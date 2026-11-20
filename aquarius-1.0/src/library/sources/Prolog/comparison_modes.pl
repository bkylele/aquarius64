/*
 * library/sources/Prolog/comparison_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# type_number'(A,B),(deref(A),uninit_reg(B)),true,
	(deref(A),nonnegative(B),deref(B)),y).
:- mode('# compare'(A,B,C,D),(deref(A),uninit(B),deref(C),deref(D)),
	nonnegative(A),((B== >;B== <;B== =),deref(B),deref(C),deref(D)),n).
:- mode('# compare_names'(A,B,C),uninit(A),(list(B),ground(B),rderef(B),
	list(C),ground(C),rderef(C)),((A == >;A == <;A == =),deref(A)),n).
:- mode('# compare_args'(A,B,C,D,E),(deref(A),deref(B),uninit(C),deref(D),
	deref(E)),(nonnegative(A),nonnegative(B),compound(D),compound(E)),
	((C == >;C == <;C == =),deref(C)),n).
:- mode('# merge'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(nonnegative(A),atom(B),ground(C),ground(D)),true,n).
