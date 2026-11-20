/*
 * back_end/sources/Prolog/back_end.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"

#if AQUARIUS
:- option(analyze).
:- option(float).
:- notoption(comment).
#endif

:- prolog_flag(character_escapes, _, on).

:- dynamic i/1, o/1, xi/1, xo/1, library/0, intermediate_output/0, dbx/0,
	   verbose/0, intermediate_input/0, noexpand/0, peep/0, profile/0,
	   macro/2, etrace/0.

#if QUINTUS2
create(FileName) :-
	save(FileName, 1), !,
	back_end,
	halt.
create(_).
#endif

#if QUINTUS3
create(FileName) :-
	save_program(FileName, back_end),
	halt.
#endif

#include "top.cpp"
#include "b_to_i1.cpp"
#include "procedural.cpp"
#include "conditional.cpp"
#include "unification.cpp"
#include "arithmetic.cpp"
#include "i1_to_i2.cpp"
#include "i2_to_i3.cpp"
#include "i3_to_i4.cpp"
#include "i4_to_i5.cpp"
#include "peephole.cpp"
#include "output.cpp"
#include "macros.cpp"

i(user_input).   % default code input is standard input	
o(user_output).  % default code output is standard output
xi(user_input).  % default chain input is standard input
xo(user_output). % default chain output is standard output
