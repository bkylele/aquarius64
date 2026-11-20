/*
 * library/sources/Prolog/comparison_modal_entry.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

%:- mode(compare(A,B,C),(deref(A),deref(B),deref(C)),true,((A== >;A== <;A== =),
%	deref(B),deref(C)),n).
:- mode('$ compare *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	((A== >;A== <;A== =),deref(A),deref(B),deref(C)),n).
:- mode('$ compare 1'(A,B,C),(deref(A),deref(B),deref(C)),(A== >;A== <;A== =),
	(deref(B),deref(C)),n).

:- modal_entry(compare(A,B,C),
   mode(uninit(A),
	entry('$ compare *1'(A,B,C)),
   mode((A== >;A== <;A== =),
	entry('$ compare 1'(A,B,C)),
	entry(compare(A,B,C))
       ))).



%:- mode(sort(A,B),(deref(A),deref(B)),true,list(B),n).
:- mode('$ sort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).

:- modal_entry(sort(A,B),
   mode(uninit(B),
	entry('$ sort *2'(A,B)),
	entry(sort(A,B))
       )).



%:- mode(msort(A,B),(deref(A),deref(B)),true,list(B),n).
:- mode('$ msort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).

:- modal_entry(msort(A,B),
   mode(uninit(B),
	entry('$ msort *2'(A,B)),
	entry(msort(A,B))
       )).



%:- mode(keysort(A,B),(deref(A),deref(B)),true,list(B),n).
:- mode('$ keysort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).

:- modal_entry(keysort(A,B),
   mode(uninit(B),
	entry('$ keysort *2'(A,B)),
	entry(keysort(A,B))
       )).
