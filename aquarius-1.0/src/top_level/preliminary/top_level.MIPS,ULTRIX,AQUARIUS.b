
% Aquarius Prolog compiler
% Copyright (C) 1989-92 Peter Van Roy
% All rights reserved.
% Creation date Wed Aug 12 19:31:38 PDT 1992



procedure('$ top_level_0'/0).
	entry('$ top_level_0'/0,0).
	allocate(0).
	call(nl/0).
	move(tatm^'Aquarius Prolog version 1.0 top-level (MIPS R3000, ULTRIX)',r(0)).
	call(write/1).
	call(nl/0).
	call(nl/0).
	deallocate(0).
	jump('$ top_level'/0).


procedure('$ init_$ top_level_0/0'/0).
	entry('$ init_$ top_level_0/0'/0,0).
	return.
