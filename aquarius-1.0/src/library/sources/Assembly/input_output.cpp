/*
 * library/sources/Assembly/input_output.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"
#include "tags.h"

#define INPUT_WORK_SPACE_SIZE 1024

#if SPARC
:- intermediate_input.

% input work space
	lcomm(input_work_space, INPUT_WORK_SPACE_SIZE).
	data.
label(input_work_space_next).
	word(input_work_space).
	text.

% '@ get0'(-Char)
% :- mode('@ get0'(A),uninit_reg(A),true,(integer(A),deref(A)),y).
simple_procedure('@ get0'/1).
	sethi(hi(input_work_space_next), t(2)).
	ld([t(2)+lo(input_work_space_next)], t(1)).
					    % check input_work_space for a char
	sethi(hi(input_work_space), t(0)).  %  left there by '@ unget'/1
	or(lo(input_work_space), t(0), t(0)).
	cmp(t(0), t(1)).
	beq(1/f).
	nop.
	sub(t(1), word(1), t(1)).
	ld([t(1)-0], r(0)).
	jmp(tcp+8).
	st(t(1), [t(2)+lo(input_work_space_next)]).

label(1).
	ld([&(current_input_stream)], t(0)).
	ld([t(0)+word(STREAM_BLOCK_FILE_OFFSET)], t(1)).
	sub(t(1), tint, t(1)).

	call_c('_fgetc', [t(1)], r(0)).

	sll(r(0), 4, r(0)).
	add(r(0), tint, r(0)).

	ld([&(current_input_stream)], t(0)).
	ld([t(0)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)], t(0)).

	ld([t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)], t(1)).
	add(t(1), tint^1-tint, t(1)).
	st(t(1), [t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)]).

	cmp(r(0), tint^10).
	beq(2/f).			    % branch if newline
	nop.

	ld([t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)], t(1)).
	add(t(1), tint^1-tint, t(1)).

	jmp(tcp+8).
	st(t(1), [t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

label(2).
	ld([t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)], t(1)).
	add(t(1), tint^1-tint, t(1)).
	st(t(1), [t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)]).

	mov(tint^0, t(2)).

	jmp(tcp+8).
	st(t(2), [t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

% '@ unget'(+Char)
% :- mode('@ unget'(A),deref(A),integer(A),true,y).
simple_procedure('@ unget'/1).
	sethi(hi(input_work_space_next), t(2)).
	ld([t(2)+lo(input_work_space_next)], t(0)).
					  % leave a char in input_work_space
	st(r(0), [t(0)-0]).
	add(t(0), word(1), t(0)).
	jmp(tcp+8).
	st(t(0), [t(2)+lo(input_work_space_next)]).

% '@ put'(+Char)
% :- mode('@ put'(A),deref(A),nonnegative(A),true,y).
simple_procedure('@ put'/1).
	sra(r(0), 4, t(1)).

	ld([&(current_output_stream)], t(0)).
	ld([t(0)+word(STREAM_BLOCK_FILE_OFFSET)], t(2)).
	sub(t(2), tint, t(2)).

	call_c('_fputc', [t(1),t(2)]).

	ld([&(current_output_stream)], t(0)).
	ld([t(0)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)], t(0)).

	ld([t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)], t(1)).
	add(t(1), tint^1-tint, t(1)).
	st(t(1), [t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)]).

	cmp(r(0), tint^10).
	beq(1/f).			    % branch if newline
	nop.

	ld([t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)], t(1)).
	add(t(1), tint^1-tint, t(1)).

	jmp(tcp+8).
	st(t(1), [t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

label(1).
	ld([t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)], t(1)).
	add(t(1), tint^1-tint, t(1)).
	st(t(1), [t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)]).

	mov(tint^0, t(2)).
	st(t(2), [t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

% Note: This is temporary!

	ld([&(current_output_stream)], t(0)).
	ld([t(0)+word(STREAM_BLOCK_FILE_OFFSET)], t(2)).
	sub(t(2), tint, t(2)).

	call_c('_fflush', [t(2)]).

	jmp(tcp+8).
	nop.
#endif /* #if SPARC */

#if MC68020
:- intermediate_input.

% input work space
	lcomm(input_work_space,INPUT_WORK_SPACE_SIZE).
	data.
label(input_work_space_next).
	word(input_work_space).
	text.

% '@ get0'(-Char)
% :- mode('@ get0'(A),uninit_reg(A),true,(integer(A),deref(A)),y).
simple_procedure('@ get0'/1).
	movl(input_work_space_next,dt(0)).  % check input_work_space for a char
	lea(input_work_space,at(0)).	    %  left there by '@ unget'/1
	cmpl(at(0),dt(0)).
	jeq(1/f).

	subl(word(1),dt(0)).
	movl([dt(0)-0],r(0)).
	movl(dt(0),input_work_space_next).

	jmp([tcp]).

label(1).
	movl([&(current_input_stream)],at(0)).
	movl([at(0)+word(STREAM_BLOCK_FILE_OFFSET)],dt(0)).
	subl(tint,dt(0)).

	call_c('_fgetc',[dt(0)],r(0)).

	lsll(4,r(0)).
	addl(tint,r(0)).

	movl([&(current_input_stream)],at(0)).
	movl([at(0)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)],at(0)).

	movl([at(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)],dt(0)).
	addl(tint^1-tint,dt(0)).
	movl(dt(0),[at(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)]).

	cmpl(tint^10,r(0)).
	jeq(2/f).			    % branch if newline

	movl([at(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)],dt(0)).
	addl(tint^1-tint,dt(0)).
	movl(dt(0),[at(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

	jmp([tcp]).

label(2).
	movl([at(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)],dt(0)).
	addl(tint^1-tint,dt(0)).
	movl(dt(0),[at(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)]).

	movl(tint^0,[at(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

	jmp([tcp]).

% '@ unget'(+Char)
% :- mode('@ unget'(A),deref(A),integer(A),true,y).
simple_procedure('@ unget'/1).
	movl(input_work_space_next,at(0)).  % leave a char in input_work_space
	movl(r(0),[at(0)-0]).
	addl(word(1),at(0)).
	movl(at(0),input_work_space_next).

	cmpl(tint^ -1,r(0)).
	jeq(1/f).			    % branch if EOF

	jmp([tcp]).

label(1).
	movl([&(current_input_stream)],at(0)).
	movl([at(0)+word(STREAM_BLOCK_FILE_OFFSET)],dt(0)).
	subl(tint,dt(0)).

	call_c('_clearerr',[dt(0)]).

	jmp([tcp]).

% '@ put'(+Char)
% :- mode('@ put'(A),deref(A),nonnegative(A),true,y).
simple_procedure('@ put'/1).
	movl(r(0),dt(0)).
	asrl(4,dt(0)).

	movl([&(current_output_stream)],at(0)).
	movl([at(0)+word(STREAM_BLOCK_FILE_OFFSET)],dt(1)).
	subl(tint,dt(1)).

	call_c('_fputc',[dt(0),dt(1)]).

	movl([&(current_output_stream)],at(0)).
	movl([at(0)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)],at(0)).

	movl([at(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)],dt(0)).
	addl(tint^1-tint,dt(0)).
	movl(dt(0),[at(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)]).

	cmpl(tint^10,r(0)).
	jeq(1/f).			    % branch if newline

	movl([at(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)],dt(0)).
	addl(tint^1-tint,dt(0)).
	movl(dt(0),[at(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

	jmp([tcp]).

label(1).
	movl([at(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)],dt(0)).
	addl(tint^1-tint,dt(0)).
	movl(dt(0),[at(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)]).

	movl(tint^0,[at(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

	jmp([tcp]).
#endif /* #if MC68020 */

#if MIPS
:- intermediate_input.

% input work space
	lcomm(input_work_space,INPUT_WORK_SPACE_SIZE).
	data.
label(input_work_space_next).
	word(input_work_space).
	text.

% '@ get0'(-Char)
% :- mode('@ get0'(A),uninit_reg(A),true,(integer(A),deref(A)),y).
simple_procedure('@ get0'/1).
	lw(t(0),input_work_space_next).	% check input_work_space for a char
	la(t(2),input_work_space).	%  left there by '@ unget'/1
	beq(t(0),t(2),1/f).
	subu(t(0),word(1)).
	lw(r(0),t(0)-0).
	sw(t(0),input_work_space_next).
	j(tcp).

label(1).
	lw(t(2),&(current_input_stream)).
	lw(t(0),t(2)+word(STREAM_BLOCK_FILE_OFFSET)).
	subu(t(0),tint).

	call_c(fgetc,[t(0)],r(0)).

	sll(r(0),4).
	addu(r(0),tint).

	lw(t(2),&(current_input_stream)).
	lw(t(2),t(2)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)).

	lw(t(0),t(2)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)).

	beq(r(0),tint^10,2/f).		% branch if newline

	lw(t(0),t(2)+word(STATE_BLOCK_LINE_POSITION_OFFSET)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(STATE_BLOCK_LINE_POSITION_OFFSET)).

	j(tcp).

label(2).
	lw(t(0),t(2)+word(STATE_BLOCK_LINE_COUNT_OFFSET)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(STATE_BLOCK_LINE_COUNT_OFFSET)).

	li(t(0),tint^0).
	sw(t(0),t(2)+word(STATE_BLOCK_LINE_POSITION_OFFSET)).

	j(tcp).

% '@ unget'(+Char)
% :- mode('@ unget'(A),deref(A),integer(A),true,y).
simple_procedure('@ unget'/1).
	lw(t(2),input_work_space_next).	% leave a char in input_work_space
	sw(r(0),t(2)-0).
	addu(t(2),word(1)).
	sw(t(2),input_work_space_next).
	j(tcp).

% '@ put'(+Char)
% :- mode('@ put'(A),deref(A),nonnegative(A),true,y).
simple_procedure('@ put'/1).
	sra(t(0),r(0),4).

	lw(t(2),&(current_output_stream)).
	lw(t(1),t(2)+word(STREAM_BLOCK_FILE_OFFSET)).
	subu(t(1),tint).

	call_c(fputc,[t(0),t(1)]).

	lw(t(2),&(current_output_stream)).
	lw(t(2),t(2)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)).

	lw(t(0),t(2)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)).

	beq(r(0),tint^10,1/f).		% branch if newline

	lw(t(0),t(2)+word(STATE_BLOCK_LINE_POSITION_OFFSET)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(STATE_BLOCK_LINE_POSITION_OFFSET)).

	j(tcp).

label(1).
	lw(t(0),t(2)+word(STATE_BLOCK_LINE_COUNT_OFFSET)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(STATE_BLOCK_LINE_COUNT_OFFSET)).

	li(t(0),tint^0).
	sw(t(0),t(2)+word(STATE_BLOCK_LINE_POSITION_OFFSET)).

	j(tcp).
#endif /* #if MIPS */

#if PARISC
:- intermediate_input.

% input work space
	lcomm(input_work_space,INPUT_WORK_SPACE_SIZE).
	data.
label(input_work_space_next).
	word(input_work_space).
	text.

% '@ get0'(-Char)
% :- mode('@ get0'(A),uninit_reg(A),true,(integer(A),deref(A)),y).
simple_procedure('@ get0'/1).
	ldw(input_work_space_next, t(1)).  % check input_work_space for a char
	ldil(left(input_work_space), t(0)). %  left there by '@ unget'/1
	ldo(t(0)+right(input_word_sparc), t(0)).
	'comb,='(t(0), t(1), 1/f).
	nop.

	ldwm([t(1)-word(1)], r(0)).

	bv(tcp).
	stw(t(1), input_work_space_next).

label(1).
	ldw([&(current_input_stream)], t(0)).
	ldw([t(0)+word(STREAM_BLOCK_FILE_OFFSET)], t(1)).
	addi(-tint, t(1), t(1)).

	call_c('_fgetc', [t(1)], r(0)).

	zdep(r(0), 31-BITS_PER_DENUMERABLE_TAG, 8, r(0)).
	addi(tint, r(0), r(0)).

	ldw([&(current_input_stream)], t(0)).
	ldw([t(0)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)], t(0)).

	ldw([t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)], t(1)).
	addi(tint^1-tint, t(1), t(1)).
	stw(t(1), [t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)]).

	'comib,='(tint^10, r(0), 2/f).
	nop.			    % branch if newline

	ldw([t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)], t(1)).
	addi(tint^1-tint, t(1), t(1)).

	bv(tcp).
	stw(t(1), [t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

label(2).
	ldw([t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)], t(1)).
	addi(tint^1-tint, t(1), t(1)).
	stw(t(1), [t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)]).

	set(tint^0, t(1)).

	bv(tcp).
	stw(t(1), [t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

% '@ unget'(+Char)
% :- mode('@ unget'(A),deref(A),integer(A),true,y).
simple_procedure('@ unget'/1).
	ldw(input_work_space_next, t(0)).  % leave a char in input_work_space
	stw(r(0), [t(0)]).
	addi(word(1), t(0), t(0)).
	stw(t(0), input_work_space_next).

	'comib,='(tint^ -1, r(0), 1/f).
	nop.			    % branch if EOF

	bv(tcp).
	nop.

label(1).
	ldw([&(current_input_stream)], t(0)).
	ldw([t(0)+word(STREAM_BLOCK_FILE_OFFSET)], t(1)).
	addi(-tint, t(1), t(1)).

	call_c('_clearerr',[t(1)]).

	bv(tcp).
	nop.

% '@ put'(+Char)
% :- mode('@ put'(A),deref(A),nonnegative(A),true,y).
simple_procedure('@ put'/1).
	extru(r(0), 31-BITS_PER_DENUMERABLE_TAG, 8, t(1)).

	ldw([&(current_output_stream)], t(0)).
	ldw([t(0)+word(STREAM_BLOCK_FILE_OFFSET)], t(2)).
	addi(-tint, t(2), t(2)).

	call_c('_fputc', [t(1),t(2)]).

	ldw([&(current_output_stream)], t(0)).
	ldw([t(0)+word(STREAM_BLOCK_STATE_BLOCK_OFFSET)], t(0)).

	ldw([t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)], t(0)).
	addi(tint^1-tint, t(1), t(1)).
	stw(t(0), [t(0)+word(STATE_BLOCK_CHARACTER_COUNT_OFFSET)]).

	'comib,='(tint^10, r(0), 1/f).
	nop.			    % branch if newline

	ldw([t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)], t(1)).
	addi(tint^1-tint, t(1), t(1)).

	bv(tcp).
	stw(t(1),[t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).

label(1).
	ldw([t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)], t(1)).
	addi(tint^1-tint, t(1), t(1)).
	stw(t(1), [t(0)+word(STATE_BLOCK_LINE_COUNT_OFFSET)]).

	set(tint^0, t(1)).

	bv(tcp).
	stw(t(1), [t(0)+word(STATE_BLOCK_LINE_POSITION_OFFSET)]).
#endif /* #if PARISC */

#if VLSI_BAM

label(input_work_space).
	skip(INPUT_WORK_SPACE_SIZE).
label(input_work_space_next).
	word(input_work_space).

% '@ get0'(-Char)
% :- mode('@ get0'(A),uninit_reg(A),true,(integer(A),deref(A)),y).
simple_procedure('@ get0'/1).

	% Load t(1) with the value in input_work_space_next

label(l(1)).
	rd(pc,t(2)).
	addi(t(2),input_work_space_next-l(1),t(2)).
	ld(t(2)+0,t(1)).

	% Load t(0) with the immediate value input_work_space

label(l(2)).
	rd(pc,t(0)).
	addi(t(0),input_work_space-l(2),t(0)).

	cmp(eq,t(0),t(1)).
	bt(1/f).

	addi(t(0),-(word(1)),t(0)).
	ld(t(0),r(0)).
	st(t(1),t(2)).
	jmpr(tcp+word(1)).

label(1).
	trap(2).	% get_char trap

	cmp(eq,r(0),tint^10).
	bt(2/f).

label(2).
	jmpr(tcp+word(1)).

simple_procedure('@ unget'/1).
label(l(1)).
	rd(pc,t(2)).
	addi(t(2),input_work_space_next-l(1),t(2)).
	ld(t(2)+0,t(0)).
	st(r(0),t(0)+0).
	addi(t(0),word(1),t(0)).
	jmpr(tcp+word(1)).

%% '@ put'(+Char)
%% :- mode('@ put'(A),deref(A),nonnegative(A),true,y).

% '@ put'(+Char)
% :- mode('@ put'(A),deref(A),nonnegative(A),true,y).

simple_procedure('@ put'/1).

	trap(1).
	jmpr(tcp+word(1)).

#endif /* #if VLSI-BAM */
