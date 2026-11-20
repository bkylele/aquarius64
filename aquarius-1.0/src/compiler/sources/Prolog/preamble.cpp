/*
 * compiler/sources/Prolog/preamble.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Convert a raw list of input Prolog clauses into a list of ptrees ready for
% further compilation.

% This file contains routines for two conversions:
% 1. Bringing together non-contiguous clauses.
% 2. Converting contiguous clauses into ptrees.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Bring together non-contiguous clauses so that they are contiguous.
% This is done while enforcing two constraints:
% 1. Directives stay in front of the predicate they are originally in front of.
% 2. The first predicate remains first.  This is for compatibility with
%    the simulator, which executes the first predicate.
% Also randomizes the order of predicates (except the first).  This ensures
% logarithmic time for the array handling done in the analysis module.

% *** Accumulator declarations:
acc_info( cls, V,   Out,     In, Out=[V|In]).
acc_info(dirs, V,   Out,     In, Out=[V|In]).

pred_info(extract_merge, 3, [dirs,cls]).

% *** Main entry point:
cont_cls(Cls, Cls) :-
	compile_option(contiguous), !.
cont_cls(Cls, CCls) :-
#if DEBUG_COMPILER
	stats(cc,1),
#endif
	keylist_cls(Cls, Keylist),
#if DEBUG_COMPILER
	stats(cc,2),
#endif
	keysort(Keylist, Sort),
#if DEBUG_COMPILER
	stats(cc,3),
#endif
	merge_cls(Sort, CCls),
#if DEBUG_COMPILER
	stats(cc,4),
#endif
	true.

% Convert clauses to keylist suitable for keysort.
% Key is of the form key(R,H,NA) where
% 1. R is the rank:
%    R=1 for directives up to & including the first clause
%        and all clauses with the same name/arity.
%    R=2 for directives & clauses up to & including the last clause
%        except those with the same name/arity as the first clause.
%    R=3 for directives beyond the last clause.
% 2. H is a hash of the name & arity.  This ensures that the predicates are
%    arranged pseudo-randomly, so that array handling has no problems later.
%    *** The hash function is replaced with zero, to keep pred. order. ***
% 3. NA is the name & arity of the next clause in the list.
keylist_cls(Cls, KCls) :-
	extract_directives(Cls, Cls2, D, L),
	first_namearity(Cls2, NA1),
	keylist_cls(Cls2, KCls, D, L, NA1).

first_namearity([Cl|_], N/A) :- !, split(Cl, Head, _), functor(Head, N, A).
first_namearity(_, _).

keylist_cls([], Ks, D, L, _) :-
	(D==L -> Ks=[] ; Ks=[key(3,_,end)-pair(D,L,L1,L1)]).
keylist_cls([Cl|Cls], [K-pair(D,L,[Cl|L1],L1)|KCls], D, L, NA1) :-
	split(Cl, Head, _),
	functor(Head, N, A),
	hash_name(N, A, H),
	(N/A=NA1 -> R=1 ; R=2),
	K = key(R,H,N/A),
	extract_directives(Cls, Cls2, D2, L2),
	keylist_cls(Cls2, KCls, D2, L2, NA1).

hash_name(_, _, 0).
% hash_name(N, A, H) :-
% 	X is A*10,
% 	name(N, NL),
% 	diff_sum(NL, X, Y),
% 	random_step(Y, Z),
% 	random_step(Z, H).

diff_sum([]) --> [].
diff_sum([A]) --> add(A).
diff_sum([A,B|L]) --> add(A), sub(B), diff_sum(L).

merge_cls([], []).
merge_cls(KCls, OutCls) :-
	extract_merge(KCls, _, OutKCls, OutCls, MidCls, MidCls, EndCls),
	merge_cls(OutKCls, EndCls).

extract_merge([], _, []) -->> !.
extract_merge([key(_,_,NA)-pair(D,L,C,L2)|KCls], NA, OutKCls) -->> !,
	insert(D, L):dirs, insert(C, L2):cls,
	extract_merge(KCls, NA, OutKCls).
extract_merge([K-Pair|KCls], _NA, [K-Pair|KCls]) -->> !.

extract_directives([], []) --> [].
extract_directives([D|Cls], Es) --> {directive(D)}, !, [D],
	extract_directives(Cls, Es).
extract_directives([Cl|Cls], [Cl|Cls]) --> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Separate the procedures into lists of clauses and convert to Ptrees:
cls_to_ptrees(Cls, Ptrees) :-
	expand_clauses(Cls, ECls),
	translate_clauses(ECls, TCls),
	cls_to_ptrees_loop(TCls, Ptrees),
	add_modes(Ptrees), !.

cls_to_ptrees_loop(Cls, Ptrees) :-
	(next_name(Cls, C2, NaAr, Ptrees, P2),
	 cls_to_proc(C2, C3, NaAr, P)
	 -> P2=[ptree(NaAr,P,_,[])|P3],
	    cls_to_ptrees_loop(C3, P3)
	  ; Ptrees=Cls
	).

next_name([D|Cls], RestCls, NaAr) --> {directive(D)}, !,
	[D], next_name(Cls, RestCls, NaAr).
next_name([Cl|Cls], [Cl|Cls], N/A) -->
	{split(Cl, Head, _), functor(Head, N, A)}.

% Handle DCG expansion:
expand_clauses([], []).
expand_clauses([C|Cls], [E|ECls]) :-
	expand_term(C, E),
	expand_clauses(Cls, ECls).

% Add modes to the ptrees from the global database:
add_modes([]).
add_modes([D|Ptrees]) :- directive(D), !,
	add_modes(Ptrees).
add_modes([ptree(Na/Ar,_,(Head:-Formula),_)|Ptrees]) :-
	functor(Head, Na, Ar),
	( require(Head,Req), before(Head,Bef),
	  combine_formula(Req, Bef, Formula)
	; Formula=true
	), !,
	add_modes(Ptrees).

% Split one procedure from a list of clauses, and return the remainder:
cls_to_proc([], [], _, []).
cls_to_proc([Cl|Cls], RestCls, NaAr, Proc) :-
	split(Cl, Head, _),
	functor(Head, N, A), NaAr=N/A, !,
	Proc=[Cl|P],
	cls_to_proc(Cls, RestCls, NaAr, P).
cls_to_proc([Cl|Cls], [Cl|Cls], _NaAr, []).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Table of generic translations done before the main compilation:
% Notes:
% 1. This translation must be done after the DCG expansion.
% 2. Macro expansion could be done here.
% 3. This adds a body to ALL clauses so that later uses of split can be
%    removed, which should be done later in a cleanup phase.
% 4. Converts calls G to dynamic predicates to '$ call_dynamic'(G).

translate_clauses([], []).
translate_clauses([D|Cls], [D|TCls]) :- directive(D), !,
	translate_clauses(Cls, TCls).
translate_clauses([C|Cls], [(H:-SB)|TCls]) :-
	split(C, H, B),
	translate(B, TB),
	simplify(TB, SB),
	translate_clauses(Cls, TCls).

% *** The gist of the translation:
% Calling a predicate:
translate(          P, call(P)) :- var(P), !.
translate(       _X^P, TP) :- !, translate(P, TP).
% These two clauses for DCG's:
#if CPROLOG
translate(   c(A,B,C), A=[B|C]) :- !.
#else
translate( 'C'(A,B,C), A=[B|C]) :- !.
#endif
% Arithmetic expressions using is/2:
translate((A is Expr),    Conj) :- number(A), !,
	top_expr(Expr, X, Conj, X=:=A).
translate((A is Expr),    Conj) :- var(A), !,
	top_expr(Expr, X, Conj, X=A).
translate(\+(A is Expr),  Conj) :- number(A), !,
	top_expr(Expr, X, Conj, X=\=A).
% translate(\+(A is Expr),  Conj) :- var(A), !,
	% top_expr(Expr, X, Conj, (integer(A),X=\=A)).
% Built-ins containing arithmetic expressions at compile-time:
translate(     put(E),    Conj) :- !,
	expr(E, NE, Conj, put(NE)).
translate(  ArithTest,    Conj) :-
	arith_test(ArithTest, A, B, Cond), !,
	expr(A, NA, Conj, C2),
	expr(B, NB, C2, NewTest),
	arith_test(NewTest, NA, NB, Cond).
% Can't do this until the inverse transformation is there too:
% translate(ComplexTest,    Test) :- merge_test(ComplexTest, Test), !.
% Don't support expressions in functor and arg:
% translate(functor(A,B,C), Conj) :- !,
% 	expr(C, NC, Conj, functor(A,B,NC)).
% translate( arg(A,B,C),    Conj) :- !,
% 	expr(A, NA, Conj, arg(NA,B,C)).
% Unification:
translate(X=Y,            Conj) :- !, translate_unify(X, Y, Conj).

% *** Control predicates:
translate( (A,B),  (TA,TB)) :- !, translate(A, TA), translate(B, TB).
translate( (A;B),  (TA;TB)) :- !, translate(A, TA), translate(B, TB).
translate((A->B), (TA->TB)) :- !, translate(A, TA), translate(B, TB).
translate(not(A),  not(TA)) :- !, translate(A, TA).
translate( \+(A),   \+(TA)) :- !, translate(A, TA).
translate( false,     fail) :- !.
translate(otherwise,  true) :- !.

% *** Dynamic predicates:
translate(G, '$ call_dynamic'(G)) :- dyn_pred(G), !.

% *** Unravel calls, if requested
translate(G, (Us,UG)) :- unravel(calls), !, unravel_atom(G, Us, UG).

% *** Default:
translate(G, G).


unravel(X) :-
	compile_option(unravel(Y)),
	( X=Y ; member(X,Y) ).

% Unravelling of a general call:
unravel_atom(A, Us, UA) :-
	functor(A, Na, Ar),
	functor(UA, Na, Ar),
	unravel_args(0, Ar, Us, A, UA).

unravel_args(Ar, Ar, true, _, _) :- !.
unravel_args(I, Ar, Us, A, UA) :-
	I1 is I + 1,
	arg(I1, A, Arg),
	( nonvar(Arg), !,
	    translate_unify(V, Arg, U),
	    Us = (U,Us2),
	    arg(I1, UA, V)
	; duparg(I, A, Arg), !,
	    Us = (V=Arg,Us2),
	    arg(I1, UA, V)
	;   Us = Us2,
	    arg(I1, UA, Arg) ),
	unravel_args(I1, Ar, Us2, A, UA).

duparg(0, _, _) :- !, fail.
duparg(I, A, Arg) :-
	arg(I, A, Ai),
	Arg == Ai, !.
duparg(I, A, Arg) :-
	I1 is I - 1,
	duparg(I1, A, Arg).

% *** Unification of two nonvariables:
% Unravel it into a conjunction of unifications of the form X=Y
% where X is a variable.
translate_unify(X, Y, (X=Y)) :- \+ unravel(unify(_)).
translate_unify(X, Y, Conj) :- nonvar(X), nonvar(Y),
	functor(X, Na, Ar), functor(Y, Na, Ar), !,
	translate_unify(X, Y, 1, Ar, Conj).
translate_unify(X, Y, fail) :- nonvar(X), nonvar(Y), !.
translate_unify(X, Y, Conj) :- var(X), !,
	( unravel(unify(full)) ->
	    unravel_atom(Y, Us, UY),
	    Conj = (Us,X=UY)
	;   Conj = (X=Y) ).
translate_unify(X, Y, Conj) :- var(Y), !,
	( unravel(unify(full)) ->
	    unravel_atom(X, Us, UX),
	    Conj = (Us,Y=UX)
	;   Conj = (Y=X) ).

translate_unify(_, _, I, Ar, true) :- I>Ar, !.
translate_unify(X, Y, I, Ar, (C,Conj)) :- I=<Ar, !,
	arg(I, X, Xi),
	arg(I, Y, Yi),
	translate_unify(Xi, Yi, C),
	I1 is I+1,
	translate_unify(X, Y, I1, Ar, Conj).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
