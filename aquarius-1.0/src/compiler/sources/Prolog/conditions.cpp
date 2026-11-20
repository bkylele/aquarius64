/*
 * compiler/sources/Prolog/conditions.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Medium level routines to do formula manipulations:
% Uses definitions from utility.pl and mutex.pl as primitives.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% General type checking:
% Routines for run-time and compile-time type checking.

% *** For testset selection:
% det_test(Test, Ra, InF, FalseLbl) --> rtest_in(Test, Ra, InF, _, FalseLbl).

% *** Compile-time checks:
% ctest(Test, InFormula, Link, Link)
%	Check that Test is satisfied at compile-time.
%	Fails if it is not.
% Arguments:
%       Test = a test that must be satisfied.
%       InFormula = the modes that hold just before the check.

ctest(Test, Formula) --> {ctest(Test, Formula)}.
ctest(Test, Formula, Formula) :- ctest(Test, Formula).
ctest(Test, Formula) :- prolog_implies(Formula, Test).

% Test that V will always be variable or nonvariable at run-time:
nonvartest(V, Formula) :- ctest(nonvar(V), Formula).
vartest(V,    Formula) :- ctest(var(V),    Formula).

% *** Run-time checks:
% rtest_in(Test, Ra, InF, InF, FailLbl, Code, Link)	No output formula
% rtest_1(Test, FailLbl, InF, OutF)	One arg. tests only
% rtest(Test, Ra, InF, OutF, FailLbl, Code, Link)	With output formula
% rtest_in_deref(X, Ra, Rb, InF, InF, Code, Link)	No output formula
% rtest_deref(X, Ra, Rb, InF, OutF, Code, Link)		With output formula
% rtest_m(Test, Varlist, InF, OutF) Do multiple argument tests
%	Generate code to ensure that Test is satisfied at run-time.
%	The code will jump to FailLbl at run-time if it is not.
% Arguments:
%       Test    = a test that must be satisfied.
%       Ra      = the register the argument is in.
%       InF     = the modes that hold just before the check.
%       OutF    = the modes that hold after the check.
%	FailLbl = label to jump to if check fails.
%	Varlist = variable usage goal.

% Check that an argument satisfies a condition.
% If it does not, insert operations that will ensure it at run-time.
% The more mode information, the less that must be checked at run-time.
% The argument of the Test must be a variable for checking code to be inserted.
rtest_in(Test, Ra, InF, FailLbl) --> rtest_in(Test, Ra, InF, _, FailLbl).
rtest_in(Test, Ra, InF, InF, FailLbl) -->
	core_rtest(Test, Ra, FailLbl, InF, _, no_update).

rtests_in(T, Ra, InF, InF, FailLbl) --> {\+T=(_,_)}, !,
	rtest_in(T, Ra, InF, FailLbl).
rtests_in((T,Ts), Ra, InF, InF, FailLbl) --> !,
	rtest_in(T, Ra, InF, FailLbl),
	rtests_in(Ts, Ra, InF, _, FailLbl).

rtest(Test, Ra, InF, OutF, FailLbl) -->
	core_rtest(Test, Ra, FailLbl, InF, OutF, update).

#if WRITE_ONCE
rtest_in_deref(X, Y, [pref,X,Y|L], L, InF, InF) -->
	{var(X), \+prolog_implies(InF, deref(X))}, !,
	[deref(X,Y)].
#else
rtest_in_deref(X, X, [X|L], L, InF, InF) -->
	[deref(X)].
#endif
rtest_in_deref(X, X, L, L, InF, InF) --> [].

#if WRITE_ONCE
rtest_deref(X, Y, [pref,X,Y|L], L, InF, OutF) -->
	{var(X), \+prolog_implies(InF, deref(X))}, !,
	[deref(X,Y)],
	{update_formula(deref(Y), InF, OutF)}.
#else
rtest_deref(X, X, [X|L], L, InF, OutF) -->
	[deref(X)],
	{update_formula(deref(X), InF, OutF)}.
#endif
rtest_deref(X, X, L, L, InF, InF) --> [].

rtests(T, Ra, InF, OutF, FailLbl) --> {\+T=(_,_)}, !,
	rtest(T, Ra, InF, OutF, FailLbl).
rtests((T,Ts), Ra, InF, OutF, FailLbl) --> !,
	rtest(T, Ra, InF, MidF, FailLbl),
	rtests(Ts, Ra, MidF, OutF, FailLbl).

% One argument tests only (and 'true'):
rtest_1(true, _, InF, InF) --> !.
rtest_1(Test, FailLbl, InF, OutF) -->
	{arg(1, Test, A)},
	rtest(Test, A, InF, OutF, FailLbl).

rtests_1(T, FailLbl, InF, OutF) --> {\+T=(_,_)}, !,
	rtest_1(T, FailLbl, InF, OutF).
rtests_1((T,Ts), FailLbl, InF, OutF) --> !,
	rtest_1(T, FailLbl, InF, MidF),
	rtests_1(Ts, FailLbl, MidF, OutF).

% Note: this routine must insert NOTHING for uninitialized variables.
core_rtest(Test, Ra, FailLbl, InF, OutF, UFlag) -->
	{\+prolog_implies(InF, Test)},
	expand_test(Test, A, Ra, InF, FailLbl),
	{var(A)}, !,
	{update_choice(UFlag, Test, InF, OutF)}.
core_rtest(_Test, _Ra, _FailLbl, F, F, _) --> [].

% This routine handles multiple argument tests, when the test's registers
% are the same as its arguments:
rtest_m(Test, Varlist, InF, OutF) -->
	rtest_m_nf(Test, Varlist, InF),
	{update_formula(Test, InF, OutF)}.

rtests_m(Tests, Varlist, InF, OutF) -->
	rtests_m_nf(Tests, Varlist, InF),
	{update_formula(Tests, InF, OutF)}.

% Same as above, but do not update the mode formula:
rtest_m_nf(_Test, '$varlist'([]), fail) --> !, [fail].
rtest_m_nf(Test, Varlist,  InF) --> expand(Test, Test, Varlist, InF, _).

rtests_m_nf((T,Tests), (V,Varlist), InF) --> !,
	rtest_m_nf(T, V, InF),
	rtests_m_nf(Tests, Varlist, InF).
rtests_m_nf(T, Varlist, InF) -->
	rtest_m_nf(T, Varlist, InF).

update_choice(no_update, _, InF,  InF) :- !.
update_choice(   update, T, InF, OutF) :- update_formula(T, InF, OutF).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Ensure validity of the test at run-time by inserting appropriate action:

% Generates no code if test is already implied:
expand_test(Test, Ra, InF) --> expand_test(Test, Ra, InF, fail).

expand_test(Test, _Ra, InF, _Lbl) --> {prolog_implies(InF, Test)}, !.
expand_test(Test, _Ra, InF, Lbl) --> {prolog_implies(InF, not(Test))}, !,
	[jump(Lbl)].
expand_test(Test, Ra, InF, Lbl) --> expand_test(Test, _, Ra, InF, Lbl).

% expand_test(Test, Arg, Reg, InF, FailLbl, Code, Link)
%	Test is a test of one argument, Arg is the argument of the test,
%	and Reg is the register holding the arg.  InF is the formula that holds
%	on input.
%	Only expands tests that do no binding at run-time.
expand_test(deref(A), A, Ra, _, _Lbl) --> !, [deref(Ra,Ra)].
expand_test(trail(A), A, Ra, _, _Lbl) --> !, [trail(Ra)].
expand_test(trail_if_var(A), A, Ra, _, _Lbl) --> !,
	{tag(var, Tvar)},
#if BAM_MODS
	[switch(Ra,[Tvar-L1],L)],
	[label(L1)],
#else
	[test(ne,Tvar,Ra,L)],
#endif
	[trail(Ra)],
	[label(L)].
expand_test(nil(A), A, Ra, _, Lbl) --> !,
	[equal(Ra,Tatm^[],Lbl)], {tag(atom, Tatm)}.
expand_test(A==B, A, Ra, _, Lbl) --> {atomic(B)}, !,
	{atomic_word(B,W)},
	[equal(Ra,W,Lbl)].
expand_test(B==A, A, Ra, _, Lbl) --> {atomic(B)}, !,
	{atomic_word(B,W)},
	[equal(Ra,W,Lbl)].
% These are handled by the default case:
% expand_test(list(A), A, Ra, _, Lbl) --> !,
% 	[test(eq,Tlst,Ra,L)], {tag(cons, Tlst)},
% 	[equal(Ra,Tatm^[],Lbl)], {tag(atom, Tatm)},
% 	[label(L)].
% expand_test(compound(A), A, Ra, _, Lbl) --> !,
% 	[test(eq,Tstr,Ra,L)],   {tag(structure, Tstr)},
% 	[test(ne,Tlst,Ra,Lbl)], {tag(cons, Tlst)},
% 	[label(L)].
#if SPLIT_INTEGER
expand_test(number(A), A, Ra, _, Lbl) --> !,
 	[test(eq,Tpos,Ra,L)],   {tag(nonnegative, Tpos)},
 	[test(ne,Tneg,Ra,Lbl)], {tag(negative, Tneg)},
 	[label(L)].
expand_test(integer(A), A, Ra, _, Lbl) --> !,
 	[test(eq,Tpos,Ra,L)],   {tag(nonnegative, Tpos)},
 	[test(ne,Tneg,Ra,Lbl)], {tag(negative, Tneg)},
 	[label(L)].
#else
expand_test(negative(A), A, Ra, _, Lbl) --> !,
	expand_test(integer(A), A, Ra, _, Lbl),
	{arith_test(_X>=_Y, Ges)},
	[jump(ti,Ges,Ra,tint^0,Lbl)].
expand_test(nonnegative(A), A, Ra, _, Lbl) --> !,
	expand_test(integer(A), A, Ra, _, Lbl),
	{arith_test(_X<_Y, Lts)},
	[jump(ti,Lts,Ra,tint^0,Lbl)].
# if !SPLIT_INTEGER
#  if !FLOAT
expand_test(number(A), A, Ra, _, Lbl) --> !,
#   if BAM_MODS
	[switch(Ra,[Tint-Next],Lbl),label(Next)], {tag(integer,Tint)}.
#   else
	[test(ne,Tint,Ra,Lbl)], {tag(integer,Tint)}.
#   endif
#  else
#   if FLOAT_OPTION
expand_test(number(A), A, Ra, _, Lbl) --> {\+float}, !,
#    if BAM_MODS
	[switch(Ra,[Tint-Next],Lbl),label(Next)], {tag(integer,Tint)}.
#    else
	[test(ne,Tint,Ra,Lbl)], {tag(integer,Tint)}.
#    endif
#   endif
#  endif
# endif
#endif
expand_test(Test, A, Ra, _, Lbl) --> {test_tag(Test,A,Tag)}, !,
#if BAM_MODS
	[switch(Ra,[Tag-Next],Lbl),label(Next)].
#else
	[test(ne,Tag,Ra,Lbl)].
#endif
expand_test('$atom_nonnil'(A), A, Ra, _, Lbl) --> !,
	{tag(atom,Tatm)},
#if BAM_MODS
	[switch(Ra,[Tatm-Next],Lbl),label(Next)],
#else
	[test(ne,Tatm,Ra,Lbl)],
#endif
	[equal(Ra,Tatm^[],L)],
	[jump(Lbl)],
	[label(L)].
% When there are no floats the float check fails.
#if FLOAT
# if FLOAT_OPTION
expand_test(float(A), A, _Ra, _InF, Lbl) -->{ \+float}, !,
	[jump(Lbl)].
# endif
#else
expand_test(float(A), A, _Ra, _InF, Lbl) --> !,
	[jump(Lbl)].
#endif
expand_test(nonvar(A), A, Ra, _, Lbl) --> !,
#if BAM_MODS
	[switch(Ra,[Tvar-Lbl],Next),label(Next)], {tag(var, Tvar)}.
#else
	[test(eq,Tvar,Ra,Lbl)], {tag(var, Tvar)}.
#endif
expand_test(functor(A,F,N), A, Ra, InF, Lbl) -->
	{atom(F), integer(N), F=='.', N==2},
	ctest(nonvar(A), InF), !,
#if BAM_MODS
	[switch(Ra,[Tlst-Next],Lbl),label(Next)], {tag(cons, Tlst)}.
#else
	[test(ne,Tlst,Ra,Lbl)], {tag(cons, Tlst)}.
#endif
expand_test(functor(A,F,N), A, Ra, InF, Lbl) -->
	{atom(F), integer(N), N>0, (F\=='.'; N\==2)},
	ctest(nonvar(A), InF), !,
	tag(atom, Tatm),
	test_one_tag(structure(A), Ra, InF, Lbl),
	{tag(structure, Tstr)},
	[pragma(tag(Ra,Tstr))],
#if HEAP_ALIGN_2
	[pragma(align(Ra,2))],
#endif
	[equal([Ra],Tatm^(F/N),Lbl)].
expand_test(functor(A,F,N), A, Ra, InF, Lbl) -->
	{atomic(F), integer(N), N==0},
	ctest(nonvar(A), InF), !,
	term_tag(A, Tag),
	[equal(Ra,Tag^F,Lbl)].
expand_test('$name_arity'(A,F,N), A, Ra, _InF, Lbl) -->
	{atom(F), integer(N), F=='.', N==2}, !,
#if BAM_MODS
	[switch(Ra,[Tlst-Next],Lbl),label(Next)], {tag(cons, Tlst)}.
#else
	[test(ne,Tlst,Ra,Lbl)], {tag(cons, Tlst)}.
#endif
expand_test('$name_arity'(A,F,N), A, Ra, InF, Lbl) -->
	{atom(F), integer(N), N>0, (F\=='.'; N\==2)}, !,
	tag(atom, Tatm),
	test_one_tag(structure(A), Ra, InF, Lbl),
	{tag(structure, Tstr)},
	[pragma(tag(Ra,Tstr))],
#if HEAP_ALIGN_2
	[pragma(align(Ra,2))],
#endif
	[equal([Ra],Tatm^(F/N),Lbl)].
expand_test('$name_arity'(A,F,N), A, Ra, _InF, Lbl) -->
	{atomic(F), integer(N), N==0}, !,
	term_tag(F, Tag),
	[equal(Ra,Tag^F,Lbl)].
expand_test(Test, A, Ra, InF, Lbl) -->
	{test_to_disj(Test, A, Disj)},
	expand_test_disj(Disj, Ra, InF, Lbl).

% Expand a disjunction of tests:
#if BAM_MODS
expand_test_disj(Disj, Ra, InF, Lbl) -->
	{expand_tag_tests(Disj, End, Disj2, SL, [])},
	( {SL == []} ->
	    []
	;
	    [switch(Ra,SL,Next),label(Next)]
	),
	expand_other_tests(Disj2, Ra, InF, End),
	[jump(Lbl),label(End)].

expand_tag_tests(fail, _, fail) --> !.
expand_tag_tests((Test;Disj), Lbl, Disj2) -->
	{test_tag(Test,Tag)}, !,
	[Tag-Lbl],
	expand_tag_tests(Disj, Lbl, Disj2).
expand_tag_tests((Test;Disj), Lbl, (Test;Disj2)) -->
	expand_tag_tests(Disj, Lbl, Disj2).

expand_other_tests(fail, _, _, _) --> !.
expand_other_tests((T;Disj), Ra, InF, End) -->
	expand_test(T, Ra, InF, L),
	[jump(End)],
	[label(L)],
	expand_other_tests(Disj, Ra, InF, End).
#else
expand_test_disj(Disj, Ra, InF, Lbl) -->
	expand_test_disj(Disj, Ra, InF,_, Lbl).

expand_test_disj(fail, _, _, End, Lbl) -->
	[jump(Lbl)],
	[label(End)].
expand_test_disj((T;Disj), Ra, InF, End, Lbl) -->
	expand_test(T, Ra, InF, L),
	[jump(End)],
	[label(L)],
	expand_test_disj(Disj, Ra, InF, End, Lbl).
#endif

test_one_tag(Test, Ra, InF, Lbl) --> test_one_tag(ne, Test, Ra, InF, Lbl).

#if BAM_MODS
test_one_tag(eq, Test, Ra, InF, Lbl) -->
	tag(Test, Tag),
	{\+ctest(Test, InF)}, !,
	[switch(Ra,[Tag-Lbl],Next),label(Next)].
test_one_tag(ne, Test, Ra, InF, Lbl) -->
	tag(Test, Tag),
	{\+ctest(Test, InF)}, !,
	[switch(Ra,[Tag-Next],Lbl),label(Next)].
#else
test_one_tag(Eq, Test, Ra, InF, Lbl) -->
	tag(Test, Tag),
	{\+ctest(Test, InF)}, !,
	[test(Eq,Tag,Ra,Lbl)].
#endif
test_one_tag(_Eq, _Test, _Ra, _InF, _Lbl) --> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Expansion of some calls to inline instructions:
% expand(SGoal, OGoal, VGoal, InF, OutF, Code, Link)
% +SGoal = source version of goal.  
% +OGoal = object version of goal.  Has registers & atomic values as args.
% -VGoal = varlist version of goal. Used in register allocation.
% +InF   = mode formula used as input.
% -Code, +Link = code generated.

% Consistency of this predicate with info in tables.pl must be maintained.

acc_info(  vl, V, Out,   In, Out=[V|In]).
acc_info(code, I, Out,   In, Out=[I|In]).
acc_info(form, F, InF, OutF, update_formula(F,InF,OutF)).

pred_info(          expand, 3, [   form,code]).
pred_info(  expand_cmp_det, 7, [   form,code]). % <- Used in proc_code.pl
pred_info(      expand_cmp, 7, [vl,form,code]).
pred_info(    expand_arith, 7, [vl,form,code]).
pred_info(  expand_integer, 7, [vl,form,code]).
pred_info(  expand_integer, 5, [vl,form,code]).
pred_info(    expand_force, 8, [vl,form,code]).
pred_info(      smart_jump, 3, [   form,code]).
#if FLOAT
pred_info(   convert2float, 4, [vl,form,code]).
#endif
pred_info(     arith_error, 3, [   form,code]).
pred_info(    single_check, 5, [   form,code]).
pred_info(    divmod_check, 4, [   form,code]).
pred_info(divmod_typecheck, 4, [   form,code]).
pred_info(divmod_zerocheck, 6, [   form,code]).
 
expand(true, true, true) -->> !.
% Comparison of two atomic terms:
expand(_, '$equal'(A,B), '$equal'(A,B)) -->> !, [equal(A,B,fail)]:code.
% Type checking goal:
expand(STest, OTest, '$varlist'([Ra])) -->>
	{arg(1,OTest,Ra)},
	InF/form,
#if DEBUG_COMPILER
	{comment(['Expanding ',STest,' with formula ',InF])},
#endif
	expand_test(STest, Ra, InF):code, !.
expand(repeat, repeat, '$varlist'([])) -->> !,[choice(1/2,[],L),label(L)]:code.
expand(_, fail, fail) -->> !, [fail]:code.
expand(A==B,        Ra==Rb, '$varlist'([Ra,Rb])) -->> InF/form,
	{implies(InF, (simple(A);simple(B)))}, !,
	[equal(Ra,Rb,fail)]:code.
expand(A\==B,      Ra\==Rb, '$varlist'([Ra,Rb])) -->> InF/form,
	{implies(InF, (simple(A);simple(B)))}, !,
	[equal(Ra,Rb,L),fail,label(L)]:code.
% These don't need to dereference (because of the way cut is implemented).
expand(_,   '$cut_load'(X), '$varlist'([X])) -->> !, [move(r(b),X)]:code.
expand(_,   '$cut_deep'(X), '$varlist'([X])) -->> !, [cut(X)]:code.
expand(_,'$cut_shallow'(X), '$varlist'([X])) -->> !, [cut(X)]:code.
% Arithmetic operations:
expand('$and'(A,B,C), '$and'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(and, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$or'(A,B,C), '$or'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(or, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$xor'(A,B,C), '$xor'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(xor, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$sll'(A,B,C), '$sll'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(sll, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$sra'(A,B,C), '$sra'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_integer(sra, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$not'(A,C), '$not'(Ra,Rc), '$varlist'(VL)) -->> !,
	expand_integer(not, A, C, Ra, Rc):vl(VL,[]).
expand('$idiv'(A,B,C), '$idiv'(Ra,Rb,Rc), '$varlist'(VL)) -->>
	expand_integer(div, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$mod'(A,B,C), '$mod'(Ra,Rb,Rc), '$varlist'(VL)) -->>
	expand_integer(mod, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand(STest, OTest, '$varlist'(VL)) -->>
	{arith_test(STest, A, B, Cond)}, !,
	{arith_test(OTest, Ra, Rb, _)},
	expand_cmp(Cond, A, B, Ra, Rb, false, fail):vl(VL,[]).
expand('$add'(A,B,C), '$add'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_arith(add, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$sub'(A,B,C), '$sub'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_arith(sub, A, B, C, Ra, Rb, Rc):vl(VL,[]).
expand('$mul'(A,B,C), '$mul'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_arith(mul, A, B, C, Ra, Rb, Rc):vl(VL,[]).
#if FLOAT
expand('$fdiv'(A,B,C), '$fdiv'(Ra,Rb,Rc), '$varlist'(VL)) -->> !,
	expand_force(div, float, A, B, C, Ra, Rb, Rc):vl(VL,[]).
#endif
% Expand the internal builtins '$if2f' and '$if2i'.
% (for the float(X) and integer(X) functions)
#if FLOAT
expand('$if2f'(A,B), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form, {implies(InF, integer(A))},
	!,
	[i2f(Ra,Rb)]:code,
	[float(B)]:form.
expand('$if2f'(A,B), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form, {implies(InF, float(A))},
	!,
	[move(Ra,Rb)]:code,
	[float(B)]:form.
expand('$if2f'(A,B), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT_OPTION
	float,
# endif
	!,
	jump_if(ne,integer(_),Ra,L):code,
	[i2f(Ra,Rb),jump(L2),label(L)]:code,
	arith_error(not([float(A),Ra]), yes, i2f(Ra,Rb)),
	[move(Ra,Rb),label(L2)]:code,
	[float(B)]:form.
#endif
#if !FLOAT | FLOAT_OPTION
expand('$if2f'(_,_), '$if2f'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT & FLOAT_OPTION
	\+float,
# endif
	!,
      warning(['Illegal use of function float(X): float option is disabled.']),
	arith_error(true, no, i2f(Ra,Rb)),
	[fail]:form.
#endif
#if FLOAT
expand('$if2i'(A,B), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form, {implies(InF, float(A))},
	!,
	[f2i(Ra,Rb)]:code,
	[integer(B)]:form.
expand('$if2i'(A,B), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form, {implies(InF, integer(A))},
	!,
	[move(Ra,Rb)]:code,
	[integer(B)]:form.
expand('$if2i'(A,B), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT_OPTION
	float,
# endif
	!,
	{tag(float, Tflt)},
# if BAM_MODS
	[switch(Ra,[Tflt-L3],L),label(L3),f2i(Ra,Rb),jump(L2),label(L)]:code,
# else
	[test(ne,Tflt,Ra,L),f2i(Ra,Rb),jump(L2),label(L)]:code,
# endif
	arith_error(not([integer(A),Ra]), yes, f2i(Ra,Rb)),
	[move(Ra,Rb),label(L2)]:code,
	[integer(B)]:form.
#endif
#if !FLOAT | FLOAT_OPTION
expand('$if2i'(A,_), '$if2i'(Ra,Rb), '$varlist'([pref,Ra,Rb])) -->>
# if FLOAT & FLOAT_OPTION
	\+float,
# endif
	!,
	arith_error(not([integer(A),Ra]), no, f2i(Ra,Rb)),
	% Later: Move A's type to B.
	[move(Ra,Rb)]:code.
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Floating point handling.

% These routines are used in expand/3, except for expand_cmp_det,
% which is used in proc_code.pl.

expand_cmp_det(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
	expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl):vl(VL,[]), % 18.10
	{local_allocate(VL)}.  % Should not allocate any new registers.

#if !FLOAT | FLOAT_OPTION
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
# if FLOAT & FLOAT_OPTION
	\+float,
# endif
	!,
	{arith_cmp(ti, Cond, Ra, Rb, Dir, Lbl, Instr)},
	arith_error(not([integer(A),Ra]) or not([integer(B),Rb]), no, Instr),
	[Instr]:code,
	[Ra,Rb]:vl,
	[integer(A),integer(B)]:form.
#endif
#if FLOAT
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form,
	{implies(InF, (integer(A),integer(B)))},
	!,
	{arith_cmp(ti, Cond, Ra, Rb, Dir, Lbl, Instr)},
	[Instr]:code,
	[Ra,Rb]:vl.
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form,
	{implies(InF, (float(A);float(B)))},
	!,
	{arith_cmp(tf, Cond, Sa, Sb, Dir, Lbl, Instr)},
	convert2float(A, Ra, Sa, Instr),
	convert2float(B, Rb, Sb, Instr),
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, Instr),
	[Instr]:code,
	[Sa,Sb]:vl,
	{make_float_types([], Floats)},
	% 18.11 24.9 {make_float_types([A,B], Floats)},
	[Floats]:form.
expand_cmp(Cond, A, B, Ra, Rb, Dir, Lbl) -->>
# if FLOAT_OPTION
	float,
# endif
	!,
	{arith_cmp(ti, Cond, Ra, Rb, Dir, Lbl, I1)},
	{arith_cmp(tf, Cond, Sa, Sb, Dir, Lbl, I2)},
	% smart_jump(integer(A), Ra, L2),
	% smart_jump(integer(B), Rb, L1),
	jump_if(ne,integer(_),Ra,L2):code,
	jump_if(ne,integer(_),Rb,L1):code,
	[I1]:code,
	[jump(End)]:code,
	[label(L1)]:code,
	[move(Rb,Sb)]:code, [pref,Rb,Sb]:vl, % 4.1.93 PVR
        convert2float(A, Ra, Sa, I2),
	[jump(L3)]:code,
	[label(L2)]:code,
	[move(Ra,Sa)]:code, [pref,Ra,Sa]:vl, % 4.1.93 PVR
        convert2float(B, Rb, Sb, I2),
	[label(L3)]:code,
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, I2),
	[I2]:code,
	[Sa,Sb]:vl,
	[label(End)]:code.
# endif

arith_cmp(Type, Cond, Ra, Rb, Dir, Lbl, Instr) :-
        arith_comparison(Type, Cond, Ra, Rb, Dir, Lbl, [Instr], []).

% Operation whose arguments must be integer; type error if not.
expand_integer(Op, A, B, C, Ra, Rb, Rc) -->>
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	[Ra,Rb,Rc]:vl,
#if FLOAT
# if FLOAT_OPTION
	( float -> FF=yes ; FF = no ),
# else
	{FF=yes},
# endif
#else
	{FF=no},
#endif
	arith_error(not([integer(A),Ra]) or not([integer(B),Rb]),FF,IntInstr),
	[IntInstr]:code,
	[integer(A),integer(B),integer(C)]:form.

expand_integer(Op, A, C, Ra, Rc) -->>
	{arith_instr(Op, Ra, _, Rc, integer, IntInstr)},
	[Ra,Rc]:vl,
#if FLOAT
# if FLOAT_OPTION
	( float -> FF=yes ; FF = no ),
# else
	{FF=yes},
# endif
#else
	{FF=no},
#endif
	arith_error(not([integer(A),Ra]),FF,IntInstr),
	[IntInstr]:code,
	[integer(A),integer(C)]:form.

#if !FLOAT | FLOAT_OPTION
expand_arith(Op, A, B, C, Ra, Rb, Rc) -->>
# if FLOAT & FLOAT_OPTION
	\+float,
# endif
	!,
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	arith_error(not([integer(A),Ra]) or not([integer(B),Rb]),no,IntInstr),
	[IntInstr]:code,
	[Ra,Rb,Rc]:vl,
	[integer(A),integer(B),integer(C)]:form.
#endif
#if FLOAT
expand_arith(Op, A, B, C, Ra, Rb, Rc) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form,
	{implies(InF, (integer(A),integer(B)))},
	!,
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	[IntInstr]:code,
	[Ra,Rb,Rc]:vl,
	[integer(C)]:form.
expand_arith(Op, A, B, C, Ra, Rb, Rc) -->>
# if FLOAT_OPTION
	float,
# endif
	InF/form,
	{implies(InF, (float(A);float(B)))},
	!,
	{arith_instr(Op, Sa, Sb, Rc, float, FltInstr)},
	convert2float(A, Ra, Sa, FltInstr),
	convert2float(B, Rb, Sb, FltInstr),
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, FltInstr),
	[FltInstr]:code,
	[Sa,Sb,Rc]:vl,
	{make_float_types([C], Floats)},
        % 18.11 24.9 {make_float_types([A,B,C], Floats)},
	[Floats]:form.
expand_arith(Op, A, B, _C, Ra, Rb, Rc) -->>
# if FLOAT_OPTION
	float,
# endif
	!,
	{arith_instr(Op, Ra, Rb, Rc, integer, IntInstr)},
	{arith_instr(Op, Sa, Sb, Rc, float, FltInstr)},
	% smart_jump(integer(A), Ra, L2),
	% smart_jump(integer(B), Rb, L1),
	jump_if(ne,integer(_),Ra,L2):code,
	jump_if(ne,integer(_),Rb,L1):code,
	[IntInstr]:code,
	% [Ra,Rb,Rc]:vl,
	[jump(End)]:code,
	[label(L1)]:code,
	[move(Rb,Sb)]:code, [pref,Rb,Sb]:vl, % 4.1.93 PVR
        convert2float(A, Ra, Sa, FltInstr),
	[jump(L3)]:code,
	[label(L2)]:code,
	[move(Ra,Sa)]:code, [pref,Ra,Sa]:vl, % 4.1.93 PVR
        convert2float(B, Rb, Sb, FltInstr),
	[label(L3)]:code,
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, FltInstr),
	[FltInstr]:code,
	[Sa,Sb,Rc]:vl,
	[label(End)]:code.
#endif

#if FLOAT
% Force the result to have a particular type:
expand_force(div, float, A, B, C, Ra, Rb, Rc) -->>
# if FLOAT_OPTION
	float,
# endif
	!,
        {arith_instr(div, Sa, Sb, Rc, float, Instr)},
        convert2float(A, Ra, Sa, Instr),
        convert2float(B, Rb, Sb, Instr),
	arith_error(not([float(A),Sa]) or not([float(B),Sb]), yes, Instr),
        [Instr]:code,
        [Sa,Sb,Rc]:vl,
        {make_float_types([C], Floats)},
        % 18.11 24.9 {make_float_types([A,B,C], Floats)},
        [Floats]:form.
#endif
#if !FLOAT | FLOAT_OPTION
% This ensures that A/B gives an error message at run-time:
expand_force(div, float, _A, _B, _C, Ra, Rb, Rc) -->>
# if FLOAT & FLOAT_OPTION
	\+float,
# endif
	!,
	warning(['Illegal use of X/Y: float option is disabled.']),
        {arith_instr(div, Ra, Rb, Rc, float, Instr)},
	arith_error(true, no, Instr),
        [Ra,Rb,Rc]:vl,
	[fail]:form.
#endif

% Jump to Lbl iff Check is *not* true at runtime.
% Use compile-time information to minimize run-time work.
smart_jump(Ch, _, _Lbl) -->> F/form, {implies(F, Ch)}, !.
smart_jump(Ch, _, Lbl) -->> F/form, {implies(F, not(Ch))}, !, [jump(Lbl)]:code.
#if BAM_MODS
smart_jump(Ch, R, Lbl) -->> tag_always(Ch, Tag),
	[switch(R,[Tag-Next],Lbl),label(Next)]:code.
#else
smart_jump(Ch, R, Lbl) -->> tag_always(Ch, Tag), [test(ne,Tag,R,Lbl)]:code.
#endif

#if FLOAT
convert2float(A, Ra, Ra, _) -->> InF/form, {implies(InF, float(A))}, !.
convert2float(A, Ra, Tflt^Fa, _) -->> {integer(A)}, !, {tag(float,Tflt)},
	{Fa is float(A)}.
convert2float(A, Ra, Sa, _) -->> InF/form, {implies(InF, integer(A))}, !,
	[i2f(Ra,Sa)]:code,
	[pref,Ra,Sa]:vl.
convert2float(_, Ra, Sa, _) -->> % {\+arith_error_check}, !,
	jump_if(ne,integer(_),Ra,L):code,
	[i2f(Ra,Sa),jump(L2), 			% 4.1.93 PVR
	 label(L),move(Ra,Sa),label(L2)]:code,
	[pref,Ra,Sa]:vl.
% Old version; bug fixed on 17.10.92:
% convert2float(A, Ra, Ra, _) -->> InF/form, {implies(InF, integer(A))}, !,
% 	[i2f(Ra,Ra)]:code.
% convert2float(A, Ra, Ra, _) -->> % {\+arith_error_check}, !,
% 	{tag(integer, Tint)},
% 	[test(ne,Tint,Ra,L),i2f(Ra,Ra),label(L)]:code.
#endif

% Collect vars that have become integer types:
make_integer_types([], true).
make_integer_types([A|L], F) :- nonvar(A), !,
        make_integer_types(L, F).
make_integer_types([A|L], (integer(A),F)) :- var(A), !,
        make_integer_types(L, F).

#if FLOAT
% Collect vars that have become float types:
make_float_types([], true).
make_float_types([A|L], F) :- nonvar(A), !,
	make_float_types(L, F).
make_float_types([A|L], (float(A),F)) :- var(A), !,
	make_float_types(L, F).
#endif

arith_instr(and, Ra, Rb, Rc, integer, and(ti,Ra,Rb,Rc)).
arith_instr( or, Ra, Rb, Rc, integer, or(ti,Ra,Rb,Rc)).
arith_instr(xor, Ra, Rb, Rc, integer, xor(ti,Ra,Rb,Rc)).
arith_instr(sll, Ra, Rb, Rc, integer, sll(ti,Ra,Rb,Rc)).
arith_instr(sra, Ra, Rb, Rc, integer, sra(ti,Ra,Rb,Rc)).
arith_instr(not, Ra,  _, Rc, integer, not(ti,Ra,Rc)).
arith_instr(add, Ra, Rb, Rc, integer, add(ti,Ra,Rb,Rc)).
arith_instr(sub, Ra, Rb, Rc, integer, sub(ti,Ra,Rb,Rc)).
arith_instr(mul, Ra, Rb, Rc, integer, mul(ti,Ra,Rb,Rc)).
arith_instr(div, Ra, Rb, Rc, integer, div(ti,Ra,Rb,Rc)).
arith_instr(mod, Ra, Rb, Rc, integer, mod(ti,Ra,Rb,Rc)).
arith_instr(add, Ra, Rb, Rc,   float, add(tf,Ra,Rb,Rc)).
arith_instr(sub, Ra, Rb, Rc,   float, sub(tf,Ra,Rb,Rc)).
arith_instr(mul, Ra, Rb, Rc,   float, mul(tf,Ra,Rb,Rc)).
arith_instr(div, Ra, Rb, Rc,   float, div(tf,Ra,Rb,Rc)).

% *** Generating code for arithmetic comparisons:
arith_comparison(Type, Cond, Ra, Rb) -->
	arith_comparison(Type, Cond, Ra, Rb, false, fail).

arith_comparison(Type, Cond, Ra, Rb, True) -->
        arith_comparison(Type, Cond, Ra, Rb, true, True).

arith_comparison(Type, Cond, Ra, Rb, true, TorFLbl) --> !,
	[jump(Type,Cond,Ra,Rb,TorFLbl)].
arith_comparison(Type, Cond, Ra, Rb, false, TorFLbl) --> !,
	{cond(Cond,Opp)},
	[jump(Type,Opp,Ra,Rb,TorFLbl)].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Run-time arithmetic error handling

% Insert run-time type checks to arithmetic instructions if the option
% arithmetic_error_check is enabled.

% arith_error(ErrCond, FloatFlag, Instr):[vl,form,code]
% ErrCond = condition for invoking error routine (only the actually occurring
%           conditions are implemented).  Examples: not([integer(A),Ra]),
%           not([float(A),Ra]) or not([float(B),Rb]).  The general form is:
%           not([Type(X),Xreg]) { or not([Type'(Y),Yreg]) }.
% FloatFlag = yes/no; is the float option enabled.
% Instr = the arithmetic instruction as compiled (comparison or operation).
%         Used to construct the call to the appropriate error routine.

% TestFlag==yes iff some error checks need to be done.
arith_error(_, _, _) -->> {\+arith_error_check}, !.
arith_error(_, _, nop) -->> !.
arith_error(true, _, Instr) -->> !,
	{error_routine(Instr, ErrName, ErrArgs)},
	[error_jump(ErrName,ErrArgs)]:code.
arith_error(not(C1) or not(C2), FF, Instr) -->>
	single_check(C1, FF, L, TestFlag, Instr),
	single_check(C2, FF, L, TestFlag, Instr),
	{TestFlag==yes},
	!,
	[jump(End)]:code,
	[label(L)]:code,
	{error_routine(Instr, ErrName, ErrArgs)},
	[error_jump(ErrName,ErrArgs)]:code,
	[label(End)]:code.
arith_error(not(C1), FF, Instr) -->>
	single_check(C1, FF, L, TestFlag, Instr),
	{TestFlag==yes},
	!,
	[jump(End)]:code,
	[label(L)]:code,
	{error_routine(Instr, ErrName, ErrArgs)},
	[error_jump(ErrName,ErrArgs)]:code,
	[label(End)]:code.
arith_error(_, _, _) -->> [].

% Check if arguments have given type.
% The first three clauses incorporate division-by-zero check into the type
% check if it is relevant.
single_check([integer(X),R], _, L, TF, div(ti,_,Rb,_)) -->> {R==Rb}, !,
	divmod_check(integer(X), R, L, TF).
single_check([integer(X),R], _, L, TF, mod(ti,_,Rb,_)) -->> {R==Rb}, !,
	divmod_check(integer(X), R, L, TF).
single_check(  [float(X),R], _, L, TF, div(tf,_,Rb,_)) -->> {R==Rb}, !,
	divmod_check(  float(X), R, L, TF).
single_check([Check,_], FF, _L, _, _) -->>
	Form/form,
	{arg(1,Check,X)}, % Extract the argument of the type check.
	{do_nothing_check(FF, Form, X)}, !.
single_check([Check,R], _, L, yes, _) -->>
	jump_if(ne, Check, R, L):code.

divmod_check(Check, R, L, TF) -->>
        divmod_typecheck(Check, R, L, TF),
        {get_typed_zero(Check, Zero, Eq)},
        divmod_zerocheck(Check, R, L, TF, Zero, Eq).

divmod_typecheck(Check, _, _L,   _) -->> Form/form, {implies(Form, Check)}, !.
divmod_typecheck(Check, R, L, yes) -->> jump_if(ne, Check, R, L):code.

divmod_zerocheck(Ch, _, _L,   _, Z, _) -->>
        F/form, {arg(1,Ch,X)}, {implies(F,X\==Z)}, !.
divmod_zerocheck( _, R, L, yes, Z, Type) -->> [jump(Type,eq,R,Z,L)]:code.

get_typed_zero(float(_), tflt^0.0, tf).
get_typed_zero(integer(_), tint^0, ti).

% Succeed if variable X does not have to be error-checked.
do_nothing_check(yes, Form, X) :- implies(Form, number(X)), !.
do_nothing_check(no,  Form, X) :- implies(Form, integer(X)), !.

#if BAM_MODS
# if FLOAT
jump_if(eq, float(_), Reg, Lbl) -->
#  if FLOAT_OPTION
	{float},
#  endif
	!,
	{tag(float,Tag)},
	[switch(Reg,[Tag-Lbl],Next),label(Next)].
jump_if(ne, float(_), Reg, Lbl) -->
#  if FLOAT_OPTION
	{float},
#  endif
	!,
	{tag(float,Tag)},
	[switch(Reg,[Tag-Next],Lbl),label(Next)].
# endif
# if SPLIT_INTEGER
jump_if(eq, integer(_), Reg, Lbl) --> !,
	{tag(negative,Tneg)},
	{tag(nonnegative,Tpos)},
	[switch(Reg,[Tneg-Lbl,Tpos-Lbl],Next),label(Next)].
jump_if(ne, integer(_), Reg, Lbl) --> !,
	{tag(negative,Tneg)},
	{tag(nonnegative,Tpos)},
	[switch(Reg,[Tneg-Next,Tpos-Next],Label),label(Next)].
# else
jump_if(eq, integer(_), Reg, Lbl) --> !,
	{tag(integer,Tag)},
	[switch(Reg,[Tag-Lbl],Next),label(Next)].
jump_if(ne, integer(_), Reg, Lbl) --> !,
	{tag(integer,Tag)},
	[switch(Reg,[Tag-Next],Lbl),label(Next)].
# endif
#else
# if FLOAT
jump_if(EqNe, float(_), Reg, Lbl) -->
#  if FLOAT_OPTION
	{float},
#  endif
	!,
	{tag(float,Tag)},
	[test(EqNe,Tag,Reg,Lbl)].
# endif
# if SPLIT_INTEGER
jump_if(eq, integer(_), Reg, Lbl) --> !,
	{tag(negative,Tneg)},
	{tag(nonnegative,Tpos)},
	[test(eq,Tneg,Reg,Lbl)],
	[test(eq,Tpos,Reg,Lbl)].
jump_if(ne, integer(_), Reg, Lbl) --> !,
	{tag(negative,Tneg)},
	{tag(nonnegative,Tpos)},
	[test(eq,Tpos,Reg,L)],
	[test(ne,Tneg,Reg,Lbl)],
	[label(L)].
# else
jump_if(EqNe, integer(_), Reg, Lbl) --> !,
	{tag(integer,Tag)},
	[test(EqNe,Tag,Reg,Lbl)].
# endif
#endif

% Table of arithmetic error routines.
% Maps an arithmetic instruction into a simple call of an error routine.
error_routine(jump(ti,eq,Ra,Rb,_),  '$ eq_error'/2,   [Ra,Rb]).
error_routine(jump(ti,ne,Ra,Rb,_),  '$ ne_error'/2,   [Ra,Rb]).
error_routine(jump(ti,lts,Ra,Rb,_), '$ lt_error'/2,   [Ra,Rb]).
error_routine(jump(ti,ges,Ra,Rb,_), '$ ge_error'/2,   [Ra,Rb]).
error_routine(jump(ti,gts,Ra,Rb,_), '$ gt_error'/2,   [Ra,Rb]).
error_routine(jump(ti,les,Ra,Rb,_), '$ le_error'/2,   [Ra,Rb]).
error_routine(jump(tf,eq,Ra,Rb,_),  '$ feq_error'/2,  [Ra,Rb]).
error_routine(jump(tf,ne,Ra,Rb,_),  '$ fne_error'/2,  [Ra,Rb]).
error_routine(jump(tf,lts,Ra,Rb,_), '$ flt_error'/2,  [Ra,Rb]).
error_routine(jump(tf,ges,Ra,Rb,_), '$ fge_error'/2,  [Ra,Rb]).
error_routine(jump(tf,gts,Ra,Rb,_), '$ fgt_error'/2,  [Ra,Rb]).
error_routine(jump(tf,les,Ra,Rb,_), '$ fle_error'/2,  [Ra,Rb]).
error_routine(add(ti,Ra,Rb,_),      '$ add_error'/2,  [Ra,Rb]).
error_routine(sub(ti,Ra,Rb,_),      '$ sub_error'/2,  [Ra,Rb]).
error_routine(mul(ti,Ra,Rb,_),      '$ mul_error'/2,  [Ra,Rb]).
error_routine(div(ti,Ra,Rb,_),      '$ div_error'/2,  [Ra,Rb]).
error_routine(mod(ti,Ra,Rb,_),      '$ mod_error'/2,  [Ra,Rb]).
error_routine(add(tf,Ra,Rb,_),      '$ fadd_error'/2, [Ra,Rb]).
error_routine(sub(tf,Ra,Rb,_),      '$ fsub_error'/2, [Ra,Rb]).
error_routine(mul(tf,Ra,Rb,_),      '$ fmul_error'/2, [Ra,Rb]).
error_routine(div(tf,Ra,Rb,_),      '$ fdiv_error'/2, [Ra,Rb]).
error_routine(f2i(Ra,_),            '$ int_error'/1,  [Ra]).
error_routine(i2f(Ra,_),            '$ flt_error'/1,  [Ra]).
error_routine(not(ti,Ra,_),         '$ not_error'/1,  [Ra]).
error_routine(and(ti,Ra,Rb,_),      '$ and_error'/2,  [Ra,Rb]).
error_routine(or(ti,Ra,Rb,_),       '$ or_error'/2,   [Ra,Rb]).
error_routine(xor(ti,Ra,Rb,_),      '$ xor_error'/2,  [Ra,Rb]).
error_routine(sll(ti,Ra,Rb,_),      '$ sll_error'/2,  [Ra,Rb]).
error_routine(sra(ti,Ra,Rb,_),      '$ sra_error'/2,  [Ra,Rb]).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Goal subsumption:

% Two entry points are defined:
% subsume(P, G, SG)
%    This entry is used for subsumption of Prolog source code.
%    Given a logical formula P and a goal sequence G, simplify G assuming P is
%    true.  All goals implied by P and left mutex with P are removed.
%    Prolog semantics are followed: if G does any 'work' then it is not removed.
%    This predicate is currently too slow when P or G are long sequences, it
%    should be max O(n^2).
% logical_subsume(P, G, SG)
%    This entry is used for subsumption of a logical formula.
%    Given two logical formulas P and G, simplify G assuming P is true.
%    Logical semantics are followed: 'work' has no meaning here.
%    Just the logical meaning of a term is important.
%    All goals implied by P and after mutex with P are removed.

% Note:
% 1. This routine is slow.
% 2. Later this routine will be extended to handle user-defined goals and goals
%    with side effects.  These goals may only be removed if they don't do any
%    work that is not done already by P.
%    Currently, the only case that is handled is bindings with unify goals.
% 3. By 'work' I mean bindings and side-effects.  This definition must be made
%    more precise.
% 4. The StopFlag stops subsumption in cases where binding can make P false.
%    For example, subsume(var(X), (X=Y,var(X)), S).  The second var(X) must
%    not be removed because X=Y can make it false through aliasing.
%    Is using the StopFlag in the logical semantics too conservative?

subsume(true, G, SG) :- !,
	simplify(G, SG).
subsume(   P, G, SG) :-
	sub(P, G, X, prolog, _),
	simplify(X, SG).

logical_subsume(true, G, SG) :- !,
	logical_simplify(G, SG).
logical_subsume(   P, G, SG) :-
	sub(P, G, X, logical, _),
	logical_simplify(X, SG).

subsume_list(_, [], []).
subsume_list(P, [Cl|Cls], [(H:-SB)|SCls]) :-
	split(Cl, H, B),
	subsume(P, B, SB),
	subsume_list(P, Cls, SCls).

% Subsume, but keep disjunction structure and don't simplify:
subdisj(P, G, DG) :-
	sub(P, G, X, prolog, _), simplify(X, Y),
	(disj_p(Y) -> DG=Y; DG=(Y;fail)).

stopflag(P, G, F) :- binding_affected(P), \+test_nobind(G), !, F=true.
stopflag(_, _, false).

% Succeeds if it contains a predicate whose truth is affected by later bindings:
% What about negation?
binding_affected((A,_)) :- binding_affected(A), !.
binding_affected((_,B)) :- binding_affected(B), !.
binding_affected((A;_)) :- binding_affected(A), !.
binding_affected((_;B)) :- binding_affected(B), !.
binding_affected(var(_)) :- !.
binding_affected(deref(_)) :- !.
binding_affected(rderef(_)) :- !.
binding_affected(U) :- an_uninit_mode(U).

sub(P, '$case'(N,I,B),     '$case'(N,I,S), L, Stop) :- !,
	sub(P, B, S, L, Stop).
sub(P, '$test'(D,R,T,A,_), '$test'(D,R,T,A,fail), prolog, Stop) :-
	mutex(P, T, left, prolog),
	!,
	stopflag(P, T, Stop).
sub(P, '$test'(D,R,T,A,_), '$test'(D,R,T,A,fail), logical, Stop) :-
	mutex(P, T, after, logical),
	!,
	stopflag(P, T, Stop).
sub(P, '$test'(D,R,T,A,B), '$test'(D,R,T,A,S), L, Stop) :- !,
	sub(P, B, S, L, Stop).
sub(P, '$else'(R,A,B),     '$else'(R,A,S), L, Stop) :- !,
	sub(P, B, S, L, Stop).
sub(P, (A;B), (SA;SB), L, Stop) :- !,
	sub(P, A, SA, L, StopA),
	sub(P, B, SB, L, StopB),
	or(StopA, StopB, Stop).
sub(P, (A,B), (SA,SB), L, Stop) :- !,
	sub(P, A, SA, L, StopA),
	end_sub(StopA, P, B, SB, L, Stop).
sub(P, (A->B), (SA->SB), L, Stop) :- !,
	sub(P, A, SA, L, StopA),
	end_sub(StopA, P, B, SB, L, Stop).
sub(P, \+(A), \+(SA), L, false) :- !,
	sub(P, A, SA, L, _).
sub(P, not(A), not(SA), L, Stop) :- !,
	sub(P, A, SA, L, Stop).
sub(P, G, SG, L, Stop) :-
	sub_goal(P, G, SG, L, Stop).

end_sub(true,  _, B,  B, _, true).
end_sub(false, P, B, SB, L, Stop) :- sub(P, B, SB, L, Stop).

% Subsumption of a single goal:
% Need the bindbag test because we don't want to remove G if it does work.
% (What if G binds variables that are not explicit?)
sub_goal(P, G, fail,  prolog, Stop) :-
	mutex(P, G, left, prolog),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G, fail, logical, Stop) :-
	mutex(P, G, after, logical),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G, true,  prolog, Stop) :-
	subsume_work(P, G, left),
	bindbag(G, P, []),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G, true, logical, Stop) :-
	logical_subsume_work(P, G, after),
	!,
	stopflag(P, G, Stop).
sub_goal(P, G,    G, _, Stop) :-
	stopflag(P, G, Stop).

% Succeeds if the work P does subsumes the work the goal G does:
% (This predicate will be extended later.)
% logical_subsume_work(P, G,    _) :- P==G, !.
logical_subsume_work(P, G,    _) :- memberv_conj(G, P), !.
logical_subsume_work(P, G, Time) :- implies(P, G, Time).

% subsume_work(P, G,    _) :- P==G, !.
subsume_work(P, G,    _) :- memberv_conj(G, P), !.
subsume_work(P, G, Time) :- prolog_implies(P, G, Time).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Else goals: else(P, G, EG)

% Keep the goals that are not mutex with not(P):
% Used in calculating the remaining goals for the else part of
% a deterministic case statement.

else(P, G, SG) :-
	simplify(not(P), NP),
	subsume(NP, G, SG).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Simplification of formulas:

% Two entry points are defined:
% simplify(In, Out)
%    Simplifies a Prolog formula, keeping with the semantics allowed by the
%    compiler options (default = standard sequential Prolog).  This takes
%    into account the number of solutions, binding, and side effects.
%    Keep predicate unchanged if to could lead to run-time error.
%    Number of solutions can be relaxed through a compiler option.
% logical_simplify(In, Out)
%    Simplifies a logical formula, to keep the same logical meaning.  Does not
%    follow Prolog semantics.
% Both predicates recognize built-ins that can be evaluated at compile-time.

% *** Main definitions:
simplify(A, SA)         :- simp_upv(A, SA, prolog), !.
logical_simplify(A, SA) :- simp_upv(A, SA, logical), !.
	% write('Simplifying '),write(A),write(' to '),write(SA), nl,!.

% *** Simplify and keep disjunction structure:
simpdisj(A, DSA) :- simplify(A, SA), (disj_p(SA) -> DSA=SA; DSA=(SA;fail)).

simp_upv(X,      SX, L) :- nonvar(X), !, simp_up(X, SX, L).
simp_upv(X, call(X), _) :-    var(X), !.

simp_up('$case'(N,I,C),    S,L):- !,
	simp_upv(C,B,L),simp_one('$case'(N,I,B),S,L).
simp_up('$test'(D,P,T,A,C),S,L):- !,
	simp_upv(C,B,L),simp_one('$test'(D,P,T,A,B),S,L).
simp_up('$else'(P,A,C),    S,L):- !,
	simp_upv(C,B,L),simp_one('$else'(P,A,B),S,L).
simp_up( (A,B), S, L) :- !,
	simp_upv(A,SA,L),simp_upv(B,SB,L),simp_one((SA,SB),S,L).
simp_up( (A;B), S, L) :- !,
	simp_upv(A,SA,L),simp_upv(B,SB,L),simp_one((SA;SB),S,L).
simp_up((A->B), S, L) :- !,
	simp_upv(A,SA,L),simp_upv(B,SB,L),simp_one((SA->SB),S,L).
simp_up( \+(A), S, L) :- !,
	simp_upv(A,SA,L),simp_one( \+(SA),S,L).
simp_up(not(A), S, L) :- !,
	simp_upv(A,SA,L),simp_one(not(SA),S,L).
simp_up(     A, S, L) :- simp_one(A, S, L).

det_control('$case'(_,_,_)).
det_control('$test'(_,_,_,_,_)).
det_control('$else'(_,_,_)).

#if SAME_NUMBER_SOLUTIONS
diff_sol :- fail.
#else
diff_sol.
#endif

% Single step of simplification:
% Note how standard Prolog semantics is kept through the utilities
% diff_sol, deterministic, no_side_effects, no_bind, succeeds, fails, errs.
simp_one(not(not(G)), G, _).
simp_one(not(A=B), A\=B, logical).
simp_one( \+(A=B), A\=B, logical).
simp_one(not(G), NG, _) :- opposite(G, NG).
simp_one( \+(G), NG, _) :- opposite(G, NG).
simp_one((A;B), A, prolog) :- A==B, diff_sol, no_side_effects(A).
simp_one((A;B), A, logical) :- A==B.
simp_one((A,B), A, prolog) :- A==B, deterministic(A), no_side_effects(A).
simp_one((A,B), A, prolog) :- A==B, diff_sol, no_side_effects(A).
simp_one((A,B), A, logical) :- A==B.
simp_one((true,A), A, _).
simp_one((A,true), A, _).
simp_one((true;A), true, prolog) :- diff_sol, no_side_effects(A), no_bind(A).
simp_one((true;_), true, logical).
simp_one((A;true), true, prolog) :- diff_sol, no_side_effects(A), no_bind(A).
simp_one((_;true), true, logical).
simp_one((A,fail), fail, prolog) :- no_side_effects(A).
simp_one((_,fail), fail, logical).
simp_one((fail,_), fail, _).
simp_one((fail;A), A, _).
simp_one((A;fail), A, _).
simp_one(('$cut_shallow'(X),B;_), ('$cut_shallow'(X),B), prolog).
simp_one(   ('$cut_deep'(X),B;_),    ('$cut_deep'(X),B), prolog).
simp_one(('$cut_shallow'(X);_), ('$cut_shallow'(X)), prolog).
simp_one(   ('$cut_deep'(X);_),    ('$cut_deep'(X)), prolog).
% Must never confuse implies with prolog_implies for this to be correct:
simp_one('$cut_shallow'(_), true, logical).
simp_one(   '$cut_deep'(_), true, logical).
simp_one((true -> A;_), A, _).
simp_one((fail -> _;B), B, _).
simp_one((A -> true;_),  A, prolog) :- deterministic(A), succeeds(A).
simp_one((A -> true;_),  A, logical) :- succeeds(A).
simp_one((A -> fail;_), fail, prolog) :- no_side_effects(A), succeeds(A).
simp_one((A -> fail;_), fail, logical) :- succeeds(A).
simp_one((A -> _;B), B, prolog) :- no_side_effects(A), fails(A).
simp_one((A -> _;B), B, logical) :- fails(A).
simp_one(not((A;B)), (not(A),not(B)), _).
simp_one(Goal, fail, prolog) :- fails(Goal), no_side_effects(Goal).
simp_one(Goal, fail, logical) :- fails(Goal).
simp_one(A, true, prolog) :- diff_sol,succeeds(A),no_side_effects(A),no_bind(A).
simp_one(A, true, logical) :- succeeds(A).
simp_one(A, true, prolog) :- deterministic(A), succeeds(A), no_bind(A).
simp_one(A, true, logical) :- succeeds(A).
simp_one(deref(X), true, _) :- nonvar(X).
simp_one('$case'(_,_,true), true, _).
simp_one('$case'(_,_,fail), fail, _).
simp_one('$test'(_,_,_,_,fail), fail, _).
simp_one(A==Atm, '$name_arity'(A,Atm,0), prolog) :- var(A), atomic(Atm).
simp_one(Atm==A, '$name_arity'(A,Atm,0), prolog) :- var(A), atomic(Atm).
simp_one(functor(A,Na,Ar),  (A=Na), prolog) :- atomic(Na), integer(Ar), Ar=:=0.
simp_one(functor(A,Na,Ar), (A=Str), prolog) :- atom(Na), integer(Ar), Ar>=0,
#ifdef FUNCTOR_LIMIT
        Ar=<FUNCTOR_LIMIT, !,
#else
        compile_option(functor_limit(N)), Ar=<N, !,
#endif
        functor(Str, Na, Ar).
simp_one(T1, T2, _) :- bitmap_simplify(T1, T2).
simp_one(A=B, true, _) :- A==B.
simp_one(G, G, _). % Need an 'else' notation for default case.

% Incorrect or ambiguous transformations:
% simp_one( \+((A;B)), (\+(A), \+(B))) :- Only if it gets simpler.
% Only true for the last choice:
% simp_one((true -> A), A).
% Not true; -> removes other choices:
% simp_one((A -> B), (A,B)) :- deterministic(A).
% Is 'true' instead of 'fail' for a purely logical implication:
% simp_one((A -> _), fail) :- fails(A).
% simp_one((not(A),not(B)), not((A;B))).

% Succeeds if the Prolog formula fails at run-time:
fails(fail).
fails((A,_)) :- fails(A).
fails((A,B)) :- no_side_effects(A), fails(B).
fails((A;B)) :- fails(A), fails(B).
fails(Test) :- 
	encode_test(Test, F1, _, A),
	type_flags(A, F2, _),
	0 is F1/\F2,
	\+errs(Test).
fails(Rel) :-
	encode_relop(Rel, A, Ord, B),
	negate_relop(Ord, OppOrd),
	test_relop(A, OppOrd, B),
	\+errs(Rel).

% Succeeds if the predicate succeeds at run-time:
% Assumes NO bindings done by the tests.
succeeds(true).
succeeds((A,B)) :- succeeds(A), succeeds(B).
succeeds((A;_)) :- succeeds(A).
succeeds((_;B)) :- succeeds(B).
succeeds(functor(F,N,A)) :-
	nonvar(F), nonvar(N), nonvar(A),
	\+errs(functor(F,N,A)), functor(F,N,A).
succeeds('$name_arity'(F,N,A)) :-
	nonvar(F), nonvar(N), nonvar(A),
	\+errs(functor(F,N,A)), functor(F,N,A).
succeeds(nonvar(A))      :- nonvar(A).
succeeds(ground(A))      :- ground(A).
succeeds(atom(A))        :- atom(A).
succeeds(nil(A))         :- nil(A).
succeeds(integer(A))     :- integer(A).
succeeds(negative(A))    :- negative(A).
succeeds(nonnegative(A)) :- nonnegative(A).
succeeds(float(A))       :- float(A).
succeeds(number(A))      :- number(A).
succeeds(atomic(A))      :- atomic(A).
succeeds(list(A))        :- list(A).
succeeds(cons(A))        :- cons(A).
succeeds(structure(A))   :- structure(A).
succeeds(compound(A))    :- compound(A).
succeeds(simple(A))      :- nonvar(A), simple(A).
succeeds(Rel)            :-
	encode_relop(Rel, A, Ord, B),
	test_relop(A, Ord, B),
	\+errs(Rel).

% Succeeds if the Prolog formula could give an error at run-time:
errs(Test) :-
	encode_relop(Test, A, _, B, arith),
	( atom(A) ; atom(B) ; compound(A) ; compound(B) ).
errs(functor(_,_,X)) :- ( atom(X) ; compound(X) ).
errs(arg(X,_,_)) :- ( atom(X) ; compound(X) ).

opposite(X, Y) :- opp(X, Y), !.
opposite(X, Y) :- opp(Y, X), !.
opposite(X, Y) :- exact_bitmap(X), not_test(X, Y).

% If adding any tests that bind here then must change simp_one:
opp(true, fail).
opp(A<B, A>=B).
opp(A>B, A=<B).
opp(A=:=B, A=\=B).
opp(A@<B, A@>=B).
opp(A@>B, A@=<B).
opp(A==B, A\==B).
opp(var(A), nonvar(A)).

% Succeeds if the formula has no side-effects and has no cut:
% (Only for combinations of tests now, later for user-def preds
%  when flow analysis determines it.)
no_side_effects(true) :- !.
no_side_effects(fail) :- !.
no_side_effects((A,B)) :- !, no_side_effects(A), no_side_effects(B).
no_side_effects((A;B)) :- !, no_side_effects(A), no_side_effects(B).
no_side_effects(A) :- test(A).

% Succeeds if the formula is deterministic, i.e. it has zero or one
% solutions, no more:
% (Only for combinations of tests now, later for user-def preds
%  when flow analysis determines it.)
deterministic(true) :- !.
deterministic(fail) :- !.
deterministic((A,B)) :- !, deterministic(A), deterministic(B).
deterministic(A) :- test(A).

% Succeeds if the formula does not bind any variables:
no_bind(true) :- !.
no_bind(fail) :- !.
no_bind((A,B)) :- !, no_bind(A), no_bind(B).
no_bind((A;B)) :- !, no_bind(A), no_bind(B).
no_bind(A) :- \+binds(A).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Mode formula abstract data type:
% (See also the conjunction handling routines in utility.pl)

% *** Add a goal to the mode formula:
% Attempts to keep size of mode formulas small.
% Nonmonotonic reasoning: Removes var(X) if the added goal implies nonvar(X).
% (Somewhat defaulty.  Let's see if the compiler can handle this too!)
% Note: if the goal being added is independent of the goals existing in the
% mode formula, then use combine_formula(G, InF, OutF) instead.  It is faster
% and it will not change the existing formula.
% Improvements for later:
% - When traversing a conjunction to be added, SoFar should be updated
%   if it exists.
% - updating with a mixture of var and uninit needs looking at.
update_formula(G, InF, OutF) --> {update_formula(G, InF, OutF)}.

% Generic update_formula:
% (Flag is connected with aliasing; see split_formula)
% For later: Also convert a test to bitmap representation if possible
% update_formula(G, InF, OutF) :-
% 	exact_bitmap(G), !,
% 	bitmap_test(G, GB),
% 	xupdate_formula(GB, InF, yes, _, OutF).
update_formula(G, InF, OutF) :-
	xupdate_formula(G, prolog, InF, yes, _, OutF).

logical_update_formula(G, InF, OutF) :-
	xupdate_formula(G, logical, InF, yes, _, OutF).

% If SoFar is passed too:
update_formula(G, SoFar, InF, OutF) :-
	xupdate_formula(G, prolog, InF, _, SoFar, OutF).

xupdate_formula(fail, _, _, _, _, fail) :- !.
xupdate_formula(_, _, fail, _, _, fail) :- !.
xupdate_formula(G, _, true, _, _, G) :- !.
xupdate_formula(true, _, G, _, _, G) :- !.
xupdate_formula(var(X), _, InF, _, _, fail) :- implies(InF, nonvar(X)), !.
xupdate_formula(var(X), _, InF, _, _, (var(X),InF)) :- !.
xupdate_formula(G, _, InF, _, _, InF) :- memberv_conj(G, InF), !.
xupdate_formula(deref(X), _, InF, _, _, InF) :- memberv_conj(rderef(X), InF), !.
xupdate_formula(deref(X), _, InF, _, _, (deref(X),InF)) :- !.
xupdate_formula(rderef(X), _, InF, _, _, (rderef(X),MidF)) :- !,
	remove_formula(deref(X), InF, MidF).
xupdate_formula((A,B), T, InF, Fl, _, OutF) :-
	nonvar(Fl), !,
	xupdate_formula(A, T, InF, Fl, _, MidF),
	xupdate_formula(B, T, MidF, Fl, _, OutF).
xupdate_formula((A,B), T, InF, Fl, SF, OutF) :-
	var(Fl), !,
	xupdate_formula(A, T, InF, _, SF, MidF),
	xupdate_formula(B, T, MidF, _, SF, OutF).
xupdate_formula(float(X), _, InF, _, _, OutF) :- !,
	i2f_formula(InF, X, MidF),
	(implies(MidF, float(X)) ->
	  OutF=MidF
	; OutF=(float(X),MidF)
	).
xupdate_formula(G, T, InF, Flag, SoFar, OutF) :-
	( T=logical ->
	  ( mutex(G, InF, after) ->
	    OutF=fail
	  ; (bitmap_combine(G, InF, OutF) -> true ; OutF=(G,InF))
	  )
	; T=prolog ->
	  ( var(Flag) -> extended_bindset(G, InF, SoFar, Bs)
	  ; nonvar(Flag) -> extended_bindset(G, InF, Bs)
	  ),
	  ( Bs=[] ->
	    ( mutex(G, InF, left, prolog) ->
	      OutF=fail
	    ; (bitmap_combine(G, InF, OutF) -> true ; OutF=(G,InF))
	    )
	  ; cons(Bs) ->
	    split_formula(Flag, SoFar, Bs, InF, SplitF, RestF),
	    remove_vars(SplitF, MidF),
	    ( mutex(G, MidF, left, prolog) ->
	      OutF=fail
	    ; combine_formula((G,MidF), RestF, OutF)
	    )
	  ; Bs=all ->
	    remove_vars(InF, MidF),
	    ( mutex(G, MidF, left, prolog) ->
	      OutF=fail
	    ; OutF=(G,MidF)
	    )
	  )
	).

% *** What happens to a formula when execution steps over a goal:
% For example, stepping over a user-defined predicate usually
% removes all var and most deref types.  Stepping over a goal that
% does not bind variables does nothing to the type formula.
% Note that the goal G itself is *not* added to the formula.
step_formula(G, SoFar, InF, OutF) :-
	extended_bindset(G, InF, SoFar, Bs),
	( Bs=[] ->
	  OutF=InF
	; cons(Bs) ->
	  split_formula(_Flag, SoFar, Bs, InF, SplitF, RestF),
	  remove_vars(SplitF, MidF),
	  combine_formula(MidF, RestF, OutF)
	; Bs=all ->
	  remove_vars(InF, OutF)
	).


% *** Handling of variable binding and aliasing:
% Because of possible aliasing, must remove ALL var(X) goals when variables
% are bound.  The design of split_formula, below, reduces the severity of
% this operation somewhat.
% In the future, anti-aliasing information from flow analysis can reduce
% the severity of this operation even more.

% Remove all var(X) goals and some deref(X) goals from a formula.
% 1. Rderef(X) is removed only if it's not known that X is ground.
% 2. Deref(X) is removed only if it's not known that X is nonvariable.
% 3. Rderef(X) is changed to deref(X) if X is known nonvar & not known ground.
% 4. Uninit modes are NOT affected by aliasing.  They are guaranteed not to be
%    aliased to anything.
remove_vars(InF, OutF) :-
	remove_all_vars(InF, MidF),
	notnonvar_ground_formula(InF, NotNV, NotGnd),
	remove_all_derefs(MidF, MidF2, NotNV, NotGnd),
	squeeze_conj(MidF2, OutF), !.

remove_all_vars((A,B), (RA,RB)) :- !,
	remove_all_vars(A, RA),
	remove_all_vars(B, RB).
remove_all_vars(VDisj, true) :- var_in_disj(VDisj), !.
remove_all_vars(Goal, Goal).

var_in_disj(var(V)) :- var(V), !.
var_in_disj(simple(V)) :- var(V), !.
var_in_disj((var(V);_)) :- var(V), !.
var_in_disj((simple(V);_)) :- var(V), !.
var_in_disj((_;Disj)) :- var_in_disj(Disj), !.

remove_all_derefs((A,B), (RA,RB), NNV, NGnd) :- !,
	remove_all_derefs(A, RA, NNV, NGnd),
	remove_all_derefs(B, RB, NNV, NGnd).
remove_all_derefs( deref(V), true,  NNV,    _) :- var(V), inv(V, NNV), !.
remove_all_derefs(rderef(V), Goal,  NNV, NGnd) :- var(V), inv(V, NGnd), !,
	( inv(V, NNV) -> Goal=true ; Goal=deref(V) ).
remove_all_derefs(     Goal, Goal,    _,    _).

% *** Remove a goal from a mode formula:
remove_formula(U, InF, OutF) :-
	an_uninit_mode(U, Type, X), !,
	remove_uninit(Type, [X], InF, OutF).
remove_formula(T, InF, OutF) :-
	pred_exists(T, InF), !,
	remove_form(T, InF, MidF),
	flat_conj(MidF, OutF).
remove_formula(_T, InF, InF).

remove_form(T, (A,B), (RA,RB)) :- !,remove_form(T, A, RA),remove_form(T, B, RB).
remove_form(T,     U,    true) :- T==U, !.
remove_form(_T,    U,       U) :- !.

% *** Split all goals containing X from a mode formula:
split_from_formula(X, (A,B), (RA,RB), (SA,SB)) :- !,
	split_from_formula(X, A, RA, SA),
	split_from_formula(X, B, RB, SB).
split_from_formula(X, G, true,    G) :- varbag(G, Bag), memberv(X, Bag), !.
split_from_formula(_, G,    G, true) :- !.

% *** Succeeds if predicate T exists in a formula:
pred_exists(T, (A,_)) :- pred_exists(T, A), !.
pred_exists(T, (_,B)) :- pred_exists(T, B), !.
pred_exists(T, U) :- T==U, !.

% *** Combine two mode formulas:
% See the definition of unionv_conj:
combine_formula(F1, F2, OutF) :- unionv_conj(F1, F2, OutF).
% combine_formula(F1, F2, OutF) :- simplify((F1,F2), F), flat_conj(F, OutF).

% *** Intersecting two mode formulas:
% Note: this routine does not know that uninit modes have different forms.
intersect_formula(F1, F2, OutF) :- intersect_formula(F1, F2, OutF, true).

intersect_formula((C1,C2), Conj) --> !,
        intersect_formula(C1, Conj),
        intersect_formula(C2, Conj).
intersect_formula(A, Conj) --> {memberv_conj(A, Conj)}, !, co(A).
intersect_formula(_A, _Conj) --> [].

% *** Intersect a list of formulas:
intersect_formula_list([F], F) :- !.
intersect_formula_list([F1|Fs], F) :- cons(Fs), !,
        intersect_formula_list(Fs, F2),
        intersect_formula(F1, F2, F).

% *** Union of two mode formulas:
union_formula(F1, F2, OutF) :- unionv_conj(F1, F2, OutF).

% *** Split the deref(X) and rderef(X) modes from a formula:
split_deref(    (A,B),   (AD,BD)) :- !, split_deref(A, AD), split_deref(B, BD).
split_deref( deref(X),  deref(X)) :- !.
split_deref(rderef(X), rderef(X)) :- !.
split_deref(       _G,      true).

split_deref(    (A,B),   (AD,BD), (AG,BG)) :- !,
	split_deref(A, AD, AG),
	split_deref(B, BD, BG).
split_deref( deref(X),  deref(X), true) :- !.
split_deref(rderef(X), rderef(X), true) :- !.
split_deref(        G,      true,    G).

% *** Trim the mode formula according to a term: (NEEDS A FIX)
% Remove all modes which do not have at least one variable in common
% with a given term.  Exception: keep 'fail' if it's there.
% This should trim the required & before modes too, or else it should be
% done elsewhere, when those modes are stored in the database.
% For correctness, must keep only those uninits that are in the head
% and remove all others:
trim_mode((H:-F), (H:-NF)) :- keep_uninit(H, F, NF).
% This version is far too strong; it removes useful modes!
% trim_mode((H:-M), (H:-TM)) :- split_formula(yes, _, H, M, TM, _).

% *** Split a mode formula into two parts: One which contains all predicates
% relevant to the variables in Term, and the rest.
% Need to follow unification terms, hence the 'vars_in_unify' predicate
% and its implementation through graph closure.  The important variables
% are those which have been initialized (in SF) AND are related textually
% (through unification terms).

% Something like this for later?
% split_formula_goal(Flag, SoFar, Goal, InF, OutF, RestF) :-
% 	varset(Goal, Vars),
% 	ground_set(InF, Gnd),
% 	uninit_set((ReqF,InF), Uni),
% 	diffv(Vars, Gnd, VG),
% 	diffv(VG, Uni, VGU),
% 	split_formula(Flag, SoFar, VGU, InF, OutF, RestF).

split_formula(SoFar, Term, InF, OutF, RestF) :-
	split_formula(_, SoFar, Term, InF, OutF, RestF).

split_formula(Flag, SoFar, Term, InF, OutF, RestF) :-
	% varset(Term, Vars),
	% intersectv(Vars, SoFar, AVars),
	% vars_in_unify(AVars, InF, RelVars),
	vars_in_unify(Term, InF, RelVars),
#if DEBUG_COMPILER
	stats(x,data(Flag,Term)),
#endif
	( var(Flag) ->
	  uninit_set(InF, Uni),
	  diffv(SoFar, Uni, AliVars),
	  aliasing_flag(AliVars, RelVars, Flag)
	; true
	),
	notnonvar_ground_formula(InF, NotNV, NotGnd),
#if DEBUG_COMPILER
	stats(x,data(notnv(NotNV),notgnd(NotGnd))),
#endif
	split_form_vars(Flag, NotNV, NotGnd, RelVars, InF, F1, SF1),
#if DEBUG_COMPILER
	stats(x,data(f1(F1),sf1(SF1))),
#endif
	logical_simplify(F1, F2),
#if DEBUG_COMPILER
	stats(x,data(f2(F2))),
#endif
	flat_conj(F2, F3),
#if DEBUG_COMPILER
	stats(x,data(f3(F3))),
#endif
	squeeze_conj(F3, OutF),
#if DEBUG_COMPILER
	stats(x,6),
#endif
	flat_conj(SF1, RestF),
#if DEBUG_COMPILER
	stats(x,7),
#endif
	!.

split_form_vars(Flag, NN, NG, RelVars, (A1,A2), (B1,B2), (C1,C2)) :- !,
	split_form_vars(Flag, NN, NG, RelVars, A1, B1, C1),
	split_form_vars(Flag, NN, NG, RelVars, A2, B2, C2).
split_form_vars(Flag, NN, NG, RelVars, A, B, C) :-
	split_one(Flag, NN, NG, RelVars, A, B, C).

% Single-goal split:
% - Var(X) is only relevant if there is possible aliasing.
% - Rderef(X) is relevant if X is not implied to be ground.
% - Deref(X) is relevant if X is not implied to be nonvar.
%   If X is implied to be nonvar, then if it's dereferenced
%   it stays that way, so it doesn't have to be split off.
%   It is split off anyway, so that its truth will be known for
%   both output formulas.  This is useful in the use of split_formula
%   in flatten.
% - Else if a goal has no variables in common with Vs,
%   then it is not relevant (which is true independent of aliasing).
split_one(_,    _,  _,  _,      true,      true, true) :- !.
split_one(_,    _,  _,  _,      fail,      fail, true) :- !.
split_one(yes,  _,  _,  _,    var(X),    var(X), true) :- !.
split_one(yes, NN,  _,  _,  deref(X),  deref(X), true) :- inv(X, NN), !.
split_one(yes,  _,  _,  _,  deref(X),  deref(X), deref(X)) :- !.
split_one(yes,  _, NG,  _, rderef(X), rderef(X), true) :- inv(X, NG), !.
split_one(yes,  _,  _,  _, rderef(X), rderef(X), rderef(X)) :- !.
split_one(_,    _,  _, Vs,         A,      true,    A) :-
	varset(A, VA), disjointv(VA, Vs), !.
split_one(_,    _,  _,  _,         A,         A, true).

% Get set of all vars NOT implied nonvar:
notnonvar_formula(Form, Vars) :-
	varset(Form, VS),
	nonvar_set(Form, NVSet),
	diffv(VS, NVSet, Vars).

% Get set of all vars NOT implied nonvar & NOT implied ground:
notnonvar_ground_formula(Form, NotNV, NotGnd) :-
	varset(Form, VS),
	nonvar_set(Form, NV),
	ground_set(Form, Gnd),
	diffv(VS, NV, NotNV),
	diffv(VS, Gnd, NotGnd).

% Get all X in a formula that are implied to be nonvar:
% nonvar_formula((A,B)) --> !, nonvar_formula(A), nonvar_formula(B).
% nonvar_formula(Goal) -->{test_varbag(Goal,TV)},!,implies_nonvar_list(TV,Goal).
% nonvar_formula(Goal) --> [].

% implies_nonvar_list([], Goal) --> !.
% implies_nonvar_list([X|TV], Goal) --> {implies(Goal, nonvar(X))}, !, [X],
% 	implies_nonvar_list(TV, Goal).
% implies_nonvar_list([_|TV], Goal) --> implies_nonvar_list(TV, Goal).

% Aliasing flag: 
% Aliasing is possible if VarsInitSoFar and RelevantVars have at least
% one variable in common.
% aliasing_flag(SoFar, Rel, F) :- intersectv(SoFar, Rel, X), cons(X), !, F=yes.
aliasing_flag(AliVars, Rel, F) :- disjointv(AliVars, Rel), !, F=no.
aliasing_flag(_AliVars, _Rel, yes).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Utilities for uninitialized variables:

% Define the notation for uninitialized variables:
an_uninit_mode(U) :- an_uninit_mode(U, _, _).

an_uninit_mode(uninit(V),     mem, V).
an_uninit_mode(uninit_reg(V), reg, V).
an_uninit_mode(uninit(T,V),     T, V) :- mem_reg(T).
an_uninit_mode(uninit(T,V,_),   T, V) :- mem_reg(T).

mem_reg(mem).
mem_reg(reg).
mem_reg(either).

% *** Split a formula into uninit modes & others:
split_uninit((A,B), (AU,BU), (AI,BI)) :- !,
	split_uninit(A, AU, AI),
	split_uninit(B, BU, BI).
split_uninit(G, G, true) :- an_uninit_mode(G), !.
split_uninit(G, true, G).

% *** Split a formula into uninit & deref modes & others:
% Uninit & deref are require modes for external mode input.
split_uninit_deref((A,B), (AU,BU), (AI,BI)) :- !,
	split_uninit_deref(A, AU, AI),
	split_uninit_deref(B, BU, BI).
split_uninit_deref(deref(X), deref(X), true) :- !.
split_uninit_deref(       G,        G, true) :- an_uninit_mode(G), !.
split_uninit_deref(       G,     true,    G).

% *** Split a formula into var + uninit modes, and others:
split_unbound((A,B), (AV,BV), (AO,BO)) :- !,
	split_unbound(A, AV, AO),
	split_unbound(B, BV, BO).
split_unbound(var(X), var(X), true) :- !.
split_unbound(     G,      G, true) :- an_uninit_mode(G), !.
split_unbound(     G,   true,    G).

% *** Gather uninitialized variables from a conjunction:
uninit_set(Conj, Set) :- uninit_bag(Conj, Bag), sort(Bag, Set).
uninit_bag(Conj, Bag) :- uninit_bag(Conj, Bag, []).

uninit_set_type(T, Conj, Set) :- uninit_bag_type(T, Conj, Bag), sort(Bag, Set).
uninit_bag_type(T, Conj, Bag) :- uninit_bag_type(T, Conj, Bag, []).

uninit_bag((A,B)) --> !, uninit_bag(A), uninit_bag(B).
uninit_bag(G) --> {an_uninit_mode(G, _, V)}, !, [V].
uninit_bag(_G) --> [].
 
uninit_bag_type(T, (A,B)) --> !, uninit_bag_type(T, A), uninit_bag_type(T, B).
uninit_bag_type(T, G) --> {an_uninit_mode(G, T, V)}, !, [V].
uninit_bag_type(_T, _G) --> [].

% *** Gather unbound variables from a conjunction:
unbound_set(Conj, Set) :- unbound_bag(Conj, Bag), sort(Bag, Set).
unbound_bag(Conj, Bag) :- unbound_bag(Conj, Bag, []).

unbound_bag((A,B)) --> !, unbound_bag(A), unbound_bag(B).
unbound_bag(var(V)) --> !, [V].
unbound_bag(G) --> {an_uninit_mode(G, _, V)}, !, [V].
unbound_bag(_G) --> [].
 
% *** Remove those uninitialized variables from a formula that are in
% the set Init (i.e. those that have been initialized):
remove_uninit(Init, InF, OutF) :-
	remove_uninit(Init, InF, MidF, true),
	flat_conj(MidF, OutF).

remove_uninit(Init, (A,B)) --> !,
        remove_uninit(Init, A),
        remove_uninit(Init, B).
remove_uninit(Init, G) -->
	{an_uninit_mode(G, _, V)}, 
        {var(V), memberv(V, Init)}, !.
remove_uninit(_Init, G) -->
        co(G).

% Same as above, of a given type only:
remove_uninit(Type, Init, InF, OutF) :-
	remove_uninit(Type, Init, InF, MidF, true),
	flat_conj(MidF, OutF).

remove_uninit(Type, Init, (A,B)) --> !,
        remove_uninit(Type, Init, A),
        remove_uninit(Type, Init, B).
remove_uninit(Type, Init, G) -->
	{an_uninit_mode(G, Type, V), memberv(V, Init)}, !.
remove_uninit(_Type, _Init, G) -->
        co(G).

% *** Keep only the uninitialized variables from a formula
% that are in the term, i.e. remove the ones that are not
% relevant to the term.
keep_uninit(Term, InF, OutF) :-
	varbag(Term, Vars),
	keep_uninit(Vars, InF, MidF, true),
	squeeze_conj(MidF, OutF).

keep_uninit(Vars, (A,B)) --> !,
        keep_uninit(Vars, A),
        keep_uninit(Vars, B).
keep_uninit(Vars, G) -->
	{an_uninit_mode(G, _, V)}, 
        {var(V), \+memberv(V, Vars)}, !.
keep_uninit(_Vars, G) -->
	co(G).

% *** Remove all uninitialized variables from a formula:
remove_all_uninit(InF, OutF) :-
        uninit_set(InF, UnVars),
        remove_uninit(UnVars, InF, OutF).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% *** Determine all variables that may be bound to a nonvariable by the
% predicate, given a mode formula.  This version knows about possible aliasing,
% and will return 'all' instead of a set if other variables in the clause may
% be aliased to the bound variables in the goal.  This version also handles
% special cases of unify goals.
extended_bindset( X=Y, InF, SF, Set) :-
	uninit_set(InF, Uni),
	e_bindset(X, Y, Uni, SF, Set), !.
extended_bindset(Goal, InF, SF, Set) :-
	bindset(Goal, B),
	grounds_in_form(InF, Gnd), diffv(B, Gnd, Set),
	disjointv(Set, SF), !.
extended_bindset(_Goal, _InF, _SF, all).

% *** Weaker version when SF set is not available:
extended_bindset( X=Y, InF, Set) :-
	uninit_set(InF, Uni),
	e_bindset(X, Y, Uni, Set), !.
extended_bindset(Goal, InF, Set) :-
	bindset(Goal, B),
	grounds_in_form(InF, Gnd), diffv(B, Gnd, Set),
	Set=[], !.
extended_bindset(_Goal, _InF, all).

e_bindset(X, Y, U, SF, BS) :- is_new(X, U, SF), is_new(Y, U, SF), !, BS=[].
e_bindset(X, _Y, U, SF, BS) :- is_new(X, U, SF), !, BS=[X].
e_bindset(_X, Y, U, SF, BS) :- is_new(Y, U, SF), !, BS=[Y].

e_bindset(X, Y, U, BS) :- inv(X, U), inv(Y, U), !, BS=[].
e_bindset(X, _Y, U, BS) :- inv(X, U), !, BS=[X].
e_bindset(_X, Y, U, BS) :- inv(Y, U), !, BS=[Y].

% Succeeds if variable is unbound & unaliased:
is_new(X,   _, SF) :- var(X), \+inv(X, SF), !.
is_new(X, Uni,  _) :- inv(X, Uni), !.

% *** Determine all variables in a predicate that may be bound to a nonvariable
% by the predicate, given a mode formula.
% This only returns the variables in the goal that may be bound.  It does not
% know about other variables (that may be aliased to the goal's variables),
% that may also be bound.
% It uses the predicate bindbag(Goal, Bag) defined in tables.pl.
bindset( X=Y, InF, BS) :- uninit_set(InF, U),
	(inv(X, U), !, BS=[X] ; inv(Y, U), !, BS=[Y]).
bindset(Goal, InF, BS) :-
	bindset(Goal, B), nonvar_set(InF, NV), diffv(B, NV, BS).

bindbag(Goal, InF, BBag) :- bindset(Goal, InF, BBag).

% *** A more discriminating bindset that also uses the set of existing
% variables: Returns those variables in the goal that are not known not to be
% bound to a nonvariable.  Does not return any variables which are either not
% bound or remain unbound (i.e. being bound to another unbound variable is ok).
%bindset( X=_Y,   _, SF, BS) :- var(X), \+inv(X, SF), !, BS=[X].
%bindset( _X=Y,   _, SF, BS) :- var(Y), \+inv(Y, SF), !, BS=[Y].
%bindset(Goal, InF,  _, BS) :- bindset(Goal, InF, BS).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
