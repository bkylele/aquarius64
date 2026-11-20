/*
 * library/sources/Prolog/load.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"



/*
 * This code derives from code for a DEC-10 Prolog compatible top level by
 * Richard A. O'Keefe.
 */

% consult/1

:- entry(consult(A),deref(A),true,true,n).
consult(Files) :-
	'$ load_files'(Files, consult, consult(Files)).



% reconsult/1

:- entry(reconsult(A),deref(A),true,true,n).
reconsult(Files) :-
	'$ load_files'(Files, reconsult, reconsult(Files)).



% '.'/2

:- entry([A|B],true,true,true,n).
[File|Files] :-
	'$ load_files'([File|Files], ., [File|Files]).



% ensure_loaded/1

:- entry(ensure_loaded(A),deref(A),true,true,n).
ensure_loaded(Files) :-
	'$ load_files'(Files, ensure_loaded, ensure_loaded(Files)).



:- mode('$ load_files'(A,B,C),(deref(A),deref(B)),atom(B),true,n).
'$ load_files'(File, _, Goal) :-
	var(File), !,
	'$ handle_error'(500, [], Goal).
'$ load_files'([File], consult, Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'([File], reconsult, Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'([-File], ., Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'([File], ., Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'([-File], ensure_loaded, Goal) :- !,
	'$ load_file'(File, reconsult_check, Goal).
'$ load_files'([File], ensure_loaded, Goal) :- !,
	'$ load_file'(File, consult_check, Goal).
'$ load_files'([File|Files], consult, Goal) :- !,
	'$ load_file'(File, consult, Goal),
	'$ load_files'(Files, consult, Goal).
'$ load_files'([File|Files], reconsult, Goal) :- !,
	'$ load_file'(File, reconsult, Goal),
	'$ load_files'(Files, reconsult, Goal).
'$ load_files'([-File|Files], ., Goal) :- !,
	'$ load_file'(File, reconsult, Goal),
	'$ load_files'(Files, ., Goal).
'$ load_files'([File|Files], ., Goal) :- !,
	'$ load_file'(File, consult, Goal),
	'$ load_files'(Files, ., Goal).
'$ load_files'([-File|Files], ensure_loaded, Goal) :- !,
	'$ load_file'(File, reconsult_check, Goal),
	'$ load_files'(Files, ensure_loaded, Goal).
'$ load_files'([File|Files], ensure_loaded, Goal) :- !,
	'$ load_file'(File, consult_check, Goal),
	'$ load_files'(Files, ensure_loaded, Goal).
'$ load_files'(File, consult, Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'(File, reconsult, Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'(-File, ., Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'(File, ., Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'(-File, ensure_loaded, Goal) :- !,
	'$ load_file'(File, reconsult_check, Goal).
'$ load_files'(File, ensure_loaded, Goal) :-
	'$ load_file'(File, consult_check, Goal).

:- mode('$ load_file'(A,B,C),(deref(A),deref(B)),atom(B),true,n).
'$ load_file'(File, Mode, Goal) :-
	'$ absolute_file_name *2'(File, AbsoluteFile, Goal),
	'$ open 1 2 *3'(AbsoluteFile, read, Stream, Goal),
	'$ load_file_1'(AbsoluteFile, Stream, Mode),
	'$ close'(Stream, _).

:- mode('$ load_file_1'(A,B,C),(deref(A),deref(B),deref(C)),
	(atom(A),ground(B),atom(C)),true,n).
'$ load_file_1'(AbsoluteFile, Stream, consult) :-
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    '$ load'(AbsoluteFile, Stream, consult, _)
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, consult, _)
	).
'$ load_file_1'(AbsoluteFile, Stream, consult_check) :-
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    true
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, consult, _)
	).
'$ load_file_1'(AbsoluteFile, Stream, reconsult) :-
	( '# recorded 1 *2 *3'('$ reconsult_level', I0, _) -> true ; I0 = 0 ),
	I is I0+1,
	'$ record 1 *3'(a, '$ reconsult_level', I, RefId),
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    '$ load'(AbsoluteFile, Stream, reconsult, I)
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, reconsult, I)
	),
	'$ erase 1'(RefId).
'$ load_file_1'(AbsoluteFile, Stream, reconsult_check) :-
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    true
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, reconsult, _)
	).

:- mode('$ load'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(atom(A),ground(B),atom(C)),true,n).
'$ load'(user, _, Mode, Level) :- !,
	'# repeat',
	    ( '$ at_end_of_file'(user_input) ->
		'$ handle_error'(685, [], Mode)
	    ; '$ current_input *1'(Input),
	      '$ set_input 1'(user_input),
	      display('| '),
	      '$ read'('| ', '     ', Term1, _),
	      '$ set_input 1'(Input)
	    ),
	    expand_term(Term1, Term2),
	    ( '$ prolog_flag 1'(arithmetic_expansion, on) ->
		'$ expand_arithmetic'(Term2, Term3)
	    ; Term3 = Term2
	    ),
	    '$ load_1'(Term3, user, Mode, Level),
	    Term3 == end_of_file,
	!,
	ttynl.
'$ load'(AbsoluteFile, Stream, Mode, Level) :-
	'# repeat',
	    ( '$ at_end_of_file'(Stream) ->
		'$ handle_error'(680, [], Mode)
	    ; '$ current_input *1'(Input),
	      '$ set_input 1'(Stream),
	      '$ read'(_, _, Term1, _),
	      '$ set_input 1'(Input)
	    ),
	    expand_term(Term1, Term2),
	    ( '$ prolog_flag 1'(arithmetic_expansion, on) ->
		'$ expand_arithmetic'(Term2, Term3)
	    ; Term3 = Term2
	    ),
	    '$ load_1'(Term3, AbsoluteFile, Mode, Level),
	    Term3 == end_of_file,
	!.

:- mode('$ load_1'(A,B,C,D),(deref(B),deref(C)),(atom(B),atom(C)),true,n).
'$ load_1'(Term, _, Mode, _) :-
	var(Term), !,
	'$ handle_error'(500, [], Mode).
'$ load_1'((:- option(_)), _, _, _) :- !.	    % compiler compatibility
'$ load_1'((:- notoption(_)), _, _, _) :- !.	    % "
'$ load_1'((:- options), _, _, _) :- !.		    % "
'$ load_1'((:- helpoptions), _, _, _) :- !.	    % "
'$ load_1'((:- mode(_)), _, _, _) :- !.		    % "
'$ load_1'((:- entry(_)), _, _, _) :- !.	    % "
'$ load_1'((:- mode(_,_,_,_,_)), _, _, _) :- !.     % "
'$ load_1'((:- entry(_,_,_,_,_)), _, _, _) :- !.    % "
'$ load_1'((:- macro(_)), _, _, _) :- !.	    % "
'$ load_1'((:- version), _, _, _) :- !.		    % "
'$ load_1'((:- statistics), _, _, _) :- !.	    % "
'$ load_1'((:- dynamic Predicates), AbsoluteFile, Mode, I) :- !,
	'$ declare_dynamic'(Predicates, AbsoluteFile, Mode, I).
'$ load_1'((:- include(File)), _, Mode, _) :- !,
	'$ load_file'(File, Mode, (:- include(File))).
'$ load_1'((:- Command), _, Mode, _) :- !,
	( call(Command) -> true
	; '$ handle_error'(400, [(:- Command)], Mode)
	).
'$ load_1'((?- Command), _, Mode, _) :- !,
	( call(Command) -> true
	; '$ handle_error'(400, [(?- Command)], Mode)
	).
'$ load_1'(end_of_file, _, consult, _) :- !.
'$ load_1'(end_of_file, _, reconsult, I) :- !,
	( '# recorded 1 *2 *3'('$ reconsult_open', X, RefId), (_, I) = X,
	  '$ erase 1'(RefId),
	  fail
	; true
	).
'$ load_1'(Clause, AbsoluteFile, consult, _) :- !,
	'$ is_legal_dynamic_clause'(Clause, Head, Body, consult),
	( '$ call_dynamic'('$ source_file'(Head, AbsoluteFile)) -> true
	; '$ functor 1 *2 *3'(Head, Symbol, Arity),
	  '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _)
	),
	'$ assert 1 *2'(z, Head, Body, _).
'$ load_1'(Clause, AbsoluteFile, reconsult, I) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, reconsult),
	( '# recorded 1 *2 *3'('$ reconsult_open', X, RefId), (Head, J) = X,
	  ( J < I ->
	      '$ erase 1'(RefId),
	      fail
	  ; !
	  )
	; '$ retractall 1'('$ source_file'(Head, _)),
	  '$ functor 1 *2 *3'(Head, Symbol, Arity),
	  '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _),
	  '$ record 1 *3'(a, '$ reconsult_open', (Head1, I), _),
	  '$ abolish'(Head1)
	),
	'$ assert 1 *2'(z, Head, Body, _).

:- mode('$ declare_dynamic'(A,B,C,D),(deref(B),deref(C)),(atom(B),atom(C)),
	true,n).
'$ declare_dynamic'(Predicate, _, Mode, _) :-
	var(Predicate), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic'((Predicate, Predicates), AbsoluteFile, Mode, I) :- !,
	'$ declare_dynamic_1'(Predicate, AbsoluteFile, Mode, I),
	'$ declare_dynamic'(Predicates, AbsoluteFile, Mode, I).
'$ declare_dynamic'(Predicate, AbsoluteFile, Mode, I) :-
	'$ declare_dynamic_1'(Predicate, AbsoluteFile, Mode, I).

:- mode('$ declare_dynamic_1'(A,B,C,D),(deref(B),deref(C)),(atom(B),atom(C)),
	true,n).
'$ declare_dynamic_1'(Predicate, _, Mode, _) :-
	var(Predicate), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic_1'(Symbol/_, _, Mode, _) :-
	var(Symbol), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic_1'(_/Arity, _, Mode, _) :-
	var(Arity), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic_1'(Symbol/Arity, AbsoluteFile, Mode, I) :-
	atom(Symbol),
	nonnegative(Arity), Arity =< 255, !,
	'$ functor *1 2 3'(Head, Symbol, Arity),
	'$ declare_dynamic'(Head, Symbol, Arity, AbsoluteFile, Mode, I).
'$ declare_dynamic_1'(Symbol/Arity, _, Mode, _) :-
	atom(Symbol),
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], Mode).
'$ declare_dynamic_1'(Predicate, _, Mode, _) :-
	'$ handle_error'(250, [Predicate], Mode).

:- mode('$ declare_dynamic'(A,B,C,D,E,F),(deref(B),deref(C),deref(D),deref(E)),
	(functor(A,B,C),rderef(A),atom(B),nonnegative(C),atom(D),atom(E)),true,
	n).
'$ declare_dynamic'(Head, Symbol, Arity, _, Mode, _) :-
	'$ predicate_property 1 *2'(Head, Property),
	(  Property == built_in, ForErrorMessage = 'built-in'
	;  Property == compiled, ForErrorMessage = compiled
	), !,
	'$ handle_error'(700, [Symbol/Arity, ForErrorMessage], Mode).
'$ declare_dynamic'(Head, Symbol, Arity, AbsoluteFile, consult, _) :- !,
	( '$ call_dynamic'('$ source_file'(Head, AbsoluteFile)) -> true
	; '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _)
	),
	'$ declare_dynamic_1'(Head).
'$ declare_dynamic'(Head, Symbol, Arity, AbsoluteFile, reconsult, I) :-
	( '# recorded 1 *2 *3'('$ reconsult_open', X, RefId), (Head, J) = X,
	  ( J < I ->
	      '$ erase 1'(RefId),
	      fail
	  ; !
	  )
	; '$ retractall 1'('$ source_file'(Head, _)),
	  '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _),
	  '$ record 1 *3'(a, '$ reconsult_open', (Head1, I), _),
	  '$ abolish'(Head1)
	),
	'$ declare_dynamic_1'(Head).

:- mode('$ declare_dynamic_1'(A),true,((atom(A);structure(A)),rderef(A)),true,
	n).
'$ declare_dynamic_1'(Head) :-
	atom(Head),
	'# get_atom_block'(Head, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       X),
	( X \== 0 ->
	    '# set_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
					X,
					CODE_STATUS_DYNAMIC)
	; '# make_databases_block'(CODE_STATUS_DYNAMIC, 0, 0, Databases),
	  '# set_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
				 AtomBlock,
				 Databases)
	).
'$ declare_dynamic_1'(Head) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  X),
	( X \== 0 ->
	    '# set_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
					X,
					CODE_STATUS_DYNAMIC)
	; '# make_databases_block'(CODE_STATUS_DYNAMIC, 0, 0, Databases),
	  '# set_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				    FunctorBlock,
				    Databases)
	).



% source_file/1

:- entry(source_file(A),deref(A),true,atom(A),n).
source_file(AbsoluteFile) :-
	var(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(AbsoluteFile)).
source_file(AbsoluteFile) :-
	atom(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(AbsoluteFile)).
source_file(AbsoluteFile) :-
	'$ handle_error'(345, [AbsoluteFile], source_file(AbsoluteFile)).



% source_file/2

:- entry(source_file(A,B),(deref(A),deref(B)),true,
	 ((atom(A);compound(A)),atom(B)),n).
source_file(Head, AbsoluteFile) :-
	number(Head), !,
	'$ handle_error'(240, Head, source_file(Head, AbsoluteFile)).
source_file(Head, AbsoluteFile) :-
	'$ source_file 1'(Head, AbsoluteFile).

:- mode('$ source_file 1'(A,B),(deref(A),deref(B)),true,
	((atom(A);compound(A)),atom(B)),n).
'$ source_file 1'(Head, AbsoluteFile) :-
	var(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(Head, AbsoluteFile)).
'$ source_file 1'(Head, AbsoluteFile) :-
	atom(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(Head, AbsoluteFile)).
'$ source_file 1'(Head, AbsoluteFile) :-
	'$ handle_error'(345, [AbsoluteFile], source_file(Head, AbsoluteFile)).
