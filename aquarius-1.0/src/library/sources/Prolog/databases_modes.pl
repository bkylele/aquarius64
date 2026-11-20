/*
 * library/sources/Prolog/databases_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# erase_item'(A,B,C,D,E,F),(deref(B),deref(C),deref(D)),
	(ground(A),rderef(A),integer(B),nonnegative(C),
	(D==record;D==clause),ground(E),rderef(E)),true,n).
:- mode('# clause 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),
	(atom(A);structure(A)),(rderef(B),nonnegative(C),deref(C)),n).
:- mode('# nonindexed_clause'(A,B,C,D),(deref(A),uninit(B),uninit(C)),
	((atom(A);structure(A)),ground(D),rderef(D)),
	(rderef(B),nonnegative(C),deref(C)),n).
:- mode('# nonindexed_clause'(A,B,C,D,E,F,G),(deref(B),deref(E),uninit(F),
	uninit(G)),(ground(A),rderef(A),nonnegative(B),ground(C),rderef(C),
	ground(D),rderef(D),(atom(E);structure(E))),true,n).
:- mode('# indexed_clause'(A,B,C,D,E),(deref(A),uninit(B),uninit(C),
	deref(E)),((atom(A);structure(A)),ground(D),rderef(D),
	nonnegative(E)),true,n).
:- mode('# indexed_clause'(A,B,C,D,E,F,G,H),(deref(B),deref(C),deref(F),
	uninit(G),uninit(H)),(ground(A),rderef(A),integer(B),nonnegative(C),
	ground(D),rderef(D),ground(E),rderef(E),(atom(F);structure(F))),true,
	n).
:- mode('# indexed_clause'(A,B,C,D,E,F,G,H,I,J),(deref(B),deref(D),deref(E),
	deref(H),uninit(I),uninit(J)),(ground(A),rderef(A),integer(B),
	ground(C),rderef(C),integer(D),nonnegative(E),ground(F),rderef(F),
	ground(G),rderef(G),(atom(H);structure(H))),true,n).
:- mode('# hash_arg'(A,B),(deref(A),uninit(B)),nonvar(A),
	(nonnegative(B),deref(B)),n).
:- mode('# recorded 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),
	 (integer(A);atom(A);compound(A)),(nonnegative(C),deref(C)),n).
:- mode('# recorded'(A,B,C),(uninit(A),uninit(B)),(ground(C),rderef(C)),true,
	n).
:- mode('# recorded'(A,B,C,D,E,F),(deref(B),uninit(E),uninit(F)),(ground(A),
	rderef(A),nonnegative(B),ground(C),rderef(C),ground(D),rderef(D)),
	true,n).
:- mode('# sweep_call_stack'(A,B,C),deref(B),(ground(A),rderef(A),
	(B==record;B==clause),ground(C),rderef(C)),true,n).
