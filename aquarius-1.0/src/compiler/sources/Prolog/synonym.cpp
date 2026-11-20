/*
 * compiler/sources/Prolog/synonym.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Synonym Optimization:

% This module performs a strength reduction of instruction arguments,
% by remembering which addressing modes have the same value.

% Notes:
% 1. This module implements an abstract data type representing a partitioning
%    of all possible arguments of the move instruction.  The internal
%    representation is as a set of equivalence classes, denoted by a list of
%    lists. An equivalence class contains all arguments with identical contents.
%    Classes of size 1 are not stored.  This implementation is sufficient
%    because there will almost always be a small number of small equivalence
%    classes.
% 2. For best results, this module should be done AFTER superfluous label
%    elimination.  The reason is that the synonym set is emptied when a
%    label is encountered.
% 3. Small improvement possible with call: only remove the registers from the
%    synonym set, and keep the environment variables.
% 4. Improvement with all conditional branches: continue down the fall-
%    through case.  Don't have to change the SynSet in any way, but doing it
%    would be an extra optimization.  For example, jump(ne,A,B,L)
%    is an equal_maker.

% Algorithm in procedural form:
% Perform the following actions while traversing the instructions:
% move(A,B) or equal(A,B,_) or unify(A,B,_,_,_) =>
%	if A and B in same equivalence class then remove the instruction.
%	else
%	    if A's equivalence class has a cheaper entry than A
%	    then replace A by the cheaper entry.
%	    else
%		if move(_,_) then remove B from its equivalence class.
%		add an equivalence class [A,B].
% a distant branch, a call with non-survive argument or a label =>
%	empty the partition.
% a switch_unify =>
%	call recursively on its arguments.
%	then empty the partition.
% destructive instruction =>
%	remove destroyed elements from all equivalence classes.
% other instruction =>
%	replace arguments by their cheapest equivalents.
%	keep the partition.

% Worst case speed is O((code_size)^2) because the abstract data type
% operations can take O(code_size).  Usually, however, these operations
% will be constant time, since the number and size of equivalence classes
% is limited.

synonym(Changed, Code, NCode) :- synonym(Code, Changed, NCode, []), !.

synonym([], _, [], _).
synonym([I|Code], Changed, NCode, SynSet) :-
	synonym(I, Code, Changed, NCode, SynSet).

synonym(Oper, Code, Changed, NCode, SynSet) :-
	equal_maker(Oper, A, B), !,
	make_set(A, B, S),
	equal_synonym(Oper, Changed, A, B, S, SynSet, OutSyn, NCode, L),
	synonym(Code, Changed, L, OutSyn).
synonym(label(Lbl), Code, Changed, [label(Lbl)|NCode], _SynSet) :- !,
	synonym(Code, Changed, NCode, []).
% Add later:
% synonym(call(N/A), Code, [call(N/A)|NCode], SynSet) :-
	% functor(G, N, A),
	% survive(G), !,
	% Remove args r(L)...r(L+A-1).
	% remove_non_permanents(SynSet, NewSynSet),
	% synonym(Code, NCode, NewSynSet).
% This is only right if L is a unique label:
% synonym(Branch, [label(L)|Code], NCode, SynSet) :-
% 	branch(Branch, Lbls),
% 	member(L, Lbls), !,
% 	synonym_step(Branch, SynSet, NewSynSet, NCode, [label(L)|NLink]),
% 	synonym(Code, NLink, NewSynSet).
synonym(Oper, Code, Changed, NCode, SynSet) :-
	synonym_step(Oper, Changed, SynSet, NewSynSet, NCode, NLink),
	synonym(Code, Changed, NLink, NewSynSet).

synonym_step(Oper, Changed, SynSet, NewSynSet, Code, Link) :-
	synonym_step1(Oper, Changed, SynSet, Code, Link),
	synonym_step2(Oper, SynSet, NewSynSet).

synonym_step1(Oper, Changed, SynSet, [DOper|L], L) :-
	map_instruction(Oper, List, DOper, DList), !,
	cheapest_list(List, Changed, SynSet, DList).
synonym_step1(Oper, _, _, [Oper|L], L).

synonym_step2(Oper, SynSet, NewSynSet) :-
	destr_instruction(Oper, Els), !,
	remove_all(SynSet, Els, NewSynSet).
synonym_step2(_Oper, SynSet, SynSet).

% Handle the case that A and B are synonyms:
% Also update the synonym set if A & B are not known yet as synonyms.
equal_synonym(Oper, Changed, _A, B, _S, InSyn, OutSyn, [DOper|Link], Link) :-
	not_independent(Oper), !,
	map_equal_maker(Oper, List, DOper, DList),
	cheapest_list(List, Changed, InSyn, DList),
	remove_if_move(Oper, InSyn, B, OutSyn).
equal_synonym(Oper, Changed, _A, B, S, InSyn, OutSyn, [DOper|Link], Link) :-
	\+is_syn(S, InSyn), !,
	map_equal_maker(Oper, List, DOper, DList),
	cheapest_list(List, Changed, InSyn, DList),
	remove_if_move(Oper, InSyn, B, MidSyn),
	add_set(MidSyn, S, OutSyn).
equal_synonym(_Oper, _, _A, _B, _S, InSyn, InSyn, Link, Link).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Instructions that result in their arguments becoming equal:
equal_maker(       move(A,B), A, B).
equal_maker(    equal(A,B,_), A, B).
equal_maker(unify(A,B,_,_,_), A, B).

% The instruction's arguments are not independent, i.e.
% doing the instruction does not make them equal:
not_independent(move(A,B)) :- ind(A), is_in(B, A).

% Map NON-destructive parts of the equal-makers:
% Note that the destination of a move can partake of the advantages of
% replacement by the cheapest element only if it is an indirection.
map_equal_maker(     move(A,[B]), [A,B],      move(S,[T]), [S,T]) :- !.
map_equal_maker(       move(A,X), [A],          move(S,X), [S]) :- \+X=[_], !.
map_equal_maker(    equal(A,B,L), [A,B],     equal(S,T,L), [S,T]) :- !.
map_equal_maker(unify(A,B,X,Y,Z), [A,B], unify(S,T,X,Y,Z), [S,T]) :- !.

% Map the NON-destructive arguments of an instruction to new arguments:
map_instruction(       pragma(tag(R,T)), [R],        pragma(tag(S,T)), [S]).
#if HEAP_ALIGN_2
map_instruction(     pragma(align(R,N)), [R],      pragma(align(S,N)), [S]).
#endif
map_instruction(                 cut(R), [R],                  cut(S), [S]).
map_instruction(               trail(R), [R],                trail(S), [S]).
map_instruction(        trail_if_var(R), [R],         trail_if_var(S), [S]).
map_instruction(    unify_atomic(A,I,L), [A],     unify_atomic(S,I,L), [S]).
map_instruction(  jump(Type,Cond,A,B,L), [A,B], jump(Type,Cond,S,T,L), [S,T]).
#if BAM_MODS
map_instruction(          hash(R,Pairs), [R],           hash(S,Pairs), [S]).
map_instruction(        switch(R,TL,OL), [R],         switch(S,TL,OL), [S]).
#else
map_instruction(     hash(Type,R,Pairs), [R],      hash(Type,S,Pairs), [S]).
map_instruction(   test(Cond,Tag,R,Lbl), [R],    test(Cond,Tag,S,Lbl), [S]).
map_instruction( switch(Tag,R,V1,S1,F1), [R],  switch(Tag,S,V1,S1,F1), [S]).
#endif
map_instruction(               f2i(A,C), [A],                f2i(S,C), [S]).
map_instruction(               i2f(A,C), [A],                i2f(S,C), [S]).
map_instruction(        add(Type,A,B,C), [A,B],       add(Type,S,T,C), [S,T]).
map_instruction(        sub(Type,A,B,C), [A,B],       sub(Type,S,T,C), [S,T]).
map_instruction(        mul(Type,A,B,C), [A,B],       mul(Type,S,T,C), [S,T]).
map_instruction(        div(Type,A,B,C), [A,B],       div(Type,S,T,C), [S,T]).
map_instruction(        mod(Type,A,B,C), [A,B],       mod(Type,S,T,C), [S,T]).
map_instruction(        and(Type,A,B,C), [A,B],       and(Type,S,T,C), [S,T]).
map_instruction(         or(Type,A,B,C), [A,B],        or(Type,S,T,C), [S,T]).
map_instruction(        xor(Type,A,B,C), [A,B],       xor(Type,S,T,C), [S,T]).
map_instruction(          not(Type,A,C), [A],           not(Type,S,C), [S]).
map_instruction(        sll(Type,A,B,C), [A,B],       sll(Type,S,T,C), [S,T]).
map_instruction(        sra(Type,A,B,C), [A,B],       sra(Type,S,T,C), [S,T]).
map_instruction(            push(A,B,N), [A,B],           push(S,T,N), [S,T]).
% User instructions: (for macro definitions)
% (ord and val handle machine integers, which should not be mixed with
% Prolog values)
% map_instruction(           ord(T,A,C), [A],              ord(T,S,C), [S]).
% map_instruction(           val(T,A,C), [A],              val(T,S,C), [S]).
% map_instruction(         val(T,A,B,C), [A,B],        val(T,S1,S2,C), [S1,S2]).
map_instruction(           trail_bda(R), [R],            trail_bda(S), [S]).
map_instruction(         queue_sda(A,B), [A,B],        queue_sda(R,S), [R,S]).

% Give list of arguments destroyed by an instruction.
% If there are none, then fail.
% Simple_call destroys exactly those arguments which are declared as
% uninit(reg,X).
destr_instruction(simple_call(N/A), Rs) :- 
	functor(Head, N, A),
	require(Head, Req),
	uninit_set_type(reg, Req, Set),
	head_regs(Head, Set, Rs),
	cons(Rs).
destr_instruction(         cut(C), [r(b)]) :- \+C=r(b).
destr_instruction(       deref(C), [C]).
destr_instruction(     deref(_,C), [C]).
destr_instruction(       f2i(_,C), [C]).
destr_instruction(       i2f(_,C), [C]).
destr_instruction(    adda(_,_,C), [C]).
destr_instruction(   add(_,_,_,C), [C]).
destr_instruction(   sub(_,_,_,C), [C]).
destr_instruction(   mul(_,_,_,C), [C]).
destr_instruction(   div(_,_,_,C), [C]).
destr_instruction(   mod(_,_,_,C), [C]).
destr_instruction(   and(_,_,_,C), [C]).
destr_instruction(    or(_,_,_,C), [C]).
destr_instruction(   xor(_,_,_,C), [C]).
destr_instruction(     not(_,_,C), [C]).
destr_instruction(   sll(_,_,_,C), [C]).
destr_instruction(   sra(_,_,_,C), [C]).
destr_instruction(    push(_,R,N), [R]) :- N=\=0. % Increments R.
destr_instruction(         pad(N), [r(h)]) :- N=\=0. % Increments r(h).
destr_instruction(choice(1/_,_,_), [r(b)]).
destr_instruction(choice(I/N,S,_), Rs) :-
	1<I, I<N, regset_to_regs(S, Rs), cons(Rs).
destr_instruction(choice(N/N,S,_), [r(b)|Rs]) :- regset_to_regs(S, Rs).
destr_instruction(        call(_), [r(b),r(h),r(_)]). % Changes r(b),r(h),temps.
destr_instruction(    allocate(_), [r(e),p(_)]). % Changes r(e) and all perms.
destr_instruction(  deallocate(_), [r(e),p(_)]). % Changes r(e) and all perms.
% User instructions: (for macro definitions)
destr_instruction(     ord(_,_,C), [C]).
destr_instruction(     val(_,_,C), [C]).
destr_instruction(   val(_,_,_,C), [C]).

regset_to_regs([], []).
regset_to_regs([N|Set], [r(N)|Rs]) :- integer(N), !, regset_to_regs(Set, Rs).
regset_to_regs([no|Set], Rs) :- regset_to_regs(Set, Rs).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Synonym list abstract data type:
% Used to implement the synonym optimizer.

% This source code is written to take full advantage of red cuts.
% The compiler should still be able to generate efficient object
% code for it.

% Data structure: SynSet, a list of lists which represents a set of
% sets of registers which are synonyms. The sets can be considered 
% to be equivalence classes.

% Operations:
% make_set, add_set, is_syn, intersect_syn, remove_all, less_p, cheapest_list

% *** Make a pair of elements into a set:
make_set(A, B, S) :- A@<B,  !, S=[A,B].
make_set(A, B, S) :- A@>=B, !, S=[B,A].

% *** Add an equivalence class to the synonym set:
add_set(SynSet, [], SynSet) :- !.
add_set(SynSet, [_], SynSet) :- !.
add_set([S1|SynSet], S, [S1|NewSyn]) :-
	disjoint(S, S1), !,
	add_set(SynSet, S, NewSyn).
add_set([S1|SynSet], S, [NS|SynSet]) :- !,
	union(S, S1, NS).
add_set([], S, [S]).

% *** Intersect two synonym sets:
intersect_syn([S|Syn1], Syn2, [ST|Result]) :-
	member(T, Syn2),
	intersection(S, T, ST),
	\+(ST=[]), !,
	subtract(Syn2, [T], _NSyn),
	intersect_syn(Syn1, Syn2, Result).
intersect_syn([_|Syn1], Syn2, Result) :-
	intersect_syn(Syn1, Syn2, Result).
intersect_syn([], _, []).

% *** Test if a set is composed of synonyms:
is_syn(S, [S1|_SynSet]) :- subset(S, S1), !.
is_syn(S,  [_|SynSet]) :- is_syn(S, SynSet).

% Remove an element from a synonym set if the instruction is a move:
% This is needed because among equal, unify, and move, only the move is
% destructive.  The others do not alter existing synonyms.
remove_if_move(move(_,_), S, El, NS) :- !, remove_all(S, [El], NS).
remove_if_move(Oper, S, _El, S) :- \+Oper=move(_,_).

% *** Remove all synonyms that use an element in the set Els
% from a synonym set (i.e. [h+2] uses h):
remove_all([], _Els, []).
remove_all([S|SynSet], Els, NewSyn) :-
	remove_one(S, Els, NS),
	(NS=[_]
	-> NewSyn=NSyn
	;  NewSyn=[NS|NSyn]
	),
	remove_all(SynSet, Els, NSyn).

% Remove all synonyms that use an element in the set Els
% from a single set:
remove_one([], _Els, []).
remove_one([X|S], Els,     NS) :- uses_el(X, Els), !, remove_one(S, Els, NS).
remove_one([X|S], Els, [X|NS]) :- remove_one(S, Els, NS).

% Succeeds for an addressing mode that uses an element of Els:
% Assumes p(V) (with var(V)) represents ALL permanent variables,
% and similarly r(V) (with var(V)) represents ALL temporary variables.
% Assumes [Q] (with Q anything) represents ALL indirections (because of
% possible aliasing, when a memory location is changed then all memory
% locations must be assumed changed also).
uses_el([X],       Els) :- uses_el(X, Els).
uses_el((X+_N),    Els) :- uses_el(X, Els).
uses_el(Tag^X,     Els) :- pointer_tag(Tag), uses_el(X, Els).
uses_el(p(_I),     Els) :- member(p(X), Els), var(X), !.
uses_el(r(_),      Els) :- member(r(X), Els), var(X), !.
uses_el([_],       Els) :- !, member([_], Els).
uses_el(El,        Els) :- memberv(El, Els).

% *** Order relation for elements:
less_p(E1, E2) :-
	cost_syn(E1, N1),
	cost_syn(E2, N2),
	N1@<N2.

% *** Replace all elements of a list by their cheapest equivalents:
cheapest_list([], _, _, []).
cheapest_list([El|Els], Changed, SynSet, [Ch|Chs]) :-
	cheapest(El, Changed, SynSet, Ch),
	cheapest_list(Els, Changed, SynSet, Chs).

% Replace an element by its cheapest equivalent:
cheapest(El, Changed, SynSet, Ch) :-
	map_ea(El, R, Ch, S),
	member(Syn, SynSet),
	member(R, Syn), !,
	minimum_el(Syn, S),
	( R==S ; Changed=yes ), !.
cheapest(El, _, _SynSet, El).

map_ea(      R, R,       S, S).
map_ea(    [R], R,     [S], S).
map_ea(  [R+N], R,   [S+N], S).
map_ea(    T^R, R,     T^S, S) :- pointer_tag(T).
map_ea(T^(R+D), R, T^(S+D), S) :- pointer_tag(T).

minimum_el([E|Els], M) :- minimum_el(Els, E, M).

minimum_el([], M, M).
minimum_el([El|Els], M1, M) :- less_p(El, M1), !, minimum_el(Els, El, M).
minimum_el([_El|Els], M1, M) :- minimum_el(Els, M1, M).

% Cost function of addressing modes.
% The cost is represented as a compound term.  Relative cost is given by
% position in the standard order of terms.
% This cost function is designed for the VLSI-BAM processor.
% Approximate VLSI-BAM cost = (2*cycles + delay slots).
cost_syn(    r(b), a(0)) :- !. % Allows create & remove of cut(b).
cost_syn(    r(h), b(0)) :- !.                 % Directly usable.
cost_syn(    r(I), b(I)) :- integer(I), !.     % Directly usable (0 cycles).
cost_syn(       A, c(0)) :- an_atom(A), !.     % Needs ldi (1 cycle).
cost_syn(    T^_X, c(0)) :- pointer_tag(T), !. % Needs lea (1 cycle).
cost_syn(    r(A), d(0)) :- atom(A), !.    % Needs ld (1 cycle + 1 slot)
cost_syn(    p(I), d(I)) :- integer(I), !. % Needs ld (1 cycle + 1 slot).
cost_syn([r(I)],   d(I)) :- integer(I), !. % Needs ld (1 cycle + 1 slot).
cost_syn([r(I)+_], d(I)) :- integer(I), !. % Needs ld (1 cycle + 1 slot).
cost_syn([r(A)],   e(0)) :- atom(A), !. % Needs 2 ld's (2 cycles + 2 slots).
cost_syn([r(A)+_], e(0)) :- atom(A), !. % Needs 2 ld's (2 cycles + 2 slots).
cost_syn([p(I)],   e(I)) :- !. % Needs 2 ld's (2 cycles + 2 slots).
cost_syn([p(I)+_], e(I)) :- !. % Needs 2 ld's (2 cycles + 2 slots).
cost_syn( r(void), f(0)) :- !. % NOT changed here, but in peep_inst.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
