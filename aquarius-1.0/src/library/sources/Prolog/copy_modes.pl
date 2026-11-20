/*
 * library/sources/Prolog/copy_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('@ make_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ continue_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ make_name_copy'(A,B),uninit_reg(B),(list(A),ground(A),rderef(A)),
	(list(B),ground(B),rderef(B)),y).
:- mode('@ make_firm_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ continue_firm_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ make_name_firm_copy'(A,B),uninit_reg(B),
	(list(A),ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
