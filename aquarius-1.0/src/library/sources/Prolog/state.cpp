/*
 * library/sources/Prolog/state.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"



% current_atom/1

:- entry(current_atom(A),deref(A),true,atom(A),n).
current_atom(Atom) :-
	var(Atom),
	'$ current_atom *1'(X), Atom = X.
current_atom(Atom) :-
	atom(Atom).

:- mode('$ current_atom *1'(A),uninit(A),true,(atom(A),deref(A)),n).
'$ current_atom *1'(Atom) :-
	'$ between'(0, NAME_HASH_TABLE_SIZE_MINUS_1, I),
	'# get_name_hash_bucket'(I, Bucket),
	Bucket \== 0,
	'$ current_atom'(Bucket, Atom).

:- mode('$ current_atom'(A,B),uninit(B),(ground(A),rderef(A)),
	(atom(B),deref(B)),n).
'$ current_atom'(AtomBlock, Atom) :-
	'# get_atom_block_arg'(ATOM_BLOCK_ATOM_OFFSET,
			       AtomBlock,
			       X), Atom = X.
'$ current_atom'(AtomBlock, Atom) :-
	'# get_atom_block_arg'(ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET,
			       AtomBlock,
			       NextAtomBlock),
	NextAtomBlock \== 0,
	'$ current_atom'(NextAtomBlock, Atom).


:- mode('$ between'(A,B,C),(deref(A),deref(B),uninit(C)),
	(nonnegative(A),nonnegative(B)),(nonnegative(C),deref(C)),n).
'$ between'(U, U, U) :- !.
'$ between'(L, _, L).
'$ between'(L, U, I) :-
	L1 is L+1,
	'$ between'(L1, U, I).



% current_predicate/2

:- entry(current_predicate(A,B),(deref(A),deref(B)),true,
	 (atom(A),(atom(B);structure(B))),n).
current_predicate(Symbol, Head) :-
	var(Symbol),
	'$ current_predicate *1'(X, Head), Symbol = X.
current_predicate(Symbol, Head) :-
	atom(Symbol),
	'$ current_predicate 1'(Symbol, Head).

:- mode('$ current_predicate *1'(A,B),(uninit(A),deref(B)),true,
	(atom(A),deref(A),(atom(B);structure(B))),n).
'$ current_predicate *1'(Symbol, Head) :-
	var(Head),
	'$ current_predicate *1 *2'(Symbol, X), Head = X.
'$ current_predicate *1'(Symbol, Head) :-
	atom(Head),
	'$ current_predicate *1 2'(Symbol, Head).
'$ current_predicate *1'(Symbol, Head) :-
	structure(Head),
	'$ current_predicate *1 2'(Symbol, Head).

:- mode('$ current_predicate 1'(A,B),(deref(A),deref(B)),atom(A),
	(atom(B);structure(B)),n).
'$ current_predicate 1'(Symbol, Head) :-
	var(Head),
	'$ current_predicate 1 *2'(Symbol, X), Head = X.
'$ current_predicate 1'(Symbol, Head) :-
	atom(Head),
	'$ current_predicate *1 2'(X, Head), Symbol = X.
'$ current_predicate 1'(Symbol, Head) :-
	structure(Head),
	'$ current_predicate *1 2'(X, Head), Symbol = X.

:- mode('$ current_predicate *1 *2'(A,B),(uninit(A),uninit(B)),true,
	(atom(A),deref(A),(atom(B);structure(B)),rderef(B)),n).
'$ current_predicate *1 *2'(Symbol, Head) :-
	'$ current_atom *1'(Symbol),
	'$ current_predicate 1 *2'(Symbol, Head).

:- mode('$ current_predicate *1 2'(A,B),(uninit(A),deref(B)),
	(atom(B);structure(B)),(atom(A),deref(A)),n).
'$ current_predicate *1 2'(_, Head) :-
	'$ is_built_in'(Head), !,
	fail.
'$ current_predicate *1 2'(Symbol, Head) :-
	atom(Head),
	'# get_atom_block'(Head, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				    Databases,
				    CodeStatus),
	CodeStatus =\= CODE_STATUS_UNDEFINED,
	Symbol = Head.
'$ current_predicate *1 2'(Symbol, Head) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				    Databases,
				    CodeStatus),
	CodeStatus =\= CODE_STATUS_UNDEFINED,
	'# get_functor_atom'(Functor, X), Symbol = X.

:- mode('$ current_predicate 1 *2'(A,B),(deref(A),uninit(B)),atom(A),
	((atom(B);structure(B)),rderef(B)),n).
'$ current_predicate 1 *2'(Symbol, Head) :-
	'# get_atom_block'(Symbol, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       Databases),
	( Databases \== 0,
	  '# get_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				      Databases,
				      CodeStatus),
	  CodeStatus =\= CODE_STATUS_UNDEFINED,
	  ( '$ is_built_in'(Symbol) ->
	      fail
	  ; Head = Symbol
	  )
	; % Databases == 0,
	  '# get_atom_block_arg'(ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET,
			         AtomBlock,
			         FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ current_predicate 1 *2'(FirstFunctorBlock, Symbol, Head)
	).

:- mode('$ current_predicate 1 *2'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),atom(B)),(structure(C),deref(C)),n).
'$ current_predicate 1 *2'(FunctorBlock, Symbol, Head) :-
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	( Databases \== 0,
	  '# get_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				      Databases,
				      CodeStatus),
	  CodeStatus =\= CODE_STATUS_UNDEFINED,
	  '# get_functor_block_arg'(FUNCTOR_BLOCK_ARITY_OFFSET,
				    FunctorBlock,
				    Arity),
	  ( Symbol == '.', Arity =:= 2 ->
	      fail
	  ; '# make_functor'(Symbol, Arity, Functor),
	    '# make_structure'(Functor, X),
	    ( '$ is_built_in'(X) ->
	        fail
	    ; Head = X
	    )
	  )
	; % Databases == 0,
	  '# get_functor_block_arg'(FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET,
				    FunctorBlock,
				    NextFunctorBlock),
	  NextFunctorBlock \== 0,
	  '$ current_predicate 1 *2'(NextFunctorBlock, Symbol, Head)
	).



% predicate_property/2

:- entry(predicate_property(A,B),(deref(A),deref(B)),true,
	 ((atom(A);compound(A)),atom(B)),n).
predicate_property(Head, Property) :-
	var(Head), !,
	'$ predicate_property *1'(X, Property), Head = X.
predicate_property(Head, Property) :-
	number(Head), !,
	'$ handle_error'(240, Head, predicate_property(Head, Property)).
predicate_property(Head, Property) :-
	'$ predicate_property 1'(Head, Property).

:- mode('$ predicate_property *1'(A,B),(uninit(A),deref(B)),true,
	((atom(A);compound(A)),rderef(A),atom(B)),n).
'$ predicate_property *1'(Head, Property) :-
	var(Property), !,
	'$ predicate_property *1 *2'(Head, X), Property = X.
'$ predicate_property *1'(Head, Property) :-
	'$ is_legal_predicate_property'(Property), !,
	'$ predicate_property *1 *2'(Head, X), Property = X.
'$ predicate_property *1'(_, Property) :-
	'$ handle_error'(280, [Property], predicate_property(_, Property)).

:- mode('$ predicate_property 1'(A,B),(deref(A),deref(B)),
	(atom(A);compound(A)),atom(B),n).
'$ predicate_property 1'(Head, Property) :-
	var(Property), !,
	'$ predicate_property 1 *2'(Head, X), Property = X.
'$ predicate_property 1'(Head, Property) :-
	'$ is_legal_predicate_property'(Property), !,
	'$ predicate_property 1 *2'(Head, X), Property = X.
'$ predicate_property 1'(Head, Property) :-
	'$ handle_error'(280, [Property], predicate_property(Head, Property)).

:- mode('$ predicate_property *1 *2'(A,B),(uninit(A),uninit(B)),true,
	((atom(A);compound(A)),rderef(A),atom(B),deref(B)),n).
'$ predicate_property *1 *2'(Head, Property) :-
	'$ current_atom *1'(Symbol),
	( Head = Symbol,
	  '$ predicate_property 1 *2'(Head, Property)
	; '# get_atom_block'(Symbol, AtomBlock),
	  '# get_atom_block_arg'(ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET,
				 AtomBlock,
				 FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ predicate_property *1 *2'(FirstFunctorBlock, Symbol, Head,
				       Property)
	).

:- mode('$ predicate_property *1 *2'(A,B,C,D),(deref(B),uninit(C),uninit(D)),
	(ground(A),rderef(A),atom(B)),((atom(C);compound(C)),rderef(C),
	atom(D),deref(D)),n).
'$ predicate_property *1 *2'(FunctorBlock, Symbol, Head, Property) :-
	'# get_functor_block_arg'(FUNCTOR_BLOCK_ARITY_OFFSET,
				  FunctorBlock,
				  Arity),
	( Symbol == '.', Arity =:= 2 ->
	    Head = [_|_]
	; '# make_functor'(Symbol, Arity, Functor),
	  '# make_structure'(Functor, X), Head = X
	),
	'$ predicate_property 1 *2'(Head, Property).
'$ predicate_property *1 *2'(FunctorBlock, Symbol, Head, Property) :-
	'# get_functor_block_arg'(FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET,
				  FunctorBlock,
				  NextFunctorBlock),
	NextFunctorBlock \== 0,
	'$ predicate_property *1 *2'(NextFunctorBlock, Symbol, Head, Property).
	  
:- mode('$ predicate_property 1 *2'(A,B),(deref(A),uninit(B)),
	(atom(A);compound(A)),(atom(B),deref(B)),n).
'$ predicate_property 1 *2'(Head, built_in) :-
	'$ is_built_in'(Head).
'$ predicate_property 1 *2'(Head, Property) :-
	atom(Head),
	'# get_atom_block'(Head, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				    Databases,
				    CodeStatus),
	'$ code_status_property'(CodeStatus, Property).
'$ predicate_property 1 *2'(Head, Property) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				    Databases,
				    CodeStatus),
	'$ code_status_property'(CodeStatus, Property).
'$ predicate_property 1 *2'(Head, Property) :-
	cons(Head),
	'# make_functor'(., 2, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				    Databases,
				    CodeStatus),
	'$ code_status_property'(CodeStatus, Property).

:- mode('$ code_status_property'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(atom(B),deref(B)),n).
'$ code_status_property'(CODE_STATUS_DYNAMIC,   (dynamic)).
'$ code_status_property'(CODE_STATUS_DYNAMIC, interpreted).
'$ code_status_property'(CODE_STATUS_COMPILED,   compiled).
'$ code_status_property'(CODE_STATUS_FOREIGN,     foreign).


:- mode('$ is_legal_predicate_property'(A),deref(A),nonvar(A),
	(atom(A),deref(A)),n).
'$ is_legal_predicate_property'(built_in).
'$ is_legal_predicate_property'((dynamic)).
'$ is_legal_predicate_property'(interpreted).
'$ is_legal_predicate_property'(compiled).



% listing/0

listing :-
	'$ current_predicate *1 *2'(_, Head),
	'$ predicate_property 1 *2'(Head, Property), Property = (dynamic),
	'$ listing_1'(Head),
	fail.
listing.



% listing/1

:- entry(listing(A),deref(A),true,true,n).
listing(Predicate) :-
	var(Predicate), !,
	listing.
listing([Predicate]) :- !,
	'$ listing'(Predicate).
listing([Predicate|Predicates]) :- !,
	'$ listing'(Predicate),
	listing(Predicates).
listing(Predicate) :-
	'$ listing'(Predicate).

:- mode('$ listing'(A),deref(A),true,true,n).
'$ listing'(Predicate) :-
	var(Predicate), !,
	listing.
'$ listing'(Symbol) :-
	atom(Symbol),
	'$ current_predicate 1 *2'(Symbol, Head),
	'$ findall *3'(Property, '$ predicate_property 1 *2'(Head, Property),
		       Properties),
	Properties = [(dynamic), interpreted],
	'$ listing_1'(Head),
	fail.
'$ listing'(Symbol/Arity) :-
	( var(Symbol) ->
	    '$ current_atom *1'(X), Symbol = X
	; atom(Symbol)
	),
	( var(Arity) ->
	    '$ current_predicate 1 *2'(Symbol, Head)
	; nonnegative(Arity), Arity =< 255 ->
	    '$ functor *1 2 3'(Head, Symbol, Arity)
	),
	'$ findall *3'(Property, '$ predicate_property 1 *2'(Head, Property),
		       Properties),
	Properties = [(dynamic), interpreted],
	'$ listing_1'(Head),
	fail.
'$ listing'(_).



:- mode('$ listing_1'(A),deref(A),(atom(A);structure(A)),true,n).
'$ listing_1'(Head) :-
	'$ findall *3'((Head :- Body), '# clause 1 *2 *3'(Head, Body, _),
		       Clauses),
	( Clauses \== [] ->
	    nl,
	    '$ listing_2'(Clauses)
	; true
	).

:- mode('$ listing_2'(A),true,(list(A),rderef(A)),true,n).
'$ listing_2'([]).
'$ listing_2'([Clause|Clauses]) :-
	portray_clause(Clause),
	'$ listing_2'(Clauses).



% prolog_flag/3

:- entry(prolog_flag(A,B,C),(deref(A),deref(B),deref(C)),true,atom(B),n).
prolog_flag(Flag, Old, New) :-
	var(Flag), !,
	'$ handle_error'(500, [], prolog_flag(Flag, Old, New)).
prolog_flag(Flag, Old, New) :-
	'$ is_legal_flag'(Flag), !,
	'$ prolog_flag 1'(Flag, Old, New).
prolog_flag(Flag, Old, New) :-
	'$ handle_error'(330, [Flag], prolog_flag(Flag, Old, New)).

:- mode('$ is_legal_flag'(A),deref(A),nonvar(A),(atom(A),deref(A)),n).
'$ is_legal_flag'(arithmetic_expansion).
'$ is_legal_flag'(character_escapes).
'$ is_legal_flag'(unknown_predicate).
'$ is_legal_flag'(unknown).
'$ is_legal_flag'(type_failure).
'$ is_legal_flag'(file_error).
'$ is_legal_flag'(fileerrors).

:- mode('$ prolog_flag 1'(A,B,C),(deref(A),deref(B),deref(C)),atom(A),atom(B),
	n).
'$ prolog_flag 1'(Flag, Old, New) :-
	var(New), !,
	( '$ compare 1'(=, New, Old) ->
	    '$ prolog_flag 1'(Flag, Old)
	; '$ handle_error'(500, [], prolog_flag(Flag, Old, New))
	).
'$ prolog_flag 1'(Flag, Old, New) :-
	'$ is_legal_flag_value'(Flag, New), !,
	'$ prolog_flag 1 3'(Flag, Old, New).
'$ prolog_flag 1'(Flag, Old, New) :-
	'$ handle_error'(335, [New, Flag], prolog_flag(Flag, Old, New)).

:- mode('$ is_legal_flag_value'(A,B),(deref(A),deref(B)),(atom(A),nonvar(B)),
	(atom(A),atom(B),deref(B)),n).
'$ is_legal_flag_value'(arithmetic_expansion, on     ).
'$ is_legal_flag_value'(arithmetic_expansion, off    ).
'$ is_legal_flag_value'(character_escapes,    off    ).
'$ is_legal_flag_value'(character_escapes,    on     ).
'$ is_legal_flag_value'(unknown_predicate,    warning).
'$ is_legal_flag_value'(unknown_predicate,    fail   ).
'$ is_legal_flag_value'(unknown,	      trace  ).
'$ is_legal_flag_value'(unknown,	      fail   ).
'$ is_legal_flag_value'(type_failure,	      warning).
'$ is_legal_flag_value'(type_failure,	      fail   ).
'$ is_legal_flag_value'(file_error,	      error  ).
'$ is_legal_flag_value'(file_error,	      fail   ).
'$ is_legal_flag_value'(fileerrors,	      on     ).
'$ is_legal_flag_value'(fileerrors,	      off    ).

:- mode('$ prolog_flag 1 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(atom(A),atom(C)),atom(B),n).
'$ prolog_flag 1 3'(arithmetic_expansion, Old, New) :-
	'# recorded 1 *2 *3'('$ arithmetic_expansion', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ arithmetic_expansion', New, _)
	).
'$ prolog_flag 1 3'(arithmetic_expansion, on, on).
'$ prolog_flag 1 3'(arithmetic_expansion, on, off) :-
	'$ record 1 *3'(a, '$ arithmetic_expansion', off, _).
'$ prolog_flag 1 3'(character_escapes, Old, New) :-
	'# recorded 1 *2 *3'('$ character_escapes', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ character_escapes', New, _)
	).
'$ prolog_flag 1 3'(character_escapes, off, off).
'$ prolog_flag 1 3'(character_escapes, off, on) :-
	'$ record 1 *3'(a, '$ character_escapes', on, _).
'$ prolog_flag 1 3'(unknown_predicate, Old, New) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ unknown_predicate', New, _)
	).
'$ prolog_flag 1 3'(unknown_predicate, warning, warning).
'$ prolog_flag 1 3'(unknown_predicate, warning, fail) :-
	'$ record 1 *3'(a, '$ unknown_predicate', fail, _).
'$ prolog_flag 1 3'(unknown, Old, New) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, RefId), !,
	( V == warning -> Old = trace
	; V == fail    -> Old = fail
	),
	( New == Old -> true
	; '$ erase 1'(RefId),
	  ( New == trace ->
	      '$ record 1 *3'(a, '$ unknown_predicate', warning, _)
	  ; New == fail  ->
	      '$ record 1 *3'(a, '$ unknown_predicate', fail, _)
	  )
	).
'$ prolog_flag 1 3'(unknown, trace, trace).
'$ prolog_flag 1 3'(unknown, trace, fail) :-
	'$ record 1 *3'(a, '$ unknown_predicate', fail, _).
'$ prolog_flag 1 3'(type_failure, Old, New) :-
	'# recorded 1 *2 *3'('$ type_failure', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ type_failure', New, _)
	).
'$ prolog_flag 1 3'(type_failure, warning, warning).
'$ prolog_flag 1 3'(type_failure, warning, fail) :-
	'$ record 1 *3'(a, '$ type_failure', fail, _).
'$ prolog_flag 1 3'(file_error, Old, New) :-
	'# recorded 1 *2 *3'('$ file_error', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ file_error', New, _)
	).
'$ prolog_flag 1 3'(file_error, error, error).
'$ prolog_flag 1 3'(file_error, error, fail) :-
	'$ record 1 *3'(a, '$ file_error', fail, _).
'$ prolog_flag 1 3'(fileerrors, Old, New) :-
	'# recorded 1 *2 *3'('$ file_error', V, RefId), !,
	( V == error -> Old = on
	; V == fail  -> Old = off
	),
	( New == Old -> true
	; '$ erase 1'(RefId),
	  ( New == on  ->
	      '$ record 1 *3'(a, '$ file_error', error, _)
	  ; New == off ->
	      '$ record 1 *3'(a, '$ file_error', fail, _)
	  )
	).
'$ prolog_flag 1 3'(fileerrors, on, on).
'$ prolog_flag 1 3'(fileerrors, on, off) :-
	'$ record 1 *3'(a, '$ file_error', fail, _).



% prolog_flag/2

:- entry(prolog_flag(A,B),(deref(A),deref(B)),true,atom(B),n).
prolog_flag(Flag, Value) :-
	var(Flag), !,
	'$ enumerate_flags'(Flag),
	'$ prolog_flag 1'(Flag, Value).
prolog_flag(Flag, Value) :-
	'$ is_legal_flag'(Flag), !,
	'$ prolog_flag 1'(Flag, Value).
prolog_flag(Flag, Value) :-
	'$ handle_error'(330, [Flag], prolog_flag(Flag, Value)).

:- mode('$ enumerate_flags'(A),deref(A),var(A),atom(A),n).
'$ enumerate_flags'(arithmetic_expansion).
'$ enumerate_flags'(character_escapes).
'$ enumerate_flags'(unknown_predicate).
'$ enumerate_flags'(type_failure).
'$ enumerate_flags'(file_error).

:- mode('$ prolog_flag 1'(A,B),(deref(A),deref(B)),atom(A),atom(B),n).
'$ prolog_flag 1'(arithmetic_expansion, Value) :-
	'# recorded 1 *2 *3'('$ arithmetic_expansion', V, _), !, Value = V.
'$ prolog_flag 1'(arithmetic_expansion, on).
'$ prolog_flag 1'(character_escapes, Value) :-
	'# recorded 1 *2 *3'('$ character_escapes', V, _), !, Value = V.
'$ prolog_flag 1'(character_escapes, off).
'$ prolog_flag 1'(unknown_predicate, Value) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, _), !, Value = V.
'$ prolog_flag 1'(unknown_predicate, warning).
'$ prolog_flag 1'(unknown, Value) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, _), !,
	( V == warning -> Value = trace
	; V == fail    -> Value = fail
	).
'$ prolog_flag 1'(unknown, trace).
'$ prolog_flag 1'(type_failure, Value) :-
	'# recorded 1 *2 *3'('$ type_failure', V, _), !, Value = V.
'$ prolog_flag 1'(type_failure, warning).
'$ prolog_flag 1'(file_error, Value) :-
	'# recorded 1 *2 *3'('$ file_error', V, _), !, Value = V.
'$ prolog_flag 1'(file_error, error).
'$ prolog_flag 1'(fileerrors, Value) :-
	'# recorded 1 *2 *3'('$ file_error', V, _), !,
	( V == error -> Value = on
	; V == fail  -> Value = off
	).
'$ prolog_flag 1'(fileerrors, on).



% unknown/2 (for Quintus Prolog compatibility)

:- entry(unknown(A,B),(deref(A),deref(B)),true,atom(A),n).
unknown(Old, New) :-
	var(New), !,
	( '$ compare 1'(=, New, Old) ->
	    '$ prolog_flag 1'(unknown, Old)
	; '$ handle_error'(500, [], unknown(Old, New))
	).
unknown(Old, trace) :- !,
	'$ prolog_flag 1 3'(unknown, Old, trace),
	display('[unknown predicates will fail with a warning message]'), nl.
unknown(Old, fail) :- !,
	'$ prolog_flag 1 3'(unknown, Old, fail),
	display('[unknown predicates will simply fail]'), nl.
unknown(Old, New) :-
	'$ handle_error'(335, [New, unknown], unknown(Old, New)).



% fileerrors/0, nofileerrors/0  (for Quintus Prolog compatibility)

fileerrors :-
	'$ prolog_flag 1 3'(fileerrors, _, on).

nofileerrors :-
	'$ prolog_flag 1 3'(fileerrors, _, off).
