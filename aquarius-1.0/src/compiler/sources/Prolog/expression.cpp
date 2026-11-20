/*
 * compiler/sources/Prolog/expression.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Compiling arithmetic expressions into basic arithmetic:

% Top level goal (X is Expr):
top_expr(Expr, X) --> {arith_eval(Expr, EExpr)}, xtop_expr(EExpr, X).

% Used for an expression in an argument:
expr(Expr, S)     --> {arith_eval(Expr, EExpr)}, xexpr(EExpr, S).

% Top level goal:
xtop_expr(Expr, X) --> {number(Expr)},   !, co((X = Expr)).
xtop_expr(Expr, X) --> {var(Expr)},      !, co((X is Expr)).
xtop_expr(Expr, X) --> {atom(Expr)},     !, co((X is Expr)).
xtop_expr(Expr, X) --> {compound(Expr)}, !, xexpr(Expr, X).

% Convert arithmetic expression into primitive operations:
xexpr(IExpr, IExpr) --> {var(IExpr)}, !.
xexpr(IExpr, IExpr) --> {number(IExpr)}, !.
xexpr([IExpr], OExpr) --> !, xexpr(IExpr, OExpr).
xexpr(IExpr, OExpr) -->
	{arith_operation(IExpr, Es, Ss, OExpr, Pred, Link)}, !,
	xexpr_list(Es, Ss), insert(Pred, Link).
xexpr(IExpr, OExpr) --> co((OExpr is IExpr)).

xexpr_list([], []) --> [].
xexpr_list([E|Es], [S|Ss]) --> xexpr(E, S), xexpr_list(Es, Ss).

arith_operation(      E1+E2, [E1,E2], [S1,S2], D) --> co('$add'(S1,S2,D)).
arith_operation(      E1-E2, [E1,E2], [S1,S2], D) --> co('$sub'(S1,S2,D)).
arith_operation(      E1*E2, [E1,E2], [S1,S2], D) --> co('$mul'(S1,S2,D)).
arith_operation(      E1/E2, [E1,E2], [S1,S2], D) --> co('$fdiv'(S1,S2,D)).
arith_operation(     E1//E2, [E1,E2], [S1,S2], D) --> co('$idiv'(S1,S2,D)).
arith_operation((E1 mod E2), [E1,E2], [S1,S2], D) --> co('$mod'(S1,S2,D)).
arith_operation( (E1 /\ E2), [E1,E2], [S1,S2], D) --> co('$and'(S1,S2,D)).
arith_operation((E1 and E2), [E1,E2], [S1,S2], D) --> co('$and'(S1,S2,D)).
arith_operation( (E1 \/ E2), [E1,E2], [S1,S2], D) --> co( '$or'(S1,S2,D)).
arith_operation( (E1 or E2), [E1,E2], [S1,S2], D) --> co( '$or'(S1,S2,D)).
arith_operation((E1 xor E2), [E1,E2], [S1,S2], D) --> co('$xor'(S1,S2,D)).
arith_operation(      -(E1),    [E1],    [S1], D) --> co( '$sub'(0,S1,D)).
arith_operation(      \(E1),    [E1],    [S1], D) --> co(   '$not'(S1,D)).
arith_operation(  float(E1),    [E1],    [S1], D) --> co('$if2f'(S1,D)).
arith_operation(integer(E1),    [E1],    [S1], D) --> co('$if2i'(S1,D)).
arith_operation( (E1 << E2), [E1,E2], [S1,S2], D) --> !,
	co('$sll'(S1,S2,D)).
arith_operation( (E1 >> E2), [E1,E2], [S1,S2], D) --> !,
	co('$sra'(S1,S2,D)).

% Evaluate as much of an arithmetic expression as possible at compile-time:
% This routine is fairly naive (it does not take commutativity and
% associativity into account), but it is better than nothing.
arith_eval(Expr, Expr) :- var(Expr), !.
arith_eval(Expr,  Res) :- nonvar(Expr), !,
	functor(Expr, Op, Arity),
	functor(EExpr, Op, Arity),
	eval_args(1, Arity, Expr, EExpr),
	arith_one(EExpr, Res).

eval_args(I, N, _, _) :- I>N, !.
eval_args(I, N, Expr, EExpr) :- I=<N, !,
	arg(I, Expr, E),
	arg(I, EExpr, EE),
	arith_eval(E, EE),
	I1 is I+1,
	eval_args(I1, N, Expr, EExpr).

arith_one(Op, Res) :- arith_one_tab(Op, Res), !.
arith_one(Op, Op).

% For now, we'll ignore the float option.  If they use floats, it will be
% caught later.
arith_one_tab(       [A], A).
#if FLOAT
arith_one_tab(  float(A), A) :- float(A).
arith_one_tab(  float(A), R) :- integer(A), R is float(A).
arith_one_tab(integer(A), R) :- float(A), R is integer(A).
#endif
arith_one_tab(integer(A), A) :- integer(A).
arith_one_tab(       A+B, R) :- number(A), number(B), R is A+B.
arith_one_tab(       A-B, R) :- number(A), number(B), R is A-B.
arith_one_tab(       A*B, R) :- number(A), number(B), R is A*B.
arith_one_tab(       A/B, R) :- number(A), number(B), R is A/B.
arith_one_tab(      A//B, R) :- integer(A), integer(B), R is A//B.
arith_one_tab( (A mod B), R) :- integer(A), integer(B), R is (A mod B).
arith_one_tab(  (A /\ B), R) :- integer(A), integer(B), R is (A /\ B).
arith_one_tab( (A and B), R) :- integer(A), integer(B), R is (A /\ B).
arith_one_tab(  (A \/ B), R) :- integer(A), integer(B), R is (A \/ B).
arith_one_tab(  (A or B), R) :- integer(A), integer(B), R is (A \/ B).
arith_one_tab( (A xor B), R) :- integer(A), integer(B), xor(A, B, R).
arith_one_tab(      -(A), R) :- integer(A), R is -(A).
arith_one_tab(      \(A), R) :- integer(A), R is \(A).
arith_one_tab(  (A << B), R) :- integer(A), integer(B), R is (A << B).
arith_one_tab(  (A >> B), R) :- integer(A), integer(B), R is (A >> B).

xor(A, B, R) :- R is (A /\ \(B)) \/ (B /\ \(A)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
