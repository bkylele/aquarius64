/*
 * library/sources/Assembly/terms.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"
#include "tags.h"

:- bam_input.

% '# ensure_functor_block'(+FunctorBlock, +AtomBlock, +PrecedingFunctorBlock,
%			   +Arity)
% :- mode('# ensure_functor_block'(A,B,C,D),deref(D),(ground(A),rderef(A),
%	  ground(B),rderef(B),ground(C),rderef(C),integer(D),D>0),true,n).
% '# ensure_functor_block'/4 is compiled by hand from
% '$ ensure_functor_block'/4:
% '$ ensure_functor_block'(FunctorBlock, AtomBlock, PrecedingFunctorBlock,
%			   Arity) :-
%	FunctorBlock == 0, !,
%	'# make_functor_block'(Arity, NewFunctorBlock),
%	( PrecedingFunctorBlock \== 0 ->
%	    '# set_functor_block_arg'(
%	      FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET,
%	      PrecedingFunctorBlock,
%	      NewFunctorBlock)
%	; '# set_atom_block_arg'(ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET,
%				 AtomBlock,
%				 NewFunctorBlock)
%	).
% '$ ensure_functor_block'(FunctorBlock, AtomBlock, PrecedingFunctorBlock,
%			   Arity) :-
%	'# get_functor_block_arg'(FUNCTOR_BLOCK_ARITY_OFFSET,
%				  FunctorBlock,
%				  Arity1),
%	( Arity =:= Arity1 ->
%	    true
%	; Arity < Arity1 ->
%	    '# make_functor_block'(Arity, NewFunctorBlock),
%	    '# set_functor_block_arg'(FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET,
%				      NewFunctorBlock,
%				      FunctorBlock),
%	    ( PrecedingFunctorBlock \== 0 ->
%		'# set_functor_block_arg'(
%		  FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET,
%		  PrecedingFunctorBlock,
%		  NewFunctorBlock)
%	    ; '# set_atom_block_arg'(ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET,
%				     AtomBlock,
%				     NewFunctorBlock)
%	    )
%	; % Arity > Arity1 ->
%	    '# get_functor_block_arg'(FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET,
%				      FunctorBlock,
%				      NextFunctorBlock),
%	    '$ ensure_functor_block'(NextFunctorBlock, _, FunctorBlock, Arity)
%	).

procedure('# ensure_functor_block'/4).
	entry('# ensure_functor_block'/4,4).
	equal(r(0),tint^0,l('# ensure_functor_block'/4,2)).
	move(r(system_heap_next),r(0)).
	adda(r(0),FUNCTOR_BLOCK_SIZE,r(system_heap_next)).
	pragma(tag(r(0),0)).
	move(r(3),[r(0)+FUNCTOR_BLOCK_ARITY_OFFSET]).
	pragma(tag(r(0),0)).
	move(tint^0,[r(0)+FUNCTOR_BLOCK_DATABASES_OFFSET]).
	pragma(tag(r(0),0)).
	move(tint^0,[r(0)+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET]).
	equal(r(2),tint^0,l('# ensure_functor_block'/4,1)).
	pragma(tag(r(1),0)).
	move(r(0),[r(1)+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET]).
	return.
label(l('# ensure_functor_block'/4,1)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET]).
	return.
label(l('# ensure_functor_block'/4,2)).
	pragma(tag(r(0),0)).
	move([r(0)+FUNCTOR_BLOCK_ARITY_OFFSET],r(4)).
	jump(ti,ne,r(3),r(4),l('# ensure_functor_block'/4,3)).
	return.
label(l('# ensure_functor_block'/4,3)).
	jump(ti,gts,r(3),r(4),l('# ensure_functor_block'/4,5)).
	move(r(system_heap_next),r(4)).
	adda(r(4),FUNCTOR_BLOCK_SIZE,r(system_heap_next)).
	pragma(tag(r(4),0)).
	move(r(3),[r(4)+FUNCTOR_BLOCK_ARITY_OFFSET]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+FUNCTOR_BLOCK_DATABASES_OFFSET]).
	pragma(tag(r(4),0)).
	move(r(0),[r(4)+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET]).
	equal(r(2),tint^0,l('# ensure_functor_block'/4,4)).
	pragma(tag(r(1),0)).
	move(r(4),[r(1)+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET]).
	return.
label(l('# ensure_functor_block'/4,4)).
	pragma(tag(r(2),0)).
	move(r(4),[r(2)+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET]).
	return.
label(l('# ensure_functor_block'/4,5)).
	move(r(0),r(2)).
	pragma(tag(r(0),0)).
	move([r(0)+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET],r(0)).
	jump('# ensure_functor_block'/4).

% '# get_atom'(+Chars, -Atom)
% :- mode('# get_atom'(A,B),(deref(A),uninit(B)),(list(A),ground(A)),
%	  (atom(B),deref(B)),n).
% '# get_atom'/2 is compiled by hand from '$ get_atom'/2:
% '$ get_atom'(Chars, Atom) :-
%	'@ make_copy'(Chars, Name), % Name is rderef.
%	'# hash_name'(Name, NAME_HASH_TABLE_SIZE_MINUS_1, 0, I),
%	'# get_name_hash_bucket'(I, Bucket),
%	'# get_atom'(Bucket, I, 0, Name, Atom).

procedure('# get_atom'/2).
	entry('# get_atom'/2,2).
	move(r(1),r(4)).
	simple_call('@ make_copy'/2).
	move(r(1),r(5)).
	move(r(1),r(0)).
	move(tint^NAME_HASH_TABLE_SIZE_MINUS_1,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	ord(integer,r(3),r(0)).
	adda(r(name_hash_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	move(r(3),r(1)).
	move(tint^0,r(2)).
	move(r(5),r(3)).
	jump('# get_atom'/5).

% '# get_atom'(+AtomBlock, ?I, +PrecedingAtomBlock, +Name, -Atom)
% :- mode('# get_atom'(A,B,C,D,E),uninit(E),(ground(A),rderef(A),
%	  ground(C),rderef(C),list(D),ground(D),rderef(D)),true,n).
% '# get_atom'/5 is compiled by hand from '$ get_atom'/5:
% '$ get_atom'(AtomBlock, I, PrecedingAtomBlock, Name, Atom) :-
%	AtomBlock == 0, !,
%	'# make_atom'(X), Atom = X,
%	'# make_atom_block'(Atom, NewAtomBlock),
%	( PrecedingAtomBlock \== 0 ->
%	    '# set_atom_block_arg'(ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET,
%				   PrecedingAtomBlock,
%				   NewAtomBlock)
%	; '# set_name_hash_bucket'(I, NewAtomBlock)
%	),
%	'@ make_name_firm_copy'(Name, FirmName),
%	'# set_atom_block_arg'(ATOM_BLOCK_NAME_OFFSET,
%			       NewAtomBlock,
%			       FirmName).
% '$ get_atom'(AtomBlock, _, _, Name, Atom) :-
%	'# get_atom_block_arg'(ATOM_BLOCK_NAME_OFFSET,
%			       AtomBlock,
%			       FirmName1),
%	'@ make_name_copy'(FirmName1, Name1),
%	( '# compare_names'(X, Name, Name1), X == = ->
%	    '# get_atom_block_arg'(ATOM_BLOCK_ATOM_OFFSET,
%				   AtomBlock,
%				   Y), Atom = Y
%	; '# get_atom_block_arg'(ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET,
%				 AtomBlock,
%				 NextAtomBlock),
%	  '$ get_atom'(NextAtomBlock, _, AtomBlock, Name, Atom)
%	).

procedure('# get_atom'/5).
	entry('# get_atom'/5,5).
	equal(r(0),tint^0,l('# get_atom'/5,3)).
	move(r(atom_count),r(0)).
	val(tatm,r(0),0,r(5)).
	add(nt,r(0),1,r(atom_count)).
	pragma(tag(r(4),tvar)).
	move(r(5),[r(4)]).
	move(r(system_heap_next),r(4)).
	adda(r(4),ATOM_BLOCK_SIZE,r(system_heap_next)).
	pragma(tag(r(4),0)).
	move(r(5),[r(4)+ATOM_BLOCK_ATOM_OFFSET]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+ATOM_BLOCK_DATABASES_OFFSET]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+ATOM_BLOCK_OPS_OFFSET]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET]).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move(r(4),[r(0)]).
	equal(r(2),tint^0,l('# get_atom'/5,1)).
	ord(integer,r(1),r(0)).
	adda(r(name_hash_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move(r(4),[r(0)]).
	jump(l('# get_atom'/5,2)).
label(l('# get_atom'/5,1)).
	pragma(tag(r(2),0)).
	move(r(4),[r(2)+ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET]).
label(l('# get_atom'/5,2)).
	move(r(3),r(0)).
	simple_call('@ make_name_firm_copy'/2).
	pragma(tag(r(4),0)).
	move(r(1),[r(4)+ATOM_BLOCK_NAME_OFFSET]).
	return.
label(l('# get_atom'/5,3)).
	move(r(0),r(2)).
	pragma(tag(r(0),0)).
	move([r(0)+ATOM_BLOCK_NAME_OFFSET],r(1)).
%	simple_call('@ make_name_copy'/2).
	allocate(4).
	move(r(2),p(0)).
	move(r(3),p(1)).
	move(r(4),p(2)).
	move(tvar^r(h),r(0)).
	adda(r(h),1,r(h)).
#if HEAP_ALIGN_2
	pad(1).
#endif
	move(r(0),p(3)).
	move(r(3),r(2)).
	call('# compare_names'/3).
	pragma(tag(p(3),tvar)).
	equal([p(3)],tatm^(=),l('# get_atom'/5,4)).
	pragma(tag(p(0),0)).
	move([p(0)+ATOM_BLOCK_ATOM_OFFSET],r(0)).
	pragma(tag(p(2),tvar)).
	move(r(0),[p(2)]).
	deallocate(4).
	return.
label(l('# get_atom'/5,4)).
	move(p(2),r(4)).
	move(p(1),r(3)).
	move(p(0),r(2)).
	pragma(tag(r(2),0)).
	move([r(2)+ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET],r(0)).
	deallocate(4).
	jump('# get_atom'/5).

% '# hash_name'(+Name, +Mask, +I0, -I)
% :- mode('# hash_name'(A,B,C,D),(deref(B),deref(C),uninit_reg(D)),
%	  (list(A),ground(A),rderef(A),nonnegative(B),nonnegative(C)),
%	  (nonnegative(D),deref(D)),y).
/*
 * y, the simple_call protocol flag, is a fib: C is not preserved.  This does
 * no harm ordinarily, but beware of cases like the following:
 *
 * foo(Name, HashTableSizeMinus1, Output) :-
 *	'# hash_name'(Name, HashTableSizeMinus1, 0, I),
 *	bar(Name, I, 0, Output).
 *
 * The third argument to bar/4 will not be set to 0 as it should be, because
 * the compiler believes r(2) remains 0 after the call to '# hash_name'/4.
 */
% '# hash_name'/4 is compiled by hand from '$ hash_name'/4:
% '$ hash_name'([], _, I, I).
% '$ hash_name'([C|Cs], Mask, I0, I) :-
%	I1 is ((I0 << 3)+I0+C) /\ Mask,
%	'$ hash_name'(Cs, Mask, I1, I).

simple_procedure('# hash_name'/4).
	equal(r(0),tatm^[],l('# hash_name'/4,1)).
	move(r(2),r(3)).
	simple_return.
label(l('# hash_name'/4,1)).
	pragma(tag(r(0),tlst)).
	move([r(0)],r(3)).
	add(ti,r(2),r(3),r(3)).
	sll(ti,r(2),tint^3,r(2)).
	add(ti,r(2),r(3),r(3)).
	and(ti,r(3),r(1),r(2)).
	pragma(tag(r(0),tlst)).
	move([r(0)+1],r(0)).
	equal(r(0),tatm^[],l('# hash_name'/4,1)).
	move(r(2),r(3)).
	simple_return.
