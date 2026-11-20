/*
 * back_end/sources/Prolog/peephole.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Thomas W. Getzinger, et al
 */

#include "config.h"
#include "memory.h"
#include "cpu.h"

#if MODULAR
module	peephole.
dynamic	peep/0.
export	i5_to_i6/2.
#endif

#if SOURCE && AQUARIUS && MODULAR
:- option(analyze).
:- option(float).
:- notoption(comment).
:- dynamic peep/0.
#endif

%%%%%%%%%%%% PEEP %%%%%%%%%%%%
% SPARC peephole optimizer and instruction reorderer
% Copyright (C) 1990 Regents of the University of California
% All rights reserved.
% Modified from an original for the VLSI-BAM processor.

% Improving the results: add the most general form of optimizations that
% are applicable in special cases, making sure that the transformed code
% is never worse.

% General principles for speeding up memory operations on SPARCstation 1:
% Loads and stores are very slow (resp. 2 & 3 cycles).  Adjacent stores
% cause stalls.  Adjacent loads do not.
% 1. Separate the stores.  This allows the write buffer to empty.
%    The separation of the stores should be about 5 cycles for best results.
% 2. Never use the result of a load in the instruction immediately
%    following the load.  (Result of load = register loaded by ld or second
%    register loaded by ldd).
% Flaw of this approach: It is not always possible to have stores separated
% by the ideal of 5 cycles (i.e. not more) with local transformations.

/*

Peep is a peephole optimizer and instruction reorderer.  It is
designed to work with SPARC assembly code resulting from translated
output of the Aquarius Prolog compiler.  It produces incorrect results
when used on hand written assembly code.  Specifically, peep assumes
the following about the input code:

	branch/jmp/call delay slots are never filled with another
	branch/jmp/call instruction,

	non-executable statements do not appear between a
	branch/jmp/call and its delay slot,

	branch/jmp/call destinations are always marked with a
	procedure or label (this excludes computed jump tables).


Peep reads the entire source code from standard input, performs
several peephole passes, and writes the result to standard output.
All code transformations are local, that is, the code is repeatedly
scanned and one or more consecutive instructions are replaced with a
new set of instructions.  Even instruction reordering and branch delay
slot filling uses local transformations augmented with destination
label search.

The peephole passes are:

peep0	A few simple transformations are performed which must be done
	before the peep1 pass.  Only one scan of the code is done.


peep1	Forms double-word memory operations.  Multiple scans of the
	code are done until there is no change.

peep1_5	Bubble up increments of r(h).

peep1_8

peep2	Non-memory operations are ``bubbled-up'' to reduce load and
	store stalls.  Multiple scans are done.

peep3	Non-memory operations are ``bubbled-down'' to reduce load and
	store stalls.  Multiple scans are done.

fill_jmp_slot
	If the delay slot of a ba/jmpl/call/bt instruction is a nop,
	then an attempt is made to move the instruction before the
	ba/jmpl/call/bt instruction into the delay slot.  Only a
	single scan is done.

fill_annul_slot
	If the delay slot of a branch instruction is a nop, then
	an attempt is made to move the instruction at the branch
	destination into the delay slot.  If this is not successful,
	then the 'always delay' branches are changed into annulling
	branches and the same is attempted.  Only a single scan is done.
	This pass modifies branch labels so that it is possible
	to jump to the second instruction in a block.

The main predicates of each pass have five arguments (two hidden by
DCG notation).  The first argument is the instruction which the scan
pointer currently points at.  It is singled out to allow some degree
of first argument indexing.  The second argument is the list of the
remaining instructions.  The third argument is the list of remaining
instructions after the peephole transformation has been performed.
The two hidden DCG argument accumulate the retired (already processed)
instructions.  The last two passes which fill branch delay slots
have an additional argument pair which accumulate a list of retired
instructions (in reverse order) to allow searching for destination
labels in the backward direction.

*/

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% pass 6: peephole optimization

#if MODULAR && (MODES | SOURCE)
:- ENTRY(i5_to_i6(A,B),uninit(B),nonvar(A),nonvar(A),n).
#endif

#if SOURCE
#if MC68020 | MIPS | PARISC
i5_to_i6(I5_items, I5_items).
#endif

#if SPARC
i5_to_i6(I5_items, I5_items) :- \+ peep.
i5_to_i6(I5_items, I6_items) :- peep,
	peephole(I5_items, I6_items).

peephole(InInsts, OutInsts) :-
	peep0(InInsts, Insts1x, []),
	peep0(Insts1x, Insts2, []),
	peep1(Insts2, Insts3),
	peep1_5(Insts3, Insts3y),
	peep1_8(Insts3y, Insts3z, []),
	peep2(Insts3z, Insts4),
	peep3(Insts4, Insts5),
	fill_jmp_slot(Insts5, [], Insts6, []),
	fill_annul_slot(Insts6, [], OutInsts, []).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

peep0([]) --> [].
peep0([Inst|Insts]) -->
	peep0(Inst, Insts, NInsts), !,
	peep0(NInsts).

peep0(ba(L), [nop,label(L)|Insts], Insts) -->
	[label(L)].
% keep ba/branch/call instructions with their delay slot
peep0(DSI, [DelaySlot|Insts], Insts) -->
	{delay_slot_inst(DSI)},
	[DSI,DelaySlot].
peep0(st(R,RD), [ld(RD,R)|Insts], Insts) --> [st(R,RD)].
peep0(st(R0,RD), [ld(RD,R1)|Insts], Insts) -->
	{\+ R0 = R1},
	{( fpu_reg(R0), fpu_reg(R1) ; \+ fpu_reg(R0), \+ fpu_reg(R1) )},
	[st(R0,RD),mov(R0,R1)].
peep0(ld([e+D],t(I)), [st(t(I),[RD]),ld([e+D],t(I))|Insts], Insts) -->
	{\+ e+D = RD},
	[ld([e+D],t(I)),st(t(I),[RD])].
peep0(ld([R+D0],R0), [ld([R+D1],R1)|Insts], Insts) -->
	{stack_pointer(R)},
	{\+ R0 = R, \+ R0 = R1},
	{consecutive(R0, R1)},
	{test_double_align(R, D0, D1)},
	[ldd([R+D0],R0)].
peep0(ld([R+D1],R1), [ld([R+D0],R0)|Insts], Insts) -->
	{stack_pointer(R)},
	{\+ R1 = R, \+ R0 = R1},
	{consecutive(R0, R1)},
	{test_double_align(R, D0, D1)},
	[ldd([R+D0],R0)].
peep0(pragma(tag(_,_)), Insts, Insts) --> [].
% Reduce size of long immediates:
% Need to add a clause for negative ints that fit in 13 bits.
% Need to split symbolic sets too, for filling delay slots.
peep0(set(L,R), Insts, [mov(L,R)|Insts]) -->
  	{integer(L)},
	{-4096=<L, L=<4095}.
peep0(set(L,R), Insts, Insts) -->
  	{integer(L)},
	{L /\ 1023 =:= 0},
	{Hi is L>>10},
	[sethi(Hi,R)].
peep0(set(L,R), Insts, Insts) -->
  	{integer(L)},
	{Lo is L/\4095},
	{Hi is (L>>12)<<2},
	[sethi(Hi,R),or(R,Lo,R)].
#if CONST_TERMS
%peep0(set(L,R), Insts, Insts) -->
%	[sethi(hi(L),R),or(R,lo(L),R)].	
#endif
% Put loads and stores into standard form:
peep0(ld(R,S), Insts, Insts)  --> {standard_disp(R,SR)}, [ld(SR,S)].
peep0(ldd(R,S), Insts, Insts) --> {standard_disp(R,SR)}, [ldd(SR,S)].
peep0(st(R,S), Insts, Insts)  --> {standard_disp(S,SS)}, [st(R,SS)].
peep0(std(R,S), Insts, Insts) --> {standard_disp(S,SS)}, [std(R,SS)].
peep0(I, Insts, Insts) --> [I].

standard_disp( [R+D], [R+D]  ) :- !.
standard_disp( [R-D], [R+MD] ) :- !, MD is -D.
standard_disp( [R],   [R+0]  ).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

peep1([], []).
peep1(Insts1, Insts3) :-
	get_next_block(Insts1, Block, Insts2),
	peep1_closure(yes, Block, Insts3, Next),
	peep1(Insts2, Next).

peep1_closure(Changed, Insts, Diff, Last) :- var(Changed), !,
	make_diff(Insts, Diff, Last).
peep1_closure(_, Insts0, Insts, Next) :-
	peep1_list(Insts0, Changed, Insts1, []),
	peep1_closure(Changed, Insts1, Insts, Next).


peep1_list([], _) --> [].
peep1_list([Inst|Insts], Changed) -->
	peep1(Inst, Insts, NInsts, Changed), !,
	peep1_list(NInsts, Changed).


% keep ba/branch/call instructions with their delay slot
peep1(DSI, [DelaySlot|Insts], Insts, _) -->
	{delay_slot_inst(DSI)},
	[DSI,DelaySlot].
peep1(pragma(push(cons)), Insts, Insts, yes) --> [].
peep1(pragma(push(variable)), Insts, Insts, yes) --> [].
peep1(pragma(push(structure(_))), Insts, Insts, yes) --> [].
% The push(term(N)) pragma is used as a scan pointer in the following
% clauses to convert write mode push instructions into push double
% instructions.
peep1(pragma(push(term(0))), Insts, Insts, yes) --> [].
peep1(pragma(push(term(N))), [I|Insts], [pragma(push(term(N)))|Insts], _) -->
        {N > 0, reg_mod(I, Mod), \+ member_p(h, Mod)},
        [I].
% Increments of h will be combined together in the peep2 pass.
peep1(pragma(push(term(N))), [add(h,N2,h)|Insts],
				[pragma(push(term(NN)))|Insts], yes) -->
	{integer(N2), NN is N-(N2//4)}, % N2 is in bytes, N is in words.
	[add(h,N2,h)].
% The following group of clauses use the align pragmas to combine loads
% into load doubles.
peep1(pragma(align(R,2)), [ld([R+D0],R0),ld([R+D1],R1)|Insts], Insts, yes) -->
	{\+ R0 = R, \+ R0 = R1},
	{consecutive(R0, R1)},
	{test_double_align(R, D0, D1)},
	[ldd([R+D0],R0)].
% What if t(1) is used across these instructions?
peep1(pragma(align(R,2)), [ld([R+D0],t(0)),st(t(0),[e+D2]),
			   ld([R+D1],t(0))|Insts], Insts, yes) -->
	{test_double_align(R, D0, D1)},
	{integer(D2)},
	{\+ t(0) = R},
	{\+ (R = e, D1 = D2)},
	{consecutive(t(0), t(1))},
	[ldd([R+D0],t(0)),st(t(0),[e+D2]),mov(t(1),t(0))].
% What if t(0) is used across these instructions?
peep1(pragma(align(R,2)), [ld([R+D0],t(1)),st(t(1),[e+D2]),
			   ld([R+D1],t(1))|Insts], Insts, yes) -->
	{test_double_align(R, D0, D1)},
	{integer(D2)},
	{\+ t(1) = R},
	{\+ (R = e, D1 = D2)},
	{consecutive(t(0), t(1))},
	[ldd([R+D0],t(0)),st(t(0),[e+D2])].
peep1(pragma(align(p(_),2)), [ld([e+D],t(0)),ld([t(0)+D0],R0),ld([e+D],t(0)),
			      ld([t(0)+D1],R1)|Insts], Insts, yes) -->
	{\+ t(0) = R0, \+ e = R0, \+ R0 = R1},
	{test_double_align(t(0), D0, D1)},
	{consecutive(R0, R1)},
	[ld([e+D],t(0)),ldd([t(0)+D0],R0)].
% If none of the above clauses worked, then just remove the align pragma.
peep1(pragma(align(_,_)), Insts, Insts, yes) --> [].
% If the base pointer for the loads is e or b, then combine them.
peep1(ld([R+D0],R0), [ld([R+D1],R1)|Insts], Insts, yes) -->
	{stack_pointer(R)},
	{\+ R0 = R, \+ R0 = R1},
	{consecutive(R0, R1)},
	{test_double_align(R, D0, D1)},
	[ldd([R+D0],R0)].
peep1(ld([R+D1],R1), [ld([R+D0],R0)|Insts], Insts, yes) -->
	{stack_pointer(R)},
	{\+ R1 = R, \+ R0 = R1},
	{consecutive(R0, R1)},
	{test_double_align(R, D0, D1)},
	[ldd([R+D0],R0)].
peep1(ld([e+D0],t(0)), [ld([t(0)+0],R0),ld([e+D1],t(0)),
			  ld([t(0)+0],R1)|Insts], Insts, yes) -->
	{test_double_align(e, D0, D1)},
	{\+ R0 = e, \+ R0 = t(1)},
	{consecutive(t(0),t(1))},
	[ldd([e+D0],t(0)),ld([t(0)+0],R0),ld([t(1)+0],R1)].
peep1(ld([e+D0],t(1)), [st(R0,[t(1)+0]),ld([e+D1],t(1))|Insts],
			Insts, yes) -->
	{test_double_align(e, D0, D1)},
	{\+ R0 = t(0), \+ R0 = t(1)},
	{consecutive(t(0),t(1))},
	[ldd([e+D0],t(0)),st(R0,[t(0)+0])].
peep1(ld([e+D0],R0), [st(R0,[R0+0]),ld([e+D1],R1)|Insts], Insts, yes) -->
	{test_double_align(e, D0, D1)},
	{\+ R0 = R1},
	{consecutive(R0, R1)},
	[ldd([e+D0],R0),st(R0,[R0+0])].
peep1(st(R0,[R+D0]), [st(R1,[R+D1])|Insts], Insts, yes) -->
	{stack_pointer(R)},
	{test_double_align(R, D0, D1)},
	{consecutive(R0, R1)},
	[std(R0,[R+D0])].
peep1(mov(R,R),   Insts, Insts, yes) --> [].
% Order consecutive loads/stores according to their displacements.
% This will bring together loads/stores that then can be combined into
% their double word versions.
peep1(Load0, [Load1|Insts], [Load1,Load0|Insts], yes) -->
	{load_inst(Load0), load_inst(Load1)},
	{arg(1, Load0, [R+D0]), arg(1, Load1, [R+D1])},
	{swappable(Load0, Load1)},
	{integer(D0), integer(D1), D0 > D1}.
peep1(Store0, [Store1|Insts], [Store1,Store0|Insts], yes) -->
	{store_inst(Store0), store_inst(Store1)},
	{arg(2, Store0, [R+D0]), arg(2, Store1, [R+D1])},
	{integer(D0), integer(D1), D0 > D1}.
% A few special case peephole optimizations
peep1(st(R0,[R1+D]), [I,ld([R1+D],R)|Insts], Insts, yes) -->
	% {\+ R0 = R },
	{( fpu_reg(R0), fpu_reg(R) ; \+ fpu_reg(R0), \+ fpu_reg(R) )},
	{non_memory_inst(I), reg_mod(I, Mod)},
	{\+ imm_intersect_p([R1,R0], Mod)},
	[st(R0,[R1+D]),I,mov(R0,R)].
% Possibly bring ld([e+D0],_)/ld([e+D1],_) pairs closer together
peep1(I, [ld([e+D1],R1)|Insts], Insts, yes) -->
	{integer(D1), D1/\7 =:= 4},
	{non_memory_inst(I)},
	{swappable(I, ld([e+D1],R1))},
	[ld([e+D1],R1),I].
peep1(I, Insts, Insts, _) --> [I].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

peep1_5(Insts0, Insts) :-
	reverse(Insts0, [], Insts1),
	peep1_5a(Insts1, Insts2, []),
	peep1_5b(Insts2, Insts3, []),
	reverse(Insts3, [], Insts).

reverse([], X, X).
reverse([H|T], X, Y) :- reverse(T, [H|X], Y).

peep1_5a([]) --> !.
% keep ba/branch/call instructions with their delay slot
peep1_5a([add(R,N,R),I,DSI|Insts]) -->
	{integer(N)},
	{delay_slot_inst(DSI)}, !,
	[add(R,N,R),I,DSI],
	peep1_5a(Insts).

% combine adjacent increments (most likely increments of r(h))
peep1_5a([add(R1,N1,R1),add(R0,N0,R1)|Insts]) -->
	{integer(N1), integer(N0)},
	{N is N0+N1, valid_immediate(N)}, !,
	peep1_5a([add(R0,N,R1)|Insts]).
% ``bubble-up'' increment of r(h)
peep1_5a([add(R,N,R),I|Insts]) -->
	{integer(N)},
	{\+ non_executable(I), member_p(R, [b,e,h])},
	{\+ (I = add(X,_,X), X @< R)},
	{MN is -N, update_stack_off(I, R, MN, NI)}, !,
	[NI],
	peep1_5a([add(R,N,R)|Insts]).
peep1_5a([I|Insts]) --> [I], peep1_5a(Insts).

peep1_5b([]) --> !.
% keep ba/branch/call instructions with their delay slot
peep1_5b([add(R,N,R),I,DSI|Insts]) -->
	{integer(N)},
	{delay_slot_inst(DSI)}, !,
	[add(R,N,R),I,DSI],
	peep1_5b(Insts).
% combine adjacent increments (most likely increments of r(h))
peep1_5b([add(R1,N1,R1),add(R0,N0,R1)|Insts]) -->
	{integer(N1), integer(N0)},
	{N is N0+N1, valid_immediate(N)}, !,
	peep1_5b([add(R0,N,R1)|Insts]).
% ``bubble-up'' increment of r(h)
peep1_5b([add(R,N,R),I|Insts]) -->
	{integer(N)},
	{\+ non_executable(I), member_p(R, [b,e,h])},
	{\+ (I = add(X,_,X), X @>= R)},
	{MN is -N, update_stack_off(I, R, MN, NI)}, !,
	[NI],
	peep1_5b([add(R,N,R)|Insts]).
peep1_5b([I|Insts]) --> [I], peep1_5b(Insts).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Convert single-word stores to double-word stores:
peep1_8([]) --> [].
peep1_8([Inst|Insts]) -->
	peep1_8(Inst, Insts, NInsts), !,
	peep1_8(NInsts).

% Makes assumptions on register use that are true of compiler output,
% but not of general SPARC code (e.g. t(0) use past K in first rule).
peep1_8(I, [st(t(T1),[h+D0]),J,st(t(T2),[h+D1]),K|Insts], [K|Insts]) -->
	{reg_load_inst(I), reg_load_inst(J)},
	{test_double_align(h, D0, D1)},
	{reg_mod(I, ModI), member_p(t(T1), ModI)},
	{reg_mod(J, ModJ), member_p(t(T2), ModJ)},
	{reg_use(K, UseK), \+ member_p(t(T1), UseK), \+ member_p(t(T2), UseK)},
	% {reg_mod(K, ModK), member_p(t(N), ModK)},
	% {consecutive(t(0),t(1))},
	{replace_dest(I, t(T1), t(0), NI)},
	{replace_dest(J, t(T2), t(1), NJ)},
	[NI,NJ,std(t(0),[h+D0])].
% This one looks real shakey!
peep1_8(I, [st(R,[h+D0]),J,st(S,[h+D1]),K|Insts], [K|Insts]) -->
	{reg_load_inst(I, R)},
	{reg_load_inst(J, S)},
	{test_double_align(r(h), D0, D1)},
	{reg_check(R, S)},
	{reg_use(K, UseK), \+ member_p(S, UseK)},
	{reg_mod(K, ModK), member_p(S, ModK)},
	{consecutive(t(0), t(1))},
	{replace_dest(I, R, t(0), NI)},
	{replace_dest(J, S, t(1), NJ)},
	[NI,NJ,std(t(0),[h+D0])].
peep1_8(I, Insts, Insts) --> [I].

% Special cases that occur in Prolog code:
reg_check(R,     R) :- !. % Same register loaded.
reg_check(t(_), _).      % t(_) loaded & anything loaded.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

peep2([], []).
peep2(Insts1, Insts3) :-
	get_next_block(Insts1, Block, Insts2),
	peep2_closure(yes, Block, Insts3, Next),
	peep2(Insts2, Next).

peep2_closure(Changed, Insts, Diff, Last) :- var(Changed), !,
	make_diff(Insts, Diff, Last).
peep2_closure(_, Insts0, Insts, Next) :-
	peep2_list(Insts0, Changed, Insts1, []),
	peep2_closure(Changed, Insts1, Insts, Next).

peep2_list([], _) --> [].
peep2_list([Inst|Insts], Changed) -->
	peep2(Inst, Insts, NInsts, Changed), !,
	peep2_list(NInsts, Changed).


% keep ba/branch/call instructions with their delay slot
peep2(DSI, [DelaySlot|Insts], Insts, _) -->
	{delay_slot_inst(DSI)},
	[DSI,DelaySlot].
% combine adjacent increments (most likely increments of r(h))
peep2(add(R0,N0,R1), [add(R1,N1,R1)|Insts], Insts, yes) -->
	{integer(N0), integer(N1)},
	{N is N0+N1, valid_immediate(N)},
	[add(R0,N,R1)].
% ``bubble-up'' increment of h
peep2(I, [add(R,N,R)|Insts], Insts, yes) -->
	{integer(N)},
	{\+ non_executable(I), member_p(R, [h,b,e])},
	{\+ I = add(X,_,X)},
	{MN is -N, update_stack_off(I, R, MN, NI)},
	[add(R,N,R),NI].
% The following clauses try to place nonmemory instructions following store
% instructions.
peep2(Store1, [Store2,NonStore|Insts], [Store2|Insts], yes) -->
	{store_stall_inst(Store1)},
	{store_stall_inst(Store2)},
	{non_store_inst(NonStore)},
	{swappable(Store2, NonStore)},
	{load_check(NonStore, Store2)},
	[Store1,NonStore].
% bubble-up excess nonmemory operations (SS 1: Stores want lots of nonmem)
% peep2(Store, [NonMem0, NonMem1|Insts], [NonMem1|Insts], yes) -->
% 	{store_stall_inst(Store)},
% 	{non_memory_inst(NonMem0), non_memory_inst(NonMem1)},
% 	{swappable(Store, NonMem0)},
% 	[NonMem0,Store].
% peep2(Store, [MemOp0,MemOp1,NonMem|Insts], [MemOp0,MemOp1|Insts], yes) -->
% 	{store_stall_inst(Store), non_memory_inst(NonMem)},
% 	{memory_inst(MemOp0), memory_inst(MemOp1)},
% 	{swappable(MemOp0, NonMem)},
% 	{swappable(MemOp1, NonMem)},
% 	[Store,NonMem].
% When you get to this clause, you know that NonMem0 could not be moved up,
% so try the next nonmemory instruction.
peep2(Store, [MemOp,NonMem0,NonMem1|Insts], [MemOp,NonMem0|Insts], yes) -->
	{store_stall_inst(Store), memory_inst(MemOp)},
	{non_memory_inst(NonMem0), non_memory_inst(NonMem1)},
	{swappable(NonMem0, NonMem1)},
	{swappable(MemOp, NonMem1)},
	[Store,NonMem1].
peep2(Load, [I,NonMem|Insts], [I|Insts], yes) -->
	{load_inst(Load), non_memory_inst(NonMem)},
	{\+ non_executable(I)},
	{reg_mod(I, Mod1), \+ member_p(pc, Mod1)},
	{reg_mod(Load, Mod0)},
	{reg_use(I, Use1), intersect_p(Mod0, Use1)},
	{reg_use(NonMem, Use2), \+ intersect_p(Mod0, Use2)},
	{swappable(I, NonMem)},
	[Load,NonMem].
peep2(ld(RD,b), [ld([b+D],hb),I|Insts], Insts, yes) -->
	{\+ non_executable(I), \+ mem_store_inst(I)},
	{reg_mod(I, Mod), \+ imm_intersect_p([b,hb,pc], Mod)},
	{reg_use(I, Use), \+ member_p(hb, Use)},
	[ld(RD,b),I,ld([b+D],hb)].
peep2(ld([R+D1],R1), [NonMem,ld([R+D0],R0)|Insts], Insts, yes) -->
	{non_memory_inst(NonMem)},
	{stack_pointer(R)},
	{consecutive(R0, R1)},
	{test_double_align(R, D0, D1)},
	{swappable(NonMem, ld([R+D0],R0))},
	{\+ R1 = R},
	[ldd([R+D0],R0),NonMem].
peep2(ld([R+D0],R0), [NonMem,ld([R+D1],R1)|Insts], Insts, yes) -->
	{non_memory_inst(NonMem)},
	{stack_pointer(R)},
	{consecutive(R0, R1)},
	{test_double_align(R, D0, D1)},
	{swappable(NonMem, ld([R+D1],R1))},
	{\+ R0 = R},
	[ldd([R+D0],R0),NonMem].
% Some miscellaneous peephole rules
peep2(st(R,RD), [ld(RD,R)|Insts], [st(R,RD)|Insts], yes) --> [].
peep2(st(R0,RD), [ld(RD,R1)|Insts], Insts, yes) -->
	{\+ R0 = R1},
	{( fpu_reg(R0), fpu_reg(R1) ; \+ fpu_reg(R0), \+ fpu_reg(R1) )},
	[st(R0,RD),mov(R0,R1)].
peep2(ld(_,R), [ld([R1+D1],R)|Insts], [ld([R1+D1],R)|Insts], yes) -->
	{\+ R = R1}.
peep2(I, Insts, Insts, _) --> [I].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

peep3([], []).
peep3(Insts1, Insts3) :-
	get_next_block(Insts1, Block, Insts2),
	peep3_closure(yes, Block, Insts3, Next),
	peep3(Insts2, Next).

peep3_closure(Changed, Insts, Diff, Last) :- var(Changed), !,
	make_diff(Insts, Diff, Last).
peep3_closure(_, Insts0, Insts, Next) :-
	peep3_list(Insts0, Changed, Insts1, []),
	peep3_closure(Changed, Insts1, Insts, Next).

peep3_list([], _) --> [].
peep3_list([Inst|Insts], Changed) -->
	peep3(Inst, Insts, NInsts, Changed), !,
	peep3_list(NInsts, Changed).


% keep ba/branch/call instructions with their delay slot
peep3(DSI, [DelaySlot|Insts], Insts, _) -->
	{delay_slot_inst(DSI)},
	[DSI,DelaySlot].
% Remove NonMem0 if its result is not used.
% (This is rather slow --> speed it up?)
% peep3(NonMem0, Insts, Insts, yes) -->
% 	{non_memory_inst(NonMem0)},
% 	{split(Insts, Mids, NonMemK)},
% 	{non_memory_inst(NonMemK)},
% 	{reg_mod(NonMem0, M0)},
% 	{reg_mod(NonMemK, MK)},
% 	{subset_p(M0, MK)},
% 	{reg_use(NonMemK, UK)},
% 	{\+ intersect_p(UK, M0)},
% 	{split_test(Mids, M0)}.
% These clauses move nonmemory instructions down to minimize store and
% load stalls.
peep3(NonStore1, [NonStore2,Store,I|Insts], Insts, yes) -->
	{non_store_inst(NonStore1)},
	{non_store_inst(NonStore2)},
	% {\+ store_stall_inst(NonStore1), \+ non_executable(NonStore1)},
	% {\+ store_stall_inst(NonStore2), \+ non_executable(NonStore2)},
	{store_stall_inst(Store)},
	{swappable(NonStore1, NonStore2)},
	{swappable(NonStore1, Store)},
	{load_check(NonStore1, I)},
	[NonStore2,Store,NonStore1,I].
peep3(NonMem0, [NonMem1,Store|Insts], [NonMem1|Insts], yes) -->
	{non_memory_inst(NonMem0)},
	{non_memory_inst(NonMem1), store_stall_inst(Store)},
	{swappable(NonMem1, Store)},
	[NonMem0,Store].
peep3(NonStore, [NonMem,Store|Insts], [NonMem|Insts], yes) -->
	{non_store_inst(NonStore)},
	% {\+ store_stall_inst(NonStore), \+ non_executable(NonStore)},
	{non_memory_inst(NonMem), store_stall_inst(Store)},
	{swappable(NonMem, Store)},
	{load_check(NonStore, Store)},
	[NonStore,Store].
% Double-jump optimization (moves two instructions down at once):
% Useful when each of two single jumps would cause performance to worsen
% (so they aren't done) while the double jump makes things better.
peep3(I, [NS,NM1,S1,NM2,S2|Insts], Insts, yes) -->
	{\+ non_executable(I)},
	{non_store_inst(NS)},
	% {\+ store_stall_inst(NS), \+ non_executable(NS)},
	{non_memory_inst(NM1)},
	{store_stall_inst(S1)},
	{non_memory_inst(NM2)},
	{store_stall_inst(S2)},
	{swappable(NS, NM1)},
	{swappable(NS, S1)},
	{swappable(NM2, S2)},
	{load_check(I, NM1)},
	{load_check(NS, S2)},
	[I,NM1,S1,NS,S2,NM2].
% peep3(NonMem0, [NonMem1,Store,MemOp,I|Insts], [NonMem0,MemOp,I|Insts], 
%		yes) -->
% 	{non_memory_inst(NonMem0), non_memory_inst(NonMem1)},
% 	{store_stall_inst(Store), memory_inst(MemOp)},
% 	{\+ member_p(I, [call(_),ba(_),jmpl(_,_)])},
% 	{swappable(NonMem0, NonMem1)},
% 	{swappable(NonMem0, Store)},
% 	[NonMem1,Store].
peep3(NonMem, [Load,I|Insts], [I|Insts], yes) -->
	{load_inst(Load), non_memory_inst(NonMem)},
	{\+ non_executable(I)},
	{reg_mod(Load, Mod1), reg_use(I, Use2), intersect_p(Mod1, Use2)},
	{swappable(NonMem, Load)},
	[Load,NonMem].
peep3(NonMem0, [NonMem1,Load,JmpCall,nop|Insts], Insts, yes) -->
	{non_memory_inst(NonMem0), non_memory_inst(NonMem1)},
	{load_inst(Load)},
	{member_p(JmpCall, [call(_),ba(_),jmpl(_,_)])},
	{swappable(NonMem1, Load)},
	[NonMem0,Load,NonMem1,JmpCall,nop].
peep3(st(R,RD), [ld(RD,R)|Insts], Insts, yes) --> [st(R,RD)].
peep3(st(R0,RD), [ld(RD,R1)|Insts], Insts, yes) -->
	{\+ R0 = R1},
	{( fpu_reg(R0), fpu_reg(R1) ; \+ fpu_reg(R0), \+ fpu_reg(R1) )},
	[st(R0,RD),mov(R0,R1)].
peep3(add(R,N,R), [add(R,M,R0),st(R0,[R1+D])|Insts],
	[st(R,[R1+D]),mov(R,R0),add(R,N,R)|Insts], yes) -->
	{integer(N), integer(M), M =:= -N},
	{\+ R1 = R, \+ R1 = R0}.
peep3(add(R,N,R), [add(R,M,R0),st(R0,[R1+D])|Insts],
	[add(R,MN,R0),st(R0,[R1+D]),add(R,N,R)|Insts], yes) -->
	{integer(N), integer(M)},
	{\+ R1 = R, \+ R1 = R0},
	{MN is M+N}.
% peep3(Store, [Load,NonMem|Insts], Insts, yes) -->
% 	{store_stall_inst(Store)},
% 	{load_inst(Load)},
% 	{non_memory_inst(NonMem)},
% 	{swappable(Load,Store)},
% 	{arg(1, Load, RD0), arg(2, Store, RD1)},
% 	{no_memory_conflict(RD0, RD1)},
% 	[Load,Store,NonMem].
peep3(I, Insts, Insts, _) --> [I].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

fill_jmp_slot([], _) --> [].
fill_jmp_slot([Inst|Insts], RInsts) -->
	fill_jmp_slot(Inst, Insts, NInsts, RInsts, NRInsts), !,
	fill_jmp_slot(NInsts, NRInsts).


% keep ba/branch/call instructions with their delay slot
fill_jmp_slot(DSI, [I|Insts], Insts, RInsts, [I,DSI|RInsts]) -->
	{delay_slot_inst(DSI)},
	[DSI,I].
% keep floating point instructions with their stall slot
% (we can do better later)
fill_jmp_slot(FPI, [I|Insts], Insts, RInsts, [I,FPI|RInsts]) -->
	{fp_inst(FPI)},
	[FPI,I].
% Prevent the swap if I is a store and the instruction at the
% destination is a memory operation (a swap would create a store stall).
fill_jmp_slot(I, [ba(L),nop|Insts], Insts, RInsts, [I,ba(L)|RInsts]) -->
	{\+ non_executable(I)},
	{((store_stall_inst(I), find_label(300, L, Insts, RInsts, [DI|_])) ->
		\+ memory_inst(DI); true)},
	{swappable(I, ba(L))},
	{\+ multi_word(I)},
	[ba(L),I].
fill_jmp_slot(I, [J,nop|Insts], Insts, RInsts, [I,J|RInsts]) -->
	{\+ non_executable(I)},
	{always_delay(J)},
	{swappable(I, J)},
	{\+ multi_word(I)},
	[J,I].
fill_jmp_slot(I0, [I1,J,nop|Insts], Insts, RInsts, [I0,J,I1|RInsts]) -->
	{\+ non_executable(I0), \+ non_executable(I1)},
	{reg_mod(I1, Mod), \+ member_p(pc, Mod)},
	{always_delay(J)},
	{swappable(I0, I1), swappable(I0, J)},
	{\+ swappable(I1, J)},
	{\+ multi_word(I0)},
	[I1,J,I0].
fill_jmp_slot(I, [label(L),jmpl(RD,R),nop|Insts], Insts, RInsts,
			[nop,jmpl(RD,R),label(L),I,jmpl(RD,R)|RInsts]) -->
	{\+ non_executable(I)},
	{swappable(I, jmpl(RD,R))},
	{\+ multi_word(I)},
	[jmpl(RD,R),I,label(L),jmpl(RD,R),nop].
fill_jmp_slot(I, Insts, Insts, RInsts, [I|RInsts]) --> [I].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

fill_annul_slot([], _) --> [].
fill_annul_slot([Inst|Insts], RInsts) -->
	fill_annul_slot(Inst, Insts, NInsts, RInsts, NRInsts), !,
	fill_annul_slot(NInsts, NRInsts).


% The following clauses deal with jumps to jumps.
% Why is the check \+member_p(pc,Use) needed?
fill_annul_slot(ba(L0), [I|Insts], [BCC,I|Insts], RInsts, RInsts) -->
	{\+ I=cmp(_,_)},
	{find_bcc(300, L0, BCC, nop, Insts, RInsts)},
	{BCC\==ba(L0)}.
fill_annul_slot(ba(L0), [nop|Insts], [BCC,I|Insts], RInsts, RInsts) -->
	{find_bcc(300, L0, BCC, I, Insts, RInsts)},
	{reg_use(I, Use), \+ member_p(pc, Use)},
	{BCC\==ba(L0)}.
fill_annul_slot(BCC, [I|Insts], [NBCC,I|Insts], RInsts, RInsts) -->
	{cond_branch_always_delay(BCC, L0, NBCC, L1)},
	{find_label(300, L0, Insts, RInsts, [ba(L1),nop|_])}.
fill_annul_slot(BCC, [nop|Insts], [NBCC,I|Insts], RInsts, RInsts) -->
%	{cond_branch_always_delay(BCC, L0, NBCC, L1)},
	{to_annulled(BCC, BCC1)},
	{cond_branch_annulled(BCC1, L0, NBCC, L1)},
	{find_label(300, L0, Insts, RInsts, [ba(L1),I|_])},
	{reg_use(I, Use), \+ member_p(pc, Use)}.
fill_annul_slot(ba(L0), [I|Insts], [ba(L1),I|Insts], RInsts, RInsts) -->
	{find_label(300, L0, Insts, RInsts, [ba(L1),nop|_])},
	{L0\==L1}.
fill_annul_slot(ba(L0), [nop|Insts], [ba(L1),I|Insts], RInsts, RInsts) -->
	{find_label(300, L0, Insts, RInsts, [ba(L1),I|_])},
	{reg_use(I, Use), \+ member_p(pc, Use)},
	{(L0\==L1 ; I\==nop)}.
fill_annul_slot(ba(L), [I|Insts], [jmpl(RD,R),I|Insts], RInsts, RInsts) -->
	{find_label(300, L, Insts, RInsts, [jmpl(RD,R),nop|_])},
	{swappable(I, jmpl(RD,R))}.
fill_annul_slot(ba(L), [nop|Insts], [jmpl(RD,R),I|Insts], RInsts, RInsts) -->
	{find_label(300, L, Insts, RInsts, [jmpl(RD,R),I|_])},
	{reg_use(I, Use), \+ member_p(pc, Use)}.
% Pull in first instruction of fail routine.
% Must be changed when fail routine is modified.
fill_annul_slot(ba(fail), [nop|Insts], Insts, RInsts,
		[ld([b-Tr_offset], t(0)),ba(fail+4)|RInsts]) -->
	{Tr_offset is CHOICE_POINT_TR_OFFSET << LOG_2_BYTES_PER_WORD},
	[ba(fail+4),ld([b-Tr_offset], t(0))].
% Pull in first instruction of fail routine.
% Must be changed when fail routine is modified.
fill_annul_slot(B, [nop|Insts], Insts, RInsts,
		[ld([b-Tr_offset], t(0)),NB|RInsts]) -->
	{to_annulled(B, AB)},
	{cond_branch_annulled(AB, fail)},
	{modify_cond_branch_annulled(AB, NB)},
	{Tr_offset is CHOICE_POINT_TR_OFFSET << LOG_2_BYTES_PER_WORD},
	[NB,ld([b-Tr_offset], t(0))].
% Place the instruction at the branch destination into the delay slot
% and add one to the label value.
fill_annul_slot(B, [nop|Insts], Insts, RInsts, [I,NB|RInsts]) -->
	{to_annulled(B, AB)},
	{cond_branch_annulled(AB, L)},
	{find_label(300, L, Insts, RInsts, [I|_])},
	{\+ non_executable(I)},
	{reg_mod(I, Mod), \+ member_p(pc, Mod)},
	{modify_cond_branch_annulled(AB, NB)},
	{\+ multi_word(I)},
	[NB,I].
fill_annul_slot(B, [nop|Insts], Insts, RInsts, [I,NB|RInsts]) -->
	{to_annulled(B, AB)},
	{cond_branch_annulled(AB, L)},
	{find_label(300, L, Insts, RInsts, [label(_),I|_])},
	{\+ non_executable(I)},
	{reg_mod(I, Mod), \+ member_p(pc, Mod)},
	{modify_cond_branch_annulled(AB, NB)},
	{\+ multi_word(I)},
	[NB,I].
fill_annul_slot(I, Insts, Insts, RInsts, [I|RInsts]) --> [I].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

reg_load_inst(I) :- reg_load_inst(I, _).

reg_load_inst(add(A,B,R), R) :- (integer(A); integer(B)), !.
reg_load_inst(or(A,B,R),  R) :- (integer(A); integer(B)), !.
reg_load_inst(xor(A,B,R), R) :- (integer(A); integer(B)), !.
reg_load_inst(sethi(A,R), R) :- integer(A).
reg_load_inst(mov(_,R),   R).
reg_load_inst(set(_,R),   R).

% Instructions that are not stores or branches:
non_store_inst(I) :- load_inst(I), !.
non_store_inst(I) :- non_memory_inst(I).

load_inst(ld(_,_)).
load_inst(ldd(_,_)).

store_inst(st(_,_)).
store_inst(std(_,_)).

store_stall_inst(st(_,_)).
store_stall_inst(std(_,_)).

mem_store_inst(st(_,_)).
mem_store_inst(std(_,_)).

memory_inst(ld(_,_)).
memory_inst(ldd(_,_)).
memory_inst(st(_,_)).
memory_inst(std(_,_)).

non_memory_inst(cmp(_,_)).
non_memory_inst(mov(_,_)).
non_memory_inst(sethi(_,_)).
non_memory_inst(set(_,_)).
non_memory_inst(and(_,_,_)).
non_memory_inst(or(_,_,_)).
non_memory_inst(xor(_,_,_)).
non_memory_inst(add(_,_,_)).
non_memory_inst(sub(_,_,_)).
non_memory_inst(sll(_,_,_)).
non_memory_inst(srl(_,_,_)).
non_memory_inst(sra(_,_,_)).
non_memory_inst(smul(_,_,_)).
non_memory_inst(sdiv(_,_,_)).

delay_slot_inst(ba(_)).
delay_slot_inst(bne(_)).
delay_slot_inst(beq(_)).
delay_slot_inst(bg(_)).
delay_slot_inst(ble(_)).
delay_slot_inst(bge(_)).
delay_slot_inst(bl(_)).
delay_slot_inst(bgu(_)).
delay_slot_inst(bleu(_)).
delay_slot_inst(bcc(_)).
delay_slot_inst(bcs(_)).
delay_slot_inst(bpos(_)).
delay_slot_inst(bneg(_)).
delay_slot_inst(bgeu(_)).
delay_slot_inst(blu(_)).
delay_slot_inst('bne,a'(_)).
delay_slot_inst('beq,a'(_)).
delay_slot_inst('bg,a'(_)).
delay_slot_inst('ble,a'(_)).
delay_slot_inst('bge,a'(_)).
delay_slot_inst('bl,a'(_)).
delay_slot_inst('bgu,a'(_)).
delay_slot_inst('bleu,a'(_)).
delay_slot_inst('bcc,a'(_)).
delay_slot_inst('bcs,a'(_)).
delay_slot_inst('bpos,a'(_)).
delay_slot_inst('bneg,a'(_)).
delay_slot_inst('bgeu,a'(_)).
delay_slot_inst('blu,a'(_)).
delay_slot_inst(fbne(_)).
delay_slot_inst(fbeq(_)).
delay_slot_inst(fbg(_)).
delay_slot_inst(fble(_)).
delay_slot_inst(fbge(_)).
delay_slot_inst(fbl(_)).
delay_slot_inst('fbne,a'(_)).
delay_slot_inst('fbeq,a'(_)).
delay_slot_inst('fbg,a'(_)).
delay_slot_inst('fble,a'(_)).
delay_slot_inst('fbge,a'(_)).
delay_slot_inst('fbl,a'(_)).
delay_slot_inst(call(_)).
delay_slot_inst(jmpl(_,_)).
delay_slot_inst(jmp(_)).

fp_inst(fcmps(_,_)).
fp_inst(fitos(_,_)).
fp_inst(fstoi(_,_)).
fp_inst(fadds(_,_)).
fp_inst(fsubs(_,_)).
fp_inst(fmuls(_,_)).
fp_inst(fdivs(_,_)).

cond_branch_always_delay(BCC) :-
	cond_branch_always_delay(BCC, _, _, _).

%cond_branch_annulled(BCC) :-
%	cond_branch_annulled(BCC, _, _, _).

cond_branch_annulled(BCC, L) :-
	cond_branch_annulled(BCC, L, _, _).

modify_cond_branch_annulled(BCC, NBCC) :-
	cond_branch_annulled(BCC, L, NBCC, L+4).

% do not include 'ba' because it is done as a special case (XX)
% always_delay(ba(_)).
always_delay(bne(_)).
always_delay(beq(_)).
always_delay(bg(_)).
always_delay(ble(_)).
always_delay(bge(_)).
always_delay(bl(_)).
always_delay(bgu(_)).
always_delay(bleu(_)).
always_delay(bcc(_)).
always_delay(bcs(_)).
always_delay(bpos(_)).
always_delay(bneg(_)).
always_delay(bgeu(_)).
always_delay(blu(_)).
always_delay(fbne(_)).
always_delay(fbeq(_)).
always_delay(fbg(_)).
always_delay(fble(_)).
always_delay(fbge(_)).
always_delay(fbl(_)).
always_delay(call(_)).
always_delay(jmpl(_,_)).
always_delay(jmp(_)).

cond_branch_always_delay(bne(L),  L, bne(L2),  L2).
cond_branch_always_delay(beq(L),  L, beq(L2),  L2).
cond_branch_always_delay(bg(L),   L, bg(L2),   L2).
cond_branch_always_delay(ble(L),  L, ble(L2),  L2).
cond_branch_always_delay(bge(L),  L, bge(L2),  L2).
cond_branch_always_delay(bl(L),   L, bl(L2),   L2).
cond_branch_always_delay(bgu(L),  L, bgu(L2),  L2).
cond_branch_always_delay(bleu(L), L, bleu(L2), L2).
cond_branch_always_delay(bcc(L),  L, bcc(L2),  L2).
cond_branch_always_delay(bcs(L),  L, bcs(L2),  L2).
cond_branch_always_delay(bpos(L), L, bpos(L2), L2).
cond_branch_always_delay(bneg(L), L, bneg(L2), L2).
cond_branch_always_delay(bgeu(L), L, bgeu(L2), L2).
cond_branch_always_delay(blu(L),  L, blu(L2),  L2).
cond_branch_always_delay(fbne(L), L, fbne(L2), L2).
cond_branch_always_delay(fbeq(L), L, fbeq(L2), L2).
cond_branch_always_delay(fbg(L),  L, fbg(L2),  L2).
cond_branch_always_delay(fble(L), L, fble(L2), L2).
cond_branch_always_delay(fbge(L), L, fbge(L2), L2).
cond_branch_always_delay(fbl(L),  L, fbl(L2),  L2).

cond_branch_annulled('bne,a'(L),  L, 'bne,a'(L2),  L2).
cond_branch_annulled('beq,a'(L),  L, 'beq,a'(L2),  L2).
cond_branch_annulled('bg,a'(L),   L, 'bg,a'(L2),   L2).
cond_branch_annulled('ble,a'(L),  L, 'ble,a'(L2),  L2).
cond_branch_annulled('bge,a'(L),  L, 'bge,a'(L2),  L2).
cond_branch_annulled('bl,a'(L),   L, 'bl,a'(L2),   L2).
cond_branch_annulled('bgu,a'(L),  L, 'bgu,a'(L2),  L2).
cond_branch_annulled('bleu,a'(L), L, 'bleu,a'(L2), L2).
cond_branch_annulled('bcc,a'(L),  L, 'bcc,a'(L2),  L2).
cond_branch_annulled('bcs,a'(L),  L, 'bcs,a'(L2),  L2).
cond_branch_annulled('bpos,a'(L), L, 'bpos,a'(L2), L2).
cond_branch_annulled('bneg,a'(L), L, 'bneg,a'(L2), L2).
cond_branch_annulled('bgeu,a'(L), L, 'bgeu,a'(L2), L2).
cond_branch_annulled('blu,a'(L),  L, 'blu,a'(L2),  L2).
cond_branch_annulled('fbne,a'(L), L, 'fbne,a'(L2), L2).
cond_branch_annulled('fbeq,a'(L), L, 'fbeq,a'(L2), L2).
cond_branch_annulled('fbg,a'(L),  L, 'fbg,a'(L2),  L2).
cond_branch_annulled('fble,a'(L), L, 'fble,a'(L2), L2).
cond_branch_annulled('fbge,a'(L), L, 'fbge,a'(L2), L2).
cond_branch_annulled('fbl,a'(L),  L, 'fbl,a'(L2),  L2).

to_annulled(bne(L),  'bne,a'(L)).
to_annulled(beq(L),  'beq,a'(L)).
to_annulled(bg(L),   'bg,a'(L)).
to_annulled(ble(L),  'ble,a'(L)).
to_annulled(bge(L),  'bge,a'(L)).
to_annulled(bl(L),   'bl,a'(L)).
to_annulled(bgu(L),  'bgu,a'(L)).
to_annulled(bleu(L), 'bleu,a'(L)).
to_annulled(bcc(L),  'bcc,a'(L)).
to_annulled(bcs(L),  'bcs,a'(L)).
to_annulled(bpos(L), 'bpos,a'(L)).
to_annulled(bneg(L), 'bneg,a'(L)).
to_annulled(bgeu(L), 'bgeu,a'(L)).
to_annulled(blu(L),  'blu,a'(L)).
to_annulled(fbne(L), 'fbne,a'(L)).
to_annulled(fbeq(L), 'fbeq,a'(L)).
to_annulled(fbg(L),  'fbg,a'(L)).
to_annulled(fble(L), 'fble,a'(L)).
to_annulled(fbge(L), 'fbge,a'(L)).
to_annulled(fbl(L),  'fbl,a'(L)).

non_executable(data).
non_executable(text).
non_executable(align(_)).
non_executable(hash(_)).
non_executable(label(_)).
non_executable(pragma(_)).
non_executable(procedure(_)).
non_executable(simple_procedure(_)).
non_executable(skip(_)).
non_executable(word(_)).
non_executable(common(_,_)).

% Multi-word instructions may not be put in a delay slot:
multi_word(set(_,_)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

swappable(I0, I1) :-
	reg_use(I0, Use0), reg_mod(I0, Mod0),
	reg_use(I1, Use1), reg_mod(I1, Mod1),
	\+ intersect_p(Use0, Mod1),
	\+ intersect_p(Use1, Mod0),
	\+ intersect_p(Mod0, Mod1),
	mem_swappable(I0, I1).

% Check that ld+st, st+ld, or st+st don't write to same memory address.
% If they do, then they may not be swapped because of the dependency.
% (Note that ld+ld does not result in a memory dependency.)
% (Assumes that if R and S are different then they are not aliased.)
mem_swappable(I0, I1) :-
	two_mem(I0, I1),
	disps(I0, R, D0),
	disps(I1, S, D1),
	R=S,
	!,
	\+ intersect_p(D0, D1).
mem_swappable(_, _).

% True for adjacent ld+st, st+st, or st+ld.
two_mem(I0, I1) :- load_inst(I0),  store_inst(I1).
two_mem(I0, I1) :- store_inst(I0), load_inst(I1).
two_mem(I0, I1) :- store_inst(I0), store_inst(I1).

% Set of displacements that are used by a memory instruction.
disps(ld([R+D],_),  R, [D]).
disps(ldd([R+D],_), R, [D,E]) :- E is D+4.
disps(st(_,[R+D]),  R, [D]).
disps(std(_,[R+D]), R, [D,E]) :- E is D+4.


% Check that there isn't a stall because I1 uses the register loaded by ld
% (or the second register loaded by ldd).
load_check(ld(_,R), I1) :- !,
	reg_use(I1, Use1),
	\+ member_p(R, Use1).
load_check(ldd(_,R), I1) :- !,
	next_reg(R, S),
	reg_use(I1, Use1),
	\+ member_p(S, Use1).
load_check(_, _).

% Because of cache line size?
%no_memory_conflict([e+D0], [e+D1]) :-
%	integer(D0), integer(D1),
%	D0/\24 =\= D1/\24.
%no_memory_conflict([b+D0], [b+D1]) :-
%	integer(D0), integer(D1),
%	D0/\24 =\= D1/\24.
%no_memory_conflict([e+_], [b+_]).
%no_memory_conflict([b+_], [e+_]).

%neg_cond(eq, ne).
%neg_cond(ne, eq).
%neg_cond(lts, ges).
%neg_cond(les, gts).
%neg_cond(gts, les).
%neg_cond(ges, lts).

stack_pointer(b).
stack_pointer(e).

% Later: use the consecutive/3 defined in config.pl.
consecutive(tr, h).
consecutive(b,  hb).
consecutive(t(0), t(1)).
consecutive(t(2), t(3)).
consecutive(r(I),  r(J)) :-
        integer(I), integer(J),
        % 1=<I, I=<11, 2=<J, J=<12,
        0 is I mod 2, J is I+1.

next_reg(h, tr) :- !.
next_reg(b,  hb) :- !.
next_reg(t(0), t(1)) :- !.
next_reg(t(2), t(3)) :- !.
next_reg(r(I),  r(J)) :- !,
	integer(I),
	% 1=<I, I=<11, 1 is I mod 2,
	J is I+1.
next_reg(R, _) :-
	comm, write( 'Unknown register in next_reg: ' ), write(R), nl.

% Test whether register R and offsets D0 and D1 are suitable for double-word:
test_double_align(R, D0, D1) :-
	integer(D0), integer(D1), D1 =:= D0+4,
	tda(R, D0).

% tda(h, D0) :- !, sparc_tag_value(threg, HTag), (D0+HTag)/\7 =:= 0.
tda(_,    D0) :- D0/\7 =:= 0.

replace_dest(add(R0,L,R),      R, NR, add(R0,L,NR)).
replace_dest(ld(RD,R),         R, NR, ld(RD,NR)).
replace_dest(set(X,R),         R, NR, set(X,NR)).
replace_dest(mov(X,R),         R, NR, mov(X,NR)).

update_stack_off(mov(S,R), S, Diff, add(S,Diff,R)) :- !.
update_stack_off(add(S,D,R), S, Diff, add(S,ND,R)) :-
	integer(D),
	\+ S = R, !,
	ND is D+Diff,
	valid_offset(ND).
update_stack_off(st(R,[S+D]), S, Diff, st(R,[S+ND])) :- !,
	\+ S = R,
	ND is D+Diff,
	valid_offset(ND).
update_stack_off(std(R0,[S+D]), S, Diff, std(R0,[S+ND])) :- !,
	\+ S = R0, next_reg(R0, R1), \+ S = R1,
	ND is D+Diff,
	valid_offset(ND).
update_stack_off(I, S, _, I) :-
	reg_use(I, Use),
	reg_mod(I, Mod),
	\+ member_p(S, Use),
	\+ member_p(S, Mod),
	\+ member_p(pc, Mod).
% update_stack_off(lea(Tag^(S+D),R), S, Diff, lea(Tag^(S+ND),R)) :-
% 	\+ S = R,
% 	ND is D+Diff,
%	valid_offset(ND).
% update_stack_off(std(R0/R1,S+D), S, Diff, std(R0/R1,S+ND)) :-
% 	\+ S = R0, \+ S = R1,
% 	ND is D+Diff,
%	valid_offset(ND).
% update_stack_off(stdc(R0/R1,S+D), S, Diff, stdc(R0/R1,S+ND)) :-
% 	\+ S = R0, \+ S = R1,
% 	ND is D+Diff,
%	valid_offset(ND).

valid_immediate(N) :-
	N >= -MAXIMUM_IMMEDIATE, N < MAXIMUM_IMMEDIATE.

valid_offset(ND) :-
	ND >= -MAXIMUM_OFFSET << LOG_2_BYTES_PER_WORD,
	ND  <  MAXIMUM_OFFSET << LOG_2_BYTES_PER_WORD.

find_label(N, I/f, Insts, _, LInsts0) :- !,
	find_label_forward(N, I, Insts, LInsts), !, LInsts0 = LInsts.
find_label(N, I/b, _, RInsts, LInsts0) :- !,
	find_label_backward(N, I, RInsts, [], LInsts), !, LInsts0 = LInsts.
find_label(N, L, Insts, _, LInsts0) :-
	find_label_forward(N, L, Insts, LInsts), !, LInsts0 = LInsts.
find_label(N, L, _, RInsts, LInsts0) :-
	find_label_backward(N, L, RInsts, [], LInsts), !, LInsts0 = LInsts.

find_label_forward(_, L, [label(L)|Insts], Insts).
find_label_forward(_, L, [procedure(L)|Insts], Insts).
find_label_forward(_, L, [simple_procedure(L)|Insts], Insts).
find_label_forward(N, L, [_|Insts], LInsts) :- N > 0,
	NN is N-1,
	find_label_forward(NN, L, Insts, LInsts).

find_label_backward(_, L, [label(L)|_], LInsts, LInsts).
find_label_backward(_, L, [procedure(L)|_], LInsts, LInsts).
find_label_backward(_, L, [simple_procedure(L)|_], LInsts, LInsts).
find_label_backward(N, L, [I|Insts], LInsts0, LInsts) :- N > 0,
	NN is N-1,
	find_label_backward(NN, L, Insts, [I|LInsts0], LInsts).

find_bcc(N, I/f, BCC, BI, Insts, _) :- !,
	find_bcc_forward(N, I, BCC, BI, Insts), !.
find_bcc(N, I/b, BCC, BI, _, RInsts) :- !,
	find_bcc_backward(N, I, BCC, BI, RInsts), !.
find_bcc(N, L, BCC, BI, Insts, _) :-
	find_bcc_forward(N, L, BCC, BI, Insts), !.
find_bcc(N, L, BCC, BI, _, RInsts) :-
	find_bcc_backward(N, L, BCC, BI, RInsts), !.

find_bcc_forward(_, L, BCC, BI, [label(L),BCC,BI|_]) :-
	!,
	cond_branch_always_delay(BCC).
find_bcc_forward(_, L, BCC, BI, [procedure(L),BCC,BI|_]) :-
	!,
	cond_branch_always_delay(BCC).
find_bcc_forward(_, L, BCC, BI, [simple_procedure(L),BCC,BI|_]) :-
	!,
	cond_branch_always_delay(BCC).
find_bcc_forward(N, L, BCC, BI, [_|Insts]) :- N > 0,
	NN is N-1,
	find_bcc_forward(NN, L, BCC, BI, Insts).

find_bcc_backward(_, L, BCC, BI, [BI,BCC,label(L)|_]) :-
	!,
	cond_branch_always_delay(BCC).
find_bcc_backward(_, L, BCC, BI, [BI,BCC,procedure(L)|_]) :-
	!,
	cond_branch_always_delay(BCC).
find_bcc_backward(_, L, BCC, BI, [BI,BCC,simple_procedure(L)|_]) :-
	!,
	cond_branch_always_delay(BCC).
find_bcc_backward(N, L, BCC, BI, [_|Insts]) :- N > 0,
	NN is N-1,
	find_bcc_backward(NN, L, BCC, BI, Insts).

get_next_block( [], [], [] ) :- !.
get_next_block( [Inst|Insts], [Inst|Block], Rest ) :-
	label_inst( Inst ), !,
	get_next_block( Insts, Block, Rest ).
get_next_block( [Inst|Insts], [Inst|Block], Rest ) :-
	get_rest_block( Insts, Block, Rest ).

get_rest_block( [], [], [] ) :- !.
get_rest_block( [Inst|Insts], [], [Inst|Insts] ) :- label_inst( Inst ), !.
get_rest_block( [Inst|Insts], [Inst|Block], Rest ) :- !,
	get_next_block( Insts, Block, Rest ).

label_inst( label(_) ) :- !.
label_inst( procedure(_) ) :- !.
label_inst( simple_procedure(_) ) :- !.

make_diff([], Last, Last) :- !.
make_diff([H|T1], [H|T2], Last) :-
	make_diff(T1, T2, Last).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% intersect_p/2 succeeds if the two lists have an element in common;
% it assumes elements of each list are sorted into standard order
% and that all elements are ground
% imm_intersect_p/2 does not assume that the first list is sorted.

imm_intersect_p(L1, L2) :- sort(L1, S1), intersect_p(S1, L2).

intersect_p([X|_], [X|_]) :- !.
intersect_p([X|Xs], [Y|Ys]) :- X @< Y, !, intersect_p(Xs, [Y|Ys]).
intersect_p([X|Xs], [Y|Ys]) :- X @> Y, intersect_p([X|Xs], Ys).

subset_p([], _) :- !.
subset_p([X|Xs], Ys) :- member_p(X, Ys), subset_p(Xs, Ys).

member_p(X, [X|_]) :- !.
member_p(X, [_|Y]) :- member_p(X, Y).

% Look ahead five instructions:
%split([I0|_],                              [], I0).
%split([I0,I1|_],                         [I0], I1).
%split([I0,I1,I2|_],                   [I0,I1], I2).
%split([I0,I1,I2,I3|_],             [I0,I1,I2], I3).
%split([I0,I1,I2,I3,I4|_],       [I0,I1,I2,I3], I4).
%split([I0,I1,I2,I3,I4,I5|_], [I0,I1,I2,I3,I4], I5).

% No instructions in Mids use any registers in Mod0:
% (This condition is too strong for what's needed--put in better one later.)
%split_test([], _).
%split_test([I|Mids], Mod0) :-
%	(memory_inst(I); non_memory_inst(I)), !,
%	reg_use(I, UseI),
%	\+ intersect_p(UseI, Mod0),
%	split_test(Mids, Mod0).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Return registers used and modified by an instruction.
reg_use(Instr, RL) :-
	reg_use_tab(Instr, Tab),
	!,
	filter_regs(Tab, F),
	sort(F, RL).
reg_use(X, []) :-
	comm, write('*** (reg_use) Unknown instruction: '), write(X), nl.

reg_mod(Instr, RL) :-
	reg_mod_tab(Instr, Tab),
	!,
	filter_regs(Tab, F),
	sort(F, RL).
reg_mod(X, []) :-
	comm, write('*** (reg_mod) Unknown instruction: '), write(X), nl.

% cc = condition code register.
reg_use_tab(add(R0,R1,_),  [R0,R1]).
reg_use_tab(and(R0,R1,_),  [R0,R1]).
reg_use_tab(andcc(R0,R1,_),[R0,R1]).
reg_use_tab('bne,a'(_),    [cc]).
reg_use_tab('beq,a'(_),    [cc]).
reg_use_tab('bg,a'(_),     [cc]).
reg_use_tab('ble,a'(_),    [cc]).
reg_use_tab('bge,a'(_),    [cc]).
reg_use_tab('bl,a'(_),     [cc]).
reg_use_tab('bgu,a'(_),    [cc]).
reg_use_tab('bleu,a'(_),   [cc]).
reg_use_tab('bcc,a'(_),    [cc]).
reg_use_tab('bcs,a'(_),    [cc]).
reg_use_tab('bpos,a'(_),   [cc]).
reg_use_tab('bneg,a'(_),   [cc]).
reg_use_tab('bgeu,a'(_),   [cc]).
reg_use_tab('blu,a'(_),    [cc]).
reg_use_tab(bne(_),        [cc]).
reg_use_tab(beq(_),        [cc]).
reg_use_tab(bg(_),         [cc]).
reg_use_tab(ble(_),        [cc]).
reg_use_tab(bge(_),        [cc]).
reg_use_tab(bl(_),         [cc]).
reg_use_tab(bgu(_),        [cc]).
reg_use_tab(bleu(_),       [cc]).
reg_use_tab(bcc(_),        [cc]).
reg_use_tab(bcs(_),        [cc]).
reg_use_tab(bpos(_),       [cc]).
reg_use_tab(bneg(_),       [cc]).
reg_use_tab(bgeu(_),       [cc]).
reg_use_tab(blu(_),        [cc]).
reg_use_tab(ba(_),         []).
reg_use_tab(call(_),       []).
reg_use_tab(call(_,_),     []).
reg_use_tab(cmp(R0,R1),    [R0,R1]).
reg_use_tab('fbeq,a'(_),   [cc]).
reg_use_tab('fbg,a'(_),    [cc]).
reg_use_tab('fbge,a'(_),   [cc]).
reg_use_tab('fbl,a'(_),    [cc]).
reg_use_tab('fble,a'(_),   [cc]).
reg_use_tab('fbne,a'(_),   [cc]).
reg_use_tab(fbeq(_),       [cc]).
reg_use_tab(fbg(_),        [cc]).
reg_use_tab(fbge(_),       [cc]).
reg_use_tab(fbl(_),        [cc]).
reg_use_tab(fble(_),       [cc]).
reg_use_tab(fbne(_),       [cc]).
reg_use_tab(fcmp(R0,R1),   [R0,R1]).
reg_use_tab(fitos(R,_),    [R]).
reg_use_tab(fstoi(R,_),    [R]).
reg_use_tab(fsubs(R0,R1,_),[R0,R1]).
reg_use_tab(jmp(R+_),      [R]) :- !.
reg_use_tab(jmp(R),        [R]).
reg_use_tab(jmpl(R+_,_),   [R]) :- !.
reg_use_tab(jmpl(R,_),     [R]).
reg_use_tab(ld([R+_],_),     [R]) :- !.
reg_use_tab(ld([R],_),       [R]).
reg_use_tab(ldd([R+_],_),    [R]) :- !.
reg_use_tab(ldd([R],_),      [R]).
reg_use_tab(mov(R,_),      [R]).
reg_use_tab(mpys(R0,R1,_), [R0,R1]).
reg_use_tab(or(R0,R1,_),   [R0,R1]).
reg_use_tab(sdiv(R0,R1,_), [R0,R1]).
reg_use_tab(set(_,_),      []).
reg_use_tab(sethi(_,_),    []).
reg_use_tab(sll(R0,R1,_),  [R0,R1]).
reg_use_tab(smul(R0,R1,_), [R0,R1]).
reg_use_tab(sra(R0,R1,_),  [R0,R1]).
reg_use_tab(srl(R0,R1,_),  [R0,R1]).
reg_use_tab(st(R0,[R1+_]),   [R0,R1]) :- !.
reg_use_tab(st(R0,[R1]),     [R0,R1]).
reg_use_tab(std(R0,[R2+_]),  [R0,R1,R2]) :- next_reg(R0,R1).
reg_use_tab(sub(R0,R1,_),  [R0,R1]).
reg_use_tab(subcc(R0,R1,_),[R0,R1]).
reg_use_tab(tst(R),        [R]).
reg_use_tab(xor(R0,R1,_),  [R0,R1]).
reg_use_tab(text,          []).
reg_use_tab(data,          []).
reg_use_tab(save,          All) :- all_regs(All).
reg_use_tab(ret,           [e]).
reg_use_tab(restore,       All) :- all_regs(All).
reg_use_tab(common(_,_),   []).
reg_use_tab(word(_),       []).
reg_use_tab(segment(_),    []).
reg_use_tab(offset(_),     []).
reg_use_tab(skip(_),       []).
reg_use_tab(align(_),      []).
reg_use_tab(label(_),      []).
reg_use_tab(procedure(_),  []).
reg_use_tab(simple_procedure(_),[]).
reg_use_tab(hash(_),       []).
reg_use_tab(pragma(_),     []).
reg_use_tab(nop,           []).

reg_mod_tab(add(_,_,R),   [R]).
reg_mod_tab(and(_,_,R),   [R]).
reg_mod_tab(andcc(_,_,R), [R,cc]).
reg_mod_tab('bne,a'(_),   [pc]).
reg_mod_tab('beq,a'(_),   [pc]).
reg_mod_tab('bg,a'(_),    [pc]).
reg_mod_tab('ble,a'(_),   [pc]).
reg_mod_tab('bge,a'(_),   [pc]).
reg_mod_tab('bl,a'(_),    [pc]).
reg_mod_tab('bgu,a'(_),   [pc]).
reg_mod_tab('bleu,a'(_),  [pc]).
reg_mod_tab('bcc,a'(_),   [pc]).
reg_mod_tab('bcs,a'(_),   [pc]).
reg_mod_tab('bpos,a'(_),  [pc]).
reg_mod_tab('bneg,a'(_),  [pc]).
reg_mod_tab('bgeu,a'(_),  [pc]).
reg_mod_tab('blu,a'(_),   [pc]).
reg_mod_tab(bne(_),       [pc]).
reg_mod_tab(beq(_),       [pc]).
reg_mod_tab(bg(_),        [pc]).
reg_mod_tab(ble(_),       [pc]).
reg_mod_tab(bge(_),       [pc]).
reg_mod_tab(bl(_),        [pc]).
reg_mod_tab(bgu(_),       [pc]).
reg_mod_tab(bleu(_),      [pc]).
reg_mod_tab(bcc(_),       [pc]).
reg_mod_tab(bcs(_),       [pc]).
reg_mod_tab(bpos(_),      [pc]).
reg_mod_tab(bneg(_),      [pc]).
reg_mod_tab(bgeu(_),      [pc]).
reg_mod_tab(blu(_),       [pc]).
reg_mod_tab(ba(_),        [pc]).
reg_mod_tab(call(_),      [cp,pc]).
reg_mod_tab(call(_,_),    [cp,pc]).
reg_mod_tab(cmp(_,_),     [cc]).
reg_mod_tab('fbeq,a'(_),  [pc]).
reg_mod_tab('fbg,a'(_),   [pc]).
reg_mod_tab('fbge,a'(_),  [pc]).
reg_mod_tab('fbl,a'(_),   [pc]).
reg_mod_tab('fble,a'(_),  [pc]).
reg_mod_tab('fbne,a'(_),  [pc]).
reg_mod_tab(fbeq(_),      [pc]).
reg_mod_tab(fbg(_),       [pc]).
reg_mod_tab(fbge(_),      [pc]).
reg_mod_tab(fbl(_),       [pc]).
reg_mod_tab(fble(_),      [pc]).
reg_mod_tab(fbne(_),      [pc]).
reg_mod_tab(fcmp(_,_),    [cc]).
reg_mod_tab(fitos(_,R),   [R]).
reg_mod_tab(fstoi(_,R),   [R]).
reg_mod_tab(fsubs(_,_,R), [R]).
reg_mod_tab(jmp(_),       [pc]).
reg_mod_tab(jmpl(_+_,R),  [R,pc]).
reg_mod_tab(ld(_,R),      [R]).
reg_mod_tab(ldd(_,R),     [R,S]) :- next_reg(R,S).
reg_mod_tab(mov(_,R),     [R]).
reg_mod_tab(mpys(_,_,R),  [R]).
reg_mod_tab(or(_,_,R),    [R]).
reg_mod_tab(sdiv(_,_,R),  [R]).
reg_mod_tab(set(_,R),     [R]).
reg_mod_tab(sethi(_,R),   [R]).
reg_mod_tab(sll(_,_,R),   [R]).
reg_mod_tab(smul(_,_,R),  [R]).
reg_mod_tab(sra(_,_,R),   [R]).
reg_mod_tab(srl(_,_,R),   [R]).
reg_mod_tab(st(_,_),      []).
reg_mod_tab(std(_,_),     []).
reg_mod_tab(sub(_,_,R),   [R]).
reg_mod_tab(subcc(_,_,R), [R,cc]).
reg_mod_tab(tst(_),       [cc]).
reg_mod_tab(xor(_,_,R),   [R]).
reg_mod_tab(text,         []).
reg_mod_tab(data,         []).
reg_mod_tab(save,         All) :- all_regs(All).
reg_mod_tab(ret,          [pc]).
reg_mod_tab(restore,      All) :- all_regs(All).
reg_mod_tab(common(_,_),  []).
reg_mod_tab(word(_),      []).
reg_mod_tab(segment(_),   []).
reg_mod_tab(offset(_),    []).
reg_mod_tab(skip(_),      []).
reg_mod_tab(align(_),     []).
reg_mod_tab(label(_),     []).
reg_mod_tab(procedure(_), []).
reg_mod_tab(simple_procedure(_), []).
reg_mod_tab(hash(_),      []).
reg_mod_tab(pragma(_),    []).
reg_mod_tab(nop,          []).

all_regs([r(0),r(1),r(3),r(4),r(5),r(6),r(7),r(8),r(9),r(10),r(11),
	  t(0),t(1),t(2),t(3),
	  sp,cp,fp,tcp,arg(0),arg(1),arg(2),arg(3),
	  arg(4),arg(5),return,f(0),f(1),f(2),f(3),f(4),f(5),
	  f(6),f(7),f(8),f(9),f(10),f(11),f(12),f(13),f(14),f(15),
	  b,hb,tr,h,overflow,offboard_registers,e,y,sda_queue_next]).

% Keep only the registers:
filter_regs([], []).
filter_regs([r(X)|L],         [r(X)|F]) :- !, filter_regs(L, F).
filter_regs([t(X)|L],         [t(X)|F]) :- !, filter_regs(L, F).
filter_regs([f(X)|L],         [f(X)|F]) :- !, filter_regs(L, F).
filter_regs([arg(X)|L],     [arg(X)|F]) :- !, filter_regs(L, F).
filter_regs([h|L],               [h|F]) :- !, filter_regs(L, F).
filter_regs([e|L],               [e|F]) :- !, filter_regs(L, F).
filter_regs([b|L],               [e|F]) :- !, filter_regs(L, F).
filter_regs([y|L],               [y|F]) :- !, filter_regs(L, F).
filter_regs([tr|L],             [tr|F]) :- !, filter_regs(L, F).
filter_regs([hb|L],             [hb|F]) :- !, filter_regs(L, F).
filter_regs([cc|L],             [cc|F]) :- !, filter_regs(L, F).
filter_regs([cp|L],             [cp|F]) :- !, filter_regs(L, F).
filter_regs([tcp|L],           [tcp|F]) :- !, filter_regs(L, F).
filter_regs([pc|L],             [pc|F]) :- !, filter_regs(L, F).
filter_regs([sp|L],             [sp|F]) :- !, filter_regs(L, F).
filter_regs([fp|L],             [fp|F]) :- !, filter_regs(L, F).
filter_regs([return|L],     [return|F]) :- !, filter_regs(L, F).
filter_regs([overflow|L], [overflow|F]) :- !, filter_regs(L, F).
filter_regs([sda_queue_next|L], [sda_queue_next|F]) :- !, filter_regs(L, F).
filter_regs([offboard_registers|L], [offboard_registers|F]) :-
					   !, filter_regs(L, F).
filter_regs([_|L],                   F) :-    filter_regs(L, F).

% Define floating point unit registers
fpu_reg(f(_)).

comm :- write('# ').

#endif
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#if MODULAR
end peephole.
#endif
