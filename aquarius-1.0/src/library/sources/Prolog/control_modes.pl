/*
 * library/sources/Prolog/control_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# call_compiled'(A,B),deref(B),(ground(A),rderef(A),compound(B)),true,
	n).

:- mode('@ abort',true,true,true,n).
:- mode('@ halt',true,true,true,n).
