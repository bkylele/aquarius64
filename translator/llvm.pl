% BAM -> textual LLVM. Initial instruction slice; unknown instructions fail
% closed. References: Appendix C instr/1 and 1.0 back_end arithmetic.cpp.
:- module(bam_llvm, [translate/2, translate/3, entry_symbol/2]).
:- use_module(config).
:- use_module(control).
:- use_module(assertions).
:- use_module(library(error)).

% SSA names are local to each function and all BAM writes go to offboard
% memory immediately, including before every guaranteed tail transfer.
translate(Instructions, Path) :-
    translate(Instructions, [], Path).
translate(Instructions, Externals, Path) :-
    must_be(list,Instructions),maplist(validate_instruction,Instructions),
    control_plan(Instructions,Externals,Plan),
    % A backtrackable global: b_getval/2 returns the plan without copying it
    % (a database fact would copy the whole plan on every access).
    b_setval(aq_current_plan,Plan),
    % Emit straight to the file and check it by streaming: modules of
    % millions of lines must not be held in memory.
    setup_call_cleanup(open(Path, write, Stream),
        with_output_to(Stream, emit_module(Plan)), close(Stream)),
    catch(assert_local_values_file(Path), E, (delete_file(Path), throw(E))).

validate_instruction(I) :-
    must_be(ground,I),functor(I,F,A),
    ( memberchk(F/A,[procedure/1,simple_procedure/1,label/1,return/0,
                    simple_return/0,call/1,simple_call/1,jump/1,jump/5,
                    jump_ind/1,equal/3,fail/0,move/2,deref/2,push/3,pad/1,
                    adda/3,nop/0,pragma/1,allocate/1,deallocate/1,choice/3,
                    cut/1,trail/1,trail_bda/1,entry/2,test/4,hash/3,
                    switch/5,unify/5,unify_atomic/3,ord/3,val/3,val/4,
                    queue_sda/2,step/0,i2f/2,f2i/2,call_c/1]) -> true
    ; I=..[Op,ti,_,_,_],arithmetic_opcode(Op,_) -> true
    ; I=..[Op,tf,_,_,_],float_opcode(Op,_) -> true
    ; I=..[Op,Type,_,_,_],memberchk(Op,[sll,sra]),memberchk(Type,[ti,nt]) -> true
    ; I=..[Op,Type,_,_,_],memberchk(Op,[div,mod]),memberchk(Type,[ti,nt]) -> true
    ; I=..[Op,nt,_,_,_],memberchk(Op,[add,sub]) -> true
    ; I=not(ti,_,_) -> true
    ; throw(error(unsupported_bam(I),_)) ).

emit_module(Plan) :-
    flag(aq_ssa, _, 0), word_type(W), word_bytes(Align),
    format('; Aquarius BAM continuation-passing LLVM~n'),
    format('declare i32 @aq_runtime_service(ptr, ~w, i32)~n',[W]),
    format('declare i1 @llvm.expect.i1(i1, i1)~n'),
    deref_helper(W, Align),
    float_box_helper,
    fail_helper,
    forall((split(Plan,I,S),I < -1),format('declare tailcc void @~w(ptr)~n',[S])),
    forall((split(Plan,Entry,Symbol),Entry>=0),emit_function(Plan,Entry,Symbol)).

emit_function(Plan,Entry,Symbol) :-
    flag(aq_ssa,_,0),
    parameter('AQ_ATOMIC_TAG_BITS', TagBits), CodeAlign is 1<<TagBits,
    format('define tailcc void @~w(ptr %regs) align ~d {~nentry:~n',[Symbol,CodeAlign]),
    format('  br label %b~d~n',[Entry]),
    function_nodes(Plan,Entry,Nodes),
    forall(member(I,Nodes),emit_node(Plan,I)),
    % Separate transfer blocks let conditional branches target another entry
    % without a phi or an SSA value crossing the musttail boundary.
    function_exits(Plan,Nodes,Exits),
    forall((member(I,Exits),split(Plan,I,S)),
      (format('b~d:~n',[I]),tail_call(S))),
    format('}~n').

emit_node(Plan,I) :-
    node(Plan,I,Term), format('b~d:~n',[I]),
    ( control_instruction(Term,I,Plan) -> true
    ; instruction(Term) -> Next is I+1, format('  br label %b~d~n',[Next])
    ; throw(error(unsupported_bam(Term),_)) ).
tail_call(Symbol) :-
    format('  musttail call tailcc void @~w(ptr %regs)~n  ret void~n',[Symbol]).
indirect_transfer(V) :-
    word_type(W), fresh(P), format('  ~w = inttoptr ~w ~w to ptr~n',[P,W,V]),
    format('  musttail call tailcc void ~w(ptr %regs)~n  ret void~n',[P]).
control_instruction(return,_,_) :- load_register(cp,V), indirect_transfer(V).
control_instruction(fail,_,_) :- tail_call(aq_fail).
control_instruction(simple_return,_,_) :- load_register(tmp_cp,V), indirect_transfer(V).
control_instruction(jump_ind(Source),_,_) :- value(Source,V), indirect_transfer(V).
control_instruction(call(Label),I,Plan) :- emit_call(cp,Label,I,Plan).
control_instruction(simple_call(Label),I,Plan) :- emit_call(tmp_cp,Label,I,Plan).
control_instruction(jump(Label),_,Plan) :-
    target(Plan,Label,I), format('  br label %b~d~n',[I]).
control_instruction(jump(tf,Condition,A,B,Label),I,Plan) :- !,
    float_value(A,X),float_value(B,Y),float_comparison(Condition,Op),
    float_type(F),fresh(Test),
    format('  ~w = fcmp ~w ~w ~w, ~w~n',[Test,Op,F,X,Y]),
    target(Plan,Label,To),Next is I+1,
    format('  br i1 ~w, label %b~d, label %b~d~n',[Test,To,Next]).
control_instruction(jump(Type,Condition,A,B,Label),I,Plan) :-
    comparison_operand(Type,A,X), comparison_operand(Type,B,Y),
    comparison(Condition,Op), compare_words(Op,X,Y,Test), target(Plan,Label,To),
    Next is I+1,
    format('  br i1 ~w, label %b~d, label %b~d~n',[Test,To,Next]).
control_instruction(equal(A,B,Label),I,Plan) :-
    value(A,X),value(B,Y),compare_words(ne,X,Y,Test),target(Plan,Label,To),Next is I+1,
    format('  br i1 ~w, label %b~d, label %b~d~n',[Test,To,Next]).
control_instruction(test(Condition,Tag,Source,Label),I,Plan) :-
    value(Source,V),tag_test(Condition,Tag,V,Test),target(Plan,Label,To),Next is I+1,
    format('  br i1 ~w, label %b~d, label %b~d~n',[Test,To,Next]).
control_instruction(switch(Tag,Source,Var,Tagged,Other),_,Plan) :-
    value(Source,V),tag_test(eq,Tag,V,T),fresh_label(CheckVar),
    target(Plan,Tagged,To),target(Plan,Var,VTo),target(Plan,Other,OTo),
    format('  br i1 ~w, label %b~d, label %~w~n~w:~n',[T,To,CheckVar,CheckVar]),
    tag_test(eq,tvar,V,IsVar),format('  br i1 ~w, label %b~d, label %b~d~n',[IsVar,VTo,OTo]).
control_instruction(hash(Kind,Source,Pairs),I,Plan) :-
    (Kind==structure -> value([Source],V) ; Kind==denumerable -> value(Source,V)
    ; throw(error(unsupported_hash_kind(Kind),_))),
    forall(member(Key-Label,Pairs),
      (value(Key,K),compare_words(eq,V,K,Eq),fresh_label(Next),target(Plan,Label,To),
       format('  br i1 ~w, label %b~d, label %~w~n~w:~n',[Eq,To,Next,Next]))),
    N is I+1,format('  br label %b~d~n',[N]).
% unify_atomic is the 1.0 untrailed assignment/comparison primitive, not
% general unification: its variable cell need not have been initialized.
control_instruction(unify_atomic(A,B,Label),I,Plan) :-
    value(A,X),value(B,Y),tag_test(eq,tvar,X,Var),
    fresh_label(Bind),fresh_label(Check),N is I+1,target(Plan,Label,To),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Var,Bind,Check,Bind]),
    pointer(X,P),store_pointer(P,Y),format('  br label %b~d~n~w:~n',[N,Check]),
    compare_words(eq,X,Y,Same),
    format('  br i1 ~w, label %b~d, label %b~d~n',[Same,N,To]).
% Runtime-BAM extension (runtime/bam/*.b only), the counterpart of the MIPS
% intermediate call_c macro (back_end macros.cpp): every BAM register is
% already in offboard memory, so the native routine sees the whole state.
% Natives continue, fail through the current choicepoint, or have already
% recorded a runtime exit status.
control_instruction(call_c(Name),I,_) :-
    native_id(Name,Id),parameter('AQ_SERVICE_NATIVE',Service),
    word_type(W),fresh(R),
    format('  ~w = call i32 @aq_runtime_service(ptr %regs, ~w ~d, i32 ~d)~n',[R,W,Id,Service]),
    parameter('AQ_NATIVE_CONTINUE',Continue),parameter('AQ_NATIVE_FAIL',Fail),
    fresh_label(Failed),fresh_label(Exit),Next is I+1,
    format('  switch i32 ~w, label %~w [ i32 ~d, label %b~d~n    i32 ~d, label %~w ]~n',
           [R,Exit,Continue,Next,Fail,Failed]),
    format('~w:~n',[Failed]),tail_call(aq_fail),format('~w:~n  ret void~n',[Exit]).
% MIPS unification.cpp unify/5: the modes are dispatched as in the 1.0
% back end, every case with a variable is inline, and only nonvar/nonvar
% calls the general unifier (support.cpp general_unify, runtime/unify.c).
control_instruction(unify(A,B,MA,MB,Label),I,Plan) :-
    memberchk(MA,[any,var,nonvar]),memberchk(MB,[any,var,nonvar]),
    value(A,X),value(B,Y),N is I+1,target(Plan,Label,To),
    format(atom(Done),'b~d',[N]),format(atom(Fail),'b~d',[To]),
    unify_dispatch(MA,MB,A-X,B-Y,Done-Fail).

unify_dispatch(nonvar,nonvar,S1,S2,K) :- unify_mode(nonvar,nonvar,S1,S2,K).
unify_dispatch(nonvar,var,S1,S2,K) :- unify_mode(nonvar,var,S1,S2,K).
unify_dispatch(nonvar,any,S1,S2,K) :- unify_mode(nonvar,any,S1,S2,K).
unify_dispatch(var,nonvar,S1,S2,K) :- unify_mode(nonvar,var,S2,S1,K).
unify_dispatch(var,var,S1,S2,K) :- unify_mode(var,var,S1,S2,K).
unify_dispatch(var,any,S1,S2,K) :- unify_mode(var,any,S1,S2,K).
unify_dispatch(any,nonvar,S1,S2,K) :- unify_mode(nonvar,any,S2,S1,K).
unify_dispatch(any,var,S1,S2,K) :- unify_mode(var,any,S2,S1,K).
unify_dispatch(any,any,S1,S2,K) :- unify_mode(any,any,S1,S2,K).

% Each case ends by branching to Done (success) or Fail.
unify_mode(nonvar,nonvar,_-X,_-Y,K) :- general_unify(X,Y,K).
unify_mode(nonvar,var,_-X,S2-Y,Done-_) :-
    pointer(Y,P),store_pointer(P,X),trail_word(Y,variable),
    unify_register_result(S2,X),format('  br label %~w~n',[Done]).
unify_mode(nonvar,any,S1,S2-Y,K) :-
    unify_if_var(Y,unify_mode(nonvar,var,S1,S2-Y,K),unify_mode(nonvar,nonvar,S1,S2-Y,K)).
unify_mode(var,var,_-X,_-Y,Done-_) :-
    compare_words(uge,X,Y,Younger),fresh_label(BindX),fresh_label(BindY),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Younger,BindX,BindY,BindX]),
    pointer(X,PX),store_pointer(PX,Y),trail_word(X,variable),
    format('  br label %~w~n~w:~n',[Done,BindY]),
    pointer(Y,PY),store_pointer(PY,X),trail_word(Y,variable),
    format('  br label %~w~n',[Done]).
unify_mode(var,any,S1,S2-Y,K) :-
    unify_if_var(Y,unify_mode(var,var,S1,S2-Y,K),unify_mode(nonvar,var,S2-Y,S1,K)).
unify_mode(any,any,S1,S2-Y,K) :-
    unify_if_var(Y,unify_mode(var,any,S2-Y,S1,K),unify_mode(nonvar,any,S2-Y,S1,K)).

unify_if_var(V,IfVar,Else) :-
    tag_test(eq,tvar,V,Var),fresh_label(L1),fresh_label(L2),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Var,L1,L2,L1]),
    call(IfVar),format('~w:~n',[L2]),call(Else).

% support.cpp general_unify compares the two words first; equal words
% unify, and unequal words unify only when both are compound. Otherwise
% the runtime unifier binds and trails as the MIPS routine does.
general_unify(X,Y,Done-Fail) :-
    compare_words(eq,X,Y,Same),fresh_label(Differ),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Same,Done,Differ,Differ]),
    compound_test(X,CX),compound_test(Y,CY),fresh(Both),fresh_label(Call),
    format('  ~w = and i1 ~w, ~w~n',[Both,CX,CY]),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Both,Call,Fail,Call]),
    load_register(u0,Old),store(r(u0),Y),fresh(Result),word_type(W),
    format('  ~w = call i32 @aq_runtime_service(ptr %regs, ~w ~w, i32 4)~n',[Result,W,X]),
    store(r(u0),Old),fresh(Ok),fresh_label(Check),fresh_label(Error),
    format('  ~w = icmp eq i32 ~w, 0~n',[Ok,Result]),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Ok,Done,Check,Check]),
    fresh(Failed),format('  ~w = icmp eq i32 ~w, 1~n',[Failed,Result]),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Failed,Fail,Error,Error]),
    fresh(Exit),format('  ~w = call i32 @aq_runtime_service(ptr %regs, ~w 2, i32 5)~n  ret void~n',[Exit,W]).
compound_test(V,T) :-
    tag_test(eq,tlst,V,L),tag_test(eq,tstr,V,S),fresh(T),
    format('  ~w = or i1 ~w, ~w~n',[T,L,S]).

% MIPS unification.cpp unify(nonvar,var,...) also overwrites the variable
% operand's register with the value (TG 1/12/93). Permanent/memory operands
% are loaded into temporaries by the original back end, so only explicit
% registers get this update.
unify_register_result(r(R),V) :- !, store(r(R),V).
unify_register_result(_,_).

tag_test(Condition,Tag,V,Test) :-
    memberchk(Tag-Key,[tvar-'AQ_TVAR',tlst-'AQ_TLST',tstr-'AQ_TSTR',
                       tflt-'AQ_TFLT',tint-'AQ_TINT',tatm-'AQ_TATM']),parameter(Key,T),
    (memberchk(Tag,[tint,tatm]) -> parameter('AQ_ATOMIC_TAG_BITS',Bits)
    ; Tag==tflt -> parameter('AQ_FLOAT_TAG_BITS',Bits)
    ; parameter('AQ_POINTER_TAG_BITS',Bits)),Mask is (1<<Bits)-1,
    binary(and,V,Mask,Actual),comparison(Condition,Op),compare_words(Op,Actual,T,Test).
emit_call(Register,Label,I,Plan) :-
    Next is I+1, split(Plan,Next,Continuation), code_word(Continuation,CP),
    store(r(Register),CP), target(Plan,Label,Target), split(Plan,Target,Symbol),
    tail_call(Symbol).
code_word(Symbol,V) :-
    fresh(V), word_type(W), format('  ~w = ptrtoint ptr @~w to ~w~n',[V,Symbol,W]).
comparison_operand(ti,X,V) :- integer_value(X,V).
comparison_operand(nt,X,V) :- raw_value(X,V).
comparison(eq,eq).
comparison(ne,ne).
comparison(lts,slt).
comparison(les,sle).
comparison(gts,sgt).
comparison(ges,sge).
comparison(ltu,ult).
comparison(leu,ule).
comparison(gtu,ugt).
comparison(geu,uge).
compare_words(Op,A,B,R) :-
    fresh(R), word_type(W), format('  ~w = icmp ~w ~w ~w, ~w~n',[R,Op,W,A,B]).

instruction(procedure(_)).
instruction(simple_procedure(_)).
instruction(label(_)).
instruction(nop).
instruction(pragma(_)).
instruction(move(Source, Destination)) :- value(Source, V), store(Destination, V).
% 1.0 arithmetic.cpp MIPS ord_register/3 and val/3,4. Ordinals are raw
% words; integer ordinals retain their sign. Atom ordinals exclude arity.
instruction(ord(integer,S,D)) :-
    value(S,V),parameter('AQ_ATOMIC_TAG_BITS',Bits),binary(ashr,V,Bits,R),store(D,R).
instruction(ord(atom,S,D)) :-
    value(S,V),parameter('AQ_ATOMIC_TAG_BITS',T),parameter('AQ_SYMBOL_ARITY_BITS',A),
    Bits is T+A,binary(lshr,V,Bits,R),store(D,R).
instruction(ord(arity,S,D)) :-
    value(S,V),parameter('AQ_ATOMIC_TAG_BITS',T),parameter('AQ_SYMBOL_ARITY_BITS',A),
    binary(lshr,V,T,R),Mask is (1<<A)-1,binary(and,R,Mask,N),store(D,N).
instruction(val(tint,S,D)) :- value(S,V),encode_integer(V,T),store(D,T).
instruction(val(tatm,S,A,D)) :-
    value(S,V),value(A,Arity),parameter('AQ_SYMBOL_ARITY_BITS',Bits),
    parameter('AQ_ATOMIC_TAG_BITS',T),parameter('AQ_TATM',Tag),
    binary(shl,V,Bits,N),binary(add,N,Arity,F),binary(shl,F,T,U),
    binary(or,U,Tag,R),store(D,R).
instruction(i2f(S,D)) :-
    value(S,Tagged),parameter('AQ_ATOMIC_TAG_BITS',Bits),binary(ashr,Tagged,Bits,V),
    fresh(FV),word_type(W),float_type(F),
    format('  ~w = sitofp ~w ~w to ~w~n',[FV,W,V,F]),box_float(FV,T),store(D,T).
% MIPS f2i uses trunc.w.s, then tags the native signed word. Guard the
% conversion before fptosi: LLVM's out-of-range/NaN poison is never allowed
% to become a BAM value. Invalid conversion uses the embedding error exit
% until the original fatal arithmetic signal/reporting path is ported.
instruction(f2i(S,D)) :-
    float_value(S,V),float_type(F),word_type(W),parameter('AQ_WORD_BITS',Bits),
    Limit is float(1<<(Bits-1)),Low is -Limit,
    format(atom(HiText),'~17e',[Limit]),format(atom(LoText),'~17e',[Low]),
    fresh(Above),fresh(Below),fresh(Valid),fresh_label(Ok),fresh_label(Error),
    format('  ~w = fcmp oge ~w ~w, ~w~n',[Above,F,V,LoText]),
    format('  ~w = fcmp olt ~w ~w, ~w~n',[Below,F,V,HiText]),
    format('  ~w = and i1 ~w, ~w~n',[Valid,Above,Below]),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Valid,Ok,Error,Error]),
    fresh(Exit),format('  ~w = call i32 @aq_runtime_service(ptr %regs, ~w 2, i32 5)~n  ret void~n~w:~n',[Exit,W,Ok]),
    fresh(N),format('  ~w = fptosi ~w ~w to ~w~n',[N,F,V,W]),encode_integer(N,T),store(D,T).
instruction(Instruction) :-
    Instruction=..[Op,tf,A,B,D],float_opcode(Op,LLVM),
    float_value(A,X),float_value(B,Y),fresh(R),float_type(F),
    format('  ~w = ~w ~w ~w, ~w~n',[R,LLVM,F,X,Y]),box_float(R,T),store(D,T).
instruction(deref(Source, Destination)) :-
    value(Source, V), fresh(R), word_type(W),
    format('  ~w = call ~w @aq_deref(~w ~w)~n', [R,W,W,V]), store(Destination,R).
instruction(push(Source, r(Reg), Increment)) :-
    must_be(positive_integer, Increment), value(Source,V), load_register(Reg,P),
    pointer(P, Address), store_pointer(Address,V),
    word_bytes(Bytes), Offset is Increment*Bytes, binary(add,P,Offset,Next),
    store(r(Reg),Next).
instruction(pad(N)) :- instruction(adda(r(h),N,r(h))).
instruction(adda(Source, Offset, Destination)) :-
    value(Source,V), raw_value(Offset,O), word_bytes(Bytes),
    binary(mul,O,Bytes,Delta), binary(add,V,Delta,Result), store(Destination,Result).
instruction(Instruction) :-
    Instruction =.. [Op,ti,A,B,D], arithmetic_opcode(Op,LLVM),
    integer_value(A,VA), integer_value(B,VB),
    binary(LLVM,VA,VB,R), encode_integer(R,Tagged), store(D,Tagged).
instruction(not(ti,A,D)) :-
    integer_value(A,VA), binary(xor,VA,-1,R), encode_integer(R,T), store(D,T).
% MIPS arithmetic.cpp add(nt,...)/sub(nt,...): wrapping raw word arithmetic
% (addu/subu), no decoding or tagging.
instruction(Instruction) :-
    Instruction=..[Op,nt,A,B,D],memberchk(Op,[add,sub]),
    value(A,X),value(B,Y),binary(Op,X,Y,R),store(D,R).
% 1.0 arithmetic.cpp MIPS sll/sra: negative counts reverse direction;
% sll reverses to LOGICAL right shift, sra to left shift. Model the
% variable-count machine operation at the configured word width, including
% its low-bit count mask. Both LLVM shifts therefore have defined counts.
instruction(Instruction) :-
    Instruction=..[Op,Type,A,B,D],memberchk(Op,[sll,sra]),memberchk(Type,[ti,nt]),
    native_integer_operand(Type,A,X),native_integer_operand(Type,B,Count),
    compare_words(slt,Count,0,Negative),binary(sub,0,Count,Negated),
    select_word(Negative,Negated,Count,Magnitude),
    parameter('AQ_WORD_BITS',Width),Mask is Width-1,
    binary(and,Magnitude,Mask,Amount),
    ( Op=sll -> Forward=shl,Reverse=lshr ; Forward=ashr,Reverse=shl ),
    binary(Forward,X,Amount,F),binary(Reverse,X,Amount,R),
    select_word(Negative,R,F,Result),
    ( Type=ti -> encode_integer(Result,T) ; T=Result ),store(D,T).
% MIPS arithmetic.cpp div/mod: truncating quotient and dividend-signed
% remainder. The developer approved correcting its constant-numerator div
% operand reversal; literal and register forms use the same order here.
instruction(Instruction) :-
    Instruction=..[Op,Type,A,B,D],memberchk(Op,[div,mod]),memberchk(Type,[ti,nt]),
    native_integer_operand(Type,A,X),native_integer_operand(Type,B,Y),
    compare_words(eq,Y,0,Zero),parameter('AQ_WORD_BITS',Width),
    Min is -(1<<(Width-1)),compare_words(eq,X,Min,MinX),
    compare_words(eq,Y,-1,MinusOne),fresh(Overflow),fresh(Invalid),
    format('  ~w = and i1 ~w, ~w~n',[Overflow,MinX,MinusOne]),
    format('  ~w = or i1 ~w, ~w~n',[Invalid,Zero,Overflow]),
    fresh_label(Error),fresh_label(Ok),word_type(W),fresh(Exit),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Invalid,Error,Ok,Error]),
    format('  ~w = call i32 @aq_runtime_service(ptr %regs, ~w 2, i32 5)~n  ret void~n~w:~n',[Exit,W,Ok]),
    ( Op=div -> LLVM=sdiv ; LLVM=srem ),binary(LLVM,X,Y,R),
    ( Type=ti -> encode_integer(R,T) ; T=R ),store(D,T).
% MIPS procedural.cpp allocate/deallocate: upward-growing BAM stack,
% environment above max(E,B), old E and CP in its last two words.
instruction(allocate(N)) :-
    must_be(nonneg,N), load_register(e,E), load_register(b,B),
    compare_words(ugt,E,B,C), fresh(Base), word_type(W),
    format('  ~w = select i1 ~w, ~w ~w, ~w ~w~n',[Base,C,W,E,W,B]),
    parameter('AQ_ENV_E',Header), Size is N+Header,
    offset_word(Base,Size,End),
    parameter('AQ_ENV_E',EO), NegE is -EO, memory_at(End,NegE,EP), store_pointer(EP,E),
    load_register(cp,CP), parameter('AQ_ENV_CP',CO), NegCP is -CO,
    memory_at(End,NegCP,CPP), store_pointer(CPP,CP), store(r(e),End).
% MIPS procedural.cpp entry/2 calls handle_overflows with ActiveRegs when
% the overflow flag is set. Here the flag is set by no timer, so the entry
% compares each dynamic section's end with its soft limit (AQ_LIMIT_*,
% published by the runtime) and calls the overflow handler only when one is
% reached or the flag is set. No hidden registers need spilling.
instruction(entry(_,Active)) :-
    must_be(nonneg,Active),parameter('AQ_OFFBOARD_SIZE',Size),parameter('AQ_R0',R0),
    (Active =< Size-R0 -> true ; throw(error(invalid_active_registers(Active),_))),
    word_type(W),
    findall(T,( member(End-Limit,[h-'AQ_LIMIT_HEAP',tr-'AQ_LIMIT_TRAIL',
                  e-'AQ_LIMIT_STACK',b-'AQ_LIMIT_STACK',firm_heap_next-'AQ_LIMIT_FIRM',
                  system_heap_next-'AQ_LIMIT_SYSTEM',atom_count-'AQ_LIMIT_ATOMS',
                  sda_queue_next-'AQ_LIMIT_SDA']),
                load_register(End,V), load_offboard(Limit,L), fresh(T),
                format('  ~w = icmp uge ~w ~w, ~w~n',[T,W,V,L]) ),Tests),
    load_offboard('AQ_OVERFLOW',Flag), fresh(Pending),
    format('  ~w = icmp ne ~w ~w, 0~n',[Pending,W,Flag]),
    foldl(or_i1,Tests,Pending,Any),
    fresh(Expect),format('  ~w = call i1 @llvm.expect.i1(i1 ~w, i1 false)~n',[Expect,Any]),
    fresh_label(Check),fresh_label(Resume),fresh_label(Error),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Expect,Check,Resume,Check]),
    fresh(Result),fresh(Ok),
    format('  ~w = call i32 @aq_runtime_service(ptr %regs, ~w ~d, i32 3)~n',[Result,W,Active]),
    format('  ~w = icmp eq i32 ~w, 0~n',[Ok,Result]),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Ok,Resume,Error,Error]),
    fresh(Exit),format('  ~w = call i32 @aq_runtime_service(ptr %regs, ~w 2, i32 5)~n  ret void~n~w:~n',[Exit,W,Resume]).
instruction(deallocate(_)) :-
    load_register(e,E), parameter('AQ_ENV_E',EO), NegE is -EO,
    memory_at(E,NegE,EP), load_pointer(EP,OldE),
    parameter('AQ_ENV_CP',CO), NegCP is -CO, memory_at(E,NegCP,CPP),
    load_pointer(CPP,CP), store(r(cp),CP), store(r(e),OldE).
instruction(choice(1/N,Arguments,Label)) :-
    must_be(integer,N), N>1, must_be(list,Arguments),
    load_register(e,E), load_register(b,OldB), max_word(E,OldB,Base),
    length(Arguments,Count), parameter('AQ_CHOICE_LAST_ARGUMENT',Last),
    Size is Count+Last-1, offset_word(Base,Size,End),
    forall(nth0(At,Arguments,Register),
      (must_be(nonneg,Register),load_register(Register,V),
       memory_at(Base,At,P),store_pointer(P,V))),
    forall(member(Reg-Key,[h-'AQ_CHOICE_H',tr-'AQ_CHOICE_TR',
                          e-'AQ_CHOICE_E',cp-'AQ_CHOICE_CP',sda_queue_next-'AQ_CHOICE_SDA']),
      (load_register(Reg,V), choice_store(End,Key,V))),
    choice_store(End,'AQ_CHOICE_B',OldB),
    value(&(Label),Address), choice_store(End,'AQ_CHOICE_RETRY',Address),
    store(r(b),End), load_register(h,H), store(r(hb),H).
instruction(choice(I/N,Arguments,Label)) :-
    must_be(integer,I), must_be(integer,N), I>1, I=<N,
    load_register(b,B), restore_arguments(B,Arguments),
    ( I<N -> value(&(Label),Address),choice_store(B,'AQ_CHOICE_RETRY',Address)
    ; Label==fail, choice_load(B,'AQ_CHOICE_B',OldB), store(r(b),OldB),
      choice_load(OldB,'AQ_CHOICE_H',HB),store(r(hb),HB) ).
instruction(cut(Source)) :-
    value(Source,B),store(r(b),B),choice_load(B,'AQ_CHOICE_H',HB),store(r(hb),HB).
instruction(trail(Source)) :- trail_value(Source,variable).
instruction(trail_bda(Source)) :- trail_value(Source,destructive).
% MIPS unification.cpp queue_sda/2 and step: defer stores, then process in
% insertion order, conditionally trailing each previous cell value.
instruction(queue_sda(A,B)) :-
    value(A,X),value(B,Y),parameter('AQ_POINTER_TAG_BITS',Bits),Mask is -(1<<Bits),
    binary(and,X,Mask,Address),load_register(sda_queue_next,Q),
    memory_at(Q,0,P0),store_pointer(P0,Address),memory_at(Q,1,P1),store_pointer(P1,Y),
    parameter('AQ_SDA_ENTRY_WORDS',N),offset_word(Q,N,Next),store(r(sda_queue_next),Next).
instruction(step) :-
    load_register(sda_queue,Start),load_register(sda_queue_next,End),
    fresh_label(Pre),fresh_label(Loop),fresh_label(Body),fresh_label(Inc),fresh_label(Done),
    fresh(Q),fresh(Next),word_type(W),
    format('  br label %~w~n~w:~n  br label %~w~n~w:~n',[Pre,Pre,Loop,Loop]),
    format('  ~w = phi ~w [ ~w, %~w ], [ ~w, %~w ]~n',[Q,W,Start,Pre,Next,Inc]),
    compare_words(eq,Q,End,Empty),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Empty,Done,Body,Body]),
    memory_at(Q,0,AP),load_pointer(AP,Address),memory_at(Q,1,VP),load_pointer(VP,New),
    trail_word(Address,destructive),pointer(Address,Cell),store_pointer(Cell,New),
    format('  br label %~w~n~w:~n',[Inc,Inc]),
    parameter('AQ_SDA_ENTRY_WORDS',N),word_bytes(Bytes),Delta is N*Bytes,
    format('  ~w = add ~w ~w, ~d~n  br label %~w~n~w:~n',[Next,W,Q,Delta,Loop,Done]),
    store(r(sda_queue_next),Start).

max_word(A,B,V) :-
    compare_words(ugt,A,B,C), fresh(V), word_type(W),
    format('  ~w = select i1 ~w, ~w ~w, ~w ~w~n',[V,C,W,A,W,B]).
choice_pointer(B,Key,P) :- parameter(Key,Offset), Neg is -Offset,memory_at(B,Neg,P).
choice_store(B,Key,V) :- choice_pointer(B,Key,P),store_pointer(P,V).
choice_load(B,Key,V) :- choice_pointer(B,Key,P),load_pointer(P,V).
restore_arguments(B,Arguments) :-
    length(Arguments,Count),parameter('AQ_CHOICE_LAST_ARGUMENT',Last),
    First is Count+Last-1,
    forall((nth0(At,Arguments,R),R\==no),
      (Offset is At-First,memory_at(B,Offset,P),load_pointer(P,V),store(r(R),V))).
fresh_label(L) :- flag(aq_ssa,N,N+1),format(atom(L),'block~d',[N]).
trail_value(Source,Kind) :-
    value(Source,V),trail_word(V,Kind).
trail_word(V,Kind) :-
    load_register(hb,HB),compare_words(ult,V,HB,Older),
    fresh_label(Save),fresh_label(Done),
    format('  br i1 ~w, label %~w, label %~w~n~w:~n',[Older,Save,Done,Save]),
    load_register(tr,TR),pointer(V,Cell),
    (Kind==variable -> Old=V,Address=V
    ; load_pointer(Cell,Old),fresh(Address),word_type(W),
      format('  ~w = ptrtoint ptr ~w to ~w~n',[Address,Cell,W])),
    memory_at(TR,0,P0),store_pointer(P0,Address),memory_at(TR,1,P1),store_pointer(P1,Old),
    parameter('AQ_TRAIL_ENTRY_WORDS',Words),offset_word(TR,Words,Next),store(r(tr),Next),
    format('  br label %~w~n~w:~n',[Done,Done]).

% Replaces the MIPS procedure(fail) in manager/sources/Assembly/support.cpp.
% BDA trail entries are [untagged address, previous word]. The loop updates
% the real offboard TR, including the zero-entry case; no C stack is involved.
fail_helper :-
    flag(aq_ssa,_,0),parameter('AQ_ATOMIC_TAG_BITS',Bits),Align is 1<<Bits,
    format('define internal tailcc void @aq_fail(ptr %regs) align ~d {~nentry:~n',[Align]),
    load_register(b,B),
    forall(member(Reg-Key,[h-'AQ_CHOICE_H',e-'AQ_CHOICE_E',cp-'AQ_CHOICE_CP',
                          sda_queue_next-'AQ_CHOICE_SDA']),
      (choice_load(B,Key,V),store(r(Reg),V))),
    choice_load(B,'AQ_CHOICE_TR',Saved),
    format('  br label %untrail~nuntrail:~n'),
    load_register(tr,TR),compare_words(eq,TR,Saved,Finished),
    format('  br i1 ~w, label %retry, label %restore~nrestore:~n',[Finished]),
    parameter('AQ_TRAIL_ENTRY_WORDS',Words),NegWords is -Words,
    offset_word(TR,NegWords,Previous),memory_at(Previous,0,AP),load_pointer(AP,Address),
    memory_at(Previous,1,VP),load_pointer(VP,Old),pointer(Address,Cell),store_pointer(Cell,Old),
    store(r(tr),Previous),format('  br label %untrail~nretry:~n'),
    choice_load(B,'AQ_CHOICE_RETRY',Retry),indirect_transfer(Retry),format('}~n').

offset_word(Base,N,Address) :- word_bytes(Bytes), Offset is N*Bytes, binary(add,Base,Offset,Address).
memory_at(Base,N,Pointer) :- offset_word(Base,N,Address), pointer(Address,Pointer).
permanent_address(I,Pointer) :-
    must_be(nonneg,I), parameter('AQ_ENV_LAST_PERMANENT',Last), Offset is -(Last+I),
    load_register(e,E), memory_at(E,Offset,Pointer).

native_id(Name,Id) :-
    must_be(atom,Name),upcase_atom(Name,Upper),atom_concat('AQ_NATIVE_',Upper,Key),
    ( parameter(Key,Id) -> true ; throw(error(unknown_native_routine(Name),_)) ).

arithmetic_opcode(add,add).
arithmetic_opcode(sub,sub).
arithmetic_opcode(mul,mul).
arithmetic_opcode(and,and).
arithmetic_opcode(or,or).
arithmetic_opcode(xor,xor).
float_opcode(add,fadd).
float_opcode(sub,fsub).
float_opcode(mul,fmul).
float_opcode(div,fdiv).
float_comparison(eq,oeq).
float_comparison(ne,une).
float_comparison(lts,olt).
float_comparison(les,ole).
float_comparison(gts,ogt).
float_comparison(ges,oge).

fresh(V) :- flag(aq_ssa,N,N+1), format(atom(V),'%v~d',[N]).
binary(Op,A,B,R) :-
    fresh(R), word_type(W), format('  ~w = ~w ~w ~w, ~w~n',[R,Op,W,A,B]).
register_index(Reg, Index) :-
    memberchk(Reg,[u0,u1,u2,u3]), !,
    atom_codes(Reg,[_,Digit]),parameter('AQ_U0',Base),Index is Base+Digit-0'0.
register_index(Reg, Index) :-
    integer(Reg), Reg>=0, parameter('AQ_R0',Base),
    parameter('AQ_OFFBOARD_SIZE',Size), Index is Base+Reg, Index<Size, !.
register_index(Reg, Index) :-
    memberchk(Reg-Key,[h-'AQ_H',hb-'AQ_HB',tr-'AQ_TR',e-'AQ_E',
                      b-'AQ_B',cp-'AQ_CP',tmp_cp-'AQ_TCP',
                      sda_queue-'AQ_SDA_QUEUE',sda_queue_next-'AQ_SDA_NEXT',
                      name_hash_table-'AQ_NAME_HASH',atom_table-'AQ_ATOM_TABLE',
                      atom_count-'AQ_ATOM_COUNT',system_heap_next-'AQ_SYSTEM_NEXT',
                      firm_heap_next-'AQ_FIRM_NEXT',ref_id_hash_table-'AQ_REF_ID_HASH',
                      integer_key_tree-'AQ_INTEGER_KEY_TREE',stream_list-'AQ_STREAM_LIST',
                      terminal_list-'AQ_TERMINAL_LIST',current_input_stream-'AQ_CURRENT_INPUT_STREAM',
                      current_output_stream-'AQ_CURRENT_OUTPUT_STREAM',clock-'AQ_CLOCK',
                      call_block_free-'AQ_CALL_BLOCK_FREE',ref_id_hash_block_free-'AQ_REF_ID_HASH_BLOCK_FREE',
                      clause_block_free-'AQ_CLAUSE_BLOCK_FREE',record_block_free-'AQ_RECORD_BLOCK_FREE',
                      stream_block_free-'AQ_STREAM_BLOCK_FREE',state_block_free-'AQ_STATE_BLOCK_FREE',
                      terminal_block_free-'AQ_TERMINAL_BLOCK_FREE',top_level_b-'AQ_TOP_LEVEL_B']),
    parameter(Key,Index), !.
register_index(Reg, _) :- throw(error(unknown_register(Reg),_)).
register_address(Reg, P) :-
    register_index(Reg,I), fresh(P), word_type(W),
    format('  ~w = getelementptr ~w, ptr %regs, ~w ~d~n',[P,W,W,I]).
load_register(Reg,V) :- register_address(Reg,P), load_pointer(P,V).
or_i1(X,A0,A) :- fresh(A), format('  ~w = or i1 ~w, ~w~n',[A,A0,X]).
% An offboard runtime slot with no BAM register name.
load_offboard(Key,V) :-
    parameter(Key,I), fresh(P), word_type(W),
    format('  ~w = getelementptr ~w, ptr %regs, ~w ~d~n',[P,W,W,I]), load_pointer(P,V).
load_pointer(P,V) :-
    fresh(V), word_type(W), word_bytes(A),
    format('  ~w = load ~w, ptr ~w, align ~d~n',[V,W,P,A]).
store_pointer(P,V) :-
    word_type(W), word_bytes(A), format('  store ~w ~w, ptr ~w, align ~d~n',[W,V,P,A]).
store(r(Reg),V) :- !, register_address(Reg,P), store_pointer(P,V).
store(p(I),V) :- !, permanent_address(I,P), store_pointer(P,V).
store([Source],V) :- !, value(Source,Address), pointer(Address,P), store_pointer(P,V).
store(D,_) :- throw(error(unsupported_destination(D),_)).
pointer(Address,P) :-
    parameter('AQ_POINTER_TAG_BITS',Bits), Mask is -(1<<Bits),
    binary(and,Address,Mask,U), fresh(P), word_type(W),
    format('  ~w = inttoptr ~w ~w to ptr~n',[P,W,U]).
value(r(Reg),V) :- !, load_register(Reg,V).
value(p(I),V) :- !, permanent_address(I,P), load_pointer(P,V).
value(Source+Offset,V) :- integer(Offset),!,value(Source,Base),offset_word(Base,Offset,V).
value(&(Label),V) :- !,
    b_getval(aq_current_plan,Plan), target(Plan,Label,I), split(Plan,I,Symbol), code_word(Symbol,V).
value([Source],V) :- !, value(Source,A), pointer(A,P), load_pointer(P,V).
value(tint^N,V) :- !, must_be(integer,N), tagged_constant(N,V).
value(tflt^N,V) :- !,
    must_be(number,N),Float is float(N),format(atom(Text),'~17e',[Float]),box_float(Text,V).
value(N,N) :- integer(N), !.
value(Tag^(r(Reg)+Offset),V) :-
    integer(Offset), !, value(Tag^r(Reg),P), word_bytes(Bytes),
    Delta is Offset*Bytes, binary(add,P,Delta,V).
value(Tag^r(Reg),V) :-
    memberchk(Tag-Key,[tvar-'AQ_TVAR',tlst-'AQ_TLST',tstr-'AQ_TSTR']), !,
    load_register(Reg,P), parameter('AQ_POINTER_TAG_BITS',Bits), Mask is -(1<<Bits),
    binary(and,P,Mask,U), parameter(Key,T), binary(or,U,T,V).
value(Source,_) :- throw(error(unsupported_source(Source),_)).
raw_value(N,N) :- integer(N), !.
raw_value(Source,V) :- value(Source,V).
native_integer_operand(nt,S,V) :- value(S,V).
native_integer_operand(ti,S,V) :-
    value(S,T),parameter('AQ_ATOMIC_TAG_BITS',Bits),binary(ashr,T,Bits,V).
select_word(C,A,B,R) :-
    fresh(R),word_type(W),
    format('  ~w = select i1 ~w, ~w ~w, ~w ~w~n',[R,C,W,A,W,B]).
integer_value(N,N) :- integer(N), !.
integer_value(tint^N,N) :- integer(N), !.
integer_value(Source,V) :-
    value(Source,Tagged), parameter('AQ_ATOMIC_TAG_BITS',Bits), binary(ashr,Tagged,Bits,V).
encode_integer(N,T) :-
    parameter('AQ_ATOMIC_TAG_BITS',Bits), parameter('AQ_TINT',Tag),
    binary(shl,N,Bits,S), binary(or,S,Tag,T).
tagged_constant(N,V) :-
    parameter('AQ_ATOMIC_TAG_BITS',Bits), parameter('AQ_WORD_BITS',Width),
    parameter('AQ_TINT',Tag), V is ((N<<Bits) \/ Tag) /\ ((1<<Width)-1).

float_value(Source,FV) :-
    value(Source,V),parameter('AQ_FLOAT_TAG_BITS',Bits),Mask is -(1<<Bits),
    binary(and,V,Mask,Raw),fresh(FV),word_type(W),float_type(F),
    format('  ~w = bitcast ~w ~w to ~w~n',[FV,W,Raw,F]).
box_float(FV,V) :-
    fresh(V),word_type(W),float_type(F),
    format('  ~w = call ~w @aq_box_float(~w ~w)~n',[V,W,F,FV]).

% manager/sources/Assembly/support.cpp single_to_29: round the low tag
% bits to nearest, ties to even. Here IEEE doubles replace IEEE singles.
% This is the one rounding definition for constants, conversion and arithmetic.
float_box_helper :-
    word_type(W),float_type(F),parameter('AQ_FLOAT_TAG_BITS',Bits),
    parameter('AQ_TFLT',Tag),Unit is 1<<Bits,Mask is Unit-1,Keep is -Unit,Half is Unit>>1,
    format('define internal ~w @aq_box_float(~w %number) alwaysinline {~nentry:~n',[W,F]),
    format('  %raw = bitcast ~w %number to ~w~n',[F,W]),
    format('  %low = and ~w %raw, ~d~n  %base = and ~w %raw, ~d~n',[W,Mask,W,Keep]),
    format('  %above = icmp ugt ~w %low, ~d~n  %tie = icmp eq ~w %low, ~d~n',[W,Half,W,Half]),
    format('  %last = and ~w %raw, ~d~n  %odd = icmp ne ~w %last, 0~n',[W,Unit,W]),
    format('  %tieup = and i1 %tie, %odd~n  %up = or i1 %above, %tieup~n'),
    format('  %delta = select i1 %up, ~w ~d, ~w 0~n',[W,Unit,W]),
    format('  %rounded = add ~w %base, %delta~n  %tagged = or ~w %rounded, ~d~n',[W,W,Tag]),
    format('  ret ~w %tagged~n}~n',[W]).

% Transparent, pure-memory helper kept recognizable and available to LLVM
% for inlining/dereference elimination (Appendix C deref_rtn/2).
deref_helper(W,Align) :-
    parameter('AQ_POINTER_TAG_BITS',Bits), Mask is (1<<Bits)-1,
    format('define internal ~w @aq_deref(~w %initial) alwaysinline {~n',[W,W]),
    format('entry:~n  br label %loop~nloop:~n'),
    format('  %value = phi ~w [ %initial, %entry ], [ %next, %load ]~n',[W]),
    format('  %tag = and ~w %value, ~d~n',[W,Mask]),
    format('  %variable = icmp eq ~w %tag, 0~n',[W]),
    format('  br i1 %variable, label %load, label %done~nload:~n'),
    format('  %address = inttoptr ~w %value to ptr~n',[W]),
    format('  %next = load ~w, ptr %address, align ~d~n',[W,Align]),
    format('  %self = icmp eq ~w %next, %value~n',[W]),
    format('  br i1 %self, label %done, label %loop~ndone:~n'),
    format('  ret ~w %value~n}~n',[W]).
