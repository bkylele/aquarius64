/*
 * library/sources/Prolog/choice_points_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('@ get_choice_point'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- mode('@ get_retry_address'(A,B),uninit_reg(B),(ground(A),rderef(A)),
	(ground(B),rderef(B)),y).
