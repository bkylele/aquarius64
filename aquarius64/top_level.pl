% Adapted from aquarius-1.0/src/top_level/sources/Prolog/top_level.cpp.
% Copyright (C) 1992 Ralph Clarke Haygood.
% The original chooses its banner by CPU and OS symbol (MIPS & ULTRIX, ...)
% and has no branch for the 64-bit LLVM configuration, which defines MIPS
% only as a code-generation family (docs/configuration.md); only the banner
% text differs. The original is checked against the shipped MIPS top level
% by aquarius64/stage2.sh.

'$ top_level_0' :-
	nl,
	write(
'Aquarius Prolog version 1.0 top-level (64-bit, LLVM)'
	     ), nl,
	nl,
	'$ top_level'.
