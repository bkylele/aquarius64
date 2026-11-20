/*
 * library/sources/Prolog/terms.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"



% ground/1

:- entry(ground(A),deref(A),true,(ground(A),deref(A)),n).
ground(Term) :-
	nonvar(Term),
	'$ functor 1 *2 *3'(Term, _, Arity),
	'$ ground'(Arity, Term).

:- mode('$ ground'(A,B),(deref(A),deref(B)),(nonnegative(A),nonvar(B)),true,n).
'$ ground'(I, _) :-
	I =:= 0.
'$ ground'(I, Term) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Term, Arg),
	ground(Arg),
	I1 is I-1,
	'$ ground'(I1, Term).



% is_list/1, is_partial_list/1, is_proper_list/1

:- entry(is_list(A),deref(A),true,((list(A);var(A)),deref(A)),n).
is_list(X) :-
	var(X), !.
is_list([]).
is_list([_|X]) :-
	is_list(X).

:- entry(is_partial_list(A),deref(A),true,((cons(A);var(A)),deref(A)),n).
is_partial_list(X) :-
	var(X), !.
is_partial_list([_|X]) :-
	is_partial_list(X).

:- entry(is_proper_list(A),deref(A),true,(list(A),deref(A)),n).
is_proper_list(X) :-
	var(X), !,
	fail.
is_proper_list([]).
is_proper_list([_|X]) :-
	is_proper_list(X).



% functor/3

:- entry(functor(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255),n).
functor(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1'(X, Symbol, Arity), Term = X.
functor(Term, Symbol, Arity) :-
	'$ functor 1'(Term, Symbol, Arity).

:- entry('$ functor *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	 (functor(A,B,C),rderef(A),atomic(B),nonnegative(C),C=<255),n).
'$ functor *1'(_, Symbol, Arity) :-
	var(Symbol), !,
	'$ handle_error'(500, [], functor(_, Symbol, Arity)).
'$ functor *1'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor *1 2'(Term, Symbol, Arity).
'$ functor *1'(_, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(_, Symbol, Arity)).

:- entry('$ functor 1'(A,B,C),(deref(A),deref(B),deref(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255),n).
'$ functor 1'(Term, Symbol, Arity) :-
	var(Symbol), !,
	'$ functor 1 *2'(Term, X, Arity), Symbol = X.
'$ functor 1'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor 1 2'(Term, Symbol, Arity).
'$ functor 1'(Term, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(Term, Symbol, Arity)).

:- entry('$ functor *2'(A,B,C),(deref(A),uninit(B),deref(C)),true,
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255),n).
'$ functor *2'(Term, _, Arity) :-
	var(Term), !,
	'$ handle_error'(500, [], functor(Term, _, Arity)).
'$ functor *2'(Term, Symbol, Arity) :-
	'$ functor 1 *2'(Term, Symbol, Arity).

:- entry('$ functor *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor *3'(Term, Symbol, _) :-
	var(Term), !,
	'$ handle_error'(500, [], functor(Term, Symbol, _)).
'$ functor *3'(Term, Symbol, Arity) :-
	'$ functor 1 *3'(Term, Symbol, Arity).

:- entry('$ functor 2'(A,B,C),(deref(A),deref(B),deref(C)),atomic(B),
	 (functor(A,B,C),nonnegative(C),C=<255),n).
'$ functor 2'(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1 2'(X, Symbol, Arity), Term = X.
'$ functor 2'(Term, Symbol, Arity) :-
	'$ functor 1 2'(Term, Symbol, Arity).

:- entry('$ functor 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonnegative(C),C=<255),(functor(A,B,C),atomic(B)),n).
'$ functor 3'(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1 3'(X, Symbol, Arity), Term = X.
'$ functor 3'(Term, Symbol, Arity) :-
	'$ functor 1 3'(Term, Symbol, Arity).

:- entry('$ functor *1 2'(A,B,C),(uninit(A),deref(B),deref(C)),atomic(B),
	 (functor(A,B,C),rderef(A),nonnegative(C),C=<255),n).
'$ functor *1 2'(_, Symbol, Arity) :-
	var(Arity), !,
	'$ handle_error'(500, [], functor(_, Symbol, Arity)).
'$ functor *1 2'(Term, Symbol, Arity) :-
	nonnegative(Arity), Arity =< 255, !,
	'$ functor *1 2 3'(Term, Symbol, Arity).
'$ functor *1 2'(_, Symbol, Arity) :-
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], functor(_, Symbol, Arity)).
'$ functor *1 2'(_, Symbol, Arity) :-
	'$ handle_error'(110, [Arity], functor(_, Symbol, Arity)).

:- entry('$ functor 1 *2'(A,B,C),(deref(A),uninit(B),deref(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255),n).
'$ functor 1 *2'(Term, Symbol, Arity) :-
	var(Arity), !,
	'$ functor 1 *2 *3'(Term, Symbol, X), Arity = X.
'$ functor 1 *2'(Term, Symbol, Arity) :-
	nonnegative(Arity), Arity =< 255, !,
	'$ functor 1 *2 3'(Term, Symbol, Arity).
'$ functor 1 *2'(Term, Symbol, Arity) :-
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], functor(Term, _, Arity)).
'$ functor 1 *2'(Term, _, Arity) :-
	'$ handle_error'(110, [Arity], functor(Term, _, Arity)).

:- entry('$ functor 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),atomic(B)),(functor(A,B,C),nonnegative(C),C=<255),n).
'$ functor 1 2'(Term, Symbol, Arity) :-
	var(Arity), !,
	'$ functor 1 2 *3'(Term, Symbol, X), Arity = X.
'$ functor 1 2'(Term, Symbol, Arity) :-
	nonnegative(Arity), Arity =< 255, !,
	'$ functor 1 2 3'(Term, Symbol, Arity).
'$ functor 1 2'(Term, Symbol, Arity) :-
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], functor(Term, Symbol, Arity)).
'$ functor 1 2'(Term, Symbol, Arity) :-
	'$ handle_error'(110, [Arity], functor(Term, Symbol, Arity)).

:- entry('$ functor *1 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	 (nonnegative(C),C=<255),(functor(A,B,C),rderef(A),atomic(B)),n).
'$ functor *1 3'(_, Symbol, Arity) :-
	var(Symbol), !,
	'$ handle_error'(500, [], functor(_, Symbol, Arity)).
'$ functor *1 3'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor *1 2 3'(Term, Symbol, Arity).
'$ functor *1 3'(_, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(_, Symbol, Arity)).

:- entry('$ functor 1 *3'(A,B,C),(deref(A),deref(B),uninit(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor 1 *3'(Term, Symbol, Arity) :-
	var(Symbol), !,
	'$ functor 1 *2 *3'(Term, X, Arity), Symbol = X.
'$ functor 1 *3'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor 1 2 *3'(Term, Symbol, Arity).
'$ functor 1 *3'(Term, Symbol, _) :-
	'$ handle_error'(165, [Symbol], functor(Term, Symbol, _)).

:- entry('$ functor 1 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),nonnegative(C),C=<255),(functor(A,B,C),atomic(B)),n).
'$ functor 1 3'(Term, Symbol, Arity) :-
	var(Symbol), !,
	'$ functor 1 *2 3'(Term, X, Arity), Symbol = X.
'$ functor 1 3'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor 1 2 3'(Term, Symbol, Arity).
'$ functor 1 3'(Term, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(Term, Symbol, Arity)).

:- entry('$ functor *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),true,
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor *2 *3'(Term, _, _) :-
	var(Term), !,
	'$ handle_error'(500, [], functor(Term, _, _)).
'$ functor *2 *3'(Term, Symbol, Arity) :-
	'$ functor 1 *2 *3'(Term, Symbol, Arity).

:- entry('$ functor 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (atomic(B),nonnegative(C),C=<255),functor(A,B,C),n).
'$ functor 2 3'(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1 2 3'(X, Symbol, Arity), Term = X.
'$ functor 2 3'(Term, Symbol, Arity) :-
	'$ functor 1 2 3'(Term, Symbol, Arity).

:- entry('$ functor *1 2 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	 (atomic(B),nonnegative(C),C=<255),(functor(A,B,C),rderef(A)),n).
'$ functor *1 2 3'(Term, Symbol, Arity) :-
	Arity =:= 0, !,
	Term = Symbol.
'$ functor *1 2 3'(Term, Symbol, Arity) :-
	Arity =:= 2,
	Symbol == ., !,
	Term = [_|_].
'$ functor *1 2 3'(Term, Symbol, Arity) :-
	atom(Symbol),
	'# make_functor'(Symbol, Arity, Functor),
	'# make_structure'(Functor, X), Term = X,
	'$ ensure_functor_block'(Symbol, Arity).

:- entry('$ functor 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor 1 *2 *3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 *2 *3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 *2 *3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.

:- entry('$ functor 1 *2 3'(A,B,C),(deref(A),uninit(B),deref(C)),(nonvar(A),
	 nonnegative(C),C=<255),(functor(A,B,C),atomic(B),deref(B)),n).
'$ functor 1 *2 3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 *2 3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 *2 3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.

:- entry('$ functor 1 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),(nonvar(A),
	 atomic(B)),(functor(A,B,C),nonnegative(C),C=<255,deref(C)),n).
'$ functor 1 2 *3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 2 *3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 2 *3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.

:- entry('$ functor 1 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),atomic(B),nonnegative(C),C=<255),functor(A,B,C),n).
'$ functor 1 2 3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 2 3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 2 3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.


/*
 * '$ ensure_functor_block'(Atom, Arity)
 * finds or, if not found, creates in the system heap the functor block for the
 * functor having atom Atom and arity Arity.
 */

:- mode('$ ensure_functor_block'(A,B),(deref(A),deref(B)),
	(atom(A),integer(B),B>0),true,n).
'$ ensure_functor_block'(Atom, Arity) :-
	'# get_atom_block'(Atom, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET,
			       AtomBlock,
			       FirstFunctorBlock),
	'# ensure_functor_block'(FirstFunctorBlock, AtomBlock, 0, Arity).



% arg/3

:- entry(arg(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (integer(A),A>0,compound(B)),n).
arg(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, Arg)).
arg(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1'(Number, Term, Arg).
arg(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], arg(Number, Term, Arg)).

:- entry('$ arg 1'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),A>0),
	 compound(B),n).
'$ arg 1'(Number, Term, Arg) :-
	var(Term),
	'$ handle_error'(500, [], arg(Number, Term, Arg)).
'$ arg 1'(Number, Term, Arg) :-
	compound(Term),
	'$ arg 1 2'(Number, Term, Arg).
'$ arg 1'(Number, Term, Arg) :-
	number(Term),
	'$ handle_error'(200, [Term], arg(Number, Term, Arg)).

:- entry('$ arg 2'(A,B,C),(deref(A),deref(B),deref(C)),compound(B),
	 (integer(A),A>0),n).
'$ arg 2'(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, Arg)).
'$ arg 2'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1 2'(Number, Term, Arg).
'$ arg 2'(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], arg(Number, Term, Arg)).

:- entry('$ arg 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A),A>0,compound(B)),true,n).
'$ arg 1 2'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# get_cons_car'(Term, X), Arg = X
	; Number =:= 2 ->
	    '# get_cons_cdr'(Term, X), Arg = X
	).
'$ arg 1 2'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# get_structure_arg'(Number, Term, X), Arg = X.

:- entry('$ arg *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (integer(A),A>0,compound(B),deref(C)),n).
'$ arg *3'(Number, Term, _) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, _)).
'$ arg *3'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1 *3'(Number, Term, Arg).
'$ arg *3'(Number, Term, _) :-
	'$ handle_error'(120, [Number], arg(Number, Term, _)).

:- entry('$ arg 1 *3'(A,B,C),(deref(A),deref(B),uninit(C)),(integer(A),A>0),
	 (compound(B),deref(C)),n).
'$ arg 1 *3'(Number, Term, _) :-
	var(Term),
	'$ handle_error'(500, [], arg(Number, Term, _)).
'$ arg 1 *3'(Number, Term, Arg) :-
	compound(Term),
	'$ arg 1 2 *3'(Number, Term, Arg).
'$ arg 1 *3'(Number, Term, _) :-
	number(Term),
	'$ handle_error'(200, [Term], arg(Number, Term, _)).

:- entry('$ arg 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),compound(B),
	 (integer(A),A>0,deref(C)),n).
'$ arg 2 *3'(Number, Term, _) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, _)).
'$ arg 2 *3'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1 2 *3'(Number, Term, Arg).
'$ arg 2 *3'(Number, Term, _) :-
	'$ handle_error'(120, [Number], arg(Number, Term, _)).

:- entry('$ arg 1 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),
	 (integer(A),A>0,compound(B)),deref(C),n).
'$ arg 1 2 *3'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# get_cons_car'(Term, X), Arg = X
	; Number =:= 2 ->
	    '# get_cons_cdr'(Term, X), Arg = X
	).
'$ arg 1 2 *3'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# get_structure_arg'(Number, Term, X), Arg = X.



% =.. /2

:- entry(A=..B,(deref(A),deref(B)),true,
	 (nonvar(A),B=[B1|B2],atomic(B1),list(B2)),n).
Term =.. List :-
	var(Term), !,
	'$ =.. *1'(X, List), Term = X.
Term =.. List :-
	'$ =.. 1'(Term, List).

:- entry('$ =.. *1'(A,B),(uninit(A),deref(B)),true,
	 (nonvar(A),rderef(A),B=[B1|B2],atomic(B1),list(B2)),n).
'$ =.. *1'(Term, List) :-
	( nonvar(List) ->
	    ( List = [Symbol|Args] ->
		( nonvar(Symbol) ->
		    ( atomic(Symbol) ->
			'$ =.. *1 car(2)'(Term, Symbol, Args)
		    ; '$ handle_error'(165, [Symbol], _ =.. List)
		    )
		; '$ handle_error'(500, [], _ =.. List)
		)
	    ; '$ handle_error'(180, [List], _ =.. List)
	    )
	; '$ handle_error'(500, [], _ =.. List)
	).

:- entry('$ =.. 1'(A,B),(deref(A),deref(B)),nonvar(A),
	 (B=[B1|B2],atomic(B1),list(B2)),n).
'$ =.. 1'(Term, List) :-
	( List = [Symbol|Args] ->
	    ( simple(Symbol) ->
		'$ =.. 1 car(2)'(Term, Symbol, Args)
	    ; '$ handle_error'(165, [Symbol], Term =.. List)
	    )
	; '$ handle_error'(180, [List], Term =.. List)
	).

:- entry('$ =.. *1 car(2)'(A,B,C),(uninit(A),deref(B),deref(C)),atomic(B),
	 (nonvar(A),rderef(A),list(C)),n).
'$ =.. *1 car(2)'(Term, Symbol, Args) :-
	is_proper_list(Args),
	'$ length 1 *2'(Args, 0, Arity), Arity =< 255, !,
	'$ =.. *1 2'(Term, Symbol, Args, Arity).
'$ =.. *1 car(2)'(_, Symbol, Args) :-
	is_partial_list(Args), !,
	'$ handle_error'(500, [], _ =.. [Symbol|Args]).
'$ =.. *1 car(2)'(_, Symbol, Args) :-
	is_list(Args), !,
	'$ length 1 *2'(Args, 0, Arity),
	'$ handle_error'(510, [Arity], _ =.. [Symbol|Args]).
'$ =.. *1 car(2)'(_, Symbol, Args) :-
	'$ handle_error'(175, [Args], _ =.. [Symbol|Args]).

:- entry('$ =.. 1 car(2)'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),simple(B)),(atomic(B),list(C)),n).
'$ =.. 1 car(2)'(Term, Symbol, Args) :-
	is_list(Args), !,
	'$ =.. 1 2'(Term, Symbol, Args).
'$ =.. 1 car(2)'(Term, Symbol, Args) :-
	'$ handle_error'(175, [Args], Term =.. [Symbol|Args]).

:- mode('$ =.. *1 2'(A,B,C,D),(uninit(A),deref(B),deref(C),deref(D)),
	(atomic(B),list(C),nonnegative(D),D=<255),(nonvar(A),rderef(A)),n).
'$ =.. *1 2'(Term, Symbol, Args, Arity) :-
	'$ functor *1 2 3'(Term, Symbol, Arity),
	'$ =.._args'(Term, Arity, Args).

:- mode('$ =.. 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),simple(B),(list(C);var(C))),(atomic(B),list(C)),n).
'$ =.. 1 2'(Term, Symbol, Args) :-
	'$ functor 1 *2 *3'(Term, X, Arity), Symbol = X,
	'$ =.._args'(Term, Arity, Args).

:- mode('$ =.._args'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),nonnegative(B),B=<255,(list(C);var(C))),list(C),n).
'$ =.._args'(Term, _, []) :-
	atomic(Term).
'$ =.._args'(Term, _, [Car, Cdr]) :-
	cons(Term),
	'# get_cons_car'(Term, X), Car = X,
	'# get_cons_cdr'(Term, Y), Cdr = Y.
'$ =.._args'(Term, Arity, Args) :-
	structure(Term),
	'$ =.._args'(0, Arity, Term, Args).

:- mode('$ =.._args'(A,B,C,D),(deref(A),deref(B),deref(C),deref(D)),
	(nonnegative(A),nonnegative(B),B=<255,structure(C),(list(D);var(D))),
	list(D),n).
'$ =.._args'(Done, Arity, _, []) :-
	Done =:= Arity.
'$ =.._args'(Done, Arity, Term, [Arg|Args]) :-
	Done =\= Arity,
	Next is Done+1,
	'# get_structure_arg'(Next, Term, X), Arg = X,
	'$ =.._args'(Next, Arity, Term, Args).



% length/2

:- entry(length(A,B),(deref(A),deref(B)),true,(list(A),nonnegative(B)),n).
length(List, Length) :-
	is_list(List), !,
	'$ length 1'(List, Length).
length(List, Length) :-
	'$ handle_error'(175, [List], length(List, Length)).

:- mode('$ length 1'(A,B),(deref(A),deref(B)),(list(A);var(A)),
	(list(A),nonnegative(B)),n).
'$ length 1'(List, Length) :-
	var(Length), !,
	'$ length 1 *2'(List, 0, X), Length = X.
'$ length 1'(List, Length) :-
	nonnegative(Length), !,
	'$ length 1 2'(List, Length).
'$ length 1'(List, Length) :-
	'$ handle_error'(110, [Length], length(List, Length)).

:- entry('$ length *2'(A,B),(deref(A),uninit(B)),true,
	 (list(A),nonnegative(B),deref(B)),n).
'$ length *2'(List, Length) :-
	is_list(List), !,
	'$ length 1 *2'(List, 0, Length).
'$ length *2'(List, _) :-
	'$ handle_error'(175, [List], length(List, _)).

:- entry('$ length 2'(A,B),(deref(A),deref(B)),nonnegative(B),list(A),n).
'$ length 2'(List, Length) :-
	is_list(List), !,
	'$ length 1 2'(List, Length).
'$ length 2'(List, Length) :-
	'$ handle_error'(175, [List], length(List, Length)).

:- mode('$ length 1 *2'(A,B,C),(deref(A),deref(B),uninit(C)),
	((list(A);var(A)),nonnegative(B)),(list(A),nonnegative(C),deref(C)),n).
'$ length 1 *2'([], Length, Length).
'$ length 1 *2'([_|Tail], Length0, Length) :-
	Length1 is Length0+1,
	'$ length 1 *2'(Tail, Length1, Length).

:- mode('$ length 1 2'(A,B),(deref(A),deref(B)),
	((list(A);var(A)),nonnegative(B)),list(A),n).
'$ length 1 2'([], I) :-
	I =:= 0.
'$ length 1 2'([_|Tail], I) :-
	I =\= 0,
	I1 is I-1,
	'$ length 1 2'(Tail, I1).



% atom_chars/2

:- entry(atom_chars(A,B),(deref(A),deref(B)),true,(atom(A),list(B),ground(B)),
	 n).
atom_chars(Atom, Chars) :-
	var(Atom), !,
	'$ atom_chars *1'(X, Chars), Atom = X.
atom_chars(Atom, Chars) :-
	atom(Atom), !,
	'$ atom_chars 1'(Atom, Chars).
atom_chars(Atom, Chars) :-
	'$ handle_error'(160, [Atom], atom_chars(Atom, Chars)).

:- entry('$ atom_chars *1'(A,B),(uninit(A),deref(B)),true,
	 (atom(A),deref(A),list(B),ground(B)),n).
'$ atom_chars *1'(Atom, Chars) :-
	'$ is_proper_chars'(Chars), !,
	'$ atom_chars *1 2'(Atom, Chars).
'$ atom_chars *1'(_, Chars) :-
	'$ is_partial_chars'(Chars), !,
	'$ handle_error'(500, [], atom_chars(_, Chars)).
'$ atom_chars *1'(_, Chars) :-
	'$ handle_error'(190, [Chars], atom_chars(_, Chars)).

:- entry('$ atom_chars 1'(A,B),(deref(A),deref(B)),atom(A),(list(B),ground(B)),
	 n).
'$ atom_chars 1'(Atom, Chars) :-
	'$ is_chars'(Chars), !,
	'$ atom_chars 1 *2'(Atom, X), Chars = X.
'$ atom_chars 1'(Atom, Chars) :-
	'$ handle_error'(190, [Chars], atom_chars(Atom, Chars)).

:- entry('$ atom_chars *2'(A,B),(deref(A),uninit(B)),true,
	 (atom(A),list(B),ground(B),rderef(B)),n).
'$ atom_chars *2'(Atom, _) :-
	var(Atom), !,
	'$ handle_error'(500, [], atom_chars(Atom, _)).
'$ atom_chars *2'(Atom, Chars) :-
	atom(Atom), !,
	'$ atom_chars 1 *2'(Atom, Chars).
'$ atom_chars *2'(Atom, _) :-
	'$ handle_error'(160, [Atom], atom_chars(Atom, _)).

:- mode('$ atom_chars *1 2'(A,B),(uninit(A),deref(B)),(list(B),ground(B)),
	(atom(A),deref(A)),n).
'$ atom_chars *1 2'(Atom, Chars) :-
	'# get_atom'(Chars, Atom).

:- entry('$ atom_chars 1 *2'(A,B),(deref(A),uninit(B)),atom(A),
	 (list(B),ground(B),rderef(B)),n).
'$ atom_chars 1 *2'(Atom, Chars) :-
	'# get_atom_block'(Atom, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_NAME_OFFSET,
			       AtomBlock,
			       FirmName),
%	'@ make_name_copy'(FirmName, X), Chars = X.
	Chars = FirmName.


% number_chars/2

:- entry(number_chars(A,B),(deref(A),deref(B)),true,
	 (number(A),list(B), ground(B)),n).
number_chars(Number, Chars) :-
	var(Number), !,
	'$ number_chars *1'(X, Chars), Number = X.
number_chars(Number, Chars) :-
	number(Number), !,
	'$ number_chars 1'(Number, Chars).
number_chars(Number, Chars) :-
	'$ handle_error'(150, [Number], number_chars(Number, Chars)).

:- entry('$ number_chars *1'(A,B),(uninit(A),deref(B)),true,
	 (number(A),deref(A),list(B),ground(B)),n).
'$ number_chars *1'(Number, Chars) :-
	'$ is_proper_chars'(Chars), !,
	'$ number_chars *1 2'(Number, Chars).
'$ number_chars *1'(_, Chars) :-
	'$ is_partial_chars'(Chars), !,
	'$ handle_error'(500, [], number_chars(_, Chars)).
'$ number_chars *1'(_, Chars) :-
	'$ handle_error'(190, [Chars], number_chars(_, Chars)).

:- entry('$ number_chars 1'(A,B),(deref(A),deref(B)),number(A),
	 (list(B),ground(B)),n).
'$ number_chars 1'(Number, Chars) :-
	'$ is_chars'(Chars), !,
	'$ number_chars 1 *2'(Number, X), Chars = X.
'$ number_chars 1'(Number, Chars) :-
	'$ handle_error'(190, [Chars], number_chars(Number, Chars)).

:- entry('$ number_chars *2'(A,B),(deref(A),uninit(B)),true,
	 (number(A),list(B),ground(B)),n).
'$ number_chars *2'(Number, _) :-
	var(Number), !,
	'$ handle_error'(500, [], number_chars(Number, _)).
'$ number_chars *2'(Number, Chars) :-
	number(Number), !,
	'$ number_chars 1 *2'(Number, Chars).
'$ number_chars *2'(Number, _) :-
	'$ handle_error'(150, [Number], number_chars(Number, _)).

:- mode('$ number_chars *1 2'(A,B),(uninit(A),deref(B)),(list(B),ground(B)),
	(number(A),deref(A)),n).
'$ number_chars *1 2'(Number, Chars) :-
	'$ chars_to_number'(Chars, Number).

:- entry('$ number_chars 1 *2'(A,B),(deref(A),uninit(B)),number(A),
	 (list(B),ground(B)),n).
'$ number_chars 1 *2'(Number, Chars) :-
	float(Number),
#if FLOAT
	'$ float_to_chars'(Number, default, [], Chars).
#else
	write('*** floats unavailable ***'), nl,
	abort.
#endif
'$ number_chars 1 *2'(Number, Chars) :-
	integer(Number),
	'$ integer_to_chars'(Number, default, [], Chars).


#if FLOAT
	
:- mode('$ chars_to_number'(A,D),(deref(A),uninit(D)),
	(list(A),ground(A)),(number(D),deref(D)),n).
'$ chars_to_number'([0'-|Chars], Number) :- !,
	'$ chars_to_number_1'(Chars, 0, 0.0, Number0),
	Number is -Number0.
'$ chars_to_number'(Chars, Number) :-
	'$ chars_to_number_1'(Chars, 0, 0.0, Number).

:- mode('$ chars_to_number_1'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(list(A),ground(A),nonnegative(B),float(C)),(number(D),deref(D)),n).
'$ chars_to_number_1'([Digit|Chars], Integer0, Float0, Number) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	Float1 is (Float0*10.0)+I,
	'$ chars_to_number_2'(Chars, Integer1, Float1, Number).

:- mode('$ chars_to_number_2'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(list(A),ground(A),nonnegative(B),float(C)),true,n).
'$ chars_to_number_2'([0'.|Chars], _, Float0, Number) :- !,
	'$ chars_to_fraction'(Chars, -1, 0.0, Fraction, Chars1),
	( ( Chars1 = [0'e|Chars2]
	  ; Chars1 = [0'E|Chars2] ) ->
	    ( Chars2 = [0'-|Chars3] ->
		'$ chars_to_integer'(Chars3, 0, Exponent),
		Float1 is Float0+Fraction,
		Exponent1 is -Exponent,
		'$ scale_float'(Float1, Exponent1, Number)
	    ; Chars2 = [0'+|Chars3] ->
		'$ chars_to_integer'(Chars3, 0, Exponent),
		Float1 is Float0+Fraction,
		'$ scale_float'(Float1, Exponent, Number)
	    ; '$ chars_to_integer'(Chars2, 0, Exponent),
	      Float1 is Float0+Fraction,
	      '$ scale_float'(Float1, Exponent, Number)
	    )
	; Chars1 == [] ->
	    Number is Float0+Fraction
	).
'$ chars_to_number_2'([Digit|Chars], Integer0, Float0, Number) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	Float1 is (Float0*10.0)+I,
	'$ chars_to_number_2'(Chars, Integer1, Float1, Number).
'$ chars_to_number_2'([], Integer, _, Integer).
	
:- mode('$ chars_to_fraction'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(D),uninit(E)),(list(A),ground(A),integer(B),float(C)),
	(number(D),deref(D),list(E),ground(E),deref(E)),n).
'$ chars_to_fraction'([Digit|Chars0], Exponent, Fraction0, Fraction, Chars) :-
	'$ digit_to_integer'(Digit, I),
	Float0 is float(I),
	'$ scale_float'(Float0, Exponent, Float),
	Exponent1 is Exponent-1,
	Fraction1 is Fraction0+Float,
	'$ chars_to_fraction_1'(Chars0, Exponent1, Fraction1, Fraction, Chars).

:- mode('$ chars_to_fraction_1'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(D),uninit(E)),(list(A),ground(A),integer(B),float(C)),true,n).
'$ chars_to_fraction_1'([Digit|Chars0], Exponent, Fraction0, Fraction, Chars)
:-	'$ digit_to_integer'(Digit, I), !,
	Float0 is float(I),
	'$ scale_float'(Float0, Exponent, Float),
	Exponent1 is Exponent-1,
	Fraction1 is Fraction0+Float,
	'$ chars_to_fraction_1'(Chars0, Exponent1, Fraction1, Fraction, Chars).
'$ chars_to_fraction_1'(Chars, _, Fraction, Fraction, Chars).

:- mode('$ chars_to_integer'(A,B,C),(deref(A),deref(B),uninit(C)),
	(list(A),ground(A),nonnegative(B)),(nonnegative(C),deref(C)),n).
'$ chars_to_integer'([Digit|Chars], Integer0, Integer) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	'$ chars_to_integer_1'(Chars, Integer1, Integer).

:- mode('$ chars_to_integer_1'(A,B,C),(deref(A),deref(B),uninit(C)),
	(list(A),ground(A),nonnegative(B)),true,n).
'$ chars_to_integer_1'([Digit|Chars], Integer0, Integer) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	'$ chars_to_integer_1'(Chars, Integer1, Integer).
'$ chars_to_integer_1'([], Integer, Integer).

:- mode('$ scale_float'(A,B,C),(deref(A),deref(B),uninit(C)),(float(A),
	integer(B)),(float(C),deref(C)),n).
'$ scale_float'(Float, Exponent, Float) :-
	Exponent =:= 0.
'$ scale_float'(Float0, Exponent, Float) :-
	Exponent < 0,
	Float1 is Float0/10.0,
	Exponent1 is Exponent+1,
	'$ scale_float'(Float1, Exponent1, Float).
'$ scale_float'(Float0, Exponent, Float) :-
	Exponent > 0,
	Float1 is Float0*10.0,
	Exponent1 is Exponent-1,
	'$ scale_float'(Float1, Exponent1, Float).

#else

:- mode('$ chars_to_number'(A,D),(deref(A),uninit(D)),
	(list(A),ground(A)),(number(D),deref(D)),n).
'$ chars_to_number'([0'-|Chars], Number) :- !,
	'$ chars_to_number_1'(Chars, 0, Number0),
	Number is -Number0.
'$ chars_to_number'(Chars, Number) :-
	'$ chars_to_number_1'(Chars, 0, Number).

:- mode('$ chars_to_number_1'(A,B,D),(deref(A),deref(B),uninit(D)),
	(list(A),ground(A),nonnegative(B)),(number(D),deref(D)),n).
'$ chars_to_number_1'([Digit|Chars], Integer0, Number) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	'$ chars_to_number_2'(Chars, Integer1, Number).

:- mode('$ chars_to_number_2'(A,B,D),(deref(A),deref(B),uninit(D)),
	(list(A),ground(A),nonnegative(B)),true,n).
'$ chars_to_number_2'([0'.|Chars], _, Number) :- !,
	write('*** floats unavailable ***'), nl,
	abort.
'$ chars_to_number_2'([Digit|Chars], Integer0, Number) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	'$ chars_to_number_2'(Chars, Integer1, Number).
'$ chars_to_number_2'([], Integer, Integer).

#endif

:- mode('$ digit_to_integer'(A,B),(deref(A),uninit_reg(B)),nonnegative(A),
	(nonnegative(B),deref(B)),n).
'$ digit_to_integer'(0'0, 0).
'$ digit_to_integer'(0'1, 1).
'$ digit_to_integer'(0'2, 2).
'$ digit_to_integer'(0'3, 3).
'$ digit_to_integer'(0'4, 4).
'$ digit_to_integer'(0'5, 5).
'$ digit_to_integer'(0'6, 6).
'$ digit_to_integer'(0'7, 7).
'$ digit_to_integer'(0'8, 8).
'$ digit_to_integer'(0'9, 9).


#if FLOAT
:- mode('$ float_to_chars'(A,B,C,D),(deref(A),deref(C),uninit(D)),(float(A),
	(atom(B);structure(B)),rderef(B),C==[]),(cons(D),ground(D),rderef(D)),
	n).
'$ float_to_chars'(Float, Style, Chars0, Chars) :-
	Float < 0.0,
	Chars = [0'-|Chars1],
	Float1 is -Float,
	'$ float_to_chars_1'(Float1, Style, Chars0, Chars1).
'$ float_to_chars'(Float, Style, Chars0, Chars) :-
	Float >= 0.0,
	'$ float_to_chars_1'(Float, Style, Chars0, Chars).

:- mode('$ float_to_chars_1'(A,B,C,D),(deref(A),deref(C),uninit(D)),(float(A),
	(atom(B);structure(B)),rderef(B),C==[]),(cons(D),ground(D),rderef(D)),
	n).
'$ float_to_chars_1'(Float, f(N), Chars0, Chars) :- !,
	% We assume N >= 0.
	Integer0 is integer(Float),
	( N >= 1 ->
%	    Fraction is Float-Integer0,
	    Fraction is Float-integer(Float), % avoids bug 921015.1
	    '$ fraction_to_chars'(Fraction, N, RoundUp, Chars0, Chars2),
	    ( RoundUp == yes ->
		Integer is Integer0+1
	    ; Integer = Integer0
	    ),
	    Chars1 = [0'.|Chars2]
	; Integer = Integer0,
	  Chars1 = Chars0
	),
	'$ integer_to_chars'(Integer, default, Chars1, Chars).
'$ float_to_chars_1'(Float, Style, Chars0, Chars) :-
	( Style = e(N) ; Style = 'E'(N) ), !,
	% We assume N >= 1.
	'$ float_to_mantissa_and_exponent'(Float, 10.0, Mantissa, Exponent0),
	Integer is integer(Mantissa),
%	Fraction is Mantissa-Integer,
	Fraction is Mantissa-integer(Mantissa), % avoids bug 921015.1
	'$ fraction_to_chars'(Fraction, N, RoundUp0, Chars2, Chars1),
	'$ integer_to_digit_with_rounding'(RoundUp0, Integer, Digit0, RoundUp),
	( RoundUp == yes ->
	    Digit = 0'1,
	    Exponent is Exponent0+1
	; Digit = Digit0,
	  Exponent = Exponent0
	),
	Chars = [Digit, 0'.|Chars1],
	( Style = e(_) ->
	    Chars2 = [0'e|Chars3]
	; % Style = 'E'(_) ->
	    Chars2 = [0'E|Chars3]
	),
	'$ exponent_to_chars'(Exponent, Chars0, Chars3).
'$ float_to_chars_1'(Float, _, Chars0, Chars) :- !,
	( Float =:= 0.0 ->
	    Chars = [0'0, 0'., 0'0|Chars0]
	; 1.0e-03 =< Float, Float < 1.0e+05 ->
	    Integer0 is integer(Float),
	    '$ significant_digits'(Integer0, 0, SignificantDigits0),
	    MaximumPrecision0 is 6-SignificantDigits0,
%	    Fraction is Float-Integer0,
	    Fraction is Float-integer(Float), % avoids bug 921015.1
	    '$ fraction_to_chars'(Fraction, MaximumPrecision0, RoundUp, Chars0,
				  Chars1_0),
	    ( RoundUp == yes ->
		Integer is Integer0+1,
		'$ significant_digits'(Integer, 0, SignificantDigits),
		MaximumPrecision is 6-SignificantDigits,
		( MaximumPrecision >= 1 ->
		    '$ integer_to_chars'(Integer, default, [0'., 0'0|Chars0],
					 Chars)
		; Chars = "1.0e+05"
		)
	    ; '$ strip_trailing_zeroes'(Chars1_0, Chars1),
	      '$ integer_to_chars'(Integer0, default, [0'.|Chars1], Chars)
	    )
	; '$ float_to_mantissa_and_exponent'(Float, 10.0, Mantissa, Exponent0),
	  Integer is integer(Mantissa),
%	  Fraction is Mantissa-Integer,
	  Fraction is Mantissa-integer(Mantissa), % avoids bug 921015.1
	  '$ fraction_to_chars'(Fraction, 5, RoundUp0, Chars2, Chars1_0),
	  ( RoundUp0 == yes ->
	    Chars1 = [0'0|Chars2]
	  ; '$ strip_trailing_zeroes'(Chars1_0, Chars1)
	  ),
	  '$ integer_to_digit_with_rounding'(RoundUp0, Integer, Digit0,
					     RoundUp),
	  ( RoundUp == yes ->
	      Digit = 0'1,
	      Exponent is Exponent0+1
	  ; Digit = Digit0,
	    Exponent = Exponent0
	  ),
	  Chars = [Digit, 0'.|Chars1],
	  Chars2 = [0'e|Chars3],
	  '$ exponent_to_chars'(Exponent, Chars0, Chars3)
	).

#define ROUND_SCAN_MAXIMUM 4

:- mode('$ fraction_to_chars'(A,B,C,D,E),(deref(A),deref(B),uninit(C),deref(D),
	uninit(E)),(float(A),nonnegative(B),(D==[];var(D))),((C==yes;C==no),
	deref(C),cons(E),rderef(E)),n).
'$ fraction_to_chars'(Fraction, Precision, RoundUp, Chars0, Chars) :-
	F is Fraction*10.0,
	I is integer(F),
%	Fraction1 is F-I,
	Fraction1 is F-integer(F), % avoids bug 921015.1
	Precision1 is Precision-1,
	( Precision1 =:= 0 ->
	    '$ rounding_direction'(Fraction1, ROUND_SCAN_MAXIMUM, RoundUp0),
	    '$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp),
	    Chars = [Digit|Chars0]
	; '$ fraction_to_chars'(Fraction1, Precision1, RoundUp0, Chars0,
				Chars1),
	  '$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp),
	  Chars = [Digit|Chars1]
	).

:- mode('$ rounding_direction'(A,B,C),(deref(A),deref(B),uninit(C)),(float(A),
	nonnegative(B)),((C==yes;C==no),deref(C)),n).
'$ rounding_direction'(_, RoundScanMaximum, RoundUp) :-
	RoundScanMaximum =:= 0,
	RoundUp = no.
'$ rounding_direction'(Fraction, RoundScanMaximum, RoundUp) :-
	RoundScanMaximum =\= 0,
	F is Fraction*10.0,
	I is integer(F),
	( I >= 5 ->
	    RoundUp = yes
	; I =:= 4 ->
	    Fraction1 is F-I,
	    RoundScanMaximum1 is RoundScanMaximum-1,
	    '$ rounding_direction'(Fraction1, RoundScanMaximum1, RoundUp)
	; % I =< 3 ->
	    RoundUp = no
	).

:- mode('$ integer_to_digit_with_rounding'(A,B,C,D),(deref(A),deref(B),
	uninit(C),uninit(D)),((A==yes;A==no),nonnegative(B)),(nonnegative(C),
	deref(C),(D==yes;D==no),deref(D)),n).
'$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp) :-
	RoundUp0 == yes,
	( I =:= 9 ->
	    Digit = 0'0,
	    RoundUp = yes
	; I1 is I+1,
	  '$ integer_to_digit'(I1, default, Digit),
	  RoundUp = no
	).
'$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp) :-
	RoundUp0 == no,
	'$ integer_to_digit'(I, default, Digit),
	RoundUp = no.

:- mode('$ exponent_to_chars'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),
	B==[],var(C)),(cons(C),ground(C),rderef(C)),n).
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	Exponent >= 0, Exponent =< 9, !,
	'$ integer_to_digit'(Exponent, default, Digit),
	Chars = [0'+, 0'0, Digit|Chars0].
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	Exponent >= -9, Exponent < 0, !,
	Exponent1 is -Exponent,
	'$ integer_to_digit'(Exponent1, default, Digit),
	Chars = [0'-, 0'0, Digit|Chars0].
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	Exponent > 9, !,
	'$ integer_to_chars_1'(Exponent, default, Chars0, Chars1),
	Chars = [0'+|Chars1].
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	'$ integer_to_chars_1'(Exponent, default, Chars0, Chars1),
	Chars = [0'-|Chars1].

:- mode('$ significant_digits'(A,B,C),(deref(A),deref(B),uninit(C)),
	(nonnegative(A),nonnegative(B)),(nonnegative(C),deref(C)),n).
'$ significant_digits'(Integer, SignificantDigits, SignificantDigits) :-
	Integer =:= 0.
'$ significant_digits'(Integer, SignificantDigits0, SignificantDigits) :-
	Integer =\= 0,
	Integer1 is Integer//10,
	SignificantDigits1 is SignificantDigits0+1,
	'$ significant_digits'(Integer1, SignificantDigits1,
			       SignificantDigits).

:- mode('$ strip_trailing_zeroes'(A,B),uninit(B),(cons(A),rderef(A)),
	(cons(B),rderef(B)),n).
'$ strip_trailing_zeroes'([Digit|Chars0], [Digit|Chars]) :-
	'$ strip_trailing_zeroes'(Chars0, Chars, _).

:- mode('$ strip_trailing_zeroes'(A,B,C),(uninit(B),uninit(C)),
	((list(A);var(A)),rderef(A)),((list(B);var(B)),rderef(B),
	(C==yes;C==no),deref(C)),n).
'$ strip_trailing_zeroes'(Chars0, Chars, Trailing) :-
	simple(Chars0), !,
	Chars = Chars0,
	Trailing = yes.
'$ strip_trailing_zeroes'([Digit|Chars1], Chars, Trailing) :-
	'$ strip_trailing_zeroes'(Chars1, Chars2, Trailing0),
	( Trailing0 == yes,
	  Digit =:= 0'0 ->
	    Chars = Chars2,
	    Trailing = yes
	; Chars = [Digit|Chars2],
	  Trailing = no
	).

:- mode('$ float_to_mantissa_and_exponent'(A,B,C,D),(deref(A),deref(B),
	uninit(C),uninit(D)),(float(A),float(B)),(float(C),deref(C),
	integer(D),deref(D)),n).
'$ float_to_mantissa_and_exponent'(Float, _, 0.0, 0) :-
	Float =:= 0.0.
'$ float_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent) :-
	Float < 0.0,
	Float1 is -Float,
	'$ float_to_mantissa_and_exponent_1'(Float1, Radix, Mantissa0,
					     Exponent),
	Mantissa is -Mantissa0.
'$ float_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent) :-
	Float > 0.0,
	'$ float_to_mantissa_and_exponent_1'(Float, Radix, Mantissa, Exponent).

:- mode('$ float_to_mantissa_and_exponent_1'(A,B,C,D),(deref(A),deref(B),
	uninit(C),uninit(D)),(float(A),float(B)),(float(C),deref(C),
	integer(D),deref(D)),n).
'$ float_to_mantissa_and_exponent_1'(Float, Radix, Mantissa, Exponent) :-
	Float < 1.0, !,
	'$ lt_1_to_mantissa_and_exponent'(Float, Radix, Mantissa, 0, Exponent).
'$ float_to_mantissa_and_exponent_1'(Float, Radix, Mantissa, Exponent) :-
	Float >= Radix, !,
	'$ ge_radix_to_mantissa_and_exponent'(Float, Radix, Mantissa, 0,
					      Exponent).
'$ float_to_mantissa_and_exponent_1'(Float, _, Float, 0).

:- mode('$ lt_1_to_mantissa_and_exponent'(A,B,C,D,E),(deref(A),deref(B),
	uninit(C),deref(D),uninit(E)),(float(A),float(B),integer(D)),(float(C),
	deref(C),integer(E),deref(E)),n).
'$ lt_1_to_mantissa_and_exponent'(Float, _, Float, Exponent, Exponent) :-
	Float >= 1.0, !.
'$ lt_1_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent0, Exponent)
:-	Float1 is Float*Radix,
	Exponent1 is Exponent0-1,
	'$ lt_1_to_mantissa_and_exponent'(Float1, Radix, Mantissa, Exponent1,
					  Exponent).

:- mode('$ ge_radix_to_mantissa_and_exponent'(A,B,C,D,E),(deref(A),deref(B),
	uninit(C),deref(D),uninit(E)),(float(A),float(B),integer(D)),(float(C),
	deref(C),integer(E),deref(E)),n).
'$ ge_radix_to_mantissa_and_exponent'(Float, Radix, Float, Exponent, Exponent)
:-	Float < Radix, !.
'$ ge_radix_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent0,
				      Exponent) :-
	Float1 is Float/Radix,
	Exponent1 is Exponent0+1,
	'$ ge_radix_to_mantissa_and_exponent'(Float1, Radix, Mantissa,
					      Exponent1, Exponent).
#endif

:- mode('$ integer_to_chars'(A,B,C,D),(deref(A),uninit(D)),(integer(A),
	(atom(B);structure(B)),rderef(B),list(C),ground(C),rderef(C)),
	(cons(D),ground(D),rderef(D)),n).
'$ integer_to_chars'(Integer, Style, Chars0, Chars) :-
	Integer =:= 0,
	( ( Style = d(N) ; Style = 'D'(N) ), N > 0 ->
	    '$ leading_zeroes_and_decimal_point'(N, Chars0, Chars)
	; Chars = [0'0|Chars0]
	).
'$ integer_to_chars'(Integer, Style, Chars0, Chars) :-
	Integer < 0,
	Chars = [0'-|Chars1],
	'$ integer_to_chars_1'(Integer, Style, Chars0, Chars1).
'$ integer_to_chars'(Integer, Style, Chars0, Chars) :-
	Integer > 0,
	'$ integer_to_chars_1'(Integer, Style, Chars0, Chars).

:- mode('$ integer_to_chars_1'(A,B,C,D),(deref(A),uninit(D)),(integer(A),
	(atom(B);structure(B)),rderef(B),list(C),ground(C),rderef(C)),
	(cons(D),ground(D),rderef(D)),n).
'$ integer_to_chars_1'(Integer, Style, Chars0, Chars) :-
	Integer =:= 0,
	( ( Style = d(N) ; Style = 'D'(N) ) ->
	    '$ leading_zeroes_and_decimal_point'(N, Chars0, Chars)
	; Chars = Chars0
	).
'$ integer_to_chars_1'(Integer, Style, Chars0, Chars) :-
	Integer =\= 0,
	( Style = 'D'(N) ->
	    ( N < 1 ->
		( N =:= -3 ->
		    Chars1 = [0',|Chars0],
		    Style1 = 'D'(-1)
		; Chars1 = Chars0,
		  N1 is N-1,
		  Style1 = 'D'(N1)
		)
	    ; Chars1 = Chars0,
	      Style1 = Style
	    )
	; Chars1 = Chars0,
	  Style1 = Style
	),
	( ( Style1 = r(Radix) ; Style1 = 'R'(Radix) ) ->
	    true
	; Radix = 10
	),
	( Integer > 0 ->
	    I is Integer mod Radix
	; % Integer < 0 ->
	    I is -(Integer mod Radix)
	),
	'$ integer_to_digit'(I, Style1, Digit),
	Chars2 = [Digit|Chars1],
	( Style1 = d(N) ->
	    ( N >= 1 ->
		( N =:= 1 ->
		    Chars3 = [0'.|Chars2]
		; Chars3 = Chars2
		),
		N1 is N-1,
		Style2 = d(N1)
	    ; Chars3 = Chars2,
	      Style2 = Style1
	    )
	; Style1 = 'D'(N) ->
	    ( N >= 1 ->
		( N =:= 1 ->
		    Chars3 = [0'.|Chars2]
		; Chars3 = Chars2
		),
		N1 is N-1,
		Style2 = 'D'(N1)
	    ; Chars3 = Chars2,
	      Style2 = Style1
	    )
	; Chars3 = Chars2,
	  Style2 = Style1
	),
	Integer1 is Integer//Radix,
	'$ integer_to_chars_1'(Integer1, Style2, Chars3, Chars).

:- mode('$ leading_zeroes_and_decimal_point'(A,B,C),(deref(A),uninit(C)),
	(integer(A),list(B),ground(B),rderef(B)),(list(D),ground(D),rderef(D)),
	n).
'$ leading_zeroes_and_decimal_point'(_, [0'.|Chars1], Chars) :- !,
	Chars = [0'0, 0'.|Chars1].
'$ leading_zeroes_and_decimal_point'(N, Chars, Chars) :-
	N =< 0.
'$ leading_zeroes_and_decimal_point'(N, Chars0, Chars) :-
	N =:= 1,
	Chars = [0'0, 0'., 0'0|Chars0].
'$ leading_zeroes_and_decimal_point'(N, Chars0, Chars) :-
	N > 1,
	N1 is N-1,
	'$ leading_zeroes_and_decimal_point'(N1, [0'0|Chars0], Chars).

:- mode('$ integer_to_digit'(A,B,C),(deref(A),uninit_reg(C)),(nonnegative(A),
	(atom(B);structure(B)),rderef(B)),(nonnegative(C),deref(C)),n).
'$ integer_to_digit'(0, _, 0'0).
'$ integer_to_digit'(1, _, 0'1).
'$ integer_to_digit'(2, _, 0'2).
'$ integer_to_digit'(3, _, 0'3).
'$ integer_to_digit'(4, _, 0'4).
'$ integer_to_digit'(5, _, 0'5).
'$ integer_to_digit'(6, _, 0'6).
'$ integer_to_digit'(7, _, 0'7).
'$ integer_to_digit'(8, _, 0'8).
'$ integer_to_digit'(9, _, 0'9).
'$ integer_to_digit'(10, r(_),   0'a).
'$ integer_to_digit'(10, 'R'(_), 0'A).
'$ integer_to_digit'(11, r(_),   0'b).
'$ integer_to_digit'(11, 'R'(_), 0'B).
'$ integer_to_digit'(12, r(_),   0'c).
'$ integer_to_digit'(12, 'R'(_), 0'C).
'$ integer_to_digit'(13, r(_),   0'd).
'$ integer_to_digit'(13, 'R'(_), 0'D).
'$ integer_to_digit'(14, r(_),   0'e).
'$ integer_to_digit'(14, 'R'(_), 0'E).
'$ integer_to_digit'(15, r(_),   0'f).
'$ integer_to_digit'(15, 'R'(_), 0'F).
'$ integer_to_digit'(16, r(_),   0'g).
'$ integer_to_digit'(16, 'R'(_), 0'G).
'$ integer_to_digit'(17, r(_),   0'h).
'$ integer_to_digit'(17, 'R'(_), 0'H).
'$ integer_to_digit'(18, r(_),   0'i).
'$ integer_to_digit'(18, 'R'(_), 0'I).
'$ integer_to_digit'(19, r(_),   0'j).
'$ integer_to_digit'(19, 'R'(_), 0'J).
'$ integer_to_digit'(20, r(_),   0'k).
'$ integer_to_digit'(20, 'R'(_), 0'K).
'$ integer_to_digit'(21, r(_),   0'l).
'$ integer_to_digit'(21, 'R'(_), 0'L).
'$ integer_to_digit'(22, r(_),   0'm).
'$ integer_to_digit'(22, 'R'(_), 0'M).
'$ integer_to_digit'(23, r(_),   0'n).
'$ integer_to_digit'(23, 'R'(_), 0'N).
'$ integer_to_digit'(24, r(_),   0'o).
'$ integer_to_digit'(24, 'R'(_), 0'O).
'$ integer_to_digit'(25, r(_),   0'p).
'$ integer_to_digit'(25, 'R'(_), 0'P).
'$ integer_to_digit'(26, r(_),   0'q).
'$ integer_to_digit'(26, 'R'(_), 0'Q).
'$ integer_to_digit'(27, r(_),   0'r).
'$ integer_to_digit'(27, 'R'(_), 0'R).
'$ integer_to_digit'(28, r(_),   0's).
'$ integer_to_digit'(28, 'R'(_), 0'S).
'$ integer_to_digit'(29, r(_),   0't).
'$ integer_to_digit'(29, 'R'(_), 0'T).
'$ integer_to_digit'(30, r(_),   0'u).
'$ integer_to_digit'(30, 'R'(_), 0'U).
'$ integer_to_digit'(31, r(_),   0'v).
'$ integer_to_digit'(31, 'R'(_), 0'V).
'$ integer_to_digit'(32, r(_),   0'w).
'$ integer_to_digit'(32, 'R'(_), 0'W).
'$ integer_to_digit'(33, r(_),   0'x).
'$ integer_to_digit'(33, 'R'(_), 0'X).
'$ integer_to_digit'(34, r(_),   0'y).
'$ integer_to_digit'(34, 'R'(_), 0'Y).
'$ integer_to_digit'(35, r(_),   0'z).
'$ integer_to_digit'(35, 'R'(_), 0'Z).



% name/2

:- entry(name(A,B),(deref(A),deref(B)),true,(atomic(A),list(B),ground(B)),n).
name(Constant, Chars) :-
	var(Constant), !,
	'$ name *1'(X, Chars), Constant = X.
name(Constant, Chars) :-
	atomic(Constant), !,
	'$ name 1'(Constant, Chars).
name(Constant, Chars) :-
	'$ handle_error'(165, [Constant], name(Constant, Chars)).

:- entry('$ name *1'(A,B),(uninit(A),deref(B)),true,
	 (atomic(A),deref(A),list(B),ground(B)),n).
'$ name *1'(Constant, Chars) :-
	'$ is_proper_chars'(Chars), !,
	'$ name *1 2'(Constant, Chars).
'$ name *1'(_, Chars) :-
	'$ is_partial_chars'(Chars), !,
	'$ handle_error'(500, [], name(_, Chars)).
'$ name *1'(_, Chars) :-
	'$ handle_error'(190, [Chars], name(_, Chars)).

:- entry('$ name 1'(A,B),(deref(A),deref(B)),atomic(A),(list(B),ground(B)),n).
'$ name 1'(Constant, Chars) :-
	'$ is_chars'(Chars), !,
	'$ name 1 *2'(Constant, X), Chars = X.
'$ name 1'(Constant, Chars) :-
	'$ handle_error'(190, [Chars], name(Constant, Chars)).

:- entry('$ name *2'(A,B),(deref(A),uninit(B)),true,
	 (atomic(A),list(B),ground(B)),n).
'$ name *2'(Constant, _) :-
	var(Constant), !,
	'$ handle_error'(500, [], name(Constant, _)).
'$ name *2'(Constant, Chars) :-
	atomic(Constant), !,
	'$ name 1 *2'(Constant, Chars).
'$ name *2'(Constant, _) :-
	'$ handle_error'(165, [Constant], name(Constant, _)).

:- mode('$ name *1 2'(A,B),(uninit(A),deref(B)),(list(B),ground(B)),
	(atomic(A),deref(A)),n).
'$ name *1 2'(Constant, Chars) :-
	'$ number_chars *1 2'(Constant, Chars), !.
'$ name *1 2'(Constant, Chars) :-
	'$ atom_chars *1 2'(Constant, Chars).

:- entry('$ name 1 *2'(A,B),(deref(A),uninit(B)),atomic(A),
	 (list(B),ground(B)),n).
'$ name 1 *2'(Constant, Chars) :-
	number(Constant),
	'$ number_chars 1 *2'(Constant, Chars).
'$ name 1 *2'(Constant, Chars) :-
	atom(Constant),
	'$ atom_chars 1 *2'(Constant, Chars).



:- mode('$ is_chars'(A),deref(A),true,((list(A);var(A)),deref(A)),n).
'$ is_chars'(X) :-
	var(X), !.
'$ is_chars'([]).
'$ is_chars'([C|Cs]) :-
	var(C),
	'$ is_chars'(Cs).
'$ is_chars'([C|Cs]) :-
	nonnegative(C),
	C =< 255,
	'$ is_chars'(Cs).

:- mode('$ is_partial_chars'(A),deref(A),true,((cons(A);var(A)),deref(A)),n).
'$ is_partial_chars'(X) :-
	var(X), !.
'$ is_partial_chars'([X|Xs]) :-
	var(X),
	'$ is_chars'(Xs).
'$ is_partial_chars'([C|Xs]) :-
	nonnegative(C),
	C =< 255,
	'$ is_partial_chars'(Xs).

:- mode('$ is_proper_chars'(A),deref(A),true,((list(A),ground(A)),deref(A)),n).
'$ is_proper_chars'(X) :-
	var(X), !,
	fail.
'$ is_proper_chars'([]).
'$ is_proper_chars'([C|Xs]) :-
	nonnegative(C),
	C =< 255,
	'$ is_proper_chars'(Xs).



% numbervars/3

:- entry(numbervars(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (ground(A),integer(B),integer(C)),n).
numbervars(Term, FirstVar, LastVar) :-
	var(FirstVar), !,
	'$ handle_error'(500, [], numbervars(Term, FirstVar, LastVar)).
numbervars(Term, FirstVar, LastVar) :-
	integer(FirstVar), !,
	'$ numbervars 2'(Term, FirstVar, LastVar).
numbervars(Term, FirstVar, LastVar) :-
	'$ handle_error'(100, [FirstVar], numbervars(Term, FirstVar, LastVar)).

:- entry('$ numbervars 2'(A,B,C),(deref(A),deref(B),deref(C)),integer(B),
	 (ground(A),integer(C)),n).
'$ numbervars 2'(Term, FirstVar, LastVar) :-
	var(LastVar), !,
	'$ numbervars 2 *3'(Term, FirstVar, X), LastVar = X.
'$ numbervars 2'(Term, FirstVar, LastVar) :-
	integer(LastVar), !,
	'$ numbervars 2 *3'(Term, FirstVar, X), LastVar =:= X.
'$ numbervars 2'(Term, FirstVar, LastVar) :-
	'$ handle_error'(100, [LastVar], numbervars(Term, FirstVar, LastVar)).

:- entry('$ numbervars *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (ground(A),integer(B),integer(C),deref(C)),n).
'$ numbervars *3'(Term, FirstVar, _) :-
	var(FirstVar), !,
	'$ handle_error'(500, [], numbervars(Term, FirstVar, _)).
'$ numbervars *3'(Term, FirstVar, LastVar) :-
	integer(FirstVar), !,
	'$ numbervars 2 *3'(Term, FirstVar, LastVar).
'$ numbervars *3'(Term, FirstVar, _) :-
	'$ handle_error'(100, [FirstVar], numbervars(Term, FirstVar, _)).

:- entry('$ numbervars 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),integer(B),
	 (ground(A),integer(C),deref(C)),n).
%'$ numbervars 2 *3'('$VAR'(Var0), Var0, Var) :- !,
%	Var is Var0+1.
%'$ numbervars 2 *3'(Term, Var0, Var) :-
%	'$ functor 1 *2 *3'(Term, _, Arity),
%	'$ numbervars_args'(0, Arity, Term, Var0, Var).
'$ numbervars 2 *3'(Term, FirstVar, LastVar) :- var(Term), !,
	Term = '$VAR'(FirstVar),
	LastVar is FirstVar + 1.
'$ numbervars 2 *3'(Term, FirstVar, LastVar) :- nonvar(Term), !,
	'$ functor 1 *2 *3'(Term, _, Arity),
	'$ numbervars_args'(0, Arity, Term, FirstVar, LastVar).

:- mode('$ numbervars_args'(A,B,C,D,E),(deref(A),deref(B),deref(C),deref(D),
	uninit(E)),(nonnegative(A),nonnegative(B),nonvar(C),integer(D)),true,
	n).
'$ numbervars_args'(Done, Arity, _, Var, Var) :-
	Done =:= Arity.
'$ numbervars_args'(Done, Arity, Term, Var0, Var) :-
	Done =\= Arity,
	Next is Done+1,
	'$ arg 1 2 *3'(Next, Term, Arg),
	'$ numbervars 2 *3'(Arg, Var0, Var1),
	'$ numbervars_args'(Next, Arity, Term, Var1, Var).



% copy_term/2

:- entry(copy_term(A,B),(deref(A),deref(B)),true,true,n).
copy_term(Term, Copy) :-
	'$ copy_term *2'(Term, X), Copy = X.

:- entry('$ copy_term *2'(A,B),(deref(A),uninit(B)),true,rderef(B),n).
'$ copy_term *2'(Term, Copy) :-
	'@ make_copy'(Term, X), Copy = X.
