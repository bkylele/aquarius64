/*
 * manager/sources/Assembly/start_up.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"

% start_up is called from the C main, inside startUp.c in order to complete
% starting execution of a Prolog program.  The name of this procedure must
% follow the C compiler naming convention.  This procedure is responsible for
% setting up the registers as expected by Prolog and jumping to the
% initialization code created by the back_end (initialize).

#if SPARC
:- intermediate_input.

procedure('_start_up').
	set('_OffboardRegisters', offboard_registers).

	st(sp, [&(initial_stack_pointer)]).

	% following locations and registers should be ordered for double loads

	ld([&(cp)], cp).
	ld([&(hb)], hb).
	ld([&(h)], h).
	ld([&(tr)], tr).
	ld([&(e)], e).
	ld([&(b)], b).

# if GC
	mov(zero, overflow).
	mov(1, t(1)).
	st(t(1), [&(prolog_context)]).
# endif

	sethi(hi(initialize), t(0)).
	jmp(t(0)+lo(initialize)).
	nop.
#endif

#if MIPS
:- intermediate_input.

procedure(start_up).
	la(offboard_registers,'OffboardRegisters').

	li(tag(tlst),tlst).
	li(tag(tstr),tstr).
	li(tag(tflt),tflt).
	li(tag(tint),tint).
	li(tag(tatm),tatm).

	lw(cp,&(cp)).
	lw(hb,&(hb)).
	lw(h,&(h)).
# if SDA
	lw(sda_queue_next,&(sda_queue_next)).
# endif
	lw(tr,&(tr)).
	lw(e,&(e)).
	lw(b,&(b)).
# if GC
	li(overflow,0).

	li(t(0),1).
	sw(t(0),&(prolog_context)).
# endif
	j(initialize).
#endif

#if MC68020
:- intermediate_input.

procedure('_start_up').
	lea('_OffboardRegisters',offboard_registers).

	movl(sp,[&(initial_stack_pointer)]).

	movl([&(cp)],cp).
	movl([&(hb)],hb).
	movl([&(h)],h).
	movl([&(tr)],tr).
	movl([&(e)],e).
	movl([&(b)],b).

# if GC
	movl(0,overflow).

	movl(1,[&(prolog_context)]).
# endif

	jmp(initialize).
#endif

#if PARISC
:- intermediate_input.

	data.
	'.import'('_OffboardRegisters').
	text.
	'.import'(initialize).

procedure('_start_up').
	ldil(left('_OffboardRegisters'), t(0)).
	ldo(t(0)+right('_OffboardRegisters'), offboard_registers).

	stw(sp, [&(initial_stack_pointer)]).

	% following locations and registers should be ordered for double loads

	ldw([&(cp)], cp).
	ldw([&(hb)], hb).
	ldw([&(h)], h).
	ldw([&(tr)], tr).
	ldw([&(e)], e).

# if GC
	copy(zero, overflow).
	ldi(1, t(1)).
	stw(t(1), [&(prolog_context)]).
# endif

	b(initialize).
	ldw([&(b)], b).
#endif
