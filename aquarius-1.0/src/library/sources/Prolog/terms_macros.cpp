/*
 * library/sources/Prolog/terms_macros.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "tags.h"

% '# make_structure'(+Functor, -Structure)
:- mode('# make_structure'(A,B),(deref(A),uninit_reg(B)),true,(structure(B),
	rderef(B)),y).
:- macro(('# make_structure'(A,B) :-
	move(tstr^r(h),B),
	push(A,r(h),1),
	ord(arity,A,R0),
#if HEAP_ALIGN_2
	and(nt,R0,1,R1),
#endif
label(L),
	push(tvar^r(h),r(h),1),
	sub(nt,R0,1,R0),
	jump(nt,ne,R0,0,L)
#if HEAP_ALIGN_2
	,xor(nt,R1,1,R1),
	adda(r(h),R1,r(h))
#endif
	)).

% '# make_firm_structure'(+Functor, -Structure)
:- mode('# make_firm_structure'(A,B),(deref(A),uninit_reg(B)),true,
	(structure(B),rderef(B)),y).
:- macro(('# make_firm_structure'(A,B) :-
	move(r(firm_heap_next),R0),
	move(tstr^R0,B),
	pragma(tag(R0,0)),
	push(A,R0,1),
	ord(arity,A,R1),
#if FIRM_HEAP_ALIGN_2
	and(nt,R1,1,R2),
#endif
label(L),
	push(tvar^R0,R0,1),
	sub(nt,R1,1,R1),
	jump(nt,ne,R1,0,L),
#if FIRM_HEAP_ALIGN_2
	xor(nt,R2,1,R2),
	adda(R0,R2,r(firm_heap_next)))).
#else
	move(R0,r(firm_heap_next)))).
#endif

% '# get_structure_functor'(+Structure, -Functor)
:- mode('# get_structure_functor'(A,B),(deref(A),uninit_reg(B)),true,
	(atom(B),deref(B)),y).
:- macro(('# get_structure_functor'(A,B) :-
	pragma(tag(A,tstr)),
	move([A],B))).

% '# get_structure_arg'(+Number, +Structure, -Arg)
:- mode('# get_structure_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	deref(C),y).
:- macro(('# get_structure_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,tstr)),
	deref([R0],C))).

% '# get_cons_car'(+Cons, -Car)
:- mode('# get_cons_car'(A,B),(deref(A),uninit_reg(B)),true,deref(B),y).
:- macro(('# get_cons_car'(A,B) :-
	pragma(tag(A,tlst)),
	deref([A],B))).

% '# get_cons_cdr'(+Cons, -Cdr)
:- mode('# get_cons_cdr'(A,B),(deref(A),uninit_reg(B)),true,deref(B),y).
:- macro(('# get_cons_cdr'(A,B) :-
	pragma(tag(A,tlst)),
	deref([A+1],B))).

% '# make_atom'(-Atom)
:- mode('# make_atom'(A),uninit_reg(A),true,atom(A),y).
:- macro(('# make_atom'(A) :-
	move(r(atom_count),R0),
	val(tatm,R0,0,A),
	add(nt,R0,1,r(atom_count)))).

% '# make_functor'(+Atom, +Arity, -Functor)
:- mode('# make_functor'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(atom(C),deref(C)),y).
:- macro(('# make_functor'(A,B,C) :-
	ord(atom,A,R0),
	ord(integer,B,R1),
	val(tatm,R0,R1,C))).

% '# get_functor_atom'(+Functor, -Atom)
:- mode('# get_functor_atom'(A,B),(deref(A),uninit_reg(B)),true,(atom(B),
	deref(B)),y).
:- macro(('# get_functor_atom'(A,B) :-
	ord(atom,A,R0),
	val(tatm,R0,0,B))).

% '# get_functor_arity'(+Functor, -Arity)
:- mode('# get_functor_arity'(A,B),(deref(A),uninit_reg(B)),true,
	(nonnegative(B),deref(B)),y).
:- macro(('# get_functor_arity'(A,B) :-
	ord(arity,A,R0),
	val(tint,R0,B))).

% '# make_atom_block'(+Atom, -AtomBlock)
:- mode('# make_atom_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# make_atom_block'(A,B) :-
	move(r(system_heap_next),R0),
	adda(R0,ATOM_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+ATOM_BLOCK_ATOM_OFFSET]),
	pragma(tag(R0,0)),
	move(0,[R0+ATOM_BLOCK_NAME_OFFSET]),
	pragma(tag(R0,0)),
	move(0,[R0+ATOM_BLOCK_DATABASES_OFFSET]),
	pragma(tag(R0,0)),
	move(0,[R0+ATOM_BLOCK_OPS_OFFSET]),
	pragma(tag(R0,0)),
	move(0,[R0+ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(0,[R0+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET]),
	ord(atom,A,R1),
	adda(r(atom_table),R1,R1),
	pragma(tag(R1,0)),
	move(R0,[R1]),
	move(R0,B))).

% '# make_functor_block'(+Arity, -FunctorBlock)
:- mode('# make_functor_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# make_functor_block'(A,B) :-
	move(r(system_heap_next),R0),
	adda(R0,FUNCTOR_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+FUNCTOR_BLOCK_ARITY_OFFSET]),
	pragma(tag(R0,0)),
	move(0,[R0+FUNCTOR_BLOCK_DATABASES_OFFSET]),
	pragma(tag(R0,0)),
	move(0,[R0+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET]),
	move(R0,B))).

% '# get_atom_block'(+Atom, -AtomBlock)
:- mode('# get_atom_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# get_atom_block'(A,B) :-
	ord(atom,A,R0),
	adda(r(atom_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],B))).

% '# get_functor_block'(+Functor, -FunctorBlock)
:- mode('# get_functor_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# get_functor_block'(A,B) :-
	ord(atom,A,R0),
	adda(r(atom_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],R0),
	pragma(tag(R0,0)),
	move([R0+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET],R1),
	ord(arity,A,R0),
	val(tint,R0,R0),
label(L1),
	pragma(tag(R1,0)),
	move([R1+FUNCTOR_BLOCK_ARITY_OFFSET],R2),
	jump(ti,eq,R0,R2,L2),
	pragma(tag(R1,0)),
	move([R1+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET],R1),
	jump(L1),
label(L2),
	move(R1,B))).

% '# get_atom_block_arg'(+Offset, +AtomBlock, -Arg)
:- mode('# get_atom_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_atom_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_functor_block_arg'(+Offset, +FunctorBlock, -Arg)
:- mode('# get_functor_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_functor_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# set_atom_block_arg'(+Offset, +AtomBlock, +Arg)
:- mode('# set_atom_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_atom_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_functor_block_arg'(+Offset, +FunctorBlock, +Arg)
:- mode('# set_functor_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_functor_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# get_name_hash_bucket'(+I, -Bucket)
:- mode('# get_name_hash_bucket'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# get_name_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(name_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],B))).

% '# set_name_hash_bucket'(+I, +AtomBlock)
:- mode('# set_name_hash_bucket'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# set_name_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(name_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move(B,[R0]))).
