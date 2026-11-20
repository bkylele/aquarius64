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
