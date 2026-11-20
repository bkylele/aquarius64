/*
 * library/sources/Prolog/input_output_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('@ get0'(A),uninit_reg(A),true,(integer(A),deref(A)),y).
:- mode('@ unget'(A),deref(A),integer(A),true,y).
:- mode('@ put'(A),deref(A),nonnegative(A),true,y).
