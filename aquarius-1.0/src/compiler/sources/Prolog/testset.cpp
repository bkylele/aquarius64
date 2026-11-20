/*
 * compiler/sources/Prolog/testset.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Architecture-dependent part of deterministic code generation:
% Determining the test-set a test belongs to.

% Succeed if Goal generates some testset:
testset(Goal) :-
	testset(Goal, _, _, _, _).

testset(Goal, Test, Name, Ident, Direc) :-
	testset(Goal, Test, true, Name, Ident, Direc).

testset(Goal, Test, Form, Name, Ident, Direc) :-
	testset(Goal, Test, Form, Name, Ident, Direc, _).

% testset(Goal, Test, Formula, Name, Ident, Direc, OppDirec)
% with: Goal  = Any goal.
%       Test  = The predicate that is true if this direction is taken.
%               The goal implies(Goal,Test) is always true, i.e. Test does
%		part of the work of Goal.
%	        Test may be different from Goal; this allows test-sets to be
%	        recognized that are only implicitly defined by a clause.
%	Form  = The type formula that is true when Goal is encountered.
%		Used to filter out three-way switches for nonvariable args.
%       Name  = Name for the particular kind test-set.
%       Ident = A structure containing all the variables in the test,
%	        which serves as a further identification of the test-set.
%               Name and Ident together uniquely identify the test-set.
%	Direc = Name of the direction the branch will take.  Code generation
%	        uses this to put the conditional code in the correct sense.

% To calculate all test-sets in less than O((c*t)^2) time it is necessary
% for single decisions to affect large groups of tests.  This is not possible
% if the selection predicate can only do an equality test; it must be able
% to do an (ordered) relational test.  Therefore instead of a
% predicate with two parameters which succeeds/fails depending on whether they
% are equivalent it is better to map test-sets onto
% an ordered set.  A test-set is uniquely identified by its name and
% by the set of arguments occurring in a test of the test-set.

% Notes:
% 1. A test may be in zero to several test-sets.  It is up to the
%    higher level selection code to take advantage of this.
% 2. What about user-defined goals?  Give them all their own number?
%    Only take goals from a clause up to the first one that fails same/1?
% 3. Is it reasonable to generalize test sets to the non-mutual exclusive case?
%    Probably not, since the mutual exclusivity allows a straightforward code
%    generation.
% 4. Modes are used elsewhere to see which variables in the tests may be bound.
%    They are not needed here.
% 5. Negation is handled through the Direc output.  A special output is given
%    to distinguish positive and negative tests.  I'm not sure how to
%    distinguish not(..) from \+(..) here.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Goodness function for testsets.
% The number of directions is weighted highest; for same number the goodness
% of the key is the tie-breaker.
% Two arguments: key(Name,Ident) and list of val(Goal,Test,ClNum,GoalNum,Dir,Cl)
% Returns: a goodness measure of the testset.
goodness_testset(key(Key,_), Values, Goodness) :-
	number_of_direcs(Values, N),
	goodness_key(Key, C),
#if BAM_MODS
	(  Key=hash,
#else
	(  Key=hash(_),
#endif
#ifdef HASH_SIZE
	   N < HASH_SIZE
#else
	   compile_option(hash_size(H)), N<H
#endif
	-> Goodness = 0
	;  Goodness is 1000*N+C
	), !,
#if DEBUG_COMPILER
	comment(['Goodness of ',Key,' is ',Goodness]),
	% w('% Goodness of '),w(Key),w(' is '),wn(Goodness),
#endif
	true.

% Ranking according to efficiency of implementation:
% This ranking is optimized for the VLSI-BAM architecture, but it can be
% modified for other architectures (e.g. see the 'mips' option).
% 0. Equal(atomic,[]) is very fast in the MIPS architecture, using the bne and
%    beq instructions and because [] is in a register.
% 1. Switch(\=atom) (i.e. swt) first because it gives more information for
%    its cost (i.e. it is three-way; it tells when something is a variable too.
% 2. Switch(atom) is slightly worse because it penalizes the recursive branch
%    (the 'other' branch) of a procedure--that branch needs an extra type check.
% 3. switch(integer) is penalized slightly because it's a bit awkward in
%    the VLSI-BAM due to its separate tpos and tneg tags.
% 3. Fast two way branches (btgeq, btgne).
% 4. Two-instruction two-way tests (cmp + branch).
% 5. Negative and nonnegative are fast in the VLSI-BAM, but maybe not so fast
%    in other architectures.  Integer is slower than them for the VLSI-BAM, but
%    faster for other architectures.
% 6. Atomic and compound need two tag checks, with speed similar to integer.
% 7. Equality comparison of a structure's name & arity needs a memory reference,
%    so it is slow.
% 8. Simple is pretty slow, it needs lots of tag checks.
% 9. Hashing is the slowest.  Hashing of atomic terms (atoms, integers, floats)
%    is slightly faster because hashing of structures needs to fetch the main
%    functor from memory.

#if MIPS | SPARC
% These are simple tests
goodness_key(equal(atomic,[]),      132).
goodness_key(equal(atomic,0),	    132).
#endif
#if !BAM_MODS
goodness_key(switch(negative),      130).
goodness_key(switch(nonnegative),   130).
goodness_key(switch(atom),          130).
# if FLOAT
goodness_key(switch(float),         130) :-
#  if FLOAT_OPTION
	float.
#  else
	true.
#  endif
# endif
goodness_key(switch(integer),       129).
goodness_key(switch(_),             131).
#endif
goodness_key(cons,                  122).
goodness_key(structure,             121).
goodness_key(var,                   120).
goodness_key(atom,                  120).
#if FLOAT
goodness_key(float,                 120) :-
# if FLOAT_OPTION
	float.
# else
	true.
# endif
#endif
#if SPLIT_INTEGER
goodness_key(negative,              120).
goodness_key(nonnegative,           120).
#else
goodness_key(integer,               120).
#endif
#if BAM_MODS
goodness_key(switch,                119). % Don't pick this unless more direcs.
#endif
goodness_key(equal,                  85).
goodness_key(equal(atomic,_),        80).
goodness_key(comparison(_,_),        80).
#if SPLIT_INTEGER
goodness_key(integer,                79).
#endif
goodness_key(atomic,                 79).
goodness_key(compound,               79).
#if !SPLIT_INTEGER
goodness_key(negative,               78).
goodness_key(nonnegative,            78).
#endif
goodness_key(equal(structure,_),     60).
goodness_key(simple,                 50).
#if BAM_MODS
goodness_key(hash,                   40).
#else
goodness_key(hash(denumerable),      41).
# if FLOAT
goodness_key(hash(float),            41) :-
#  if FLOAT_OPTION
	float.
#  else
	true.
#  endif
# endif
goodness_key(hash(structure),        40).
#endif

% The number of different directions in the list of values:
number_of_direcs(Values, N) :-
	get_direcs(Values, Direcs),
	sort(Direcs, Sort),
	length(Sort, N).

get_direcs([], []).
get_direcs([val(_,_,_,_,D,_)|Values], [D|Direcs]) :- get_direcs(Values, Direcs).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** The testsets which may be used when the test is a relational predicate.
% This is necessary to maintain proper trapping behavior for arithmetic
% comparisons.

relational_testset(comparison(_,arith)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Expand a testset to have a choice for each possible direction.
% Currently only switch(_) is expanded since it really needs **three**
% directions, a condition which is not often satisfied in selection.pl.
% Call: full_testset(Name, Ident, OldTestSet, NewTestSet)

#if !BAM_MODS
full_testset(switch(Kind), v(X), TS, NewTS) :- !,
	switch_testset_list(Kind, X, TL),
	update_testset(TS, TL, TS, NewTS).
#endif
full_testset(_, _, TS, TS).

#if !BAM_MODS
update_testset([val(_,_,_,_,Direc,_)|TS], TL, OldTS, NewTS) :-
	delete(TL, val(_,_,_,_,Direc,_), NewTL),
	update_testset(TS, NewTL, OldTS, NewTS).
update_testset([], TL, OldTS, NewTS) :- append(OldTS, TL, NewTS).

switch_testset_list(Kind, X,
	[val(_,var(X),none,_,  var,ErrCl),
	 val(_,  Test,none,_, Kind,ErrCl),
	 val(_, OTest,none,_,other,ErrCl)]) :-
	ErrCl = ('$sel_error',true),
	type_test(Kind, X, Test),
	disj_test(var(X), Test, NT),
	not_test(NT, OTest).
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** BAM-specific testsets ***

% *** Equality to a given atom:
testset(Goal, '$name_arity'(A,Na,0), _,
	    equal(atomic,Na), v(A), true, false) :-
	test_type_name_arity(Goal, A, Type, Na, 0),
	atomic_type(Type).
testset(Goal, not('$name_arity'(A,Na,0)), _,
	    equal(atomic,Na), v(A), false, true):-
	logical_simplify(not(Goal), NotG),
	test_type_name_arity(NotG, A, Type, Na, 0),
	atomic_type(Type).

% *** Equality to a given structure:
testset(Goal, '$name_arity'(A,Na,Ar), _,
	    equal(structure,Na/Ar),v(A),true,false):-
	test_type_name_arity(Goal, A, structure, Na, Ar).
testset(Goal, not('$name_arity'(A,Na,Ar)), _,
	    equal(structure,Na/Ar), v(A),false,true):-
	logical_simplify(not(Goal), NotG),
	test_type_name_arity(NotG, A, structure, Na, Ar).

% *** Hashing:
% Assumes the existence of a hashing instruction (similar to WAM)
#if BAM_MODS
testset(Goal, '$name_arity'(A,Na,Ar), _, hash, v(A), Direc, not(Direc)) :-
	test_type_name_arity(Goal, A, T, Na, Ar),
	T\==cons,
	(Ar>0 -> Direc=(Na/Ar); Direc=Na).
#else
testset(Goal, '$name_arity'(A,Na,Ar), _, hash(Type), v(A), Direc, not(Direc)) :-
	test_type_name_arity(Goal, A, T, Na, Ar),
	T\==cons,
# if FLOAT
	( T==float ->
	  % Floats are hashed differently (they have a different ordinal func):
	  Type=float
# else
	( T==float ->
	  % This is an error condition; it should be flagged earlier. If the
	  % float option is disabled, a float in the code should give an error.
	  Type=denumerable
# endif
	; denumerable_type(T) ->
	  % Integers are hashed the same as atoms:
	  Type=denumerable
	; Type=structure
	),
	(Ar>0 -> Direc=(Na/Ar); Direc=Na).
#endif

% *** Two-way relational branches:
% Assumes the existence of conditional branches, i.e.
% A<B, A>=B, B>A, and B=<A are in a single test-set
% since a single branch can distinguish between them.
testset(Goal, Goal, _, comparison(Class,Kind), v(A,B), Direc, NotD) :-
	Kind=arith,
	encode_relop(Goal, A, _J, B, Kind),
	A@=<B,
	map_relop(Goal, Class, Direc, NotD).
testset(Goal, Goal, _, comparison(Class,Kind), v(A,B), Direc, NotD) :-
	Kind=arith,
	encode_relop(Goal, B, J, A, Kind),
	A@=<B,
	flip(J, I),
	encode_relop(Flip, A, I, B, Kind),
	map_relop(Flip, Class, Direc, NotD).

% *** Two-way Type/NotType branches:
testset(Goal, Test, _, Type, v(A), True, False) :-
	many_way(Goal, Test, A, Type, True, False).

#if BAM_MODS
% Multi-way tag branches:
testset(Goal, Test, Form, switch, v(A), Direc, not(Direc)) :-
	many_way(Goal, Test, A, Direc, true, false).
#else
% *** Three-way branches (also used in unify) (only use if A is not nonvar):
testset(Goal, Test, Form, switch(T1), v(A), Direc, not(Direc)) :-
	many_way(Goal, Test, A, T2, true, false),
	tag_type(T1), T1\==var,
	\+implies(Form, nonvar(A)),
	map_three(T1, T2, Direc).
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Local utilities:

% Goal implies that A has structure Na/Ar:
test_type_name_arity(Goal, A, Type, Na, Ar) :-
	encode_name_arity(Goal, A, Na, Ar, true),
	name_arity_type(Na, Ar, Type).

name_arity_type(Na, Ar, atom) :-
	atom(Na), integer(Ar), Ar=:=0.
#if FLOAT
name_arity_type(Na, Ar, float) :-
# if FLOAT_OPTION
	float,
# endif
	float(Na), integer(Ar), Ar=:=0.
#endif
name_arity_type(Na, Ar, integer) :-
	integer(Na), integer(Ar), Ar=:=0.
#if SPLIT_INTEGER
name_arity_type(Na, Ar, negative) :-
	negative(Na), integer(Ar), Ar=:=0.
name_arity_type(Na, Ar, nonnegative) :- fail,
	negative(Na), integer(Ar), Ar=:=0.
#endif
name_arity_type(Na, Ar, structure) :-
	nonvar(Na), integer(Ar), Ar>0, \+((Na='.', Ar=:=2)).
name_arity_type(Na, Ar, cons) :-
	Na=='.', integer(Ar), Ar=:=2.

% Map a relational test into a branch condition, a branch direction
% and the opposite direction.
map_relop(Test, Cond, true, false) :-
	arith_test(Test, Cond),
	special_cond(Cond).
map_relop(Test, Cond, false, true) :-
	opposite(Test, NotT),
	arith_test(NotT, Cond),
	special_cond(Cond).

% Find & return a test that a goal satisfies:
% (use mutex to make this more powerful and slower?)
many_way(Test, Test, X, Type, true, false) :- type_test(Type, X, Test).
many_way(Goal, Test, A, Type, true, false) :-
	test_type_name_arity(Goal, A, Type, _Na, _Ar),
	type_test(Type, A, Test).
many_way(Not,  NotT, A, Type, True, False) :-
	negation(Not, Goal),
	many_way(Goal, Test, A, Type, False, True),
	out_negation(Test, NotT).
many_way(Goal, nonvar(X), X, var, false, true) :-
	test_varbag(Goal, Vs),
	member(X, Vs),
	implies(Goal, nonvar(X)).

% Negation:
negation(\+(Goal), Goal) :- !.
negation(not(Goal), Goal) :- !.
% negation(nonvar(A), var(A)) :- !.

out_negation(not(Goal), Goal) :- !.
out_negation(Goal, not(Goal)) :- !.

% Map multiple choices onto the ones possible with a three-way branch:
map_three(_Type,    var,   var).
map_three(Type,   Type,  Type).
% map_three(Type, InType, other) :- InType\==var, InType\==Type.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
