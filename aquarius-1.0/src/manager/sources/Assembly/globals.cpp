/*
 * manager/sources/Assembly/globals.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "registers.h"

% globalSuccess0 is responsible for jumping to the C routine, globalSuccess()
% when a user program successfully completes.  It must deal with the C compiler
% naming convention for both globalSuccess0 and globalSuccess.  globalSuccess0
% is loaded into the cp in the C routine, startUp.
% This could use the Foreign language interface.  I'm not sure why it doesn't.

#if SPARC
:- intermediate_input.

procedure('_globalSuccess0').
#if GC
	st(zero, [&(prolog_context)]).
#endif
	sethi(hi('_globalSuccess'), t(0)).
	jmp(t(0)+lo('_globalSuccess')).
	ld([&(initial_stack_pointer)], sp).
#endif

#if MIPS
:- intermediate_input.

procedure(globalSuccess0).
# if GC
	li(ARG0_REGISTER,0).
	sw(ARG0_REGISTER,&(prolog_context)).
# endif
	j(globalSuccess).
#endif

#if MC68020
:- intermediate_input.

procedure('_globalSuccess0').
# if GC
	movl(0,[&(prolog_context)]).
# endif
	movl([&(initial_stack_pointer)],sp).
	jmp('_globalSuccess').
#endif

#if PARISC
:- intermediate_input.

	text.
	'.import'('_globalSuccess').

procedure('_globalSuccess0').
# if GC
	stw(zero, [&(prolog_context)]).
# endif
	b('_globalSuccess').
	ldw([&(initial_stack_pointer)], sp).
#endif


% globalFailure0 is responsible for jumping to the C routine, globalFailure()
% when a user program fails.  It must deal with the C compiler naming
% convention, for both globalFailure0 and globalFailure.  The C routine,
% startUp creates an initial choicepoint with this routine as the failure
% address.
% This could use the Foreign language interface.  I'm not sure why it doesn't.

#if SPARC
:- intermediate_input.

procedure('_globalFailure0').
# if GC
	st(zero, [&(prolog_context)]).
# endif
	sethi(hi('_globalFailure'), t(0)).
	jmp(t(0)+lo('_globalFailure')).
	ld([&(initial_stack_pointer)], sp).
#endif

#if MIPS
:- intermediate_input.

procedure(globalFailure0).
# if GC
	li(ARG0_REGISTER,0).
	sw(ARG0_REGISTER,&(prolog_context)).
# endif
	j(globalFailure).
#endif

#if MC68020
:- intermediate_input.

procedure('_globalFailure0').
# if GC
	movl(0,[&(prolog_context)]).
# endif
	movl([&(initial_stack_pointer)],sp).
	jmp('_globalFailure').
#endif

#if PARISC
:- intermediate_input.

	text.
	'.import'('_globalFailure').

procedure('_globalFailure0').
# if GC
	stw(zero, [&(prolog_context)]).
# endif
	b('_globalFailure').
	ldw([&(initial_stack_pointer)], sp).
#endif
