/*
 * manager/sources/Assembly/check_for_overflows.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "registers.h"

#if GC

% checkForOverflows0 is called when the memory overflow timer is signalled.
% It calls the C routine checkForOverflows to determine if we should really
% do the overflow check (i.e., we are executing in Prolog, currently, and
% not C).  It returns a flag, in the C return register, to indicate if we
% should, and if so, the Prolog overflow register is set non-zero.  If this
% can be done directly in C (as on some processor/OS combinations), this
% routine is not needed.

# if SPARC | MIPS
% Note: This is not needed for these processors
# endif

# if MC68020
:- intermediate_input.

procedure('_checkForOverflows0').
	jsr('_checkForOverflows').
	cmpl(0, RETURN_REGISTER).
	jeq(overflow_check_done).

#  if HPUX
/*
 * HP-UX makes it absurdly difficult to assign a value to a register from a
 * signal handler.  It is necessary to write into a stack frame from which
 * registers are restored.  It would be sensible if the appropriate part of
 * this stack frame were accessible via the sigcontext data structure, but
 * it is not.  The following instruction was determined by experiment.
 */
	movl(1, [sp+(word(12)+word(OVERFLOW_REGISTER_NUMBER))]).
#  endif
#  if SUNOS
/*
 * SunOS is more reasonable.
 */
	movl(1, overflow).
#  endif

label(overflow_check_done).
	rts.

# endif

# if PARISC
I don't know whether or not this is needed.
# endif

#endif
