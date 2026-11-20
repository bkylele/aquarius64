/*
 * library/sources/Prolog/for_compiler.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"



:- entry('$ eq_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ eq_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ eq_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ eq'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ eq'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ eq'(X, Y))
	).

:- entry('$ feq_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ feq_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ feq_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ eq'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ eq'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ eq'(X, Y))
	).

:- entry('$ ne_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ ne_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ ne_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ne'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ne'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ne'(X, Y))
	).

:- entry('$ fne_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fne_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fne_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ne'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ne'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ne'(X, Y))
	).

:- entry('$ lt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ lt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ lt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ lt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ lt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ lt'(X, Y))
	).

:- entry('$ flt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ flt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ flt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ lt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ lt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ lt'(X, Y))
	).

:- entry('$ ge_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ ge_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ ge_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ge'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ge'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ge'(X, Y))
	).

:- entry('$ fge_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fge_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fge_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ge'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ge'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ge'(X, Y))
	).

:- entry('$ gt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ gt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ gt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ gt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ gt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ gt'(X, Y))
	).

:- entry('$ fgt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fgt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fgt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ gt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ gt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ gt'(X, Y))
	).

:- entry('$ le_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ le_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ le_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ le'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ le'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ le'(X, Y))
	).

:- entry('$ fle_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fle_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fle_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ le'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ le'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ le'(X, Y))
	).

:- entry('$ add_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ add_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ add_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ add'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ add'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ add'(Y, Z, _))
	).

:- entry('$ fadd_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fadd_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
		write('*** erroneous ''$ fadd_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ add'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ add'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ add'(Y, Z, _))
	).

:- entry('$ sub_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ sub_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ sub_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ sub'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ sub'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sub'(Y, Z, _))
	).

:- entry('$ fsub_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fsub_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
		write('*** erroneous ''$ fsub_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ sub'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ sub'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sub'(Y, Z, _))
	).

:- entry('$ mul_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ mul_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ mul_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ mul'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ mul'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ mul'(Y, Z, _))
	).

:- entry('$ fmul_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fmul_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
		write('*** erroneous ''$ fmul_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ mul'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ mul'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ mul'(Y, Z, _))
	).

:- entry('$ fdiv_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fdiv_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
	    ( Z =\= 0.0 ->
		write('*** erroneous ''$ fdiv_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(155, [Y/Z], '$ div'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Z], '$ div'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ div'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ div'(Y, Z, _))
	).

:- entry('$ div_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ div_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		write('*** erroneous ''$ div_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(105, [Y//Z], '$ quo'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Z], '$ quo'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ quo'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ quo'(Y, Z, _))
	).

:- entry('$ mod_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ mod_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		write('*** erroneous ''$ mod_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(105, [Y mod Z], '$ rem'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Z], '$ rem'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ rem'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ rem'(Y, Z, _))
	).

:- entry('$ int_error'(A),deref(A),true,true,n).
'$ int_error'(Y) :-
	( nonvar(Y) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ int_error''/1 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ int'(Y, _))
	    )
	; '$ handle_error'(500, [], '$ int'(Y, _))
	).

:- entry('$ flt_error'(A),deref(A),true,true,n).
'$ flt_error'(Y) :-
	( nonvar(Y) ->
	    ( float(Y) ->
		write('*** erroneous ''$ flt_error''/1 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ flt'(Y, _))
	    )
	; '$ handle_error'(500, [], '$ flt'(Y, _))
	).

:- entry('$ not_error'(A),deref(A),true,true,n).
'$ not_error'(Y) :-
	( nonvar(Y) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ not_error''/1 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Y], '$ not'(Y, _))
	    )
	; '$ handle_error'(500, [], '$ not'(Y, _))
	).

:- entry('$ and_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ and_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ and_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ and'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ and'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ and'(Y, Z, _))
	).

:- entry('$ or_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ or_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ or_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ or'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ or'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ or'(Y, Z, _))
	).

:- entry('$ sll_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ sll_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ sll_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ sll'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ sll'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sll'(Y, Z, _))
	).

:- entry('$ sra_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ sra_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ sra_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ sra'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ sra'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sra'(Y, Z, _))
	).



:- entry('$ declare_dynamic'(A),true,true,true,n).
'$ declare_dynamic'(Predicate) :-
	( Predicate = Symbol/Arity,
	  atom(Symbol),
	  nonnegative(Arity), Arity =< 255 ->
	    '$ functor *1 2 3'(Head, Symbol, Arity),
	    ( '$ predicate_property 1 *2'(Head, Property),
	      ( Property == built_in, ForErrorMessage = 'built-in'
	      ; Property == compiled, ForErrorMessage = compiled
	      ) ->
		'$ handle_error'(700, [Predicate, ForErrorMessage],
				 '$ declare_dynamic'(Predicate))
	    ; atom(Head) ->
		'# get_atom_block'(Head, AtomBlock),
		'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
				       AtomBlock,
				       X),
		( X \== 0 ->
		    '# set_databases_block_arg'(
		      DATABASES_BLOCK_CODE_STATUS_OFFSET,
		      X,
		      CODE_STATUS_DYNAMIC)
		; '# make_databases_block'(CODE_STATUS_DYNAMIC, 0, 0,
					   Databases),
		  '# set_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
					 AtomBlock,
					 Databases)
		)
	    ; structure(Head) ->
		'# get_structure_functor'(Head, Functor),
		'# get_functor_block'(Functor, FunctorBlock),
		'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
					  FunctorBlock,
					  X),
		( X \== 0 ->
		    '# set_databases_block_arg'(
		      DATABASES_BLOCK_CODE_STATUS_OFFSET,
		      X,
		      CODE_STATUS_DYNAMIC)
		; '# make_databases_block'(CODE_STATUS_DYNAMIC, 0, 0,
					   Databases),
		  '# set_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
					    FunctorBlock,
					    Databases)
		)
	    )
	; Predicate = Symbol/Arity,
	  atom(Symbol),
	  nonnegative(Arity) ->
	    '$ handle_error'(510, [Arity], '$ declare_dynamic'(Predicate))
	; '$ handle_error'(250, [Predicate], '$ declare_dynamic'(Predicate))
	).



:- entry('$ asserta'(A),true,true,true,n).
'$ asserta'(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, '$ asserta'(Clause)),
	'$ assert 1 *2'(a, Head, Body, _).



:- entry('$ assertz'(A),true,true,true,n).
'$ assertz'(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, '$ assertz'(Clause)),
	'$ assert 1 *2'(z, Head, Body, _).
