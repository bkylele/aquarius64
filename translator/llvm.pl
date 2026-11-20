% BAM -> textual LLVM. Initial instruction slice; unknown instructions fail
% closed. References: Appendix C instr/1 and 1.0 back_end arithmetic.cpp.
:- module(bam_llvm, [translate/2]).
:- use_module(config).
:- use_module(library(error)).

% At this stage one entry is accepted; control-flow splitting is the next
% increment. SSA names are local to this function and all BAM writes go to
% offboard memory immediately, including before the guaranteed tail transfer.
translate([procedure(_)|Instructions], Path) :-
    must_be(list, Instructions),
    setup_call_cleanup(open(Path, write, Stream),
        with_output_to(Stream, emit_module(Instructions)), close(Stream)).

emit_module(Instructions) :-
    flag(aq_ssa, _, 0), word_type(W), word_bytes(Align),
    format('; Aquarius BAM instruction slice~n'),
    deref_helper(W, Align),
    parameter('AQ_ATOMIC_TAG_BITS', TagBits), CodeAlign is 1<<TagBits,
    format('define tailcc void @aq_test(ptr %regs) align ~d {~nentry:~n',[CodeAlign]),
    emit_sequence(Instructions),
    format('}~n').

emit_sequence([return]) :- !,
    load_register(cp, CP), word_type(W), fresh(P),
    format('  ~w = inttoptr ~w ~w to ptr~n', [P,W,CP]),
    format('  musttail call tailcc void ~w(ptr %regs)~n  ret void~n', [P]).
emit_sequence([I|Is]) :- !,
    ( instruction(I) -> true ; throw(error(unsupported_bam(I), _)) ),
    emit_sequence(Is).
emit_sequence([]) :- throw(error(missing_return, _)).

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
                      b-'AQ_B',cp-'AQ_CP',tmp_cp-'AQ_TCP']), parameter(Key,Index), !.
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
store([Source],V) :- !, value(Source,Address), pointer(Address,P), store_pointer(P,V).
store(D,_) :- throw(error(unsupported_destination(D),_)).
pointer(Address,P) :-
    parameter('AQ_POINTER_TAG_BITS',Bits), Mask is -(1<<Bits),
    binary(and,Address,Mask,U), fresh(P), word_type(W),
    format('  ~w = inttoptr ~w ~w to ptr~n',[P,W,U]).
value(r(Reg),V) :- !, load_register(Reg,V).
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
