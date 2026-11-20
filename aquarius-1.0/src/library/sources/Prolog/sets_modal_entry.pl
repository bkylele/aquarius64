/*
 * library/sources/Prolog/sets_modal_entry.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

%:- mode(setof(A,B,C),(deref(A),deref(B),deref(C)),true,cons(C),n).
:- mode('$ setof *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,cons(C),n).

:- modal_entry(setof(A,B,C),
   mode(uninit(C),
	entry('$ setof *3'(A,B,C)),
	entry(setof(A,B,C))
       )).



%:- mode(bagof(A,B,C),(deref(A),deref(B),deref(C)),true,cons(C),n).
:- mode('$ bagof *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(cons(C),deref(C)),n).

:- modal_entry(bagof(A,B,C),
   mode(uninit(C),
	entry('$ bagof *3'(A,B,C)),
	entry(bagof(A,B,C))
       )).



%:- mode(findall(A,B,C),(deref(A),deref(B),deref(C)),true,list(C),n).
:- mode('$ findall *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(list(C),rderef(C)),n).

:- modal_entry(findall(A,B,C),
   mode(uninit(C),
	entry('$ findall *3'(A,B,C)),
	entry(findall(A,B,C))
       )).
