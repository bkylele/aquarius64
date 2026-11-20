/*
 * compiler/sources/Prolog/multiple.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

#if COMPLEXITY != 0

% Multiple specialization:

% This module calculates program complexity, as a prelude for implementing
% multiple specialization.  Probably not a good idea.  Better to do it as
% a part of analysis.

% The idea is to make a duplicate definition of a predicate for each time
% that it is called.  If analysis finds different modes for each definition
% then it can be compiled more efficiently than a single definition can.

% For example, chat_parser.pl runs in 3900727 cycles (15/6/90) in its original
% form.  If each call to terminal/5 is replaced by a call to a duplicate
% definition (which results in 22 definitions of duplicates of terminal/5)
% then the execution time is reduced to 3360868 cycles, an improvement of 14%.

% The problem is to avoid a code size explosion and to avoid a compilation
% time explosion.

% Heuristic for deciding when specialize:
% Define:
% 1."Unification complexity" = total number of tests in all clauses
%   where counting starts from the head & stops at the first non-test.
%   This is a measure of how well different modes will affect clause selection.
% 2."Goal complexity" = total number of remaining goals in all clauses.
%   This is a measure of the predicate's code size.
% 3."Number of calls" = number of times the predicate is called in the program,
%   not counting recursive calls in the predicate itself.

pass_info(name).

acc_info(calls, T, In, Out, table_command(T,In,Out)).
acc_info(compl, T, In, Out, table_command(T,In,Out)).
acc_info(   uc, I, In, Out, (Out is In+I)). % Unification complexity.
acc_info(   gc, I, In, Out, (Out is In+I)). % Goal complexity.
acc_info(   tc, I, In, Out, (Out is In+I)). % Total complexity.

pred_info(init_mult_strees, 1, [calls]).
pred_info( init_mult_stree, 1, [calls]).
pred_info(     mult_strees, 1, [calls,compl,tc]).
pred_info(      mult_stree, 1, [calls,compl,tc]).
pred_info(       mult_disj, 1, [calls,name,gc,uc]).
pred_info(  mult_conj_head, 1, [calls,name,gc,uc]).
pred_info(  mult_conj_body, 1, [calls,name,gc]).
pred_info(       mult_goal, 1, [calls,name]).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

complexity(Strees, Strees) :-
	compile_option(complexity), !,
	init_mult_strees(Strees, ICalls),
	mult_strees(Strees, ICalls, OCalls, _, OCompl, 0, TC),
	seal(OCompl),
#if DEBUG_COMPILER
	comment(['Total complexity of program is ',TC]),
#endif
	print_mult_strees(OCompl, OCalls).
complexity(Strees, Strees).

mult_strees([]) -->> [].
mult_strees([S|Strees]) -->> mult_stree(S), mult_strees(Strees).

mult_stree(stree(NaAr,(_Head:-Disj),_,_,DList,_,_)) -->> !,
	mult_disj(Disj):[name(NaAr),uc(0,UC),gc(0,GComp)],
	[get(NaAr,[UC|AllGComp])]:compl,
	[UC]:tc,
	[GComp]:tc,
	TC1/tc,
	mult_strees(DList),
	TC2/tc,
	{AllGC is GComp+(TC2-TC1)}.
mult_stree(D) -->> {directive(D)}, !.

mult_disj(fail) -->> [].
mult_disj((Conj;Disj)) -->> mult_conj_head(Conj), mult_disj(Disj).

% Count unification complexity:
mult_conj_head(true) -->> !.
mult_conj_head((Goal,Conj)) -->> {test(Goal)}, !,
	[1]:uc,
	mult_conj_head(Conj).
mult_conj_head(Conj) -->> mult_conj_body(Conj).

% Count goal complexity:
mult_conj_body(true) -->> [].
mult_conj_body((Goal,Conj)) -->>
	mult_goal(Goal),
	[1]:gc,
	mult_conj_body(Conj).

% Count number of times each predicate is called:
mult_goal(Goal) -->> {functor(Goal, N, A), NA=N/A}, NaAr/name, {NaAr\==NA},
	[fget(NA,X)]:calls,
	{X1 is X+1},
	[set(NA,X1)]:calls,
	!.
mult_goal(_) -->> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

init_mult_strees(Strees, ICalls) :-
	init_mult_strees(Strees, _, ICalls),
	seal(ICalls).

init_mult_strees([]) -->> [].
init_mult_strees([S|Strees]) -->>
	init_mult_stree(S),
	init_mult_strees(Strees).

init_mult_stree(stree(NaAr,_,_,_,DList,_,_)) -->> !,
	[get(NaAr,0)]:calls,
	init_mult_strees(DList).
init_mult_stree(D) -->> {directive(D)}, !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

print_mult_strees(node(L,NA,[UC|GComp],R), node(LC,NA,C,RC)) :- !,
#if DEBUG_COMPILER
	TC is UC+GComp,
	comment(['uc= ',UC,' gc= ',GComp,' tc= ',TC,
	 	 ' times_called= ',C,' pred= ',NA]),
#endif
	print_mult_strees(L, LC),
	print_mult_strees(R, RC).
print_mult_strees(leaf, leaf) :- !.
print_mult_strees(_, _) :- !,
	error(['Mismatch in complexity measurement.']).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

#endif
