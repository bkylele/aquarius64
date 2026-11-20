/*
 * manager/sources/Assembly/abort.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"

% abort() is called from C.  It jumps to '@ abort'/0, written in Prolog.
% The procedure name must match the conventions of the C compiler.

#if SPARC
:- intermediate_input.

procedure('_abort').
	sethi(hi('@ abort'/0), t(0)).
	jmp(t(0)+lo('@ abort'/0)).
	nop.
#endif

#if MIPS
:- intermediate_input.

procedure(abort).
	j('@ abort'/0).
#endif

#if MC68020
:- intermediate_input.

procedure('_abort').
	jmp('@ abort'/0).
#endif

#if PARISC
:- intermediate_input.

	text.
	'.import'('@ abort'/0).

procedure('_abort').
	b('@ abort'/0).
	nop.
#endif
