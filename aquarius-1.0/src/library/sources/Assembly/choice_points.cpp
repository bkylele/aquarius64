/*
 * library/sources/Assembly/choice_points.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"

% This file defines some low-level routines for manipulating choicepoints.
% These routines should really be implemented as BAM macros.  This will be
% more efficient, and it will be transportable.

#if SPARC
:- intermediate_input.

% '@ get_choice_point'(-ChoicePoint)
% :- mode('@ get_choice_point'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ get_choice_point'/1).
	jmp(tcp+word(2)).
	mov(b, r(0)).

% '@ get_retry_address'(+ChoicePoint, -RetryAddress)
% :- mode('@ get_retry_address'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (ground(B),rderef(B)),y).
simple_procedure('@ get_retry_address'/2).
	jmp(tcp+word(2)).
	ld([r(0)-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], r(1)).
#endif

#if MC68020
:- intermediate_input.

% '@ get_choice_point'(-ChoicePoint)
% :- mode('@ get_choice_point'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ get_choice_point'/1).
	movl(b,r(0)).
	jmp([tcp]).

% '@ get_retry_address'(+ChoicePoint, -RetryAddress)
% :- mode('@ get_retry_address'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (ground(B),rderef(B)),y).
simple_procedure('@ get_retry_address'/2).
	movl([r(0)-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)],r(1)).
	jmp([tcp]).
#endif

#if MIPS
:- intermediate_input.

% '@ get_choice_point'(-ChoicePoint)
% :- mode('@ get_choice_point'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ get_choice_point'/1).
	move(r(0),b).
	j(tcp).

% '@ get_retry_address'(+ChoicePoint, -RetryAddress)
% :- mode('@ get_retry_address'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (ground(B),rderef(B)),y).
simple_procedure('@ get_retry_address'/2).
	lw(r(1),r(0)-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)).
	j(tcp).
#endif

#if PARISC
:- intermediate_input.

% '@ get_choice_point'(-ChoicePoint)
% :- mode('@ get_choice_point'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ get_choice_point'/1).
	bv(tcp).
	copy(b, r(0)).

% '@ get_retry_address'(+ChoicePoint, -RetryAddress)
% :- mode('@ get_retry_address'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (ground(B),rderef(B)),y).
simple_procedure('@ get_retry_address'/2).
	bv(tcp).
	ldw([r(0)-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)],r(1)).
#endif

#if VLSI_BAM
:- intermediate_input.

% '@ get_choice_point'(-ChoicePoint)
% :- mode('@ get_choice_point'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ get_choice_point'/1).
	mov(b, r(0)).
	jmpr(tcp+word(2)).

% '@ get_retry_address'(+ChoicePoint, -RetryAddress)
% :- mode('@ get_retry_address'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (ground(B),rderef(B)),y).
simple_procedure('@ get_retry_address'/2).
	ld([r(0)-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], r(1)).
	jmpr(tcp+word(2)).

#endif
