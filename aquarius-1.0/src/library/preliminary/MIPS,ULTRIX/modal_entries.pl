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
/*
 * library/sources/Prolog/terms_modal_entry.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

%:- mode(functor(A,B,C),(deref(A),deref(B),deref(C)),true,
%	(functor(A,B,C),atomic(B),nonnegative(C),C=<255),n).
:- mode('$ functor *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	(functor(A,B,C),rderef(A),atomic(B),nonnegative(C),C=<255),n).
:- mode('$ functor 1'(A,B,C),(deref(A),deref(B),deref(C)),nonvar(A),
	(functor(A,B,C),atomic(B),nonnegative(C),C=<255),n).
:- mode('$ functor *2'(A,B,C),(deref(A),uninit(B),deref(C)),true,
	(functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255),n).
:- mode('$ functor *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(functor(A,B,C),atomic(B),nonnegative(C),C=<255,deref(C)),n).
:- mode('$ functor 2'(A,B,C),(deref(A),deref(B),deref(C)),atomic(B),
	(functor(A,B,C),nonnegative(C),C=<255),n).
:- mode('$ functor 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonnegative(C),C=<255),(functor(A,B,C),atomic(B)),n).
:- mode('$ functor *1 2'(A,B,C),(uninit(A),deref(B),deref(C)),atomic(B),
	(functor(A,B,C),rderef(A),nonnegative(C),C=<255),n).
:- mode('$ functor 1 *2'(A,B,C),(deref(A),uninit(B),deref(C)),nonvar(A),
	(functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255),n).
:- mode('$ functor 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),atomic(B)),(functor(A,B,C),nonnegative(C),C=<255),n).
:- mode('$ functor *1 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	(nonnegative(C),C=<255),(functor(A,B,C),rderef(A),atomic(B)),n).
:- mode('$ functor 1 *3'(A,B,C),(deref(A),deref(B),uninit(C)),nonvar(A),
	(functor(A,B,C),atomic(B),nonnegative(C),C=<255,deref(C)),n).
:- mode('$ functor 1 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),nonnegative(C),C=<255),(functor(A,B,C),atomic(B)),n).
:- mode('$ functor *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),true,
	(functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255,deref(C)),n).
:- mode('$ functor 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(atomic(B),nonnegative(C),C=<255),functor(A,B,C),n).
:- mode('$ functor *1 2 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	(atomic(B),nonnegative(C),C=<255),(functor(A,B,C),rderef(A)),n).
:- mode('$ functor 1 *2 *3'(A,B,C),(deref(A),uninit_reg(B),uninit_reg(C)),
	nonvar(A),(functor(A,B,C),atomic(B),deref(B),
	nonnegative(C),C=<255,deref(C)),n).
:- mode('$ functor 1 *2 3'(A,B,C),(deref(A),uninit_reg(B),deref(C)),(nonvar(A),
	nonnegative(C),C=<255),(functor(A,B,C),atomic(B),deref(B)),n).
:- mode('$ functor 1 2 *3'(A,B,C),(deref(A),deref(B),uninit_reg(C)),(nonvar(A),
	atomic(B)),(functor(A,B,C),nonnegative(C),C=<255,deref(C)),n).
:- mode('$ functor 1 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),atomic(B),nonnegative(C),C=<255),functor(A,B,C),n).

:- modal_entry(functor(A,B,C),
   mode(nonvar(A),
	mode(uninit_reg(B),
	     mode(uninit_reg(C),
		  entry('$ functor 1 *2 *3'(A,B,C)),
	     mode((nonnegative(C),C=<255),
		  entry('$ functor 1 *2 3'(A,B,C)),
		  mode(uninit(B),
		       entry('$ functor 1 *2'(A,B,C)),
		       entry(functor(A,B,C))))),
	mode(uninit(B),
   	     entry('$ functor 1 *2'(A,B,C)),
	mode(atomic(B),
	     mode(uninit(C),
		  entry('$ functor 1 2 *3'(A,B,C)),
	     mode((nonnegative(C),C=<255),
		  entry('$ functor 1 2 3'(A,B,C)),
		  entry('$ functor 1 2'(A,B,C))
		 )),
	     mode(uninit(C),
		  entry('$ functor 1 *3'(A,B,C)),
	     mode((nonnegative(C),C=<255),
		  entry('$ functor 1 3'(A,B,C)),
		  entry('$ functor 1'(A,B,C))
		 ))
	    ))),
   mode(uninit(A),
	mode(atomic(B),
	     mode((nonnegative(C),C=<255),
		  entry('$ functor *1 2 3'(A,B,C)),
		  entry('$ functor *1 2'(A,B,C))
		 ),
	     mode((nonnegative(C),C=<255),
		  entry('$ functor *1 3'(A,B,C)),
		  entry('$ functor *1'(A,B,C))
		 )
	    ),
	mode(uninit(B),
	     mode(uninit(C),
		  entry('$ functor *2 *3'(A,B,C)),
		  entry('$ functor *2'(A,B,C))
		 ),
	mode(atomic(B),
	     mode((nonnegative(C),C=<255),
		  entry('$ functor 2 3'(A,B,C)),
		  entry('$ functor 2'(A,B,C))
		 ),
	     mode(uninit(C),
		  entry('$ functor *3'(A,B,C)),
	     mode((nonnegative(C),C=<255),
		  entry('$ functor 3'(A,B,C)),
		  entry(functor(A,B,C))
		 ))
	    ))
       ))).



%:- mode(arg(A,B,C),(deref(A),deref(B),deref(C)),true,
%	(integer(A),A>0,compound(B)),n).
:- mode('$ arg 1'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),A>0),
	compound(B),n).
:- mode('$ arg 2'(A,B,C),(deref(A),deref(B),deref(C)),compound(B),
	(integer(A),A>0),n).
:- mode('$ arg 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	(integer(A),A>0,compound(B)),true,n).
:- mode('$ arg *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(integer(A),A>0,compound(B),deref(C)),n).
:- mode('$ arg 1 *3'(A,B,C),(deref(A),deref(B),uninit(C)),(integer(A),A>0),
	(compound(B),deref(C)),n).
:- mode('$ arg 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),compound(B),
	(integer(A),A>0,deref(C)),n).
:- mode('$ arg 1 2 *3'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	(integer(A),A>0,compound(B)),deref(C),n).

:- modal_entry(arg(A,B,C),
   mode(A>0,
	mode(compound(B),
	     mode(uninit_reg(C),
		  entry('$ arg 1 2 *3'(A,B,C)),
		  entry('$ arg 1 2'(A,B,C))
		 ),
	     mode(uninit(C),
		  entry('$ arg 1 *3'(A,B,C)),
		  entry('$ arg 1'(A,B,C))
		 )
	    ),
	mode(compound(B),
	     mode(uninit(C),
		  entry('$ arg 2 *3'(A,B,C)),
		  entry('$ arg 2'(A,B,C))
		 ),
	     mode(uninit(C),
		  entry('$ arg *3'(A,B,C)),
		  entry(arg(A,B,C))
		 )
	    )
       )).



%:- mode(A=..B,(deref(A),deref(B)),true,
%	(nonvar(A),B=[B1|B2],atomic(B1),list(B2)),n).
:- mode('$ =.. *1'(A,B),(uninit(A),deref(B)),true,
	(nonvar(A),rderef(A),B=[B1|B2],atomic(B1),list(B2)),n).
:- mode('$ =.. 1'(A,B),(deref(A),deref(B)),nonvar(A),
	(B=[B1|B2],atomic(B1),list(B2)),n).
:- mode('$ =.. *1 car(2)'(A,B,C),(uninit(A),deref(B),deref(C)),atomic(B),
	(nonvar(A),rderef(A),list(C)),n).
:- mode('$ =.. 1 car(2)'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),simple(B)),(atomic(B),list(C)),n).

:- modal_entry(A=..B,
   mode(nonvar(A),
	mode((var(B);(B=[B1|B2],simple(B1))),
	     entry('$ =.. 1 car(2)'(A,B1,B2)),
	     entry('$ =.. 1'(A,B))
	    ),
   mode(uninit(A),
	mode((B=[B1|B2],atomic(B1)),
	     entry('$ =.. *1 car(2)'(A,B1,B2)),
	     entry('$ =.. *1'(A,B))
	    ),
	entry(A=..B)
       ))).



%:- mode(length(A,B),(deref(A),deref(B)),true,(list(A),nonnegative(B)),n).
:- mode('$ length *2'(A,B),(deref(A),uninit(B)),true,
	(list(A),nonnegative(B),deref(B)),n).
:- mode('$ length 2'(A,B),(deref(A),deref(B)),nonnegative(B),list(A),n).

:- modal_entry(length(A,B),
   mode(uninit(B),
	entry('$ length *2'(A,B)),
   mode(nonnegative(B),
	entry('$ length 2'(A,B)),
	entry(length(A,B))
       ))).



%:- mode(atom_chars(A,B),(deref(A),deref(B)),true,(atom(A),list(B),ground(B)),
%	n).
:- mode('$ atom_chars *1'(A,B),(uninit(A),deref(B)),true,
	(atom(A),deref(A),list(B),ground(B)),n).
:- mode('$ atom_chars 1'(A,B),(deref(A),deref(B)),atom(A),(list(B),ground(B)),
	n).
:- mode('$ atom_chars *2'(A,B),(deref(A),uninit(B)),true,
	(atom(A),list(B),ground(B)),n).
:- mode('$ atom_chars 1 *2'(A,B),(deref(A),uninit_reg(B)),atom(A),
	(list(B),ground(B)),n).

:- modal_entry(atom_chars(A,B),
   mode(atom(A),
	mode(uninit_reg(B),
	     entry('$ atom_chars 1 *2'(A,B)),
	     entry('$ atom_chars 1'(A,B))
	    ),
   mode(uninit(A),
	entry('$ atom_chars *1'(A,B)),
	mode(uninit(B),
	     entry('$ atom_chars *2'(A,B)),
	     entry(atom_chars(A,B))
	    )
       ))).



%:- mode(number_chars(A,B),(deref(A),deref(B)),true,
%	(number(A),list(B),ground(B)),n).
:- mode('$ number_chars *1'(A,B),(uninit(A),deref(B)),true,
	(number(A),deref(A),list(B),ground(B)),n).
:- mode('$ number_chars 1'(A,B),(deref(A),deref(B)),number(A),
	(list(B),ground(B)),n).
:- mode('$ number_chars *2'(A,B),(deref(A),uninit(B)),true,
	(number(A),list(B),ground(B)),n).
:- mode('$ number_chars 1 *2'(A,B),(deref(A),uninit(B)),number(A),
	(list(B),ground(B)),n).

:- modal_entry(number_chars(A,B),
   mode(number(A),
	mode(uninit(B),
	     entry('$ number_chars 1 *2'(A,B)),
	     entry('$ number_chars 1'(A,B))
	    ),
   mode(uninit(A),
	entry('$ number_chars *1'(A,B)),
	mode(uninit(B),
	     entry('$ number_chars *2'(A,B)),
	     entry(number_chars(A,B))
	    )
       ))).



%:- mode(name(A,B),(deref(A),deref(B)),true,(atomic(A),list(B),ground(B)),n).
:- mode('$ name *1'(A,B),(uninit(A),deref(B)),true,
	(atomic(A),deref(A),list(B),ground(B)),n).
:- mode('$ name 1'(A,B),(deref(A),deref(B)),atomic(A),(list(B),ground(B)),n).
:- mode('$ name *2'(A,B),(deref(A),uninit(B)),true,
	(atomic(A),list(B),ground(B)),n).
:- mode('$ name 1 *2'(A,B),(deref(A),uninit(B)),atomic(A),
	(list(B),ground(B)),n).

:- modal_entry(name(A,B),
   mode(atomic(A),
	mode(uninit(B),
	     entry('$ name 1 *2'(A,B)),
	     entry('$ name 1'(A,B))
	    ),
   mode(uninit(A),
	entry('$ name *1'(A,B)),
	mode(uninit(B),
	     entry('$ name *2'(A,B)),
	     entry(name(A,B))
	    )
       ))).



%:- mode(numbervars(A,B,C),(deref(A),deref(B),deref(C)),true,
%	(ground(A),integer(B),integer(C)),n).
:- mode('$ numbervars 2'(A,B,C),(deref(A),deref(B),deref(C)),integer(B),
	(ground(A),integer(C)),n).
:- mode('$ numbervars *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(ground(A),integer(B),integer(C),deref(C)),n).
:- mode('$ numbervars 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),integer(B),
	(ground(A),integer(C),deref(C)),n).

:- modal_entry(numbervars(A,B,C),
   mode(integer(B),
	mode(uninit(C),
	     entry('$ numbervars 2 *3'(A,B,C)),
	     entry('$ numbervars 2'(A,B,C))
	    ),
	mode(uninit(C),
	     entry('$ numbervars *3'(A,B,C)),
	     entry(numbervars(A,B,C))
	    )
       )).



%:- mode(copy_term(A,B),(deref(A),deref(B)),true,true,n).
:- mode('$ copy_term *2'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),n).

:- modal_entry(copy_term(A,B),
   mode(uninit_reg(B),
	entry('$ copy_term *2'(A,B)),
	entry(copy_term(A,B))
       )).
