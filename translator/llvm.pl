% BAM -> textual LLVM. Initial instruction slice; unknown instructions fail
% closed. References: Appendix C instr/1 and 1.0 back_end arithmetic.cpp.
:- module(bam_llvm, [translate/2, entry_symbol/2]).
:- use_module(config).
:- use_module(control).
:- use_module(assertions).
:- use_module(library(error)).
:- thread_local current_plan/1.

% SSA names are local to each function and all BAM writes go to offboard
% memory immediately, including before every guaranteed tail transfer.
translate(Instructions, Path) :-
    must_be(list,Instructions),maplist(validate_instruction,Instructions),
    control_plan(Instructions,Plan),
    setup_call_cleanup(asserta(current_plan(Plan),Ref),
        with_output_to(string(Text),emit_module(Plan)),erase(Ref)),
    assert_local_values(Text),
    setup_call_cleanup(open(Path, write, Stream),
        format(Stream,'~s',[Text]), close(Stream)).

validate_instruction(I) :-
    must_be(ground,I),functor(I,F,A),
    ( memberchk(F/A,[procedure/1,simple_procedure/1,label/1,return/0,
                    simple_return/0,call/1,simple_call/1,jump/1,jump/5,
                    jump_ind/1,equal/3,fail/0,move/2,deref/2,push/3,pad/1,
                    adda/3,nop/0,pragma/1,allocate/1,deallocate/1,choice/3,
                    cut/1,trail/1,trail_bda/1]) -> true
    ; I=..[Op,ti,_,_,_],arithmetic_opcode(Op,_) -> true
    ; I=not(ti,_,_) -> true
    ; throw(error(unsupported_bam(I),_)) ).

emit_module(Plan) :-
    flag(aq_ssa, _, 0), word_type(W), word_bytes(Align),
    format('; Aquarius BAM continuation-passing LLVM~n'),
    deref_helper(W, Align),
    fail_helper,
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
    forall((split(Plan,I,S),I\=Entry),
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
control_instruction(jump(Type,Condition,A,B,Label),I,Plan) :-
    comparison_operand(Type,A,X), comparison_operand(Type,B,Y),
    comparison(Condition,Op), compare_words(Op,X,Y,Test), target(Plan,Label,To),
    Next is I+1,
    format('  br i1 ~w, label %b~d, label %b~d~n',[Test,To,Next]).
control_instruction(equal(A,B,Label),I,Plan) :-
    value(A,X),value(B,Y),compare_words(ne,X,Y,Test),target(Plan,Label,To),Next is I+1,
    format('  br i1 ~w, label %b~d, label %b~d~n',[Test,To,Next]).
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
    value(Source,V),load_register(hb,HB),compare_words(ult,V,HB,Older),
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

arithmetic_opcode(add,add).
arithmetic_opcode(sub,sub).
arithmetic_opcode(mul,mul).
arithmetic_opcode(and,and).
arithmetic_opcode(or,or).
arithmetic_opcode(xor,xor).
% Division and shifts await checked lowering: LLVM poison must not leak
% into BAM semantics for exceptional divisors or out-of-range shift counts.

fresh(V) :- flag(aq_ssa,N,N+1), format(atom(V),'%v~d',[N]).
binary(Op,A,B,R) :-
    fresh(R), word_type(W), format('  ~w = ~w ~w ~w, ~w~n',[R,Op,W,A,B]).
register_index(Reg, Index) :-
    integer(Reg), Reg>=0, parameter('AQ_R0',Base),
    parameter('AQ_OFFBOARD_SIZE',Size), Index is Base+Reg, Index<Size, !.
register_index(Reg, Index) :-
    memberchk(Reg-Key,[h-'AQ_H',hb-'AQ_HB',tr-'AQ_TR',e-'AQ_E',
                      b-'AQ_B',cp-'AQ_CP',tmp_cp-'AQ_TCP',
                      sda_queue_next-'AQ_SDA_NEXT']), parameter(Key,Index), !.
register_index(Reg, _) :- throw(error(unknown_register(Reg),_)).
register_address(Reg, P) :-
    register_index(Reg,I), fresh(P), word_type(W),
    format('  ~w = getelementptr ~w, ptr %regs, ~w ~d~n',[P,W,W,I]).
load_register(Reg,V) :- register_address(Reg,P), load_pointer(P,V).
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
value(&(Label),V) :- !,
    current_plan(Plan), target(Plan,Label,I), split(Plan,I,Symbol), code_word(Symbol,V).
value([Source],V) :- !, value(Source,A), pointer(A,P), load_pointer(P,V).
value(tint^N,V) :- !, must_be(integer,N), tagged_constant(N,V).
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
