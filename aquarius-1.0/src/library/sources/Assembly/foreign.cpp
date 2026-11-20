/*
 * library/sources/Assembly/foreign.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "registers.h"
#include "tags.h"

#define FOREIGN_WORK_SPACE_SIZE 1024

#if SPARC
:- intermediate_input.

% foreign work space
	lcomm(foreign_work_space,FOREIGN_WORK_SPACE_SIZE).
	data.
label(foreign_work_space_next).
	word(foreign_work_space).
	text.

% '@ prolog_address_to_c_address'(+Address, -Arg)
% :- mode('@ prolog_address_to_c_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_address_to_c_address'/2).
	jmp(tcp+8).
	sub(r(0), tint, r(1)).

% '@ prolog_integer_to_c_integer'(+Integer, -Arg)
% :- mode('@ prolog_integer_to_c_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_integer_to_c_integer'/2).
	jmp(tcp+8).
	srl(r(0), 4, r(1)).

% '@ prolog_name_to_c_string'(+Name, -Arg)
% :- mode('@ prolog_name_to_c_string'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_name_to_c_string'/2).
	sethi(hi(foreign_work_space_next), t(1)).
	ld([t(1)+lo(foreign_work_space_next)], r(1)).
	cmp(r(0), tatm^[]).
	beq(2/f).
	mov(r(1), t(0)).
	mov(r(0), t(1)).
label(1).
	ld([t(1)-tlst], t(2)).
	srl(t(2), 4, t(2)).
	stb(t(2), [t(0)-0]).
	ld([t(1)+(word(1)-tlst)], t(1)).
	cmp(t(1), tatm^[]).
	bne(1/b).
	add(t(0), 1, t(0)).
label(2).
	stb(zero, [t(0)-0]).
	add(t(0), 1, t(0)).
	sethi(hi(foreign_work_space_next), t(1)).
	jmp(tcp+8).
	st(t(0), [t(1)+lo(foreign_work_space_next)]).

% '@ prolog_term_to_c_word'(+Term, -Arg)
% :- mode('@ prolog_term_to_c_word'(A,B),(deref(A),uninit_reg(B)),true,
%	  (ground(B),rderef(B)),y).
simple_procedure('@ prolog_term_to_c_word'/2).
	jmp(tcp+8).
	mov(r(0), r(1)).

% '@ reserve_c_integer'(-Arg)
% :- mode('@ reserve_c_integer'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ reserve_c_integer'/1).
	sethi(hi(foreign_work_space_next), t(1)).
	ld([t(1)+lo(foreign_work_space_next)], r(0)).
	add(r(0), 4, t(0)).
	jmp(tcp+8).
	st(t(0), [t(1)+lo(foreign_work_space_next)]).

% '@ call_c'(+Code, +Args, +ArgCount, -ReturnValue)
% :- mode('@ call_c'(A,B,C,D),(deref(C),uninit_reg(D)),(ground(A),rderef(A),
%	  list(B),ground(B),rderef(B),nonnegative(C)),(ground(D),rderef(D)),n).
procedure('@ call_c'/4).
# if GC
	st(zero, [&(prolog_context)]).		% clear prolog_context
# endif
	st(cp, [&(cp)]).			% save registers

	ld([&(initial_stack_pointer)], sp).	% restore initial sp

	srl(r(2), 4, t(1)).			% t(1) <- arg count (ordinal)

	sll(t(1), 2, t(2)).			% t(2) <- frame size (bytes)
	and(t(2), 4, t(0)).
	xor(t(0), 4, t(0)).
	add(t(2), t(0), t(2)).
	sub(sp, t(2), t(2)).			% create stack frame

	cmp(t(1), zero).
	beq(2/f).
	sub(t(2), word(17), sp).

	mov(r(1), t(0)).
label(1).
	ld([t(0)-tlst], r(1)).		    % The datum passed in r(1) is not
	st(r(1), [t(2)-0]).		    % needed anymore, so r(1) can be
	cmp(t(1), 1).
	beq(2/f).
	sub(t(1), 1, t(1)).		    % used like a temporary.
	add(t(2), 4, t(2)).
	ba(1/b).
	ld([t(0)+(word(1)-tlst)], t(0)).

label(2).
	ld([sp+word(17)], ARG0_REGISTER).
	ld([sp+word(18)], ARG1_REGISTER).
	ld([sp+word(19)], ARG2_REGISTER).
	ld([sp+word(20)], ARG3_REGISTER).
	ld([sp+word(21)], ARG4_REGISTER).
	jmpl(r(0), cp).
	ld([sp+word(22)], ARG5_REGISTER).

	% Restore registers
	sethi(hi('_OffboardRegisters'), offboard_registers).
	or(lo('_OffboardRegisters'), offboard_registers, offboard_registers).
	ld([&(cp)], cp).

	mov(RETURN_REGISTER, r(3)).	    % handle return value

	sethi(hi(foreign_work_space), t(0)). % reset foreign_work_space_next
	or(lo(foreign_work_space), t(0), t(0)).
	sethi(hi(foreign_work_space_next), t(1)).
# if GC
	mov(1, t(2)).
	st(t(2), [&(prolog_context)]).	    % set prolog_context
	ld([&(overflow)], overflow).
# endif
	jmp(cp+8).
	st(t(0), [t(1)+lo(foreign_work_space_next)]).

% '@ c_address_to_prolog_address'(+ReturnValue, -Address)
% :- mode('@ c_address_to_prolog_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ c_address_to_prolog_address'/2).
	jmp(tcp+8).
	add(r(0), tint, r(1)).

% '@ c_integer_to_prolog_integer'(+ReturnValue, -Integer)
% :- mode('@ c_integer_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_to_prolog_integer'/2).
	sll(r(0), 4, r(1)).
	jmp(tcp+8).
	add(r(1), tint, r(1)).

% '@ c_integer_output_to_prolog_integer'(+Arg, -Integer)
% :- mode('@ c_integer_output_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_output_to_prolog_integer'/2).
	ld([r(0)], r(1)).
	sll(r(1), 4, r(1)).
	jmp(tcp+8).
	add(r(1), tint, r(1)).

% '@ c_vector_descriptor_address_to_prolog_list'(+ReturnValue, -List)
% :- mode('@ c_vector_descriptor_address_to_prolog_list'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_vector_descriptor_address_to_prolog_list'/2).
	ld([r(0)+0], t(1)).
	cmp(t(1), zero).
	'bne,a'(1/f).
	add(h, tlst, r(1)).

	jmp(tcp+8).
	mov(tatm^[], r(1)).

label(1).
	ld([r(0)+4], t(0)).
label(2).
	ld([t(0)-0], t(2)).
	add(h, word(2), h).
	st(t(2), [h-word(2)]).
	cmp(t(1), 1).
	beq(3/f).
	sub(t(1), 1, t(1)).

	add(h, tlst, t(2)).
	st(t(2), [h-word(1)]).
	ba(2/b).
	add(t(0), 4, t(0)).

label(3).
	mov(tatm^[], t(2)).
	jmp(tcp+8).
	st(t(2), [h-word(1)]).

% '@ c_string_to_prolog_name'(+ReturnValue, -Name)
% :- mode('@ c_string_to_prolog_name'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_string_to_prolog_name'/2).
	mov(zero, t(1)).
	ldub([r(0)-0], t(1)).
	cmp(t(1), zero).
	'bne,a'(1/f).
	add(h, tlst, r(1)).

	jmp(tcp+8).
	mov(tatm^[], r(1)).

label(1).
	add(r(0), 1, t(0)).
label(2).
	sll(t(1), 4, t(1)).
	add(t(1), tint, t(1)).
	add(h, word(2), h).
	st(t(1), [h-word(2)]).
	mov(zero, t(1)).
	ldub([t(0)-0], t(1)).
	cmp(t(1), zero).
	'beq,a'(3/f).
	mov(tatm^[], t(0)).

	add(h, tlst, t(2)).
	st(t(2), [h-word(1)]).
	ba(2/b).
	add(t(0), 1, t(0)).

label(3).
	jmp(tcp+8).
	st(t(0), [h-word(1)]).
#endif /* #if SPARC */

#if MC68020
:- intermediate_input.

% foreign work space
	global(foreign_work_space).
	lcomm(foreign_work_space,FOREIGN_WORK_SPACE_SIZE).
	data.
	global(foreign_work_space_next).
label(foreign_work_space_next).
	word(foreign_work_space).
	text.

% '@ prolog_address_to_c_address'(+Address, -Arg)
% :- mode('@ prolog_address_to_c_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_address_to_c_address'/2).
	movl(r(0),r(1)).
	subl(tint,r(1)).
	jmp([tcp]).

% '@ prolog_integer_to_c_integer'(+Integer, -Arg)
% :- mode('@ prolog_integer_to_c_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_integer_to_c_integer'/2).
	movl(r(0), r(1)).
	lsrl(4, r(1)).
	jmp([tcp]).

% '@ prolog_name_to_c_string'(+Name, -Arg)
% :- mode('@ prolog_name_to_c_string'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_name_to_c_string'/2).
	movl(foreign_work_space_next,r(1)).
	movl(r(1),at(0)).
	cmpl(tatm^[],r(0)).
	jeq(2/f).
	movl(r(0),dt(0)).
label(1).
	movl([dt(0)-tlst],dt(1)).
	lsrl(4,dt(1)).
	movb(dt(1),[at(0)-0]).
	addl(1,at(0)).
	movl([dt(0)+(word(1)-tlst)],dt(0)).
	cmpl(tatm^[],dt(0)).
	jne(1/b).
label(2).
	movb(0,[at(0)-0]).
	addl(1,at(0)).
	movl(at(0),foreign_work_space_next).
	jmp([tcp]).

% '@ prolog_term_to_c_word'(+Term, -Arg)
% :- mode('@ prolog_term_to_c_word'(A,B),(deref(A),uninit_reg(B)),true,
%	  (ground(B),rderef(B)),y).
simple_procedure('@ prolog_term_to_c_word'/2).
	movl(r(0),r(1)).
	jmp([tcp]).

% '@ reserve_c_integer'(-Arg)
% :- mode('@ reserve_c_integer'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ reserve_c_integer'/1).
	movl(foreign_work_space_next, r(0)).
	movl(r(0), at(0)).
	addl(4, at(0)).
	movl(at(0), foreign_work_space_next).
	jmp([tcp]).

% '@ call_c'(+Code, +Args, +ArgCount, -ReturnValue)
% :- mode('@ call_c'(A,B,C,D),(deref(C),uninit_reg(D)),(ground(A),rderef(A),
%	  list(B),ground(B),rderef(B),nonnegative(C)),(ground(D),rderef(D)),n).
procedure('@ call_c'/4).
#if GC
	movl(0,[&(prolog_context)]).	    % clear prolog_context
#endif
	movl(cp,[&(cp)]).		    % save registers

	movl([&(initial_stack_pointer)],sp).  % restore initial sp

	movl(r(2),dt(0)).		    % dt(0) <- arg count (ordinal)
	lsrl(4,dt(0)).

	cmpl(0,dt(0)).
	jeq(2/f).

	movl(dt(0),dt(1)).		    % dt(1) <- frame size (bytes)
	lsll(2,dt(1)).

	subl(dt(1),sp).			    % push frame, handle args

	movl(sp,dt(1)).
	movl(r(1),at(0)).
label(1).
	movl([at(0)-tlst],r(1)).	    % The datum passed in r(1) is not
	movl(r(1),[dt(1)-0]).		    % needed anymore, so r(1) can be
	subl(1,dt(0)).			    % used like a temporary.
	cmpl(0,dt(0)).
	jeq(2/f).
	addl(4,dt(1)).
	movl([at(0)+(word(1)-tlst)],at(0)).
	jmp(1/b).

label(2).
	movl(r(0),at(0)).
	jsr([at(0)]).

	lea('_OffboardRegisters', offboard_registers).	% restore registers
	movl([&(cp)],cp).

	movl(RETURN_REGISTER,[&(r(3))]).    % handle return value

	lea(foreign_work_space,at(0)).	    % reset foreign_work_space_next
	movl(at(0),foreign_work_space_next).
#if GC
	movl(1,[&(prolog_context)]).	    % set prolog_context
	movl([&(overflow)],overflow).
#endif
	jmp([cp]).

% '@ c_address_to_prolog_address'(+ReturnValue, -Address)
% :- mode('@ c_address_to_prolog_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ c_address_to_prolog_address'/2).
	movl(r(0),r(1)).
	addl(tint,r(1)).
	jmp([tcp]).

% '@ c_integer_to_prolog_integer'(+ReturnValue, -Integer)
% :- mode('@ c_integer_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_to_prolog_integer'/2).
	movl(r(0),r(1)).
	lsll(4,r(1)).
	addl(tint,r(1)).
	jmp([tcp]).

% '@ c_integer_output_to_prolog_integer'(+Arg, -Integer)
% :- mode('@ c_integer_output_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_output_to_prolog_integer'/2).
	movl([r(0)+0], r(1)).
	lsll(4, r(1)).
	addl(tint, r(1)).
	jmp([tcp]).

% '@ c_vector_descriptor_address_to_prolog_list'(+ReturnValue, -List)
% :- mode('@ c_vector_descriptor_address_to_prolog_list'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_vector_descriptor_address_to_prolog_list'/2).
	movl([r(0)+0],dt(0)).
	cmpl(0,dt(0)).
	jne(1/f).
	movl(tatm^[],r(1)).
	jmp([tcp]).
label(1).
	movl(h,r(1)).
	addl(tlst,r(1)).
	movl([r(0)+4],at(0)).
label(2).
	movl([at(0)-0],dt(1)).
	addl(word(2),h).
	movl(dt(1),[h-word(2)]).
	subl(1,dt(0)).
	cmpl(0,dt(0)).
	jeq(3/f).
	movl(h,dt(1)).
	addl(tlst,dt(1)).
	movl(dt(1),[h-word(1)]).
	addl(4,at(0)).
	jmp(2/b).
label(3).
	movl(tatm^[],[h-word(1)]).
	jmp([tcp]).

% '@ c_string_to_prolog_name'(+ReturnValue, -Name)
% :- mode('@ c_string_to_prolog_name'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_string_to_prolog_name'/2).
	movl(0,dt(0)).
	movb([r(0)-0],dt(0)).
	cmpl(0,dt(0)).
	jne(1/f).
	movl(tatm^[],r(1)).
	jmp([tcp]).
label(1).
	movl(h,r(1)).
	addl(tlst,r(1)).
	movl(r(0),at(0)).
	addl(1,at(0)).
label(2).
	lsll(4,dt(0)).
	addl(tint,dt(0)).
	addl(word(2),h).
	movl(dt(0),[h-word(2)]).
	movl(0,dt(0)).
	movb([at(0)-0],dt(0)).
	cmpl(0,dt(0)).
	jeq(3/f).
	movl(h,dt(1)).
	addl(tlst,dt(1)).
	movl(dt(1),[h-word(1)]).
	addl(1,at(0)).
	jmp(2/b).
label(3).
	movl(tatm^[],[h-word(1)]).
	jmp([tcp]).
#endif /* #if MC68020 */

#if MIPS
:- intermediate_input.

% foreign work space
	lcomm(foreign_work_space,FOREIGN_WORK_SPACE_SIZE).
	data.
label(foreign_work_space_next).
	word(foreign_work_space).
	text.

% '@ prolog_address_to_c_address'(+Address, -Arg)
% :- mode('@ prolog_address_to_c_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_address_to_c_address'/2).
	subu(r(1),r(0),tint).
	j(tcp).

% '@ prolog_integer_to_c_integer'(+Integer, -Arg)
% :- mode('@ prolog_integer_to_c_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_integer_to_c_integer'/2).
	move(r(1), r(0)).
	srl(r(1), 4).
	j(tcp).

% '@ prolog_name_to_c_string'(+Name, -Arg)
% :- mode('@ prolog_name_to_c_string'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_name_to_c_string'/2).
	lw(r(1),foreign_work_space_next).
	move(t(2),r(1)).
	beq(r(0),tatm^[],2/f).
	move(t(0),r(0)).
label(1).
	lw(t(1),t(0)-tlst).
	srl(t(1),4).
	sb(t(1),t(2)-0).
	addu(t(2),1).
	lw(t(0),t(0)+(word(1)-tlst)).
	bne(t(0),tatm^[],1/b).
label(2).
	li(t(0),0).
	sb(t(0),t(2)-0).
	addu(t(2),1).
	sw(t(2),foreign_work_space_next).
	j(tcp).

% '@ prolog_term_to_c_word'(+Term, -Arg)
% :- mode('@ prolog_term_to_c_word'(A,B),(deref(A),uninit_reg(B)),true,
%	  (ground(B),rderef(B)),y).
simple_procedure('@ prolog_term_to_c_word'/2).
	move(r(1),r(0)).
	j(tcp).

% '@ reserve_c_integer'(-Arg)
% :- mode('@ reserve_c_integer'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
simple_procedure('@ reserve_c_integer'/1).
	lw(r(0), foreign_work_space_next).
	addu(t(2), r(0), 4).
	sw(t(2), foreign_work_space_next).
	j(tcp).

% '@ call_c'(+Code, +Args, +ArgCount, -ReturnValue)
% :- mode('@ call_c'(A,B,C,D),(deref(C),uninit_reg(D)),(ground(A),rderef(A),
%	  list(B),ground(B),rderef(B),nonnegative(C)),(ground(D),rderef(D)),n).
procedure('@ call_c'/4).
#if GC
	li(ARG0_REGISTER,0).		% clear prolog_context
	sw(ARG0_REGISTER,&(prolog_context)).
#endif
	srl(t(0),r(2),4).		% t(0) <- arg count (ordinal)

	bgt(t(0),4,1/f).
	li(r(3),16).			% r(3) <- frame size (bytes)
	j(2/f).
label(1).
	sll(r(3),t(0),2).		% r(3) <- frame size (bytes)

label(2).
	subu(sp,r(3)).			% push frame, handle args

	beq(t(0),0,4/f).

	lw(ARG0_REGISTER,r(1)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).

	lw(t(2),r(1)+(word(1)-tlst)).
	lw(ARG1_REGISTER,t(2)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).

	lw(t(2),t(2)+(word(1)-tlst)).
	lw(ARG2_REGISTER,t(2)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).

	lw(t(2),t(2)+(word(1)-tlst)).
	lw(ARG3_REGISTER,t(2)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).

	addu(t(1),sp,16).
label(3).
	lw(t(2),t(2)+(word(1)-tlst)).
	lw(r(1),t(2)-tlst).		% The datum passed in r(1) is not
	sw(r(1),t(1)-0).		% needed anymore, so r(1) can be
	subu(t(0),1).			% used like a temporary.
	beq(t(0),0,4/f).
	addu(t(1),4).
	j(3/b).

label(4).
	sw(r(3),&(r(3))).		% save registers
	sw(cp,&(cp)).

	jal(r(0)).

	li(tag(tlst),tlst).		% restore registers
	li(tag(tstr),tstr).
	li(tag(tflt),tflt).
	li(tag(tint),tint).
	li(tag(tatm),tatm).
	lw(r(3),&(r(3))).
	lw(cp,&(cp)).

	addu(sp,r(3)).			% pop frame

	move(r(3),RETURN_REGISTER).	% handle return value

	la(t(0),foreign_work_space).	% reset foreign_work_space_next
	sw(t(0),foreign_work_space_next).
# if GC
	li(t(0),1).			% set prolog_context
	sw(t(0),&(prolog_context)).
	lw(overflow,&(overflow)).
# endif
	j(cp).

% '@ c_address_to_prolog_address'(+ReturnValue, -Address)
% :- mode('@ c_address_to_prolog_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ c_address_to_prolog_address'/2).
	addu(r(1),r(0),tint).
	j(tcp).

% '@ c_integer_to_prolog_integer'(+ReturnValue, -Integer)
% :- mode('@ c_integer_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_to_prolog_integer'/2).
	sll(r(1),r(0),4).
	addu(r(1),tint).
	j(tcp).

% '@ c_integer_output_to_prolog_integer'(+Arg, -Integer)
% :- mode('@ c_integer_output_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_output_to_prolog_integer'/2).
	lw(r(1), r(0)+0).
	sll(r(1), r(1), 4).
	addu(r(1), tint).
	j(tcp).

% '@ c_vector_descriptor_address_to_prolog_list'(+ReturnValue, -List)
% :- mode('@ c_vector_descriptor_address_to_prolog_list'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_vector_descriptor_address_to_prolog_list'/2).
	lw(t(0),r(0)+0).
	bne(t(0),0,1/f).
	li(r(1),tatm^[]).
	j(tcp).
label(1).
	addu(r(1),h,tlst).
	lw(t(2),r(0)+4).
label(2).
	lw(t(1),t(2)-0).
	addu(h,word(2)).
	sw(t(1),h-word(2)).
	subu(t(0),1).
	beq(t(0),0,3/f).
	addu(t(1),h,tlst).
	sw(t(1),h-word(1)).
	addu(t(2),4).
	j(2/b).
label(3).
	li(t(0),tatm^[]).
	sw(t(0),h-word(1)).
	j(tcp).

% '@ c_string_to_prolog_name'(+ReturnValue, -Name)
% :- mode('@ c_string_to_prolog_name'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_string_to_prolog_name'/2).
	li(t(0),0).
	lb(t(0),r(0)-0).
	bne(t(0),0,1/f).
	li(r(1),tatm^[]).
	j(tcp).
label(1).
	addu(r(1),h,tlst).
	addu(t(2),r(0),1).
label(2).
	sll(t(0),4).
	addu(t(0),tint).
	addu(h,word(2)).
	sw(t(0),h-word(2)).
	li(t(0),0).
	lb(t(0),t(2)-0).
	beq(t(0),0,3/f).
	addu(t(1),h,tlst).
	sw(t(1),h-word(1)).
	addu(t(2),1).
	j(2/b).
label(3).
	li(t(0),tatm^[]).
	sw(t(0),h-word(1)).
	j(tcp).
#endif /* #if MIPS */

#if PARISC
:- intermediate_input.

% foreign work space
	lcomm(foreign_work_space,FOREIGN_WORK_SPACE_SIZE).
	data.
label(foreign_work_space_next).
	word(foreign_work_space).
	text.

% '@ prolog_address_to_c_address'(+Address, -Arg)
% :- mode('@ prolog_address_to_c_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_address_to_c_address'/2).
	bv(tcp).
	addi(-tint, r(0), r(1)).

% '@ prolog_name_to_c_string'(+Name, -Arg)
% :- mode('@ prolog_name_to_c_string'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_name_to_c_string'/2).
	ldw(foreign_work_space_next, r(1)).
	copy(r(1), t(0)).
	'comib,='(tatm^[], r(0), 2/f).
	nop.
	copy(r(0), t(1)).
label(1).
	ldw([t(1)-tlst], t(2)).
	extru(t(2), 31-BITS_PER_DENUMERABLE_TAG, 8, t(2)).
	stb(t(2), [t(0)]).
	addi(1, t(0), t(0)).
	ldw([t(1)+(word(1)-tlst)], t(1)).
	'comib,<>'(tatm^[], t(1), 1/b).
	nop.
label(2).
	stb(zero, [t(0)]).
	addi(1, t(0), t(0)).
	bv(tcp).
	stw(t(0), foreign_work_space_next).

% '@ prolog_term_to_c_word'(+Term, -Arg)
% :- mode('@ prolog_term_to_c_word'(A,B),(deref(A),uninit_reg(B)),true,
%	  (ground(B),rderef(B)),y).
simple_procedure('@ prolog_term_to_c_word'/2).
	bv(tcp).
	copy(r(0), r(1)).

% '@ call_c'(+Code, +Args, +ArgCount, -ReturnValue)
% :- mode('@ call_c'(A,B,C,D),(deref(C),uninit_reg(D)),(ground(A),rderef(A),
%	  list(B),ground(B),rderef(B),nonnegative(C)),(ground(D),rderef(D)),n).
procedure('@ call_c'/4).
# if GC
	stw(zero, [&(prolog_context)]).	    % clear prolog_context
# endif
	stw(cp, [&(cp)]).		    % save registers

	ldw([&(initial_stack_pointer)], sp).  % restore initial sp

	extru(r(2), 31-BITS_PER_DENUMERABLE_TAG, % t(1) <- arg count 
	            32-BITS_PER_DENUMERABLE_TAG, t(1)). % (ordinal)

	'comb,='(zero, t(1), 2/f).
	nop.

	copy(t(1), t(2)).		    % dt(1) <- frame size (bytes)
%	lsll(2,dt(1)).

%	subl(dt(1),sp).			    % push frame, handle args

%	movl(sp,dt(1)).
%	movl(r(1),at(0)).
%label(1).
%	movl([at(0)-tlst],r(1)).	    % The datum passed in r(1) is not
%	movl(r(1),[dt(1)-0]).		    % needed anymore, so r(1) can be
%	subl(1,dt(0)).			    % used like a temporary.
%	cmpl(0,dt(0)).
%	jeq(2/f).
%	addl(4,dt(1)).
%	movl([at(0)+(word(1)-tlst)],at(0)).
%	jmp(1/b).

%label(2).
%	movl(r(0),at(0)).
%	jsr([at(0)]).

%	lea('_OffboardRegisters', offboard_registers).	% restore registers
%	movl([&(cp)],cp).

%	movl(RETURN_REGISTER,[&(r(3))]).    % handle return value

%	lea(foreign_work_space,at(0)).	    % reset foreign_work_space_next
%	movl(at(0),foreign_work_space_next).
%# if GC
%	movl(1,[&(prolog_context)]).	    % set prolog_context
%# endif
%	jmp([cp]).

% '@ c_address_to_prolog_address'(+ReturnValue, -Address)
% :- mode('@ c_address_to_prolog_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ c_address_to_prolog_address'/2).
	bv(tcp).
	addi(tint, r(0), r(1)).

% '@ c_integer_to_prolog_integer'(+ReturnValue, -Integer)
% :- mode('@ c_integer_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_to_prolog_integer'/2).
	zdep(r(0), 31-BITS_PER_DENUMERABLE_TAG,
	           32-BITS_PER_DENUMERABLE_TAG, r(1)).
	bv(tcp).
	addi(tint, r(1), r(1)).

% '@ c_vector_descriptor_address_to_prolog_list'(+ReturnValue, -List)
% :- mode('@ c_vector_descriptor_address_to_prolog_list'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_vector_descriptor_address_to_prolog_list'/2).
	ldw([r(0)], t(1)).
	'comb,<>'(zero, t(1), 1/f).
	nop.
	bv(tcp).
	set(tatm^[], r(1)).
label(1).
	addi(tlst, h, r(1)).
	ldw([r(0)+4], t(0)).
label(2).
	ldw([t(0)], t(2)).
	addi(word(2), h, h).
	stw(t(2), [h-word(2)]).
	addi(-1, t(1), t(1)).
	'comb,='(zero, t(1), 3/f).
	nop.
	addi(tlst, h, t(2)).
	stw(t(2), [h-word(1)]).
	b(2/b).
	addi(4, t(0), t(0)).
label(3).
	set(tatm^[], t(0)).
	bv(tcp).
	stw(t(0), [h-word(1)]).

% '@ c_string_to_prolog_name'(+ReturnValue, -Name)
% :- mode('@ c_string_to_prolog_name'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_string_to_prolog_name'/2).
	ldb([r(0)], t(1)).
	'comb,<>'(zero, t(1), 1/f).
	nop.
	bv(tcp).
	set(tatm^[], r(1)).
label(1).
	addi(tlst, h, r(1)).
	add(1, r(0), t(0)).
label(2).
	zdep(t(1), 31-BITS_PER_DENUMERABLE_TAG, 8, t(1)).
	addi(tint, t(1), t(1)).
	addi(word(2), h, h).
	stw(t(1), [h-word(2)]).
	ldb([t(0)], t(1)).
	'comb,='(zero, t(1), 3/f).
	nop.
	addi(tlst, h, t(2)).
	stw(t(2),[h-word(1)]).
	b(2/b).
	addi(1, t(0), t(0)).
label(3).
	set(tatm^[],t(0)).
	bv(tcp).
	stw(t(0), [h-word(1)]).
#endif /* #if PARISC */

#if VLSI_BAM
:- intermediate_input.

% Note: this is a copy of the SPARC code.

% foreign work space
	lcomm(foreign_work_space,FOREIGN_WORK_SPACE_SIZE).
	data.
label(foreign_work_space_next).
	word(foreign_work_space).
	text.

% '@ prolog_address_to_c_address'(+Address, -Arg)
% :- mode('@ prolog_address_to_c_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_address_to_c_address'/2).
	jmp(tcp+8).
	sub(r(0), tint, r(1)).

% '@ prolog_name_to_c_string'(+Name, -Arg)
% :- mode('@ prolog_name_to_c_string'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ prolog_name_to_c_string'/2).
	sethi(hi(foreign_work_space_next), t(1)).
	ld([t(1)+lo(foreign_work_space_next)], r(1)).
	cmp(r(0), tatm^[]).
	beq(2/f).
	mov(r(1), t(0)).
	mov(r(0), t(1)).
label(1).
	ld([t(1)-tlst], t(2)).
	srl(t(2), 4, t(2)).
	stb(t(2), [t(0)-0]).
	ld([t(1)+(word(1)-tlst)], t(1)).
	cmp(t(1), tatm^[]).
	bne(1/b).
	add(t(0), 1, t(0)).
label(2).
	stb(zero, [t(0)-0]).
	add(t(0), 1, t(0)).
	sethi(hi(foreign_work_space_next), t(1)).
	jmp(tcp+8).
	st(t(0), [t(1)+lo(foreign_work_space_next)]).

% '@ prolog_term_to_c_word'(+Term, -Arg)
% :- mode('@ prolog_term_to_c_word'(A,B),(deref(A),uninit_reg(B)),true,
%	  (ground(B),rderef(B)),y).
simple_procedure('@ prolog_term_to_c_word'/2).
	jmp(tcp+8).
	mov(r(0), r(1)).

% '@ call_c'(+Code, +Args, +ArgCount, -ReturnValue)
% :- mode('@ call_c'(A,B,C,D),(deref(C),uninit_reg(D)),(ground(A),rderef(A),
%	  list(B),ground(B),rderef(B),nonnegative(C)),(ground(D),rderef(D)),n).
procedure('@ call_c'/4).
# if GC
	st(zero, [&(prolog_context)]).		% clear prolog_context
# endif
	st(cp, [&(cp)]).			% save registers

	ld([&(initial_stack_pointer)], sp).	% restore initial sp

	srl(r(2), 4, t(1)).			% t(1) <- arg count (ordinal)

	sll(t(1), 2, t(2)).			% t(2) <- frame size (bytes)
	and(t(2), 4, t(0)).
	xor(t(0), 4, t(0)).
	add(t(2), t(0), t(2)).
	sub(sp, t(2), t(2)).			% create stack frame

	cmp(t(1), zero).
	beq(2/f).
	sub(t(2), word(17), sp).

	mov(r(1), t(0)).
label(1).
	ld([t(0)-tlst], r(1)).		    % The datum passed in r(1) is not
	st(r(1), [t(2)-0]).		    % needed anymore, so r(1) can be
	cmp(t(1), 1).
	beq(2/f).
	sub(t(1), 1, t(1)).		    % used like a temporary.
	add(t(2), 4, t(2)).
	ba(1/b).
	ld([t(0)+(word(1)-tlst)], t(0)).

label(2).
	ld([sp+word(17)], ARG0_REGISTER).
	ld([sp+word(18)], ARG1_REGISTER).
	ld([sp+word(19)], ARG2_REGISTER).
	ld([sp+word(20)], ARG3_REGISTER).
	ld([sp+word(21)], ARG4_REGISTER).
	jmpl(r(0), cp).
	ld([sp+word(22)], ARG5_REGISTER).

	% Restore registers
	sethi(hi('_OffboardRegisters'), offboard_registers).
	or(lo('_OffboardRegisters'), offboard_registers, offboard_registers).
	ld([&(cp)], cp).

	mov(RETURN_REGISTER, r(3)).	    % handle return value

	sethi(hi(foreign_work_space), t(0)). % reset foreign_work_space_next
	or(lo(foreign_work_space), t(0), t(0)).
	sethi(hi(foreign_work_space_next), t(1)).
# if GC
	mov(1, t(2)).
	st(t(2), [&(prolog_context)]).	    % set prolog_context
	ld([&(overflow)], overflow).
# endif
	jmp(cp+8).
	st(t(0), [t(1)+lo(foreign_work_space_next)]).

% '@ c_address_to_prolog_address'(+ReturnValue, -Address)
% :- mode('@ c_address_to_prolog_address'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(ground(B),rderef(B)),y).
simple_procedure('@ c_address_to_prolog_address'/2).
	jmp(tcp+8).
	add(r(0), tint, r(1)).

% '@ c_integer_to_prolog_integer'(+ReturnValue, -Integer)
% :- mode('@ c_integer_to_prolog_integer'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(integer(B),deref(B)),y).
simple_procedure('@ c_integer_to_prolog_integer'/2).
	sll(r(0), 4, r(1)).
	jmp(tcp+8).
	add(r(1), tint, r(1)).

% '@ c_vector_descriptor_address_to_prolog_list'(+ReturnValue, -List)
% :- mode('@ c_vector_descriptor_address_to_prolog_list'(A,B),uninit_reg(B),
%	  (ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_vector_descriptor_address_to_prolog_list'/2).
	ld([r(0)+0], t(1)).
	cmp(t(1), zero).
	'bne,a'(1/f).
	add(h, tlst, r(1)).

	jmp(tcp+8).
	mov(tatm^[], r(1)).

label(1).
	ld([r(0)+4], t(0)).
label(2).
	ld([t(0)-0], t(2)).
	add(h, word(2), h).
	st(t(2), [h-word(2)]).
	cmp(t(1), 1).
	beq(3/f).
	sub(t(1), 1, t(1)).

	add(h, tlst, t(2)).
	st(t(2), [h-word(1)]).
	ba(2/b).
	add(t(0), 4, t(0)).

label(3).
	mov(tatm^[], t(2)).
	jmp(tcp+8).
	st(t(2), [h-word(1)]).

% '@ c_string_to_prolog_name'(+ReturnValue, -Name)
% :- mode('@ c_string_to_prolog_name'(A,B),uninit_reg(B),(ground(A),rderef(A)),
%	  (list(B),ground(B),rderef(B)),y).
simple_procedure('@ c_string_to_prolog_name'/2).
	mov(zero, t(1)).
	ldub([r(0)-0], t(1)).
	cmp(t(1), zero).
	'bne,a'(1/f).
	add(h, tlst, r(1)).

	jmp(tcp+8).
	mov(tatm^[], r(1)).

label(1).
	add(r(0), 1, t(0)).
label(2).
	sll(t(1), 4, t(1)).
	add(t(1), tint, t(1)).
	add(h, word(2), h).
	st(t(1), [h-word(2)]).
	mov(zero, t(1)).
	ldub([t(0)-0], t(1)).
	cmp(t(1), zero).
	'beq,a'(3/f).
	mov(tatm^[], t(0)).

	add(h, tlst, t(2)).
	st(t(2), [h-word(1)]).
	ba(2/b).
	add(t(0), 1, t(0)).

label(3).
	jmp(tcp+8).
	st(t(0), [h-word(1)]).
#endif
