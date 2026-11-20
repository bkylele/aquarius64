/*
 * compiler/sources/Prolog/mutex.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Implication:

% Given goal sequences A and B, if implies(A,B) succeeds then
% A implies B is true.  But the predicate will fail in some cases
% where an implication does exist.

% Logical implication
implies(A, B) :- logical_simplify(not(B), NB), mutex(A, NB, left), !.
implies(A, B, Time) :- logical_simplify(not(B), NB), mutex(A, NB, Time), !.

% Prolog implication:
% (A and B are Prolog formulas)
prolog_implies(A, B) :- simplify(not(B), NB), prolog_mutex(A, NB, left), !.
prolog_implies(A, B, Time) :- simplify(not(B), NB), prolog_mutex(A, NB, Time),!.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Logical mutual exclusion: mutex(A, B, Time)
% Prolog mutual exclusion: prolog_mutex(A, B, Time)

% Determine whether two goal sequences are mutually exclusive:
% Success is sufficient but not necessary for mutual exclusion.

% If Time=before:
% If the goal mutex(S1, S2) succeeds then there does not exist an
% assignment of values to variables which causes both S1 and S2
% to succeed separately.  The values after S1 and after S2 do not have
% to be consistent.

% If Time=after:
% If the goal mutex(S1, S2) succeeds then there does not exist an
% assignment of values to variables which exists after both S1 and S2
% have succeeded.

% Time=left:
% There does not exist an assignment of values to variables which exists
% after (S1,S2) has successfully executed.

% Time=right:
% There does not exist an assignment of values to variables which exists
% after (S2,S1) has successfully executed.

% Because this predicate will be used many times in the compilation of a
% program I have sacrificed its completeness for execution efficiency.
% For example, (A==B,var(A)) and nonvar(B) are mutually exclusive, yet this
% predicate will not be able to determine it.  However, the predicate is
% still not fast enough!

% The bit arrays used give a partitioning of all possible values of
% a variable into several disjoint sets.  This allows fast determination
% when two such sets are mutually exclusive.  If the arrays overlap
% then a more complex calculation could be done.

% Notes:
% 1. Two important definitions related to uninitialized variables which are
%    recognized here:
%	unbound(X)    == ( uninit(mem,X) ; uninit(reg,X) ; var(X) )
%	uninit(any,X) == ( uninit(mem,X) ; uninit(reg,X) )
%	uninit(either,X) --> uninit(mem,X)
%	uninit(either,X) --> uninit(reg,X)
%    uninit(either,X) implies uninit(mem,X) implies uninit(any,X).
%    uninit(either,X) implies uninit(reg,X) implies uninit(any,X).
% 2. For best results the input to mutex should sometimes be simplified before
%    the call.  I.e. var(x(_)) will simplify to fail, which is mutex to
%    anything.
% 3. Relational operators as tests could be assumed to require
%    numeric operands, even if they are negated.  not(A<3) means A>=3, so
%    A must be a number for success. (This point is not completely clear:
%    not(A<3) could also succeed for nonnumeric A.  Also, A could be
%    evaluated before doing the test, which is what C-Prolog does.)
% 4. Mutual exclusion can exist even between predicates that do binding,
%    e.g. A=a and A=b are mutually exclusive.

% Possible extensions:
% 1. Incorporation of user-defined predicates by means of a predicate/2
%    clause, i.e. predicate(P, Def) succeeds if P is a predicate and Def
%    its definition (considered as a disjunction).  Watch out for infinite
%    loops and binding!
% 2. For tests, more info such as values of small ints or arities of strucs
%    can be kept in the bitmap to make mutex more powerful.
%    A whole data structure can be attached to the bitmap to keep
%    sets of possible values around for even more power.  Is this a useful
%    thing to do?  In general, a data structure can subsume the
%    present distinction between relational operators and tests.

mutex(A, B, T)        :- mutex(A, B, T, logical).
prolog_mutex(A, B, T) :- mutex(A, B, T, prolog).

mutex(A, B, T, L) :- mutex2(A, B, T, L), !.

% 1. Mutual exclusion with failure:
mutex2(fail, _, _, _).
mutex2(_, fail, _, _).
mutex2('$test'(_,0), _, _, _).
mutex2(_, '$test'(_,0), _, _).

% 2. Mutual exclusion of if-then-else (=> and ->):
mutex2((A->B;C), D, T, L) :- mutex2((A,B),D, T, L), mutex2((\+(A),C),D, T, L).
mutex2(A, (B->C;D), T, L) :- mutex2(A,(B,C), T, L), mutex2(A,(\+(B),D), T, L).
mutex2((A->_), C, T, L) :- mutex2(A, C, T, L).
mutex2((_->B), C, T, L) :- mutex2(B, C, T, L).
mutex2(A, (B->_), T, L) :- mutex2(A, B, T, L).
mutex2(A, (_->C), T, L) :- mutex2(A, C, T, L).

% 3. Mutual exclusion of conjunctions and disjunctions:
mutex2((A,_), C, T, L) :- mutex2(A, C, T, L).
mutex2((_,B), C, T, L) :- mutex2(B, C, T, L).
mutex2(A, (B,_), T, L) :- mutex2(A, B, T, L).
mutex2(A, (_,C), T, L) :- mutex2(A, C, T, L).
mutex2((A;B), C, T, L) :- mutex2(A, C, T, L), mutex2(B, C, T, L).
mutex2(A, (B;C), T, L) :- mutex2(A, B, T, L), mutex2(A, C, T, L).

% 4. Mutual exclusion of negation (not and \+):
mutex2(A, B, _T, logical) :-
	logical_simplify(A, SA), logical_simplify(B, SB),
	(SA==not(SB); SB==not(SA)).
mutex2(A, B, _T, prolog) :-
	simplify(A, SA), simplify(B, SB),
	(SA==not(SB); SB==not(SA)).

mutex2(not((A;_)), C, T, L) :- mutex2(not(A), C, T, L).
mutex2(not((_;B)), C, T, L) :- mutex2(not(B), C, T, L).
mutex2(A, not((B;_)), T, L) :- mutex2(A, not(B), T, L).
mutex2(A, not((_;C)), T, L) :- mutex2(A, not(C), T, L).
mutex2(not((A,B)), C, T, L) :- mutex2(not(A), C, T, L), mutex2(not(B), C, T, L).
mutex2(A, not((B,C)), T, L) :- mutex2(A, not(B), T, L), mutex2(A, not(C), T, L).

mutex2(\+((A;_)), C, T, L) :- mutex2(\+(A), C, T, L).
mutex2(\+((_;B)), C, T, L) :- mutex2(\+(B), C, T, L).
mutex2(A, \+((B;_)), T, L) :- mutex2(A, \+(B), T, L).
mutex2(A, \+((_;C)), T, L) :- mutex2(A, \+(C), T, L).
mutex2(\+((A,B)), C, T, L) :- mutex2(\+(A), C, T, L), mutex2(\+(B), C, T, L).
mutex2(A, \+((B,C)), T, L) :- mutex2(A, \+(B), T, L), mutex2(A, \+(C), T, L).

% 5. Mutual exclusion of predicates related to uninitialized variables:
mutex2(A, not(B), _, _) :- u_match(A, B).
mutex2(A, not(B), _, _) :- u_match(B, A).
mutex2(A, not(B), _, _) :- u_implies(A, B).
mutex2(not(A), B, _, _) :- u_match(A, B).
mutex2(not(A), B, _, _) :- u_match(B, A).
mutex2(not(A), B, _, _) :- u_implies(B, A).

% 6. Mutual exclusion of relational operations:
mutex2(Rel1, Rel2, _, _) :-
	encode_relop(Rel1, A,F1,B),
	encode_relop(Rel2, C,F2,D),
	check_relops(A,F1,B, C,F2,D).

% 7. Mutual exclusion of tests:
mutex2(Test1, Test2, Time, _) :-
	encode_test(Test1, S1, F1, A, Binds1),
	encode_test(Test2, S2, F2, B, Binds2),
	A==B,
	\+can_overlap(Time, S1, F1, S2, F2, Binds1, Binds2).

% 8. Mutual exclusion of compound terms:
mutex2(Test1, Test2, _, _) :-
	encode_name_arity(Test1, A, Na, Aa, Fa),
	encode_name_arity(Test2, B, Nb, Ab, Fb),
	A==B,
	check_name_arity(Fa, Fb, Na, Aa, Nb, Ab).

% Equivalences & Implications related to uninitialized variables:
u_match(trail(X),      trail_if_var(Y)) :- X==Y.
u_match(uninit(V),       uninit(mem,W)) :- V==W.
u_match(uninit(V),     uninit(mem,W,_)) :- V==W.
u_match(uninit(mem,V), uninit(mem,W,_)) :- V==W.
u_match(uninit(reg,V),   uninit_reg(W)) :- V==W.

u_implies(var(V),       unbound(W)) :- V==W.
u_implies(rderef(V),      deref(W)) :- V==W.
u_implies(uninit(either,V), Uninit) :-
	an_uninit_mode(Uninit, _, W),
	V==W.
u_implies(Uninit, Goal) :-
	an_uninit_mode(Uninit, _, V),
	u_implies_goal(Goal, W),
	V==W.

u_implies_goal(unbound(W),      W).
u_implies_goal(uninit(any,W),   W).
u_implies_goal(deref(W),        W).
u_implies_goal(rderef(W),       W).
u_implies_goal(trail(W),        W).
u_implies_goal(trail_if_var(W), W).

% Check that a predicate is a (built-in?) test:
test(T) :- encode_relop(T, _, _, _), !.
test(T) :- encode_test(T, _, _, _), !.
test(T) :- encode_name_arity(T, _, _, _, _), !.

% A test that does no binding:
test_nobind(T) :- test(T), \+bind_test(T).

bind_test(_=_).
bind_test(_ is _).
bind_test(functor(_,_,_)).
bind_test(_=.._).

% From a test, get the variables that are tested:
test_varset(T, V) :- test_varbag(T, B), sort(B, V).
test_varbag(T, V) :- test_varbag(T, V, []).

% test_varbag(X=Y) --> {var(X), var(Y)}, !.
test_varbag(T) --> {encode_relop(T, X, _, Y, _)},      filter_vars([X,Y]), !.
test_varbag(T) --> {encode_test(T, _, _, X, _)},       filter_vars([X]), !.
test_varbag(T) --> {encode_name_arity(T, X, _, _, _)}, filter_vars([X]), !.

% Relational test with numbers:
relational_test(T, X, Y) :- encode_relop(T, X, _, Y, arith), !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% If X is implied to be atomic in a formula,
% return its value if possible.  Fail otherwise.

atomic_value((A,_), X, Value) :- atomic_value(A, X, Value).
atomic_value((_,B), X, Value) :- atomic_value(B, X, Value).
atomic_value( Test, X, Value) :-
	encode_name_arity(Test, Y, Na, Ar, true),
	X==Y,
	Ar=0,
	atomic(Na),
	Value=Na.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Returns the operands and a three-bit array of flags telling
% what comparison is being done.  The three-bit array consists
% of flags <less,equal,greater>.

% Three kinds of comparison are distinguished:
% arith: arithmetic, numeric comparison.  The test traps if the arguments
%	 are not numbers.
% stand: standard term ordering.
% unify: unification of terms.

standard_order(Test) :- encode_relop(Test, _, _, _, stand).

encode_relop(A,B,C,D) :- encode_relop(A,B,C,D,_).

encode_relop('$name_arity'(A,F,N), A, 2'010, F, unify) :- atomic(F), N==0.
encode_relop(functor(A,F,N), A, 2'010, F, unify) :- number(F), N==0.
encode_relop(functor(A,F,N), A, 2'010, F, unify) :- atom(F), N==0.
encode_relop(functor(A,F,N), A, 2'010, F, unify) :- var(F), N==0.
encode_relop(functor(A,_,N), N, 2'010, K, unify) :- nonvar(A),functor(A,_,K).
encode_relop(functor(A,F,_), F, 2'010, K, unify) :- nonvar(A),functor(A,K,_).
encode_relop(A>B,   A, 2'001, B, arith). % arithmetic comparison
encode_relop(A@>B,  A, 2'001, B, stand). % standard ordering
encode_relop(A=:=B, A, 2'010, B, arith). % arithmetic comparison
encode_relop(A==B,  A, 2'010, B, stand). % standard ordering
encode_relop(A=B,   A, 2'010, B, unify). % unification
encode_relop(A is B,A, 2'010, B, arith). % arithmetic evaluation
encode_relop(A>=B,  A, 2'011, B, arith). % arithmetic comparison
encode_relop(A@>=B, A, 2'011, B, stand). % standard ordering
encode_relop(A<B,   A, 2'100, B, arith). % arithmetic comparison
encode_relop(A@<B,  A, 2'100, B, stand). % standard ordering
encode_relop(A=\=B, A, 2'101, B, arith). % arithmetic comparison
encode_relop(A\==B, A, 2'101, B, stand). % standard ordering
encode_relop(A\=B,  A, 2'101, B, unify). % unification (never binds)
encode_relop(A=<B,  A, 2'110, B, arith). % arithmetic comparison
encode_relop(A@=<B, A, 2'110, B, stand). % standard ordering
encode_relop(not(RelOp), A, F, B, Kind) :-
	nonvar(RelOp),
	encode_relop(RelOp, A, Flags, B, Kind),
	negate_relop(Flags, F).
encode_relop(\+(RelOp), A, F, B, Kind) :-
	nonvar(RelOp),
	encode_relop(RelOp, A, Flags, B, Kind),
	negate_relop(Flags, F).

% Check that the two relations (A f1 B) and (C f2 D)
% are mutually exclusive.
check_relops(A,F1,B, C,F2,D) :-
	A==D,
	flip(F2, I2),
	get_relop(F1, I2, R),
	test_relop(B, R, C).
check_relops(A,F1,B, C,F2,D) :-
	A==C,
	get_relop(F1, F2, R),
	test_relop(B, R, D).
check_relops(A,F1,B, C,F2,D) :-
	B==D,
	flip(F1,I1),
	flip(F2,I2),
	get_relop(I1, I2, R),
	test_relop(A, R, C).
check_relops(A,F1,B, C,F2,D) :-
	B==C,
	flip(F1,I1),
	get_relop(I1, F2, R),
	test_relop(A, R, D).

% Bit reversal:
flip(N, I) :- I is (N/\2'001)<<2 \/ (N/\2'010) \/ (N/\2'100)>>2.

% Opposite condition:
negate_relop(Order, OppOrder) :- OppOrder is \(Order) /\ 2'111.

% get_relop(F1, F2, Rel)
% Get the relational operator Rel such that if (N1 Rel N2)
% holds then (A F1 N1) and (A F2 N2) are mutex.

% The table of 36 entries was obtained by iterating
% bagof_get_relop.  It is based on this table of
% nine entries:
%                 f2
% OpTable |   <    =    >
% --------+----------------
%      <  | never  =<   =<
%  f1  =  |  >=    \=   =<
%      >  |  >=    >=  never

get_relop(2'001, 2'001, 2'000).
get_relop(2'001, 2'010, 2'011).
get_relop(2'001, 2'011, 2'000).
get_relop(2'001, 2'100, 2'011).
get_relop(2'001, 2'101, 2'000).
get_relop(2'001, 2'110, 2'011).
get_relop(2'010, 2'001, 2'110).
get_relop(2'010, 2'010, 2'101).
get_relop(2'010, 2'011, 2'100).
get_relop(2'010, 2'100, 2'011).
get_relop(2'010, 2'101, 2'010).
get_relop(2'010, 2'110, 2'001).
get_relop(2'011, 2'001, 2'000).
get_relop(2'011, 2'010, 2'001).
get_relop(2'011, 2'011, 2'000).
get_relop(2'011, 2'100, 2'011).
get_relop(2'011, 2'101, 2'000).
get_relop(2'011, 2'110, 2'001).
get_relop(2'100, 2'001, 2'110).
get_relop(2'100, 2'010, 2'110).
get_relop(2'100, 2'011, 2'110).
get_relop(2'100, 2'100, 2'000).
get_relop(2'100, 2'101, 2'000).
get_relop(2'100, 2'110, 2'000).
get_relop(2'101, 2'001, 2'000).
get_relop(2'101, 2'010, 2'010).
get_relop(2'101, 2'011, 2'000).
get_relop(2'101, 2'100, 2'000).
get_relop(2'101, 2'101, 2'000).
get_relop(2'101, 2'110, 2'000).
get_relop(2'110, 2'001, 2'110).
get_relop(2'110, 2'010, 2'100).
get_relop(2'110, 2'011, 2'100).
get_relop(2'110, 2'100, 2'000).
get_relop(2'110, 2'101, 2'000).
get_relop(2'110, 2'110, 2'000).

%bagof_get_relop(F1, F2, Rel) :-
%	% Get all possibilities:
%	bagof(X, op_table(F1, F2, X), OpBag), !,
%	% AND them together:
%	and_list(OpBag, 2'111, Rel).
%bagof_get_relop(_F1, _F2, 2'000).

%and_list([], N, N).
%and_list([X|L], I, N) :- I1 is X /\ I, and_list(L, I1, N).

op_table(Op1, Op2, 2'000) :- lt(Op1), lt(Op2).
op_table(Op1, Op2, 2'110) :- lt(Op1), eq(Op2).
op_table(Op1, Op2, 2'110) :- lt(Op1), gt(Op2).
op_table(Op1, Op2, 2'011) :- eq(Op1), lt(Op2).
op_table(Op1, Op2, 2'101) :- eq(Op1), eq(Op2).
op_table(Op1, Op2, 2'110) :- eq(Op1), gt(Op2).
op_table(Op1, Op2, 2'011) :- gt(Op1), lt(Op2).
op_table(Op1, Op2, 2'011) :- gt(Op1), eq(Op2).
op_table(Op1, Op2, 2'000) :- gt(Op1), gt(Op2).

lt(Op) :- 2'100 is 2'100 /\ Op.
eq(Op) :- 2'010 is 2'010 /\ Op.
gt(Op) :- 2'001 is 2'001 /\ Op.

% Test that two terms will satisfy a given order at run-time:
% Succeeds iff Order subsumes StrongOrder.
test_relop(X, Order, Y) :-
	strong_compare(X, StrongOrder, Y),
	0 is (\(Order) /\ 2'111 /\ StrongOrder).

% Calculate the Strong Comparison between two terms A and B:
% Return the set of possible orders that A and B can have at run-time,
% given their current (partial) instantiation.
strong_compare(A, 2'010, B) :- A==B, !.
strong_compare(A, 2'111, B) :- A\==B, var(A), !.
strong_compare(A, 2'111, B) :- A\==B, var(B), !.
strong_compare(A, Order, B) :-
	A\==B, nonvar(A), nonvar(B), !,
	functor(A, An, Aa),
	functor(B, Bn, Ba),
	weak_compare(Aa/An, Ord, Ba/Bn), % Note: Arity comparison done FIRST.
	(Ord=2'010
	 -> strong_compare_args(1, Aa, A, Order, B)
	  ; Order=Ord
	).

strong_compare_args(I, Aa, _A, 2'010, _B) :- I>Aa, !.
strong_compare_args(I, Aa, A, Order, B) :- I=<Aa, !,
	arg(I, A, Ai),
	arg(I, B, Bi),
	strong_compare(Ai, Ord, Bi),
	(Ord=2'111	% Unordered
	 -> Order=Ord
	  ; (Ord=2'010	% Equal
	     -> I1 is I+1,
	        strong_compare_args(I1, Aa, A, Order, B)
	      ; Order=Ord
	    )
	).

% Calculate the Weak Comparison between two terms A and B:
% Return the order that A and B presently have.
% If A\==B the order can change at run-time due to further instantiation.
weak_compare(A, 2'100, B) :- A@<B.
weak_compare(A, 2'010, B) :- A==B.
weak_compare(A, 2'001, B) :- A@>B.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Calculations using bitmap tests:

% Get the bitmap test or bitmap type of a variable implied by a mode formula:
get_type_test(InF, X, '$test'(X,B)) :- get_type(InF, X, 2'111111111, B).

% Get the tag of X implied by a mode formula.  Fail if there is none such.
get_tag(InF, X, Tag) :-
	get_type(InF, X, 2'111111111, B),
	bitmap_type(B, Type),
	tag(Type, Tag).

get_type((T1,T2), X) --> !, get_type(T1, X), get_type(T2, X).
get_type(T, X) --> {encode_test(T, Bits, _, Y, _), X==Y}, !, and_bits(Bits).
get_type(_, _) --> [].

and_bits(A, B, C) :- C is A /\ B.

% ! Watch out: often, converting from a regular test into a bitmap test
% broadens the set of values that can succeed.  The bitmap test is a necessary
% but not sufficient replacement for the regular test.
conj_test(T1, T2, '$test'(X,B)) :-
	encode_test(T1, B1, _, X, _),
	encode_test(T2, B2, _, Y, _),
	X==Y, !,
	B is B1 /\ B2.
disj_test(T1, T2, '$test'(X,B)) :-
	encode_test(T1, B1, _, X, _),
	encode_test(T2, B2, _, Y, _),
	X==Y, !,
	B is B1 \/ B2.
not_test(T1, '$test'(X,B)) :- encode_test(T1, _, B, X, _), !.
bitmap_test(T1, '$test'(X,B)) :- encode_test(T1, B, _, X, _), !.

% Create a single bitmap test from a sequence of conjunctions, disjunctions,
% and nots.  The bitmap test means exactly the same as this sequence.
merge_test(T, '$test'(X,B)) :- exact_bitmap(T, X, B), !.
merge_test((A,B), CT) :- merge_test(A, AT), merge_test(B, BT), !,
	conj_test(AT, BT, CT).
merge_test((A;B), DT) :- merge_test(A, AT), merge_test(B, BT), !,
	disj_test(AT, BT, DT).
merge_test(\+(A), BT) :- merge_test(A, AT), !, not_test(AT, BT).

% Simplify a bitmap test:
bitmap_simplify('$test'(_,2'000000000), fail).
bitmap_simplify('$test'(_,2'111111111), true).

% Merge bitmap test into a formula:
% Fail if it is not possible.
bitmap_combine('$test'(X,B), InF, OutF) :- bitmap_combine(InF, X, B, OutF).

bitmap_combine('$test'(Y,B1), X, B2, '$test'(Y,B)) :- X==Y, !, B is B1/\B2.
bitmap_combine((T1,T2), X, B, (TB1,T2)) :- bitmap_combine(T1, X, B, TB1), !.
bitmap_combine((T1,T2), X, B, (T1,TB2)) :- bitmap_combine(T2, X, B, TB2), !.

bitmap_name_arity(2'000000010, _, '.', 2) :- !.
bitmap_name_arity(2'001000000, _,  [], 0) :- !.
bitmap_name_arity(B,          X,   X, 0) :- B=\=0, B /\ 2'100000011 =:= 0.

% Replace all parts of a formula that imply that X is an integer
% by the equivalent formula that implies that X is a float.
% This updates a formula to imply that X is a float (see update_formula).
% Note: i2f_formula and f2i_formula are NOT exact inverses!
% Note: it is allowed to replace an integer type by a float type because
%       both types fit in a register, and hence aliasing is not possible.
%       If floats are put in memory then a new variable is needed.
i2f_formula((A,B),  X, (RA,RB)) :- !, i2f_formula(A,X,RA), i2f_formula(B,X,RB).
i2f_formula((A;B),  X, (RA;RB)) :- !, i2f_formula(A,X,RA), i2f_formula(B,X,RB).
i2f_formula(not(A), X, not(RA)) :- !, f2i_formula(A,X,RA).
i2f_formula( '$test'(Y,B0), X, '$test'(Y,B2)) :- X==Y, !,
	(B0/\2'000110000=\=0 ->    % If X is integer then:
	  B1 is B0 /\ 2'111001111, % Remove int.
	  B2 is B1 \/ 2'000001100  % Add float.
	; B2=B0			  % Else do nothing.
	).
i2f_formula(    integer(Y), X, float(Y)) :- X==Y, !.
i2f_formula(nonnegative(Y), X, float(Y)) :- X==Y, !.
i2f_formula(   negative(Y), X, float(Y)) :- X==Y, !.
i2f_formula(denumerable(Y), X, atomic(Y)) :- X==Y, !.
i2f_formula(           Y=I, X,  Y=F) :- X==Y, integer(I), !, F is float(I).
i2f_formula(           I=Y, X,  Y=F) :- X==Y, integer(I), !, F is float(I).
i2f_formula(          Y==I, X, Y==F) :- X==Y, integer(I), !, F is float(I).
i2f_formula(          I==Y, X, Y==F) :- X==Y, integer(I), !, F is float(I).
i2f_formula(         Y=:=I, X, Y==F) :- X==Y, integer(I), !, F is float(I).
i2f_formula(         I=:=Y, X, Y==F) :- X==Y, integer(I), !, F is float(I).
i2f_formula(          Test, _, Test).

f2i_formula((A,B),  X, (RA,RB)) :- !, f2i_formula(A,X,RA), f2i_formula(B,X,RB).
f2i_formula((A;B),  X, (RA;RB)) :- !, f2i_formula(A,X,RA), f2i_formula(B,X,RB).
f2i_formula(not(A), X, not(RA)) :- !, i2f_formula(A,X,RA).
f2i_formula('$test'(Y,B0), X, '$test'(Y,B2)) :- X==Y, !,
	(B0/\2'000001100=\=0 ->    % If X is float then:
	  B1 is B0 /\ 2'111110011, % Remove float.
	  B2 is B1 \/ 2'000110000  % Add int.
	; B2=B0			  % Else do nothing.
	).
f2i_formula(     float(Y), X, integer(Y)) :- X==Y, !.
f2i_formula(    atomic(Y), X, denumerable(Y)) :- X==Y, !.
f2i_formula(          Y=F, X,  Y=I) :- X==Y, !, I is integer(F).
f2i_formula(          F=Y, X,  Y=I) :- X==Y, !, I is integer(F).
f2i_formula(         Y==F, X, Y==I) :- X==Y, !, I is integer(F).
f2i_formula(         F==Y, X, Y==I) :- X==Y, !, I is integer(F).
f2i_formula(        Y=:=F, X, Y==I) :- X==Y, !, I is integer(F).
f2i_formula(        F=:=Y, X, Y==I) :- X==Y, !, I is integer(F).
f2i_formula(         Test, _, Test).

% Convert a test to a disjunction of tests that are easy
% to implement.  This for bitmap tests and others as well.
test_to_disj('$test'(X,B), X, Disj) :- !, bitmap_to_disj(X, B, Disj).
test_to_disj(Test, X, Disj) :-
	exact_bitmap(Test, X, B1),
#if FLOAT
	B2 = B1,
#else
	B2 is B1 /\ \(2'000001100),
#endif
	bitmap_to_disj(X, B2, Disj).

bitmap_to_disj(X, B, Disj) :- bitmap_to_disj(B, B, X, Disj, fail).

bitmap_to_disj(0, _, _) --> !.
bitmap_to_disj(B, AllB, X) --> {B=\=0},
	{exact_bitmap(Test, X, B1)},
	{\+complex_bitmap(Test)}, % Check that Test is easy to implement.
	{0 =:= (B1 /\ \(AllB))}, % Check that B1 is a subset of the original B.
	{NewB is B /\ \(B1)},    % Subtract the bits B1 from the current B.
	{NewB =\= B}, % Check that it has some effect.
	!,
	di(Test),
	bitmap_to_disj(NewB, AllB, X).
bitmap_to_disj(B, _, _) -->
	{error(['Could not convert bitmap ''',B,''' to a disjunction.',nl,
		'Replacing by fail.'])}.

% Tests that mean exactly the same as their bitmap:
% (In particular, they also do no binding)
exact_bitmap(Test)    :- exact_bitmap(Test, _, _).
exact_bitmap(Test, B) :- exact_bitmap(Test, _, B).

exact_bitmap(nonvar(A),         A, 2'011111111).
exact_bitmap(atom(A),           A, 2'011000000).
exact_bitmap(var(A),            A, 2'100000000).
exact_bitmap(cons(A),           A, 2'000000010).
exact_bitmap(structure(A),      A, 2'000000001).
exact_bitmap(nil(A),            A, 2'001000000).
exact_bitmap(A==B,              A, 2'001000000) :- B==[].
exact_bitmap(B==A,              A, 2'001000000) :- B==[].
exact_bitmap(negative(A),       A, 2'000010000).
exact_bitmap(nonnegative(A),    A, 2'000100000).
exact_bitmap(denumerable(A),    A, 2'011110000).
exact_bitmap(float(A),          A, 2'000001100).
exact_bitmap(simple(A),         A, 2'111111100).
exact_bitmap(compound(A),       A, 2'000000011).
exact_bitmap(list(A),           A, 2'001000010).
exact_bitmap(atomic(A),         A, 2'011111100).
exact_bitmap(number(A),         A, 2'000111100).
exact_bitmap(integer(A),        A, 2'000110000).
exact_bitmap('$atom_nonnil'(A), A, 2'010000000).

% These require multiple tests to implement in BAM code:
complex_bitmap(simple(_)).
complex_bitmap(compound(_)).
complex_bitmap(list(_)).
complex_bitmap(atomic(_)).
complex_bitmap(number(_)).
complex_bitmap(denumerable(_)).
#if SPLIT_INTEGER
complex_bitmap(integer(_)).
#else
complex_bitmap(negative(_)).
complex_bitmap(nonnegative(_)).
#endif

bitmap_type(2'100000000, var).
bitmap_type(2'000000010, cons).
bitmap_type(2'000000001, structure).
bitmap_type(2'011000000, atom).
bitmap_type(2'001000000, atom).
bitmap_type(2'010000000, atom).
#if SPLIT_INTEGER
bitmap_type(2'000010000, negative).
bitmap_type(2'000100000, nonnegative).
#else
bitmap_type(2'000110000, integer).
bitmap_type(2'000010000, integer).
bitmap_type(2'000100000, integer).
#endif
#if FLOAT
bitmap_type(2'000001100, float).
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Gathering information from a mode formula:

% Get the set of ground arguments implied by a mode formula:
ground_set(Form, GndSet) :-
	ground_bag(Form, Bag, []),
	filter_vars_set(Bag, GndSet).
	% 24.9 sort(Bag, GSet),
	% 24.9 filter_vars_set(GSet, GndSet).

ground_bag((A;B)) --> !,
	{ground_set(A, NA)},
	{ground_set(B, NB)},
	{intersectv(NA, NB, N)},
	difflist(N).
ground_bag((A,B)) --> !, ground_bag(A), ground_bag(B).
ground_bag(Test) --> {encode_relop(Test, X, _, Y, arith)}, !, [X,Y].
ground_bag(Test) --> {encode_test(Test, F, _, X, _), 0=:=F/\2'100000011},!, [X].
ground_bag(ground(X)) --> !, [X].
ground_bag(_) --> [].

% Get the set of nonvar arguments implied by a mode formula:
nonvar_set(Form, NonSet) :-
	nonvar_bag(Form, Bag, []),
	filter_vars_set(Bag, NonSet).
	% 24.9 sort(Bag, NSet),
	% 24.9 filter_vars_set(NSet, NonSet).

nonvar_bag((A;B)) --> !,
	{nonvar_set(A, NA)},
	{nonvar_set(B, NB)},
	{intersectv(NA, NB, N)},
	difflist(N).
nonvar_bag((A,B)) --> !, nonvar_bag(A), nonvar_bag(B).
nonvar_bag(Test) --> {encode_test(Test, F, _, X, _), 0=:=F/\2'100000000},!, [X].
nonvar_bag(_) --> [].

% Get the set of dereferenced arguments implied by a mode formula:
% (Only top level is dereferenced)
deref_set(Form, DrfSet) :-
	deref_bag(Form, Bag, []),
	filter_vars_set(Bag, DrfSet).
	% 24.9 sort(Bag, DSet),
	% 24.9 filter_vars(DSet, DrfSet).

deref_bag((A;B)) --> !,
	{deref_set(A, NA)},
	{deref_set(B, NB)},
	{intersectv(NA, NB, N)},
	difflist(N).
deref_bag((A,B)) --> !, deref_bag(A), deref_bag(B).
deref_bag(rderef(X)) --> !, [X].
deref_bag(deref(X)) --> !, [X].
deref_bag(_) --> [].

% Get the set of full recursively dereferenced arguments implied by a mode
% formula.  This includes rderef modes & simple modes which are dereferenced.
rderef_set(Form, RDrfSet) :-
	rderef_bag(Form, Bag, []),
	filter_vars_set(Bag, RFSet),
	% 24.9 sort(Bag, RSet),
	% 24.9 filter_vars(RSet, RFSet),
	simple_set(Form, ASet),
	deref_set(Form, DSet),
	intersectv(ASet, DSet, ADSet),
	unionv(ADSet, RFSet, RDrfSet).

rderef_bag((A;B)) --> !,
	{rderef_set(A, NA)},
	{rderef_set(B, NB)},
	{intersectv(NA, NB, N)},
	difflist(N).
rderef_bag((A,B)) --> !, rderef_bag(A), rderef_bag(B).
rderef_bag(rderef(X)) --> !, [X].
rderef_bag(_) --> [].

% Get the set of atomic arguments implied by a mode formula:
atomic_set(Form, AtmSet) :-
	atomic_bag(Form, Bag, []),
	filter_vars_set(Bag, AtmSet).
	% 24.9 sort(Bag, ASet),
	% 24.9 filter_vars(ASet, AtmSet).

atomic_bag((A;B)) --> !,
	{atomic_set(A, NA)},
	{atomic_set(B, NB)},
	{intersectv(NA, NB, N)},
	difflist(N).
atomic_bag((A,B)) --> !, atomic_bag(A), atomic_bag(B).
atomic_bag(T) --> {encode_relop(T, X, _, Y, arith)}, !, [X,Y].
atomic_bag(T) --> {encode_test(T, F, _, X, _), 0 =:= F /\ 2'100000011}, !, [X].
atomic_bag(_) --> [].

% Get the set of simple arguments implied by a mode formula:
simple_set(Form, SmpSet) :-
	simple_bag(Form, Bag, []),
	filter_vars_set(Bag, SmpSet).
	% 24.9 sort(Bag, SSet),
	% 24.9 filter_vars(SSet, SmpSet).

simple_bag((A;B)) --> !,
	{simple_set(A, NA)},
	{simple_set(B, NB)},
	{intersectv(NA, NB, N)},
	difflist(N).
simple_bag((A,B)) --> !, simple_bag(A), simple_bag(B).
simple_bag(T) --> {encode_relop(T, X, _, Y, arith)}, !, [X,Y].
simple_bag(T) --> {encode_test(T, F, _, X, _), 0 =:= F /\ 2'000000011}, !, [X].
simple_bag(_) --> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Returns the subset of all possible terms that a term has AFTER
%     a successful test, and the subset of terms that lead to failure.

% Returns a flag (y or n) indicating whether the test binds its argument
% if it's a variable.

% The subset is encoded as an array of nine flags:
% <var,nonnil_atom,nil,nonneg_int,neg_int,nonneg_float,neg_float,list,struc>
% This array of flags represents a partition of all possible terms.
% Each flag represents a set of terms.
% The success and failure arrays do not have to be complements
% of each other.

% Notes:
% 1. This predicate assumes that the success of arithmetic relational
%    operations implies that the operands are integers (float disabled)
%    or either integers or floats (float enabled).

encode_test(A,B,C,D)   :- encode_test(A,B,C,D,_).

% Goal implies Test: (Is this correct?)
% (This predicate uses backtracking to try the tests
%  defined due to the tag definitions)
subsuming_test(Goal, Test, Type, true) :-
	encode_test(Goal, F1, _, A, n),
	type_test(Type, A, Test),
	encode_test(Test, F2, _, A, n),
	0 =:= \(F2) /\ F1.
subsuming_test(Goal, not(Test), Type, false) :-
	encode_test(Goal, F1, _, A, n),
	type_test(Type, A, Test),
	encode_test(Test, _, F2, A, n),
	0 =:= \(F2) /\ F1.

encode_test('$test'(X,Bitmap),        Bitmap,        Neg, X, n) :- 
	nonvar(Bitmap), Neg is \(Bitmap) /\ 2'111111111.
encode_test('$name_arity'(A,F,N), 2'010000000, 2'111111111, A, n) :-
	atom(F), F\==[], N==0.
encode_test('$name_arity'(A,F,N), 2'001000000, 2'110111111, A, n) :-
	F==[], N==0.
encode_test('$name_arity'(A,F,N), 2'000100000, 2'111111111, A, n) :-
	nonnegative(F), N==0.
encode_test('$name_arity'(A,F,N), 2'000010000, 2'111111111, A, n) :-
	negative(F), N==0.
encode_test('$name_arity'(A,F,N), 2'000001000, 2'111111111, A, n) :-
	number(F), \+integer(F), N==0, F>=0.
encode_test('$name_arity'(A,F,N), 2'000000100, 2'111111111, A, n) :-
	number(F), \+integer(F), N==0, F<0.
encode_test('$name_arity'(A,F,N), 2'000000010, 2'111111101, A, n) :-
	atom(F), integer(N), F='.', N=:=2.
encode_test('$name_arity'(A,F,N), 2'000000001, 2'111111111, A, n) :-
	atom(F), integer(N), N>0, (F\=='.'; N=\=2).
encode_test(functor(A,F,N),       2'010000000, 2'111111111, A, y) :-
	atom(F), F\==[], N==0.
encode_test(functor(A,F,N),       2'001000000, 2'110111111, A, y) :-
	F==[], N==0.
encode_test(functor(A,F,N),       2'000100000, 2'111111111, A, y) :-
	nonnegative(F),N==0.
encode_test(functor(A,F,N),       2'000010000, 2'111111111, A, y) :-	
	negative(F), N==0.
encode_test(functor(A,F,N),       2'000001000, 2'111111111, A, y) :-
	number(F), \+integer(F), N==0, F>=0.
encode_test(functor(A,F,N),       2'000000100, 2'111111111, A, y) :-
	number(F), \+integer(F), N==0, F<0.
encode_test(functor(A,F,N),       2'000000010, 2'111111101, A, y) :-
	atom(F), integer(N), F='.', N=:=2.
encode_test(functor(A,F,N),       2'000000001, 2'111111111, A, y) :-
	atom(F), integer(N), N>0, (F\=='.'; N=\=2).
encode_test(functor(A,_,N),       2'000100000, 2'111111111, N, y) :-
	atomic(A).
encode_test(functor(A,_,N),       2'000100000, 2'111111111, N, y) :-
	compound(A).
encode_test(functor(A,F,_),       2'010000000, 2'111111111, F, y) :-
	atom(A), A\==[].
encode_test(functor(A,F,_),       2'001000000, 2'110111111, F, y) :-
	A==[].
encode_test(functor(A,F,_),       2'000100000, 2'111111111, F, y) :-
	nonnegative(A).
encode_test(functor(A,F,_),       2'000010000, 2'111111111, F, y) :-
	negative(A).
encode_test(functor(A,F,_),       2'011000000, 2'111111111, F, y) :-
	compound(A).
encode_test(functor(_,A,_),       2'011111100, 2'111111111, A, y).
encode_test(functor(_,_,A),       2'000100000, 2'111111111, A, y).
encode_test(A=.._,                2'011111111, 2'111111111, A, y).
encode_test(_=..A,                2'000000010, 2'111111111, A, y).
encode_test(var(A),               2'100000000, 2'011111111, A, n).
encode_test(nonvar(A),            2'011111111, 2'100000000, A, n).
encode_test(ground(A),            2'011111111, 2'100000011, A, n).
encode_test(atom(A),              2'011000000, 2'100111111, A, n).
encode_test('$atom_nonnil'(A),    2'010000000, 2'101111111, A, n).
encode_test(nil(A),               2'001000000, 2'110111111, A, n).
encode_test(integer(A),           2'000110000, 2'111001111, A, n).
encode_test(negative(A),          2'000010000, 2'111101111, A, n).
encode_test(nonnegative(A),       2'000100000, 2'111011111, A, n).
encode_test(number(A),            2'000111100, 2'111000011, A, n).
encode_test(denumerable(A),       2'011110000, 2'100001111, A, n).
encode_test(float(A),             2'000001100, 2'111110011, A, n).
encode_test(atomic(A),            2'011111100, 2'100000011, A, n).
encode_test(list(A),              2'001000010, 2'110111101, A, n).
encode_test(cons(A),              2'000000010, 2'111111101, A, n).
encode_test(structure(A),         2'000000001, 2'111111110, A, n).
encode_test(compound(A),          2'000000011, 2'111111100, A, n).
encode_test(simple(A),            2'111111100, 2'000000011, A, n).
encode_test(A is _, 2'000111100, 2'011111111, A, y).
encode_test(Rel,   S, I, A, n) :- sign_flags(Rel, S, I, A).
#if FLOAT
encode_test(Rel,    2'000111100, 2'000111100, A, n) :-
	\+sign_flags(Rel, _, _, _), arith_test(Rel, A, _).
encode_test(Rel,    2'000111100, 2'000111100, A, n) :-
	\+sign_flags(Rel, _, _, _), arith_test(Rel, _, A).
#else
encode_test(Rel,    2'000110000, 2'000110000, A, n) :-
	\+sign_flags(Rel, _, _, _), arith_test(Rel, A, _).
encode_test(Rel,    2'000110000, 2'000110000, A, n) :-
	\+sign_flags(Rel, _, _, _), arith_test(Rel, _, A).
#endif
encode_test(A=X,   T, I, A, y) :- type_flags(X, S, I), T is 2'000000000\/S.
encode_test(X=A,   T, I, A, y) :- type_flags(X, S, I), T is 2'000000000\/S.
encode_test(A\=X,  S, F, A, n) :- type_flags(X, I, S), F is 2'100000000\/I.
encode_test(X\=A,  S, F, A, n) :- type_flags(X, I, S), F is 2'100000000\/I.
encode_test(A==X,  S, F, A, n) :- type_flags(X, S, I), F is 2'100000000\/I.
encode_test(X==A,  S, F, A, n) :- type_flags(X, S, I), F is 2'100000000\/I.
encode_test(A\==X, T, I, A, n) :- type_flags(X, I, S), T is 2'100000000\/S.
encode_test(X\==A, T, I, A, n) :- type_flags(X, I, S), T is 2'100000000\/S.
encode_test(not(G), S, I, A, T) :- nonvar(G), encode_test(G, I, S, A, T).
encode_test( \+(G), S, I, A, n) :- nonvar(G), encode_test(G, I, S, A, _).

% Flags and inverses from equality tests:
% Fails if X is a variable, since X can be any type at run-time.
% Does not take variable flag into account.
type_flags(X, 2'010000000, 2'011111111) :- atom(X), X\==[].
type_flags(X, 2'001000000, 2'010111111) :- nil(X).
type_flags(X, 2'000100000, 2'011111111) :- nonnegative(X).
type_flags(X, 2'000010000, 2'011111111) :- negative(X).
type_flags(X, 2'000001000, 2'011111111) :- float(X), X>=0.
type_flags(X, 2'000000100, 2'011111111) :- float(X), X<0. 
type_flags(X, 2'000000010, 2'011111111) :- cons(X).
type_flags(X, 2'000000001, 2'011111111) :- structure(X).

% When the sign of a relational operator can be determined:
% Note that A's type can be int or float irrespective of N's type.
sign_flags( A>N, Pos, Neg, A) :- number(N), N>=0, sign_bits(Pos, Neg).
sign_flags(A>=N, Pos, Neg, A) :- number(N), N>=0, sign_bits(Pos, Neg).
sign_flags( N<A, Pos, Neg, A) :- number(N), N>=0, sign_bits(Pos, Neg).
sign_flags(N=<A, Pos, Neg, A) :- number(N), N>=0, sign_bits(Pos, Neg).
sign_flags( N>A, Neg, Pos, A) :- number(N), N=<0, sign_bits(Pos, Neg).
sign_flags(N>=A, Neg, Pos, A) :- number(N), N<0, sign_bits(Pos, Neg).
sign_flags( A<N, Neg, Pos, A) :- number(N), N=<0, sign_bits(Pos, Neg).
sign_flags(A=<N, Neg, Pos, A) :- number(N), N<0, sign_bits(Pos, Neg).
sign_flags(N=:=A, Pos, Neg, A) :- number(N), N>=0, sign_bits(Pos, Neg).
sign_flags(A=:=N, Pos, Neg, A) :- number(N), N>=0, sign_bits(Pos, Neg).
sign_flags(N=:=A, Neg, Pos, A) :- number(N), N<0, sign_bits(Pos, Neg).
sign_flags(A=:=N, Neg, Pos, A) :- number(N), N<0, sign_bits(Pos, Neg).

#if FLOAT
sign_bits(2'000101000, 2'000010100).
#else
sign_bits(2'000100000, 2'000010000).
#endif

% can_overlap(Time, S1, F1, S2, F2, Binds1, Binds2)
% Succeeds if Test1 and Test2 can succeed together:
% This takes into account the possibility of binding by one of the tests.
% It does NOT take into account the trapping behavior of relational tests.
can_overlap(     _, S1,  _, S2,  _, _, _) :- 0 =\= S1 /\ S2.
can_overlap(  left, S1,  _,  _,  _, _, y) :- 0 =\= 2'100000000 /\ S1.
can_overlap( right,  _,  _, S2,  _, y, _) :- 0 =\= 2'100000000 /\ S2.
can_overlap(before, S1,  _,  _,  _, _, y) :- 0 =\= 2'100000000 /\ S1.
can_overlap(before,  _,  _, S2,  _, y, _) :- 0 =\= 2'100000000 /\ S2.

% These formulas take into account what happens when the predicates
% can abort on a type not listed in the success & fail flags:
% (This occurs for relational operations)
left_overlap( S1,  _, S2, F2) :- 0 =\= S1 /\ (S2 \/ \(S2 \/ F2)).
right_overlap(S1, F1, S2,  _) :- 0 =\= S2 /\ (S1 \/ \(S1 \/ F1)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Returns the functor and arity of a variable at run-time, if it can be found.
% This predicate gives more precise information about compound terms
% than encode_test's flag bits.  It tells whether the name and arity are
% equal or not equal to a given variable or atom.

% What is represented by F & A:
% Flag = true: F AND A.
% Flag = false: F OR A (F & A being negative terms here).

encode_name_arity('$test'(_,B), Y, F, A, true) :-
	bitmap_name_arity(B,          Y,   F, A).
encode_name_arity(_=..Y, Y, '.', 2, true).
encode_name_arity(  X=Y, X, F, A, true) :- nonvar(Y), functor(Y, F, A).
encode_name_arity(  X=Y, Y, F, A, true) :- nonvar(X), functor(X, F, A).
encode_name_arity( X==Y, X, F, A, true) :- nonvar(Y), functor(Y, F, A).
encode_name_arity( X==Y, Y, F, A, true) :- nonvar(X), functor(X, F, A).
encode_name_arity(X=:=Y, X, F, A, true) :- number(Y), functor(Y, F, A).
encode_name_arity(X=:=Y, Y, F, A, true) :- number(X), functor(X, F, A).
% These are wrong:
% encode_name_arity( X\=Y, X, F, A, false) :- nonvar(Y), functor(Y, F, A).
% encode_name_arity( X\=Y, Y, F, A, false) :- nonvar(X), functor(X, F, A).
encode_name_arity(X=\=Y, X, not(F), not(A), false) :- number(Y),functor(Y,F,A).
encode_name_arity(X=\=Y, Y, not(F), not(A), false) :- number(X),functor(X,F,A).
encode_name_arity(X\==Y, X, not(F), not(A), false) :- atomic(Y),functor(Y,F,A).
encode_name_arity(X\==Y, Y, not(F), not(A), false) :- atomic(X),functor(X,F,A).
encode_name_arity(functor(X,F,A), X, F, A, true).
encode_name_arity(functor(X,F,_), F, F, 0, true) :- var(X).
encode_name_arity(functor(X,F,_), F, G, 0, true) :- nonvar(X), functor(X, G, _).
encode_name_arity(functor(X,_,A), A, A, 0, true) :- var(X).
encode_name_arity(functor(X,_,A), A, B, 0, true) :- nonvar(X), functor(X, _, B).
encode_name_arity('$name_arity'(X,F,A), X, F, A, true).
encode_name_arity(atom(X),        X, X, 0, true).
encode_name_arity('$atom_nonnil'(X), X, X, 0, true).
encode_name_arity(nil(X),         X, [], 0, true).
encode_name_arity(integer(X),     X, X, 0, true).
encode_name_arity(negative(X),    X, X, 0, true).
encode_name_arity(nonnegative(X), X, X, 0, true).
encode_name_arity(float(X),       X, X, 0, true).
encode_name_arity(number(X),      X, X, 0, true).
encode_name_arity(atomic(X),      X, X, 0, true).
encode_name_arity(cons(X),        X, '.', 2, true).
encode_name_arity(not(P), X, NotF, NotA, NotJ) :-
	nonvar(P),
	\+invalid_negation(P),
	encode_name_arity(P, X, F, A, J),
	negate(F, NotF),
	negate(A, NotA),
	negate_boolean(J, NotJ).

% Negating these predicates does not imply anything about the main functor
% since the failure could be due to an argument.
invalid_negation(_=.._).
invalid_negation(_=_).
invalid_negation(_\=_).
invalid_negation(X==Y) :- \+one_atomic(X, Y).
invalid_negation(X\==Y) :- \+one_atomic(X, Y).

one_atomic(X, _) :- atomic(X).
one_atomic(_, Y) :- atomic(Y).

negate(N,      X) :- nonvar(N), N=not(X), !.
negate(N, not(N)) :- var(N), !.
negate(N, not(N)) :- \+N=not(_), !.

% Given the name & arity information of two predicates,
% and whether the known values are logically positive or negative,
% succeeds for two tests that are mutually exclusive:
check_name_arity(true,  true, Na, Aa, Nb, Ab) :-
	( check_different(Na, Nb)
	; check_different(Aa, Ab)
	), !.
check_name_arity(true, false, Na, Aa, Nb, Ab) :-
	check_different(Na, Nb),
	check_different(Aa, Ab).
check_name_arity(false, true, Na, Aa, Nb, Ab) :-
	check_different(Na, Nb),
	check_different(Aa, Ab).

% Succeeds for two atoms or variables that are guaranteed to be different at
% run-time.
% (i.e. variables don't match against atoms since they could be the same,
%  but X and not(X) are different for all X.)
check_different(X, Y) :- atomic(X), atomic(Y), X\==Y.
check_different(X, Y) :- nonvar(X), X=not(Z), atomic(Z), Z==Y.
check_different(X, Y) :- nonvar(Y), Y=not(Z), atomic(Z), X==Z.

% Get opposite logical combiner:
negate_boolean(true, false).
negate_boolean(false, true).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

