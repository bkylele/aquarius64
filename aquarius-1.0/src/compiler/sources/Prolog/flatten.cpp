/*
 * compiler/sources/Prolog/standard.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Flattening transformation.
% Remove all disjunctions from a predicate.

% Notes:
% 1. Flatten passes mode information into the dummy predicates.
% 2. Flatten provides additional Mode information for the dummy procedures
%    it creates.  This is implemented by
%    collecting all the goals traversed in the disjunction and adding them
%    to the modes formula.
%    Question: is this really needed?  In clause_code,
%    a formula will be given that subsumes this, right?
% 3. Depending on the style of transformation, a single clause could result in
%    multiple clauses.  This is an improvement for later.
%    a:-(b;c),d results in multiple clauses, a:-d,(b;c) does not.

% Convert an stree into a flattened stree, i.e. all disjunctions are removed
% from the component procedures and dummy strees are created for them.
% All output strees are in standard form with independent variables.
% The input must be an stree in standard form.

% Flatten an stree.  This version does not worry about cut.
flatten_stree(stree(NaAr,(Head:- Disj),Modes,OH, DList,SD,AR),
	      stree(NaAr,(Head:-FDisj),(Head:-Formula),OH,FDList,SD,AR)) :- !,
	% Must do copy before varset, else subtle bug exists: (!)
	copy_term(Modes, (Head:-Formula)), % 24.9
	varset(Head, HVars),
	require(Head, RF),
	before(Head, BF),
	( mode_option(Head,_,_,_,_) -> AM=true; AM=fail ),
	flatten_disj(NaAr, Disj, FDisj, RF, BF, HVars, [], SD, AM, FDList, L),
	flatten_strees(DList, L).
flatten_stree(D, D) :- directive(D), !.

flatten_strees([], []).
flatten_strees([S|Strees], [FS|FStrees]) :-
	flatten_stree(S, FS),
	flatten_strees(Strees, FStrees).

% Remove all disjunctions from inside a disjunction:
% This gives a list of strees.
flatten_disj(NaAr, (C;Cs), (NC;NCs), RF, BF, Bef, OutsideAft, SD, AM) -->
	{disj_inside(C)}, !,
	flatten(NaAr, C, NC, RF, BF, Bef, _, OutsideAft, SD, AM),
	flatten_disj(NaAr, Cs, NCs, RF, BF, Bef, OutsideAft, SD, AM).
flatten_disj(NaAr, (C;Cs), (C;NCs), RF, BF, Bef, OutsideAft, SD, AM) -->
	{\+disj_inside(C)}, !,
	flatten_disj(NaAr, Cs, NCs, RF, BF, Bef, OutsideAft, SD, AM).
flatten_disj(_NaAr, fail, fail, _, _, _, _, _, _) --> [].

% Succeed if there's a disjunction inside:
disj_inside((A,_)) :- disj_inside(A), !.
disj_inside((_,B)) :- disj_inside(B), !.
disj_inside((_;_)).

% Bef = vars existing before D.
% Aft = vars existing after D; in Body and beyond it.
% OutsideAft = vars existing beyond Body.
flatten(NaAr, (D,Body), (Head,NewBody), RF, BF, Bef, NewAft, OutsideAft, SD,
	    AM) -->
	{strong_disj_p(D)}, !,
	{varset(D, VD)},
	{unionv(VD, Bef, NewBef)},
	% Keep only those required modes that aren't used in D:
	{split_formula2(Bef, D, RF, BF, RF2)},
	{remove_vars(BF, BF2)},
	flatten(NaAr, Body, NewBody, RF2, BF2, NewBef, Aft, OutsideAft, SD,
	        AM),
	{unionv(VD, Aft, NewAft)},
	dummy_proc(NaAr, D, VD, RF, BF, Bef, Aft, Head, SD, AM).
flatten(NaAr, (D,Body), (D,NewBody), RF, BF, Bef, NewAft, OutsideAft, SD,
	    AM) -->
	{\+strong_disj_p(D)}, !,
	{varset(D, VD)},
	{unionv(VD, Bef, NewBef)},
	{after(D, DAfter)},
	% Keep only those required modes that aren't used in D:
	{split_formula2(Bef, D, RF, BF, RF2)},
	{step_formula(D, Bef, BF, BF1)},
	{update_formula(DAfter, Bef, BF1, BF2)},
	flatten(NaAr, Body, NewBody, RF2, BF2, NewBef, Aft, OutsideAft, SD,
	        AM),
	{unionv(VD, Aft, NewAft)}.
flatten(_NaAr, true, true, _, _, _, OutsideAft, OutsideAft, _, _) --> [].

% Convert a single disjunction into a new dummy procedure (represented as Stree)
% (Calls flatten recursively for nested disjunctions.)
dummy_proc(NaAr, D, VD, RF, BF, Bef, Aft, Head, SD, AM, [Stree|Link], Link) :-
	% strong_disj_p(D), !,
	flatten_disj(NaAr, D, ND, RF, BF, Bef, Aft, SD, AM, SL, []),
	unionv(Bef, Aft, Outside),
	intersectv(VD, Outside, DArgs),
	gensym("$fla_", NaAr, Name),
	Head=..[Name|DArgs],
	functor(Head,Name,Arity),
	% Selection depth is NOT copied along: (see calc_select_depth)
	flat_conj((RF,BF), Formula),
	trim_mode((Head:-Formula), HeadForm),
	copy_term(stree(Name/Arity,(Head:-ND),HeadForm,[],SL,_,_), Stree), % 24.9
	( AM=true ->
	    add_mode_option(dummy_mode(Head,RF,BF))
	;   true ).

% Make sure that split_formula has all the information it needs
% so that it is not overly conservative:
split_formula2(SoFar, D, RF, BF, RF2) :-
	unionv_conj(RF, BF, AllF),
	split_formula(yes, SoFar, D, AllF, _, AllF2),
	intersectv_conj(AllF2, RF, RF2).

% Succeed if there is a disjunction in the goal list:
disj_exists((G,L)) :- (disj_p(G) -> true; disj_exists(L)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
