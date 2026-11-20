/*
 * library/sources/Prolog/databases_modal_entry.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

%:- mode(erase(A),deref(A),true,true,n).
:- mode('$ erase 1'(A),deref(A),nonnegative(A),true,n).

:- modal_entry(erase(A),
   mode((A='$ ref'(A1),nonnegative(A1)),
	entry('$ erase 1'(A1)),
	entry(erase(A))
       )).



%:- mode(instance(A,B),(deref(A),deref(B)),true,true,n).
:- mode('$ instance 1'(A,B),(deref(A),deref(B)),nonnegative(A),true,n).

:- modal_entry(instance(A,B),
   mode((A='$ ref'(A1),nonnegative(A1)),
	entry('$ instance 1'(A1,B)),
	entry(instance(A,B))
       )).



%:- mode(assert(A,B),(deref(A),deref(B)),true,(B='$ ref'(B1),nonnegative(B1)),
%	n).
%:- mode(asserta(A,B),(deref(A),deref(B)),true,(B='$ ref'(B1),nonnegative(B1)),
%	n).
%:- mode(assertz(A,B),(deref(A),deref(B)),true,(B='$ ref'(B1),nonnegative(B1)),
%	n).
:- mode('$ assert *2'(A,B,C,D),(deref(A),deref(B),uninit(C)),(A==a;A==z),
	(C='$ ref'(C1),nonnegative(C1),rderef(C)),n).

:- modal_entry(assert(A,B),
   mode(uninit(B),
	entry('$ assert *2'(z,A,B,assert(A,_))),
	entry(assert(A,B))
       )).

:- modal_entry(asserta(A,B),
   mode(uninit(B),
	entry('$ assert *2'(a,A,B,assert(A,_))),
	entry(asserta(A,B))
       )).

:- modal_entry(assertz(A,B),
   mode(uninit(B),
	entry('$ assert *2'(z,A,B,assert(A,_))),
	entry(assertz(A,B))
       )).



%:- mode(clause(A,B,C),(deref(A),deref(B),deref(C)),true,
%	((atom(A);structure(A)),C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ clause *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	((atom(A);structure(A)),rderef(A),C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ clause *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	((atom(A);structure(A)),C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
:- mode('$ clause 3'(A,B,C),(deref(A),deref(B),deref(C)),nonnegative(C),
	(atom(A);structure(A)),n).
:- mode('$ clause *1 *2 3'(A,B,C),(uninit_reg(A),uninit_reg(B),deref(C)),
	nonnegative(C),((atom(A);structure(A)),rderef(A),rderef(B)),n).

:- modal_entry(clause(A,B,C),
	mode((uninit_reg(A),uninit_reg(B)),
             entry('$ clause *1 *2 3'(A,B,C)),
	mode(uninit(A),
             entry('$ clause *1'(A,B,C)),
	mode(uninit(C),
	     entry('$ clause *3'(A,B,C)),
	mode((C='$ ref'(C1),nonnegative(C1)),
	     entry('$ clause 3'(A,B,C1)),
	     entry(clause(A,B,C))
	    ))
       ))).



%:- mode(recorda(A,B,C),(deref(A),deref(B),deref(C)),true,
%	(C='$ ref'(C1),nonnegative(C1)),n).
%:- mode(recordz(A,B,C),(deref(A),deref(B),deref(C)),true,
%	(C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ recorda 1'(A,B,C),(deref(A),deref(B),deref(C)),
	(integer(A);atom(A);compound(A)),(C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ recordz 1'(A,B,C),(deref(A),deref(B),deref(C)),
	(integer(A);atom(A);compound(A)),(C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ recorda *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
:- mode('$ recordz *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
:- mode('$ record 1 *3'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	((A==a;A==z),(integer(B);atom(B);compound(B))),
	(nonnegative(D),deref(D)),n).

:- modal_entry(recorda(A,B,C),
   mode((integer(A);atom(A);compound(A)),
	mode(uninit(C),
	     entry((C='$ ref'(C1),'$ record 1 *3'(a,A,B,C1))),
	     entry('$ recorda 1'(A,B,C))
	    ),
	mode(uninit(C),
	     entry('$ recorda *3'(A,B,C)),
	     entry(recorda(A,B,C))
	    )
       )).

:- modal_entry(recordz(A,B,C),
   mode((integer(A);atom(A);compound(A)),
	mode(uninit(C),
	     entry((C='$ ref'(C1),'$ record 1 *3'(z,A,B,C1))),
	     entry('$ recordz 1'(A,B,C))
	    ),
	mode(uninit(C),
	     entry('$ recordz *3'(A,B,C)),
	     entry(recordz(A,B,C))
	    )
       )).



%:- mode(recorded(A,B,C),(deref(A),deref(B),deref(C)),true,
%	((integer(A);atom(A);compound(A)),C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ recorded *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	((integer(A);atom(A);compound(A)),rderef(A),
	C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ recorded 1'(A,B,C),(deref(A),deref(B),deref(C)),
	(integer(A);atom(A);compound(A)),(C='$ ref'(C1),nonnegative(C1)),n).
:- mode('$ recorded *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	((integer(A);atom(A);compound(A)),
	C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
:- mode('$ recorded 3'(A,B,C),(deref(A),deref(B),deref(C)),nonnegative(C),
	(integer(A);atom(A);compound(A)),n).
:- mode('$ recorded *1 *2 3'(A,B,C),(uninit_reg(A),uninit_reg(B),deref(C)),
	nonnegative(C),((integer(A);atom(A);compound(A)),rderef(A)),n).
:- mode('# recorded 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),
	(integer(A);atom(A);compound(A)),(nonnegative(C),deref(C)),n).

:- modal_entry(recorded(A,B,C),
   mode((uninit_reg(A),uninit_reg(B),C='$ ref'(C1),nonnegative(C1)),
	entry('$ recorded *1 *2 3'(A,B,C1)),
   mode(uninit(A),
        entry('$ recorded *1'(A,B,C)),
   mode((integer(A);atom(A);compound(A)),
	mode((uninit(B),uninit(C)),
	     entry((C='$ ref'(C1),'# recorded 1 *2 *3'(A,B,C1))),
	     entry('$ recorded 1'(A,B,C))
	    ),
	mode(uninit(C),
	     entry('$ recorded *3'(A,B,C)),
	mode((C='$ ref'(C1),nonnegative(C1)),
	     entry('$ recorded 3'(A,B,C1)),
	     entry(recorded(A,B,C))
	    ))
       )))).
