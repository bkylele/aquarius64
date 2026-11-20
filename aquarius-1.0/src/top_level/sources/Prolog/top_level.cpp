/*
 * top_level/sources/top_level.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood
 */

'$ top_level_0' :-
	nl,
	write(
#if MC68020 & HPUX
'Aquarius Prolog version 1.0 top-level (MC68020, HP-UX)'
#endif
#if PARISC & HPUX
'Aquarius Prolog version 1.0 top-level (PARISC, HP-UX)'
#endif
#if MC68020 & SUNOS
'Aquarius Prolog version 1.0 top-level (MC68020, SunOS)'
#endif
#if SPARC & SUNOS
'Aquarius Prolog version 1.0 top-level (SPARC, SunOS)'
#endif
#if MIPS & RISCOS
'Aquarius Prolog version 1.0 top-level (MIPS R3000, RISC/os)'
#endif
#if MIPS & ULTRIX
'Aquarius Prolog version 1.0 top-level (MIPS R3000, ULTRIX)'
#endif
	     ), nl,
	nl,
	'$ top_level'.
