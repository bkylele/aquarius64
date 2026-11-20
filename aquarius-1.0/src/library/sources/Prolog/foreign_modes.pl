/*
 * library/sources/Prolog/foreign_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

:- mode('@ prolog_address_to_c_address'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ prolog_integer_to_c_integer'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ prolog_name_to_c_string'(A,B),uninit_reg(B),
	(list(A),ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ prolog_term_to_c_word'(A,B),(deref(A),uninit_reg(B)),true,
	(ground(B),rderef(B)),y).
:- mode('@ reserve_c_integer'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- mode('@ call_c'(A,B,C,D),(deref(C),uninit_reg(D)),(ground(A),rderef(A),
	list(B),ground(B),rderef(B),nonnegative(C)),(ground(D),rderef(D)),n).
:- mode('@ c_address_to_prolog_address'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ c_integer_to_prolog_integer'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(integer(B),deref(B)),y).
:- mode('@ c_integer_output_to_prolog_integer'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(integer(B),deref(B)),y).
:- mode('@ c_vector_descriptor_address_to_prolog_list'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
:- mode('@ c_string_to_prolog_name'(A,B),uninit_reg(B),(ground(A),rderef(A)),
	(list(B),ground(B),rderef(B)),y).
