/*
 * compiler/sources/Prolog/segment.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Split a procedure in standard form into segments which are used in
% determinism extraction.  Changes the order of goals when that better
% exposes the determinism.  Care is taken not to change the semantics
% when goals are reordered.

% Returns a list of bodies and a disjunction which incorporates the goals
% which are useful for procedural clause selection.
% Format as follows:
%  A segment head = Tests,$body(($b_name(Args..NewArgs):-Body),BodyVars,Entries)
%  A segment body = body(($b_name(Args..NewArgs):-Body),Entries)
% The $body structure is compiled as a call.  Useful information is wrapped
% into the $body structure for other parts of the compiler:
% 1. The body call $b_name(...), which is compiled as a call.
%    Currently, this call imposes an order on the arguments.  Later, better
%    interaction between the caller & callee (using preferred registers)
%    could get around this problem.
% 2. The Body itself, which is very useful for gathering information about
%    what comes AFTER this call (see choice_block in proc_code.pl and
%    req_uninit_varset in clause_code.pl).  It is used to look BEYOND this
%    call, even though the $body goal is compiled as a single call.
% 3. BodyVars - The set of all variables in the body.
% 4. Entries - a list of entry(NaAr,Form), i.e. entry labels and formulas with
%    which $body is called.  In clause_code.pl the correct code is generated
%    for each entry.

% Notes:
% 1. Only those tests all of whose variables are in the head and are not
%    bound are split off.
%    This makes point 2 below superfluous since the heads don't change.
%    I'll keep 2's code around for now.
% 2. For each choice in the disjunction, add arguments to make a $body head.
%    The extra arguments are those that are common between the tests and
%    the body of the choice:
%    BodyHead = Head U ((TestVars /\ BodyVars) - HeadVars)
%    The arguments already in the head are not duplicated.
%    The extra arguments link together the selection code and the
%    clause body code so that register allocation will be consistent.
%    Existing head arguments are kept so that there won't be any superfluous
%    move operations.
% 3. Create_bodies does a lot of effort to simplify the bodies and to give them
%    as many modes as possible.  This effort speeds up test set selection.
%    Should check to see that this effort isn't duplicated elsewhere.
% 4. Later improvements will also segment user-defined tests.
% 5. An effort is done to arrange goals as follows: non-binding tests,
%    var modes, others (incl. uninit modes).  Var modes are affected by
%    aliasing, uninit modes are not.

% Entry point: a single procedure in standard form.
segment_disj(Head, Disj, SegDisj, Modes) -->
	{Modes=(Head:-Formula)},
	{varset(Head, HVar)},
	create_bodies(Disj, SDisj, LinkHeads, TVars, BVars, HVar, Formula),
	{create_heads(LinkHeads, Head, HVar, TVars, BVars)},
	{standard_disj(SDisj, SegDisj)}.
	% {comment(Head, ['Segmented disjunction is ',SegDisj])}.

% CommonV is the set of variables in common between the Head+Test and
% the Body.  If CommonV is [] then no arguments need be passed to the
% clause body code.
create_heads([], _, _, [], []).
create_heads([LH|LinkHeads], Head, HV, [TV|TVars], [BV|BVars]) :-
	intersectv(TV, BV, AllExtraArgs),
	diffv(AllExtraArgs, HV, ExtraArgs),
	unionv(TV, HV, AllV),
	intersectv(AllV, BV, CommonV),
	new_head(CommonV, "$b_", Head, ExtraArgs, LH),
	create_heads(LinkHeads, Head, HV, TVars, BVars).

new_head(CommonV, Prefix, Head, ExtraArgs, NewHead) :-
	cons(CommonV), !,
	new_head(Prefix, Head, ExtraArgs, NewHead).
new_head(CommonV, Prefix, Head, _ExtraArgs, NewHead) :-
	nil(CommonV), !,
	functor(Head, Name, Arity),
	gensym(Prefix, Name/Arity, NewHead).

% 24.9 Is defined in utility.pl:
% new_head(Prefix, Head, ExtraArgs, NewHead) :-
% 	functor(Head,Name,Arity),
% 	Head=..[Name|Args],
% 	append(Args, ExtraArgs, NewArgs),
% 	gensym(Prefix, Name/Arity, NewName),
% 	NewHead=..[NewName|NewArgs].

create_bodies(fail, fail, [], [], [], _, _, Link, Link) :- !.
create_bodies((D;Disj), (SD;SegDisj), LHs, TVs, BVs, HVar, InF, Bs, Link) :-
	segment_test(D, SBody, Tests, HVar, InF),
	% Use InF to simplify Tests or vice-versa?
	(  length_test_user(SBody, Nt, Nu),
	   Su = USER_TEST_SIZE_U, St = USER_TEST_SIZE_T,
	   % 24.9 compile_option(user_test_size(Su,St)),
	   Nu=<Su, Nt=<St
	-> flat_conj((Tests,SBody), SD),
	   Bs=Bs2,
	   LHs=LHs2,
	   TVs=TVs2,
	   BVs=BVs2
	 ; flat_conj(SBody, FBody),
	   varset(Tests, TV),
	   varset(FBody, BV),
	   SD=(Tests,'$body'((LH:-FBody),BV,Entries)),
	   Bs=[body((LH:-FBody),Entries)|Bs2],
	   LHs=[LH|LHs2],
	   TVs=[TV|TVs2],
	   BVs=[BV|BVs2]
	),
	create_bodies(Disj, SegDisj, LHs2, TVs2, BVs2, HVar, InF, Bs2, Link).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% New implementation of segmentation:
% Notes:
% 1. Big disadvantage of current selection scheme: A test may not create
%    new variables.
% 2. The mode formula is only updated for goals that remain in the 'test'
%    accumulator.
% 3. The 'testvars' accumulator is only updated for var and uninit modes
%    that are pushed to the end.
% 4. For later: A block of unify goals may be rearranged in any way
%    without changing the semantics.  Would it be useful to have a separate
%    segment routine just for unify goals?  Problem: HOW to rearrange?
% 5. Related question: in (A=T1,B=T2) the mode var(B) is known.  Should the
%    var mode unification come first or last?  How to decide?

% testvars = variables that may not occur in a test, since their value
% is given by a var or uninit mode unification which has been reordered.
% sf = variables with a value.

acc_info(uninit, T, Out, In, (Out=(T,In)), _, _).
acc_info(test, T, Out, In, (Out=(T,In))).
acc_info(var, T, Out, In, (Out=(T,In))).
acc_info(testvars, X, In, Out, includev(X,In,Out)).
acc_info(form, F, InF, OutF, update_formula(F,InF,OutF)).
acc_info(sf, Vs, In, Out, unionv(Vs,In,Out)).

pred_info(segment_1, 2, [test,var,uninit,testvars,sf,form]).
pred_info(add_name_arity, 1, [test,form]).

% For debugging:
st(InBody, Head, InF) :-
	varset(Head, HVar),
	segment_test(InBody, OutB, Ts, HVar, InF),
	wn(Ts),
	wn(OutB).

% Keep all tests that bind only first-occurrence variables.
% Collect all var-mode and uninit-mode unifications & put
% them afterwards.
% Stop at a standard order test, since it depends on the result of
% unification.
segment_test(InBody, OutBody, Ts, HVar, InF) :-
	Te=true, 
	OutBody=Vs, Ve=Us, Ue=Rest,
	segment_1(InBody, Rest, Ts,Te, Vs,Ve, Us,Ue, [], _, HVar, _, InF, _).
	% This is one way to calculate output mode, if it's needed:
	% update_formula(Ts, InF, OutF).

segment_1(true, true) -->> !.
segment_1(B, Rest) -->> {next_goal(B, Goal, Body), split_unify(Goal, X, Term)},
	{var(X),atomic(Term)},
	F/form, {implies(F, nonvar(X))}, !,
	['$name_arity'(X,Term,0)]:test,
	['$name_arity'(X,Term,0)]:form,
	segment_1(Body, Rest).
segment_1(B, Rest) -->> {next_goal(B, Goal, Body), test(Goal)},
	{\+standard_order(Goal)},
	{varset(Goal, Vs)},
	TV/testvars,
	{intersectv(Vs, TV, [])},
	SF/sf,
	{subsetv(Vs, SF)},
	F/form,
	{bindset(Goal, F, [])}, !,
	add_name_arity(Goal),
	[Goal]:test,
	[Goal]:form,
	segment_1(Body, Rest).
segment_1(B, Rest) -->> {next_goal(B, Goal, Body), split_unify(Goal, X, Term)},
	{var(X),compound(Term)},
	F/form, {implies(F, nonvar(X))},
	SF/sf, {varset(Term, Vs)}, {intersectv(Vs, SF, [])}, !,
	{functor(Term,Na,Ar)},
	['$name_arity'(X,Na,Ar)]:test,
	[Goal]:test,
	insert(InF, MidF):form, {update_formula(Goal, SF, InF, MidF)},
	[[X],Vs]:sf,
	segment_1(Body, Rest).
segment_1(B,    B) -->> {next_goal(B, Goal, _Body),
	split_unify(Goal, X, Term)},
	{var(X),compound(Term)},
	F/form, {implies(F, nonvar(X))}, !,
	{functor(Term,Na,Ar)},
	['$name_arity'(X,Na,Ar)]:test,
	['$name_arity'(X,Na,Ar)]:form.
segment_1(B, Rest) -->> {next_goal(B, Goal, Body),
	split_unify(Goal, X, _Term)},
	{var(X)},
	F/form, {implies(F, var(X))}, !,
	[Goal]:var,
	[X]:testvars,
	segment_1(Body, Rest).
segment_1(B, Rest) -->> {next_goal(B, Goal, Body),
	split_unify(Goal, X, _Term)},
	{var(X)},
	F/form, {implies(F, uninit(any,X))}, !,
	[Goal]:uninit,
	[X]:testvars,
	segment_1(Body, Rest).
segment_1(Rest, Rest) -->> !.

% This could be extended to look inside '$body' goals:
next_goal((Goal,Body), Goal, Body) :- !.
next_goal(Goal, Goal, true).

% Add '$name_arity' for a unify goal when the argument is implied nonvar:
add_name_arity(Goal) -->>
	{split_unify(Goal, X, Term)},
	{var(X), nonvar(Term)},
	Form/form, {implies(Form, nonvar(X))}, !,
	{functor(Term, Na, Ar)},
	['$name_arity'(X,Na,Ar)]:test,
	['$name_arity'(X,Na,Ar)]:form.
add_name_arity(_Goal) -->> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% 'Naive' segmenting for argument selection without modes:
% All tests are collected, whether they bind or not.
% Also gets the set of args that are args of some unification that is
% not known to succeed (i.e. neither arg is known to be unbound).
% (The format of body-linkage is compatible with that done in the more 
% discriminating segmenting done above.)
% Note that the more discriminating segmenting must be compiled before
% the naive one, to instantiate the naive one's input formula, or else
% the compiler will think the naive one is not being called.
segment_all_disj(Disj, Head, Form, TestDisj, BodyList, GoodVars) :-
	varset(Head, HVs),
	unbound_set(Form, UVs),
	segment_all_disj(Disj, Head, HVs, UVs, TestDisj, VBag, [], BodyList),
	% Make sure that variable X is an argument of a unification
	% which does not have an arg known to be unbound.
	% (Being an argument of another test is not useful, since other
	% tests don't need the var/nonvar distinction)
	sort(VBag, VSet),
	intersectv(VSet, HVs, GoodVars).

segment_all_disj(fail, _, _, _, fail, Link, Link, []).
segment_all_disj((D;Disj), H, HVs, UVs, (T;TDisj), Vs, Link, BodyList) :-
        segment_all_conj(D, Tests, Body, UVs, Vs, Mid),
	varset(Tests, TVs),
	(  length_test_user(Body, Nt, Nu),
	   % compile_option(user_test_size(Su,St)),
	   Nu =< USER_TEST_SIZE_U, Nt =< USER_TEST_SIZE_T
	-> T = (Tests,Body),
	   BodyList = NewList
	;  varset(Body, BVs),
	   intersectv(TVs, BVs, X),
	   diffv(X, HVs, ExtraArgs),
           new_head("$s_", H, ExtraArgs, LH),
           T = (Tests,'$body'((LH:-Body),BVs,Entries)),
           BodyList = [body((LH:-Body),Entries)|NewList]
	),
        segment_all_disj(Disj, H, HVs, UVs, TDisj, Mid, Link, NewList).
 
segment_all_conj(true, true, true, _UVs) --> !.
segment_all_conj((T,B), (T,Ts), Body, UVs) --> {T=(X=Y)},
	{filter_vars([X,Y], UBag)},
	{sort(UBag, USet)},
	{disjointv(USet, UVs)}, !,
	insert(USet),
        segment_all_conj(B, Ts, Body, UVs).
segment_all_conj((T,B), (T,Ts), Body, UVs) --> {test(T)}, !,
        segment_all_conj(B, Ts, Body, UVs).
segment_all_conj((T,B), true, (T,B), _UVs) --> {\+test(T)}, !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
