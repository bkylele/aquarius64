/*
 * library/sources/Prolog/operators_macros.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"
#include "tags.h"

% '# make_ops_block'(-Ops)
:- mode('# make_ops_block'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- macro(('# make_ops_block'(A) :-
	move(r(system_heap_next),R0),
	adda(R0,OPS_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(tint^0,[R0+OPS_BLOCK_PREFIX_TYPE_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+OPS_BLOCK_PREFIX_PRECEDENCE_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+OPS_BLOCK_INFIX_TYPE_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+OPS_BLOCK_INFIX_PRECEDENCE_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+OPS_BLOCK_POSTFIX_TYPE_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+OPS_BLOCK_POSTFIX_PRECEDENCE_OFFSET]),
	move(R0,A))).

% '# get_ops_block_args'(+Offset, +Ops, -Type, -Precedence)
:- mode('# get_ops_block_args'(A,B,C,D),(deref(A),deref(B),uninit_reg(C),
	uninit_reg(D)),true,(atomic(C),deref(C),nonnegative(D),deref(D)),y).
:- macro(('# get_ops_block_args'(A,B,C,D) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0+0],C),
	pragma(tag(R0,0)),
	move([R0+1],D))).

% '# set_ops_block_args'(+Offset, +Ops, +Type, +Precedence)
:- mode('# set_ops_block_args'(A,B,C,D),(deref(A),deref(B),deref(C),deref(D)),
	true,true,y).
:- macro(('# set_ops_block_args'(A,B,C,D) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0+0]),
	pragma(tag(R0,0)),
	move(D,[R0+1]))).
