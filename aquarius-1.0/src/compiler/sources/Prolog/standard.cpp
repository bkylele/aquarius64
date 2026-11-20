/*
 * compiler/sources/Prolog/standard.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Standard form:
% Utilities for converting Prolog clauses into kernel Prolog.

% Notes:
% 1. In an stree, Head in mode formula and Head of disjunction are the same.
% 2. Goals that are variables must be surrounded by call() and reported.
% 3. The standard form allows easy 'cdring down' conjunctions and disjunctions.
% 4. Standard form of a procedure is (Head:-Disj) where Disj is a disjunction
%    whose choices are all in standard form and all the variables of Head 
%    are distinct.

% Top level call:
ptrees_to_strees([], []).
ptrees_to_strees([P|Ps], [S|Ss]) :-
	ptree_to_stree(P, S),
	ptrees_to_strees(Ps, Ss).

% Convert a ptree to an stree:
% (Selection limit is calculated in compile_strees)
ptree_to_stree(ptree(Name,Cls,Mode,PDummy),
	       stree(Name,(Head:-Disj),(Head:-Form),OldHeads,SDummy,_,_)) :- !,
	standard_cls(Cls, Mode, Head, OldHeads, Disj),
	copy_term(Mode, (Head:-Form)), % 24.9
	ptrees_to_strees(PDummy, SDummy).
ptree_to_stree(D, D) :- directive(D), !.

% Convert a procedure Cls (a list of raw input clauses)
% into a Head and a single disjunction in standard form.
% (Also returns the old clause heads so that they can be unraveled
% again in analyze with the information gleaned there.)
standard_cls([], _, _, [], fail).
standard_cls([C|Cls], Mode, Head, [OldHead|OHs], (Body;Disj)) :-
	expand_term(C, E),
	copy_term(E, Cl), % 24.9
	standard_form(Cl, Mode, OldHead, Head, Body),
	standard_cls(Cls, Mode, Head, OHs, Disj).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Convert a clause to standard form:

% Standard form of a clause =
% 1. Conjunctions and disjunctions are reorganized to be right associative.
% 2. Conjunctions have no internal true and are terminated by true.
% 3. Disjunctions have no internal fail and are terminated by fail.
% 4. Single goals inside disjunctions are considered as conjunctions.
% 5. Single goals inside conjunctions are just single goals (except ->, see 9)
% 6. The head is unraveled, body goals are unchanged.
% 7. \+ is converted to ->.
% 8. Arguments of -> are in standard conjunctive form, i.e. terminated by true.
% 9. (A->B) as a goal in a conjunction is terminated by fail like a disjunction.
% 10. Unify goals are written as X=T where if T is var then X is var.

% Note:
% 1. The single asymmetry between conjunctions and disjunctions exists
%    to make removing disjunctions from clauses easier.

% Assumes that clause head has distinct variables:
standard_form(Clause, Head, SBody) :-
	split(Clause, Head, Body),
	simplify(Body, SimpBody),
	standard_conj(SimpBody, SBody).

% Any input clause is acceptable:
% This version will also unravel the clause's head, using the mode information
% to create the resulting unifications to aid determinism extraction.
standard_form(Clause, Mode, Head, SHead, SBody) :-
	split(Clause, Head, Body),
	simplify(Body, SimpBody),
	unr_head(Head, Mode, SHead, SBody, B),
	standard_conj(SimpBody, B).

standard_conj(Body, SBody) :- conj(Body, SBody, true).
standard_disj(Body, SBody) :- disj(Body, SBody, fail).

conj((A,B)) --> !, conj(A), conj(B).
conj(true)  --> !.
conj(G) --> {\+conj_p(G)}, inside_conj(G).

disj((A;B)) --> !, disj(A), disj(B).
disj(fail)  --> !.
disj(G) --> {\+disj_p(G)}, inside_disj(G).
 
% (Note: C-Prolog does not recognize if-then-else inside DCG's.)
inside_disj(\+(A)) --> {!, simplify(\+(A),B)}, negation_as_failure_disj(B).
inside_disj((A->B)) --> {!, conj(A,C,true), conj(B,D,true)}, di((C->D)).
inside_disj(G) --> {conj_p(G), !, conj(G,GConj,true)}, di(GConj).
inside_disj(G) --> {\+conj_p(G), !, co(G,GConj,true)}, di(GConj).

inside_conj(\+(A)) --> {!, simplify(\+(A),B)}, negation_as_failure_conj(B).
inside_conj((A->B)) --> {!, conj(A,C,true), conj(B,D,true)}, co(((C->D);fail)).
inside_conj(G) --> {disj_p(G), !, disj(G,GD,fail)}, co(GD).
inside_conj(G) --> {\+disj_p(G), \+anyregs(G)}, !, co(G).
inside_conj(G) --> {\+disj_p(G),   anyregs(G)}, !, unr_goal(G).

negation_as_failure_conj(\+(G)) --> !, {conj(G,GConj,true)},
	co((GConj->fail,true;true;fail)).
negation_as_failure_conj(G) --> conj(G).

negation_as_failure_disj(\+(G)) --> !, {conj(G,GConj,true)},
	di(((GConj->fail,true;true;fail),true)).
negation_as_failure_disj(G) --> disj(G).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Utilities for unraveling a goal into a new goal and a series of unifications:

% Unraveling of the head is done in two steps.  First, those arguments that
% are known to be nonvar or unbound at run-time are split off from the others.
% The nonvars are put last & the unbounds are put first in the argument list.
% Second, this list is traversed & explicit unify goals are created for args
% that are identical.  Since the nonvars are last, they are unified together
% (if they are identical).  Since the unbounds are first, their arguments are
% replaced before the others, which means that any other tests in the clause
% DON'T get unbound arguments.
% The nonvar unifications are put first, followed by the other unifications
% and finally the unbound unifications, which always succeed.
% The nonvar unify goals are put before the other unify goals, and the
% unbound unify goals are put last.
% Goals which are not unbound (i.e. nonvar & other) are replaced first at the
% highest argument number, and the result is reversed so that unifications
% of low argument numbers come first.
% This transformation encourages better determinism extraction.

acc_info(unbound, X, Out, In, (Out=[X|In])).
acc_info(  other, X, Out, In, (Out=[X|In])).
acc_info( nonvar, X, Out, In, (Out=[X|In])).
acc_info( nonvar_goal, G, Out, In, (Out=(G,In))).
acc_info(  other_goal, G, Out, In, (Out=(G,In))).
acc_info(unbound_goal, G, Out, In, (Out=(G,In))).

pred_info(split_nonvars, 5, [unbound,other,nonvar]).
pred_info(    match_unr, 5, [nonvar_goal,other_goal,unbound_goal]).
pred_info(     conj_unr, 4, [nonvar_goal,other_goal,unbound_goal]).

unr_head(Head, (_:-true), NewHead, Conj, Link) :- !,
	functor(Head, _, A),
	downrange_list(A, 1, ArgNums),
	match_unr(ArgNums, [], [], Head, NewHead, Conj, Link).
unr_head(Head, (FHead:-Formula), NewHead, Conj, Link) :-
	functor(Head, _, A),
	split_nonvars(1, Formula, FHead, Head, A, Unb,[], Other,[], Nonvar,[]),
	reverse(Other, ROther),
	reverse(Nonvar, RNonvar),
	append(Unb, ROther, RNonvar, ArgNums),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead, Conj, Link).

match_unr(ArgNums, Nonvar, Unb, Head, NewHead, Conj, Link) :-
	functor(Head, N, A),
	functor(NewHead, N, A),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead, NC,true,OC,true,UC,Link),
	reverse_conj(NC, RNC),
	reverse_conj(OC, ROC),
	append_conj(RNC, ROC, UC, Conj).

% Split arguments into those implied to be nonvar, those implied to be unbound,
% and others.  Note that FHead and Head must be kept separate, because Head's
% arguments can be anything--unifying them together ruins the form of FHead.
split_nonvars(I, _Formula, _FHead, _Head, A) -->> {I>A}, !.
split_nonvars(I, Formula, FHead, Head, A) -->> {I=<A},
	{arg(I, FHead, Y), implies(Formula, nonvar(Y))}, !,
	[I]:nonvar,
	{I1 is I+1},
	split_nonvars(I1, Formula, FHead, Head, A).
split_nonvars(I, Formula, FHead, Head, A) -->> {I=<A},
	{arg(I, FHead, Y), implies(Formula, unbound(Y))}, !,
	[I]:unbound,
	{I1 is I+1},
	split_nonvars(I1, Formula, FHead, Head, A).
split_nonvars(I, Formula, FHead, Head, A) -->> {I=<A}, !,
	[I]:other,
	{I1 is I+1},
	split_nonvars(I1, Formula, FHead, Head, A).

% Unravel head so that all its arguments become different variables:
% Nonvar & unbound are handled correctly due to the order of ArgNums.
match_unr([], _, _, _, _) -->> !.
match_unr([I|ArgNums], Nonvar, Unb, Head, NewHead) -->>
	{arg(I, Head, X), var(X)},
	{member(J, ArgNums), arg(J, Head, X2), X==X2}, !,
	{arg(I, NewHead, Var)},
	conj_unr(Var=X, I, Nonvar, Unb),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead).
match_unr([I|ArgNums], Nonvar, Unb, Head, NewHead) -->>
	{arg(I, Head, X), var(X)}, !,
	{arg(I, NewHead, X)},
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead).
match_unr([I|ArgNums], Nonvar, Unb, Head, NewHead) -->>
	{arg(I, Head, X), nonvar(X)}, !,
	{arg(I, NewHead, Var)},
	conj_unr(Var=X, I, Nonvar, Unb),
	match_unr(ArgNums, Nonvar, Unb, Head, NewHead).

conj_unr(Goal, I, Nonvar, _) -->> {member(I,Nonvar)}, !, [Goal]:nonvar_goal.
conj_unr(Goal, I, _,    Unb) -->> {member(I,Unb)}, !, [Goal]:unbound_goal.
conj_unr(Goal, _, _,      _) -->> [Goal]:other_goal.

% *** Unraveling a body goal:
% Unifications are put in the right order.
% Non-unification goals are unraveled.
unr_goal(Goal) --> unr_goal(Goal, NGoal), co(NGoal).

unr_goal(A=B, fail) --> {\+(A=B)}, !.
unr_goal(A=B, A=B)  --> {var(A)}, {\+(\+(A=B))}, !.
unr_goal(A=B, B=A)  --> {var(B)}, {\+(\+(A=B))}, !.
unr_goal(A=B, A=B)  --> {nonvar(A), nonvar(B)}, !.
unr_goal(Goal, NGoal) --> {\+unify_p(Goal)}, !,
	unr_str(Goal, NGoal).

% Unravel term into single-word item:
unr_sng(Sng, Sng) --> {single_word(Sng)}, !.
unr_sng(Mul, Var) --> {\+single_word(Mul)}, !, co(Var=Mul).

% True iff X can be stored in a single word:
single_word(X) :- var(X), !.
single_word(X) :- atomic(X), !.

% Unravel term into structure: 
% (Possible later optimization: use arg instead of univ.)
unr_str(Str, NStr) -->
	{Str=..[Name|Args]},
	unr_args(Args, NArgs),
	{NStr=..[Name|NArgs]}.

unr_args([], []) --> [].
unr_args([A|Args], [NA|NArgs]) --> unr_sng(A, NA), unr_args(Args, NArgs).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Unravel the old heads with new mode information:
% This is an optimization pass done after flow analysis, to increase the
% opportunities for determinism extraction.  This pass is not needed for
% correctness.

% This code assumes that running unr_head again with the new mode information
% gives the same number of unification goals that it did before.
re_unr_strees(Ss, NSs) :-
	compile_option(compile), !,
	re_unr_strees_2(Ss, NSs).
re_unr_strees(Ss, Ss) :-
	\+compile_option(compile), !.

re_unr_strees_2([], []).
re_unr_strees_2([S|Ss], [NS|NSs]) :-
	re_unr_stree(S, NS),
	re_unr_strees_2(Ss, NSs).

re_unr_stree(stree(NaAr,   (Head:-Disj),Mode,OldHeads,DL,SD,AR),
	     stree(NaAr,(Head:-NewDisj),Mode,OldHeads,NDL,SD,AR)) :-
	cons(OldHeads),
	non_trivial(Mode), !,
	re_unr_disj(OldHeads, Head, Disj, NewDisj, Mode),
	re_unr_strees(DL, NDL).
% There are no old heads to unravel, or the mode is trivial:
re_unr_stree(stree(NaAr,HeadDisj,Mode,OldHeads,DL,SD,AR),
	     stree(NaAr,HeadDisj,Mode,OldHeads,NDL,SD,AR)) :- !,
	re_unr_strees(DL, NDL).
re_unr_stree(D, D) :- directive(D), !.

re_unr_disj([], _, fail, fail, _).
re_unr_disj([OH|OHs], Head, (Conj;Disj), (NewConj;NewDisj), Mode) :-
	% Copy the old head & the conj to retain variable structure:
	copy_term((OH:-Conj), (COH:-CConj)), % 24.9
	% Unravel the old head with the new mode information:
	unr_head(COH, Mode, Head, RepConj, true),
	replace_start_conj(RepConj, CConj, NewConj),
	re_unr_disj(OHs, Head, Disj, NewDisj, Mode).

non_trivial((_:-Formula)) :- \+Formula=true.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
