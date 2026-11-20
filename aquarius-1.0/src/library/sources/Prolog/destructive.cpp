/*
 * library/sources/Prolog/destructive.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

% setarg/3

:- entry(setarg(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (integer(A),A>0,compound(B)),n).
#if BDA
setarg(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], setarg(Number, Term, Arg)).
setarg(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ setarg 1'(Number, Term, Arg).
setarg(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], setarg(Number, Term, Arg)).
#else
setarg(_Number, _Term, _Arg) :-
	write('*** backtrackable destructive assignment unavailable ***'), nl,
	abort.
#endif

#if BDA
:- entry('$ setarg 1'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),A>0),
	 compound(B),n).
'$ setarg 1'(Number, Term, Arg) :-
	var(Term),
	'$ handle_error'(500, [], setarg(Number, Term, Arg)).
'$ setarg 1'(Number, Term, Arg) :-
	compound(Term),
	'$ setarg 1 2'(Number, Term, Arg).
'$ setarg 1'(Number, Term, Arg) :-
	number(Term),
	'$ handle_error'(200, [Term], setarg(Number, Term, Arg)).

:- entry('$ setarg 2'(A,B,C),(deref(A),deref(B),deref(C)),compound(B),
	 (integer(A),A>0),n).
'$ setarg 2'(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], setarg(Number, Term, Arg)).
'$ setarg 2'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ setarg 1 2'(Number, Term, Arg).
'$ setarg 2'(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], setarg(Number, Term, Arg)).

:- entry('$ setarg 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A),A>0,compound(B)),true,n).
'$ setarg 1 2'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# bda_cons_car'(Term, Arg)
	; Number =:= 2 ->
	    '# bda_cons_cdr'(Term, Arg)
	).
'$ setarg 1 2'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# bda_structure_arg'(Number, Term, Arg).
#endif


% steparg/3

:- entry(steparg(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (integer(A),A>0,compound(B)),n).
#if SDA
steparg(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], steparg(Number, Term, Arg)).
steparg(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ steparg 1'(Number, Term, Arg).
steparg(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], steparg(Number, Term, Arg)).
#else
steparg(_Number, _Term, _Arg) :-
	write('*** steppable destructive assignment unavailable ***'), nl,
	abort.
#endif

#if SDA
:- entry('$ steparg 1'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),A>0),
	 compound(B),n).
'$ steparg 1'(Number, Term, Arg) :-
	var(Term),
	'$ handle_error'(500, [], steparg(Number, Term, Arg)).
'$ steparg 1'(Number, Term, Arg) :-
	compound(Term),
	'$ steparg 1 2'(Number, Term, Arg).
'$ steparg 1'(Number, Term, Arg) :-
	number(Term),
	'$ handle_error'(200, [Term], steparg(Number, Term, Arg)).

:- entry('$ steparg 2'(A,B,C),(deref(A),deref(B),deref(C)),compound(B),
	 (integer(A),A>0),n).
'$ steparg 2'(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], steparg(Number, Term, Arg)).
'$ steparg 2'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ steparg 1 2'(Number, Term, Arg).
'$ steparg 2'(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], steparg(Number, Term, Arg)).

:- entry('$ steparg 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A),A>0,compound(B)),true,n).
'$ steparg 1 2'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# sda_cons_car'(Term, Arg)
	; Number =:= 2 ->
	    '# sda_cons_cdr'(Term, Arg)
	).
'$ steparg 1 2'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# sda_structure_arg'(Number, Term, Arg).
#endif


% step/0

#if SDA
step :-
	'# step'.
#else
step :-
	write('*** steppable destructive assignment unavailable ***'), nl,
	abort.
#endif
