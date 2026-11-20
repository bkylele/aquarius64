/*
 * compiler/sources/Prolog/selection.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Determinism extraction from a predicate.
% Convert a predicate in standard form into a form that exposes the
% inherent determinism.

% Notes:
% 1. It is necessary to retain ordering of tests because of data dependencies,
%    e.g. in (h(A) :- A=[X], X<3) the unification must be done before the test.
%    Factoring takes care of some cases of this.  In other cases a fundamental
%    problem remains: (A=[X],X<10) and (A=[Y],Y>=10) are not recognized as
%    mutex because X and Y are different variables!  The algorithm
%    given here is too simplistic.  The written notes contain one possible
%    solution to the problem using the notion of the 'origin' of a variable.
%    The currently implemented solution is to do a head factorization first,
%    and to allow segmenting to take place only for tests all of whose vars
%    are in the head.  Variables with the same origin are considered identical.
% 2. Even for rather simple predicates and a simple collection of test-sets,
%    a large number of mostly useless test-sets is generated in find_testset.
%    This can lead to memory problems with large predicates.  One solution is
%    to allow the measure of goodness parameter of each test-set to influence
%    find_testset to gather only test-sets that are sufficiently good.
% 4. Nested testing in code_testset: new modes are (Test,Formula), new prev.vars
%    are (TVars U HVars).  Selection is called recursively.
% 5. The output has the form $case(Name,Ident,Case)
%    where Name & Ident identify the particular test-set,
%    Case = ($test(Direc,Pre,Test,BV,Code);$test(..);...;$else(Pre,BV,Code))
%    Direc = the direction of each test.
%    This form allows straightforward code generation.
% 6. Giving lots of modes will slow down selection significantly.  Need to
%    optimize the speed of mutex?

% Possible extensions:
% 1. Instead of disj only as data struc, better is disj+prev vars
%    where prev vars = set of vars existing before the disj.
%    Flattening takes care of this at pred. level, but need to consider
%    nested case selection.
% 2. Internal_testset predicate: user-defined tests can have different
%    arg. variables in different clauses - the actual testset depends
%    on modes, possibly on def. of the predicate.  Unraveling removes
%    some of the correspondence between clauses - can worsen results.
%    This will be solved later using idea of variable origins.
%    At the same time, can remove the use of Prolog variables to represent
%    variables in the source code.  These are really meta-variables, and
%    it may be better to represent them as constants or compound terms.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Generate deterministic code from a predicate:

% Entry point 1: Assume predicate is in standard form.
%    The result is not simplified.
selection_disj(Head, Disj, Modes, CaseDisj) :-
	copy_term(Modes, (Head:-Formula)), % 24.9
	varset(Head, HVars),
	subsume(Formula, Disj, SDisj),
	selection_3(SDisj, Head, [], HVars, Formula, CaseDisj), !.
	
% Entry point 2: Assume source is a conjunction,
%    or a disjunction of conjunctions.
%    The result is not simplified.
selection(Source, Head, PrevKeys, PrevVars, Formula, Code) :-
	simplify(Source, SimpSource),
	selection_3(SimpSource, Head, PrevKeys, PrevVars, Formula, Code), !.

% Entry point 3: Assume predicate is a simplified disjunction and the
%    previously existing variables are known.
%    The result is not simplified.
%    There must be more than one choice for any selection to be done.
selection_3(Disj, Head, PrevKeys, PrevVars, Formula, Code) :-
	length_disj(Disj, N), N>1,
#if DEBUG_COMPILER
	stats(s,1),
#endif
	find_testset(Disj, Head, PrevKeys, PrevVars, Formula, Tests, TestSets),
#if DEBUG_COMPILER
	stats(s,2),
#endif
	pick_testset(TestSets, Tests, TestSet),
	!,
#if DEBUG_COMPILER
	stats(s,3),
#endif
	thin_testset(TestSet, ThinTestSet),
#if DEBUG_COMPILER
	stats(s,4),
#endif
	code_testset(ThinTestSet, Head, PrevKeys, PrevVars, Formula, Disj,Code),
#if DEBUG_COMPILER
	stats(s,5),
	( compile_option(debug) ->
	   write('Selection code:'), nl,
	   write(Code), nl
	;  true
	),
#endif
	!.
selection_3(Disj, _, _PrevKeys, _PrevVars, _Formula, Disj).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Collect the test-sets of all tests in a predicate.
% A predicate is represented as (Head:-Disj), and only the disjunction
% is given as an argument here.
% A test may be in several test-sets.  This code recognizes that fact.
% An test-set member is represented here as the structure
% (key/2 is used only to gather like test-sets efficiently with keysort)
%	key(Name,Ident)-val(Goal,Test,ClauseNum,GoalNum,Direc,ClauseBody)
% with meaning:
%	key(Name,Ident)	Uniquely identifies the testset. (Name is ground and
%			Ident contains the variables needed by the test-set.)
%	Goal		The source goal that caused selection of this testset.
%	Test		The test that can be done by the testset.  Test does
%			part of the work of Goal, i.e. Goal implies Test.
%	ClauseNum	Number of the clause containing Goal (starting from 1).
%	GoalNum		Number of the goal in the clause (starting from 1).
%	Direc		Direction of the branch.
%	ClauseBody	The body of the clause containing Goal.
% A returned testset is a list of val(Goal,Test,ClauseNum,GoalNum,Direc).
% Execution time of this module is O(c + t log t) where c = number of clauses,
% t = total number of tests in all clauses.
% Needed: testset/6 predicate which depends on the ISP.

find_testset(Disj, Head, PrevKeys, PrevVars, Formula, UnorderTests, TestSets) :-
	unbound_set(Formula, US),
	pred_gather(Disj, Head, PrevKeys, PrevVars, US, Formula, 1,
		    UnorderTests, []),
	keysort(UnorderTests, Ordered),
	part_testset(Ordered, TestSets).

% *** Gather all test-set members in a predicate:
pred_gather((Conj;Disj), Head, PrevKeys, PrevVars, US, Formula, Nc) --> !,
	{flat_conj(Conj, Flat)},
	clause_gather(Flat, Head, Conj, PrevKeys, PrevVars, US, Formula,Nc,1,_),
	{Nc1 is Nc+1},
	pred_gather(Disj, Head, PrevKeys, PrevVars, US, Formula, Nc1).
pred_gather(Conj, Head, PrevKeys, PrevVars, US, Formula, Nc) -->
	{flat_conj(Conj, Flat)},
	clause_gather(Flat, Head, Conj, PrevKeys, PrevVars, US, Formula,Nc,1,_).

% Gather all test-set members in a clause.
% Constraints:
% Don't pick a test-set when:
% 1. It has been used already, or
% 2. Formula => Test, i.e. no extra information is obtained from
%    picking it since it is already known.
% 3. For an arithmetic relation, only pick testsets with
%    the same trapping behavior.
% 4. It needs an environment (\+survive).
% 5. It has arguments known from Formula to be unbound.
% 6. Stop traversing the clause when encountering a cut.
% Still to do: compound terms as arguments of tests.
clause_gather(true, _, _, _, _, _, _, _, Nb, Nb) --> [].
clause_gather((Goal,_Body), _, _, _, _, _, _, _, Nb, Ob) -->
	{cut_p(Goal)}, !, {Nb=Ob}.
clause_gather((Goal,Body), Head, Cl, PrevKeys, PrevVars, US, Form, Nc,Nb,Ob) -->
	one_clause_gather(Goal, Head, Cl, PrevKeys, PrevVars, US,Form,Nc,Nb,Mb),
	!,
	clause_gather(Body, Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Mb, Ob).
% Default clause:
clause_gather((_,Body), Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Nb, Ob) -->
	{Mb is Nb+1},
	clause_gather(Body, Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Mb, Ob).

one_clause_gather(Goal, Head, Cl, PrevKeys, PrevVars, US, Form, Nc, Nb, Ob) -->
	{Ob is Nb+1},
	{bagof(key(Name,Ident)-val(Goal,Test,Nc,Nb,Direc,_),
	       valid_testset(Goal, Head, Form, Name, Ident, Direc, Test,
			     PrevKeys, PrevVars, US),
	       Bag)}, !,
	{make_correct(Goal, Cl, Bag)},
	difflist(Bag).

% The conditions upon which it is valid to pick a test-set:
valid_testset(Goal, Head, Form, Name, Ident, Direc, Test,
	      PrevKeys, PrevVars, US) :-
	internal_testset(Goal,Form,Name,Ident,Direc,T),
	logical_simplify(T, Test),
	relational_check(Goal,Form,Name),
	\+memberv(key(Name,Ident),PrevKeys),
	\+implies(Form,Test),
	survive_form(Test, Form),
	varset(Goal,Vs), subsetv(Vs,PrevVars),
	varset(Ident,Is), disjointv(Is,US).
	% 24.9 valid_option(Goal, Head, Vs).

% For evaluation of determinism selection:
% valid_option(Goal, Head, _Vs) :-
% 	firstarg_option(Head, Goal, Vs),
% 	goal_type(Head, Goal, Type),
% 	test_option(Type), !.

% For evaluation of determinism selection:
% Allow only tests containing the first argument
#ifndef FIRSTARG
% firstarg_option(Head, Goal, Vs) :-
% 	compile_option(firstarg),
% 	\+unify_p(Goal),
% 	!,
% 	arg(1, Head, X),
% 	memberv(X, Vs).
% firstarg_option(Head, Goal, _Vs) :-
% 	compile_option(firstarg),
% 	unify_p(Goal),
% 	!,
% 	split_unify(Goal, X, _Y),
% 	arg(1, Head, Z),
% 	X==Z.
% firstarg_option(_, _, _).
#else
# if FIRSTARG == 0
% firstarg_option(_, _, _).
# else
% firstarg_option(Head, Goal, Vs) :-
% 	\+unify_p(Goal),
% 	!,
% 	arg(1, Head, X),
% 	memberv(X, Vs).
% firstarg_option(Head, Goal, _Vs) :-
% 	unify_p(Goal),
% 	!,
% 	split_unify(Goal, X, _Y),
% 	arg(1, Head, Z),
% 	X==Z.
# endif
#endif

% For evaluation of determinism selection:
% Allow only tests of a given type:
% test_option(unify)     :- compile_option(test), compile_option(test_unify), !.
% test_option(arith)     :- compile_option(test), compile_option(test_arith), !.
% test_option(typecheck) :- compile_option(test),compile_option(test_typecheck),!.
% test_option(_) :- \+ compile_option(test).

% For evaluation of determinism selection:
% Get type of test:
% goal_type(_,      Goal, unify) :- split_unify_v_nv(Goal, _, _), !.
% goal_type(H,    var(_), unify) :- select_option(H, _), !.
% goal_type(H, nonvar(_), unify) :- select_option(H, _), !.
% goal_type(_, '$name_arity'(_,_,_), unify) :- !.
% goal_type(_,      Goal, arith) :- encode_relop(Goal, _, _, _, arith), !.
% goal_type(_,     _Goal, typecheck).

% Link to testset/6 predicate in testset.pl:
% Note: When unification binds then it's usually not a test, because it
%  usually succeeds.  Therefore unification is only accepted here when it
%  binds nothing.  This is a heuristic incorporated to take care of
%  predicates such as max/3 when mode analysis doesn't say that one of
%  the arguments is a variable.
% (Generalize later to: a goal that always succeeds is not a test.)
% Note: The predicate valid after the testset is returned in Test.  For unify
%  goals, only the top level is returned (as a 'functor' goal),  since the
%  tests of a testset do not currently look
%  inside of compound terms.
internal_testset(Goal, Formula, Name, Ident, Direc, Test) :-
	bindbag(Goal, Formula, []),
	testset(Goal, Test, Formula, Name, Ident, Direc).
internal_testset(A=B, Formula, equal, v(A,B), true, '$equal'(A,B)) :-
	implies(Formula, (atomic(A),atomic(B))), !.
% Take only tests that don't bind:
internal_testset(Goal, Formula, Name, Ident, Direc, Test) :-
	\+unify_p(Goal),
	bindbag(Goal, Formula, []),
	testset(Goal, Test, Formula, Name, Ident, Direc).

% Check whether a particular testset is allowed for a particular goal:
% This is used to guarantee that a relational operator that needs
% integers, but has some trapping behavior on non-integers, will choose
% a testset that has the same behavior on non-integers.
relational_check(Goal, _Formula, _Name) :-
	\+relational_test(Goal, _X, _Y), !.
relational_check(Goal, _Formula, Name) :-
	relational_test(Goal, _X, _Y),
	relational_testset(Name), !.
relational_check(Goal, Formula, Name) :-
	relational_test(Goal, X, Y),
	\+relational_testset(Name),
	logical_simplify((integer(X),integer(Y)), Ints),
	implies(Formula, Ints), !.

% Ensure that variables in Bag are instantiated correctly:
% Note that logically this predicate is superfluous.
% It is needed because bagof generates new sets of variables.
make_correct(G, Cl, [_-val(G,_,_,_,_,Cl)|Bag]) :- !, make_correct(G, Cl, Bag).
make_correct(_, _, []).

% *** Partition all contiguous matching keys into separate test-sets:
part_testset(List, [Key-[Val|C]|TestSets]) :-
	List=[Key-Val|Rest], !,
	one_testset(Key, Val, Rest, C, NewList),
	part_testset(NewList, TestSets).
part_testset([], []).

% Gather all contiguous keys matching Key into a single test-set:
% Take only one value of a series of contiguous identical ones.
one_testset(Key, Val, [K-V|List], TestSet, NewList) :-
	Key==K, Val==V, !,
	one_testset(Key, V, List, TestSet, NewList).
one_testset(Key, Val, [K-V|List], [V|TestSet], NewList) :-
	Key==K, Val\==V, !,
	one_testset(Key, V, List, TestSet, NewList).
one_testset(Key, _Val, [K-V|List], [], [K-V|List]) :-
	Key\==K, !.
one_testset(_, _, [], [], []).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Pick the best test-set.
% Methods:
% For later:
%    Calculate information (in #bits) for each test-set, pick maximum.
%    This is done by seeing how many clauses are mutex with each member
%    of the test-set, and using the info theoretic formula sum(Pi log Pi)
%    to get a bit value.  This may be slow.
% Now:
% 1. Pick the test-set with largest value of goodness function.  This is simple,
%    but it doesn't always give good results.  Speed O(t) where t = total number
%    of tests.  The goodness function is architecture-dependent and is therefore
%    defined in testset.pl.
% 2. If the first test in the predicate is a relational operator then pick the
%    best of the relational testsets.  If the first test is not a relational
%    operator, then pick the best of the non-relational testsets.  This is for
%    correct handling of the trapping behavior of relational tests.
%    However, it's not complete yet.

% Method 2:
pick_testset(TestSets, Tests, KCBest) :-
	first_test(Tests, FK-FV),
#if DEBUG_COMPILER
	comment(['First test is ',FK-FV]),
#endif
	rel_flag(FK, Flag),
	pick_eq(none-[], 0, TestSets, KCBest, GBest, Flag),
	% Check that one was chosen:
	GBest>0, !.

pick_eq(KC, G, [K2-C2|TestSets], KCBest, GBest, Flag) :- !,
	((rel_flag(K2, F), F=Flag,
	  goodness_testset(K2,C2,Goodness), Goodness>G)
	-> pick_eq(K2-C2,Goodness,TestSets, KCBest, GBest, Flag)
	 ; pick_eq(KC, G, TestSets, KCBest, GBest, Flag)
	).
pick_eq(KC, G, [], KC, G, _).

% *** Find the first goal in the list of tests:
first_test(Tests, First) :-
	Tests=[T|Ts],
	T=_-val(_,_,Nc,Nb,_,_),
	first_test(Ts, Nc, Nb, T, First).

first_test([], _, _, InT, InT).
first_test([T|Ts], Ic, Ib, _InT, OutT) :-
	T=_-val(_,_,Nc,Nb,_,_),
	(Nc<Ic; Nc=:=Ic, Nb<Ib), !,
	first_test(Ts, Nc, Nb, T, OutT).
first_test([_T|Ts], Ic, Ib, InT, OutT) :-
	first_test(Ts, Ic, Ib, InT, OutT).

rel_flag(key(Name,_), yes) :-   relational_testset(Name), !.
rel_flag(key(Name,_),  no) :- \+relational_testset(Name), !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Make sure a test-set contains no redundant information.
% Such information results in redundant code and increased compilation time.

thin_testset(Key-TestSet, Key-Thin) :-
	show_tests(TestSet, ShowTs),
	keysort(ShowTs, SortTs),
	make_thin(SortTs, Thin), !. % Remove duplicate tests.

% Expose the clause number for keysort:
show_clnum([], []).
show_clnum([val(A,T,B,C,D,E)|Ts], [B-val(A,T,B,C,D,E)|Ks]) :-
	show_clnum(Ts, Ks).

% Expose the Test+Direc for keysort:
show_tests([], []).
show_tests([val(A,T,B,C,D,E)|Ts], [[D|T]-val(A,T,B,C,D,E)|Ks]):-
	show_tests(Ts, Ks).

% Keep only one unique copy of each [D|T]:
make_thin([T|Ts], Thin) :- make_thin(T, Ts, Thin).

make_thin(_K-V, [], [V]).
make_thin(K1-_, [K2-V2|Ts],      Thin) :-  K1==K2,!,make_thin(K2-V2, Ts, Thin).
make_thin(K1-V1, [K2-V2|Ts], [V1|Thin]) :- K1\==K2,!,make_thin(K2-V2, Ts, Thin).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Generate case selection code using an test-set:

% Notes:
% 1. This version handles tests that bind, although such tests are not presently
%    used.  That part will need extensions if binding tests are added.
% 2. For each test, collect the clauses that are not mutually exclusive with it.
%    Format: $test(Direc,Preamble,Test,BindVars,Disj)
%    where:
%	Direc = direction of branch
%	Preamble = saves and restores needed for tests that bind vars.
%	Test = the test
%	BindVars = the vars that may be bound in the test
%	Disj = the code to be executed if the test succeeds
%    Also collect an '$else' case of clauses selectable if none of the tests
%    succeed.
%    Format: $else(Preamble,BindVars,Disj)
% 3. Needs Formula parameter to do correct binding code generation.  Note that
%    present alg. does not look at body for determining which vars are to be
%    saved & restored.  A more accurate alg. would set
%    BTVars = BTVars /\ (Vars in SDisj).
% 4. The predicates extract_else_disj and merge_disj_list are needed to reduce
%    execution time from O(test_clauses ^ 2) to O(test_clauses * other_clauses).
%    This shows up in the compilation of large databases of facts.
% 5. Note that the '$else' case is what needs to be executed if all others fail.
%    It may be that the others cannot all fail at the same time.  In that
%    situation, the '$else' case may be ignored.

code_testset(Key-TestSet, Head, PrevKeys, HVars, Formula, Disj,
	     '$case'(Name,Ident,Code)) :-
	Key=key(Name,Ident),
	% skim_testset(TestSet, SkimSet),
	get_clause_nums(TestSet, Nums, []),
	sort(Nums, SNums),
	extract_else_disj(SNums, 1, Disj, EDisj, EList),
	% comment(['Clnums: ',SNums,' EDisj: ',EDisj,' EList: ',EList]),
	full_testset(Name, Ident, TestSet, NewTestSet),
	% If 'var' testset then can't remove anything from Else disjunction
	% because the var can become instantiated, so that the removed clauses
	% may have to be called anyway.  'Var' is special because it can become
	% false.
	( Name=var ->
	  ElseDisj = Disj
	; ElseDisj = EDisj
	),
	code_testset(NewTestSet, Head, [Key|PrevKeys], HVars, Formula, [],
		     EList, EDisj, ElseDisj, Code).

code_testset([val(_,Test,Nc,_,Direc,Cl)|TestSet],
	     Head, PK, HV, F, BVars, EList, EDisj, Else,
	     ('$test'(Direc,Preamble,Test,BTVars,Code);Case)) :-
	needset(Test, HV, TVars),
	bindset(Test, F, BTVars),
	restore_block(TVars, BVars, Preamble, T),
	save_block(BTVars, T, true),
	unionv(BVars, BTVars, BVars2),
	merge_disj_list(EList, Nc, EDisj, Cl, MDisj),
	% comment(['Merge: ',EList, Nc, EDisj, Cl, MDisj]),
	subsume(Test, MDisj, SDisj),
	% comment(['Subsume: ',Test, SDisj]),
	else(Test, Else, NewElse),
	% comment(['Else: ',Else, NewElse]),
	% Nested det. extraction of SDisj is done here:
	% If SDisj is not simplified then do not continue recursion.
	% (commented out since for ex(a13) this is not the right condition)
	( fail /* Disj==SDisj */ ->
	  Code=SDisj
	; unionv(TVars, HV, PrevVars),
	% \/ The following should be replaced by a non-monotonic update_formula
	  logical_subsume(Test, F, SF),
	  logical_simplify((Test,SF), NewF),
          selection(SDisj, Head, PK, PrevVars, NewF, Code)
	),
	code_testset(TestSet, Head, PK, HV, F, BVars2, EList, EDisj, NewElse,
		     Case),!.
code_testset([], Head, PK, HV, F, BVars, _EList, _EDisj, Else,
             '$else'(Preamble,BVars,Code)) :-
	restore_block(BVars, BVars, Preamble, true),
	selection(Else, Head, PK, HV, F, Code).

get_clause_nums([]) --> [].
get_clause_nums([val(_,_,Nc,_,_,_)|TS]) --> [Nc], get_clause_nums(TS).

% *** Remove all clauses whose number is in the set Nums.
% Retain the other clauses & their numbers.
extract_else_disj([N|Nums], I, (Conj;Disj), (Conj;EDisj), [I|EList]) :-
	I<N, !,
	I1 is I+1,
	extract_else_disj([N|Nums], I1, Disj, EDisj, EList).
extract_else_disj([I|Nums], I, (_;Disj), EDisj, EList) :- !,
	I1 is I+1,
	extract_else_disj(Nums, I1, Disj, EDisj, EList).
extract_else_disj([I],      I,        _,  fail, []).
extract_else_disj([], I, Disj, Disj, EList) :-
	number_disj(Disj, I, EList).

number_disj(fail, _, []) :- !.
number_disj((_;Disj), I, [I|List]) :- !, I1 is I+1, number_disj(Disj, I1, List).
number_disj(_, I, [I]).

% *** Merge the current clause into the other (non-testset) clauses:
merge_disj_list(_, none, EDisj, _, EDisj) :- !.
merge_disj_list([I|EList], Nc, (Conj;EDisj), Cl, (Conj;MDisj)) :-
	I<Nc, !,
	merge_disj_list(EList, Nc, EDisj, Cl, MDisj).
merge_disj_list(_, _, EDisj, Cl, (Cl;EDisj)).

% *** Determine the variables that Test needs:
needset(Test, HVars, TVars) :- varset(Test, TV), intersectv(HVars, TV, TVars).

% *** Generate blocks of save and restore goals.
% Do save(BT) for all BT in BTs.
% Assumes ordered lists as sets.
save_block([BT|BTs]) --> co(save(BT)), save_block(BTs).
save_block([]) --> [].

% Do restore(T) if T in Ts/\Bs.
% Assumes ordered lists as sets.
restore_block([T|Ts], [B|Bs]) --> {T@<B}, restore_block(Ts, [B|Bs]).
restore_block([T|Ts], [B|Bs]) --> {T==B}, co(restore(T)), restore_block(Ts, Bs).
restore_block([T|Ts], [B|Bs]) --> {T@>B}, restore_block([T|Ts], Bs).
restore_block(_, []) --> [].
restore_block([], _) --> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
