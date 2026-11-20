/*
 * library/sources/Prolog/terms_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# ensure_functor_block'(A,B,C,D),deref(D),(ground(A),rderef(A),
	ground(B),rderef(B),ground(C),rderef(C),integer(D),D>0),true,n).
:- mode('# get_atom'(A,B),(deref(A),uninit(B)),(list(A),ground(A)),
	(atom(B),deref(B)),n).
:- mode('# get_atom'(A,B,C,D,E),uninit(E),(ground(A),rderef(A),
	ground(C),rderef(C),list(D),ground(D),rderef(D)),true,n).
:- mode('# hash_name'(A,B,C,D),(deref(B),deref(C),uninit_reg(D)),
	(list(A),ground(A),rderef(A),nonnegative(B),nonnegative(C)),
	(nonnegative(D),deref(D)),y).
/*
 * y, the simple_call protocol flag, is a fib: C is not preserved.  This does
 * no harm ordinarily, but beware of cases like the following:
 *
 * foo(Name, HashTableSizeMinus1, Output) :-
 *	'# hash_name'(Name, HashTableSizeMinus1, 0, I),
 *	bar(Name, I, 0, Output).
 *
 * The third argument to bar/4 will not be set to 0 as it should be, because
 * the compiler believes r(2) remains 0 after the call to '# hash_name'/4.
 */
