/*
 * library/sources/Prolog/input_output_modal_entry.pl is part of Aquarius
 * Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

%:- mode(put(A),deref(A),true,true,n).
:- mode('$ put_1'(A,B),deref(A),ground(A),true,n).
:- mode('@ put'(A),deref(A),true,true,y).

:- modal_entry(put(A),
   mode((nonnegative(A),A=<127),
	entry('@ put'(A)),
   mode(ground(A),
	entry('$ put_1'(A,put(A))),
	entry(put(A))
       ))).



%:- mode(tab(A),deref(A),true,true,n).
:- mode('$ tab_1'(A,B),deref(A),ground(A),true,n).
:- mode('$ tab'(A),deref(A),integer(A),true,n).

:- modal_entry(tab(A),
   mode(integer(A),
	entry('$ tab'(A)),
   mode(ground(A),
	entry('$ tab_1'(A,tab(A))),
	entry(tab(A))
       ))).
