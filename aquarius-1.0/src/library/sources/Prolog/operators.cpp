/*
 * library/sources/Prolog/operators.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"



% op/3

:- entry(op(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
op(Precedence, Type, Ops) :-
	'$ op'(Precedence, Type, Ops, op(Precedence, Type, Ops)).

:- mode('$ op'(A,B,C,D),(deref(A),deref(B),deref(C)),true,true,n).
'$ op'(Precedence, Type, Op, Goal) :-
	var(Op), !,
	'$ handle_error'(500, [], Goal).
'$ op'(Precedence, Type, [Op], Goal) :- !,
	'$ op_1'(Precedence, Type, Op, Goal).
'$ op'(Precedence, Type, [Op|Ops], Goal) :- !,
	'$ op_1'(Precedence, Type, Op, Goal),
	'$ op'(Precedence, Type, Ops, Goal).
'$ op'(Precedence, Type, Op, Goal) :-
	'$ op_1'(Precedence, Type, Op, Goal).

:- mode('$ op_1'(A,B,C,D),(deref(A),deref(B),deref(C)),true,true,n).
'$ op_1'(Precedence, _, _, Goal) :-
	var(Precedence), !,
	'$ handle_error'(500, [], Goal).
'$ op_1'(Precedence, Type, Op, Goal) :-
	nonnegative(Precedence), Precedence =< 1200, !,
	'$ op 1'(Precedence, Type, Op, Goal).
'$ op_1'(Precedence, _, _, Goal) :-
	'$ handle_error'(290, [Precedence], Goal).

:- mode('$ op 1'(A,B,C,D),(deref(A),deref(B),deref(C)),nonnegative(A),true,n).
'$ op 1'(_, Type, _, Goal) :-
	var(Type), !,
	'$ handle_error'(500, [], Goal).
'$ op 1'(Precedence, Type, Op, Goal) :-
	'$ is_legal_op_type'(Type), !,
	'$ op 1 2'(Precedence, Type, Op, Goal).
'$ op 1'(_, Type, _, Goal) :-
	'$ handle_error'(300, [Type], Goal).

:- mode('$ op 1 2'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(nonnegative(A),atom(B)),true,n).
'$ op 1 2'(_, _, Op, Goal) :-
	var(Op), !,
	'$ handle_error'(500, [], Goal).
'$ op 1 2'(Precedence, Type, Op, _) :-
	atom(Op), !,
	'$ op 1 2 3'(Precedence, Type, Op).
'$ op 1 2'(_, _, Op, Goal) :-
	'$ handle_error'(160, [Op], Goal).

:- mode('$ op 1 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonnegative(A),atom(B),atom(C)),true,n).
'$ op 1 2 3'(Precedence, Type, Op) :-
	'# get_atom_block'(Op, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_OPS_OFFSET,
			       AtomBlock,
			       X),
	( X \== 0 ->
	    ( Precedence =\= 0 ->
		'$ define_op'(Precedence, Type, X)
	    ; '$ cancel_op'(Type, X)
	    )
	; Precedence =\= 0 ->
	    '# make_ops_block'(Ops),
	    '$ define_op'(Precedence, Type, Ops),
	    '# set_atom_block_arg'(ATOM_BLOCK_OPS_OFFSET,
				   AtomBlock,
				   Ops)
	; true
	).

:- mode('$ define_op'(A,B,C),(deref(A),deref(B)),
	(nonnegative(A),atom(B),ground(C),rderef(C)),true,n).
'$ define_op'(Precedence, fx, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_PREFIX_OFFSET,
			       Ops,
			       fx,
			       Precedence).
'$ define_op'(Precedence, fy, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_PREFIX_OFFSET,
			       Ops,
			       fy,
			       Precedence).
'$ define_op'(Precedence, xfx, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_INFIX_OFFSET,
			       Ops,
			       xfx,
			       Precedence).
'$ define_op'(Precedence, xfy, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_INFIX_OFFSET,
			       Ops,
			       xfy,
			       Precedence).
'$ define_op'(Precedence, yfx, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_INFIX_OFFSET,
			       Ops,
			       yfx,
			       Precedence).
'$ define_op'(Precedence, xf, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_POSTFIX_OFFSET,
			       Ops,
			       xf,
			       Precedence).
'$ define_op'(Precedence, yf, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_POSTFIX_OFFSET,
			       Ops,
			       yf,
			       Precedence).

:- mode('$ cancel_op'(A,B),deref(A),(atom(A),ground(B),rderef(B)),true,n).
'$ cancel_op'(fx, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_PREFIX_OFFSET, Ops, 0, 0).
'$ cancel_op'(fy, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_PREFIX_OFFSET, Ops, 0, 0).
'$ cancel_op'(xfx, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_INFIX_OFFSET, Ops, 0, 0).
'$ cancel_op'(xfy, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_INFIX_OFFSET, Ops, 0, 0).
'$ cancel_op'(yfx, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_INFIX_OFFSET, Ops, 0, 0).
'$ cancel_op'(xf, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_POSTFIX_OFFSET, Ops, 0, 0).
'$ cancel_op'(yf, Ops) :-
	'# set_ops_block_args'(OPS_BLOCK_POSTFIX_OFFSET, Ops, 0, 0).



% current_op/3

:- entry(current_op(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (nonnegative(A),atom(B),atom(C)),n).
current_op(Precedence, Type, Op) :-
	var(Op), !,
	'$ current_op *3'(Precedence, Type, X), Op = X.
current_op(Precedence, Type, Op) :-
	atom(Op), !,
	'$ current_op 3'(Precedence, Type, Op).
current_op(Precedence, Type, Op) :-
	'$ handle_error'(160, [Op], current_op(Precedence, Type, Op)).

:- mode('$ current_op *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(nonnegative(A),atom(B),atom(C),deref(C)),n).
'$ current_op *3'(Precedence, Type, Op) :-
	var(Type), !,
	'$ current_op *2 *3'(Precedence, X, Op), Type = X.
'$ current_op *3'(Precedence, Type, Op) :-
	'$ is_legal_op_type'(Type), !,
	'$ current_op 2 *3'(Precedence, Type, Op).
'$ current_op *3'(Precedence, Type, _) :-
	'$ handle_error'(300, [Type], current_op(Precedence, Type, _)).

:- mode('$ current_op 3'(A,B,C),(deref(A),deref(B),deref(C)),atom(C),
	(nonnegative(A),atom(B)),n).
'$ current_op 3'(Precedence, Type, Op) :-
	var(Type), !,
	'$ current_op *2 3'(Precedence, X, Op), Type = X.
'$ current_op 3'(Precedence, Type, Op) :-
	'$ is_legal_op_type'(Type), !,
	'$ current_op 2 3'(Precedence, Type, Op).
'$ current_op 3'(Precedence, Type, Op) :-
	'$ handle_error'(300, [Type], current_op(Precedence, Type, Op)).

:- mode('$ current_op *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),true,
	(nonnegative(A),atom(B),deref(B),atom(C),deref(C)),n).
'$ current_op *2 *3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_atom *1'(Op),
	'$ current_op *1 *2 3'(X, Type, Op), Precedence = X.
'$ current_op *2 *3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_atom *1'(Op),
	'$ current_op *1 *2 3'(X, Type, Op), Precedence =:= X.
'$ current_op *2 *3'(Precedence, _, _) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, _, _)).

:- mode('$ current_op 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),atom(B),
	(nonnegative(A),atom(C),deref(C)),n).
'$ current_op 2 *3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_atom *1'(Op),
	'$ current_op *1 2 3'(X, Type, Op), Precedence = X.
'$ current_op 2 *3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_atom *1'(Op),
	'$ current_op *1 2 3'(X, Type, Op), Precedence =:= X.
'$ current_op 2 *3'(Precedence, Type, _) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, Type, _)).

:- mode('$ current_op *2 3'(A,B,C),(deref(A),uninit(B),deref(C)),atom(C),
	(nonnegative(A),atom(B),deref(B)),n).
'$ current_op *2 3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_op *1 *2 3'(X, Type, Op), Precedence = X.
'$ current_op *2 3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_op *1 *2 3'(X, Type, Op), Precedence =:= X.
'$ current_op *2 3'(Precedence, _, Op) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, _, Op)).

:- mode('$ current_op 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(atom(B),atom(C)),nonnegative(A),n).
'$ current_op 2 3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_op *1 2 3'(X, Type, Op), Precedence = X.
'$ current_op 2 3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_op *1 2 3'(X, Type, Op), Precedence =:= X.
'$ current_op 2 3'(Precedence, Type, Op) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, Type, Op)).

:- mode('$ current_op *1 *2 3'(A,B,C),(uninit(A),uninit(B),deref(C)),atom(C),
	(nonnegative(A),deref(A),atom(B),deref(B)),n).
'$ current_op *1 *2 3'(Precedence, Type, Op) :-
	'# get_atom_block'(Op, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_OPS_OFFSET,
			       AtomBlock,
			       Ops),
	Ops \== 0,
	( '# get_ops_block_args'(OPS_BLOCK_PREFIX_OFFSET,
				 Ops,
				 X,
				 Y), Y =\= 0, Type = X, Precedence = Y
	; '# get_ops_block_args'(OPS_BLOCK_INFIX_OFFSET,
				 Ops,
				 X,
				 Y), Y =\= 0, Type = X, Precedence = Y
	; '# get_ops_block_args'(OPS_BLOCK_POSTFIX_OFFSET,
				 Ops,
				 X,
				 Y), Y =\= 0, Type = X, Precedence = Y
	).

:- mode('$ current_op *1 2 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	(atom(B),atom(C)),(nonnegative(A),deref(A)),n).
'$ current_op *1 2 3'(Precedence, Type, Op) :-
	'# get_atom_block'(Op, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_OPS_OFFSET,
			       AtomBlock,
			       Ops),
	Ops \== 0,
	'$ current_op'(Precedence, Type, Ops).

:- mode('$ current_op'(A,B,C),(uninit(A),deref(B)),
	(atom(B),ground(C),rderef(C)),(nonnegative(A),deref(A)),n).
'$ current_op'(Precedence, fx, Ops) :-
	'# get_ops_block_args'(OPS_BLOCK_PREFIX_OFFSET,
			       Ops,
			       X,
			       Y), X == fx, Precedence = Y.
'$ current_op'(Precedence, fy, Ops) :-
	'# get_ops_block_args'(OPS_BLOCK_PREFIX_OFFSET,
			       Ops,
			       X,
			       Y), X == fy, Precedence = Y.
'$ current_op'(Precedence, xfx, Ops) :-
	'# get_ops_block_args'(OPS_BLOCK_INFIX_OFFSET,
			       Ops,
			       X,
			       Y), X == xfx, Precedence = Y.
'$ current_op'(Precedence, xfy, Ops) :-
	'# get_ops_block_args'(OPS_BLOCK_INFIX_OFFSET,
			       Ops,
			       X,
			       Y), X == xfy, Precedence = Y.
'$ current_op'(Precedence, yfx, Ops) :-
	'# get_ops_block_args'(OPS_BLOCK_INFIX_OFFSET,
			       Ops,
			       X,
			       Y), X == yfx, Precedence = Y.
'$ current_op'(Precedence, xf, Ops) :-
	'# get_ops_block_args'(OPS_BLOCK_POSTFIX_OFFSET,
			       Ops,
			       X,
			       Y), X == xf, Precedence = Y.
'$ current_op'(Precedence, yf, Ops) :-
	'# get_ops_block_args'(OPS_BLOCK_POSTFIX_OFFSET,
			       Ops,
			       X,
			       Y), X == yf, Precedence = Y.



:- mode('$ is_legal_op_type'(A),deref(A),nonvar(A),(atom(A),deref(A)),n).
'$ is_legal_op_type'(fx).
'$ is_legal_op_type'(fy).
'$ is_legal_op_type'(xfx).
'$ is_legal_op_type'(xfy).
'$ is_legal_op_type'(yfx).
'$ is_legal_op_type'(xf).
'$ is_legal_op_type'(yf).
