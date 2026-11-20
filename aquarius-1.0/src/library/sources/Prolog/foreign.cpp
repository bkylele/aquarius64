/*
 * library/sources/Prolog/foreign.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"



:- mode('$ call_foreign'(A),deref(A),(atom(A);structure(A)),true,n).
 '$ call_foreign'(Goal) :-
	'$ functor 1 *2 *3'(Goal, Symbol, Arity),
	'$ functor *1 2 3'(Specification, Symbol, Arity),
	foreign(_, _, Specification),
	'$ prolog_to_foreign'(Arity, Specification, Goal, [], Args, 0,
			      ArgCount),
	'$ call_foreign'(Goal, Args, ArgCount, ReturnValue),
	'$ foreign_to_prolog'(1, Arity, Specification, Args, ReturnValue,
			      Goal).

:- mode('$ prolog_to_foreign'(A,B,C,D,E,F,G),
	(deref(A),deref(B),deref(C),uninit(E),deref(F),uninit(G)),
	(nonnegative(A),(atom(B);(structure(B),ground(B))),
	(atom(C);structure(C)),list(D),ground(D),rderef(D),nonnegative(F)),
	(list(E),ground(E),rderef(E),nonnegative(G),deref(G)),n).
'$ prolog_to_foreign'(I, _, _, Args, Args, ArgCount, ArgCount) :-
	I =:= 0.
'$ prolog_to_foreign'(I, Specification, Goal, Args0, Args, ArgCount0,
		      ArgCount) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Specification, ArgSpecification),
	'$ arg 1 2 *3'(I, Goal, Arg),
	'$ prolog_to_foreign'(ArgSpecification, Arg, Args0, Args1, ArgCount0,
			      ArgCount1),
	I1 is I-1,
	'$ prolog_to_foreign'(I1, Specification, Goal, Args1, Args, ArgCount1,
			      ArgCount).

:- mode('$ prolog_to_foreign'(A,B,C,D,E,F),
	(deref(B),uninit(D),deref(E),uninit(F)),
	(compound(A),ground(A),rderef(A),list(C),ground(C),rderef(C),
	nonnegative(E)),
	(list(D),ground(D),rderef(D),nonnegative(F),deref(F)),n).
'$ prolog_to_foreign'(+address(_), Address, Args, [Arg|Args], ArgCount0,
		      ArgCount) :- !,
	'@ prolog_address_to_c_address'(Address, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(+integer, Integer, Args, [Arg|Args], ArgCount0,
		      ArgCount) :- !,
	'@ prolog_integer_to_c_integer'(Integer, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(+string, Atom, Args, [Arg|Args], ArgCount0, ArgCount) :-
!,	'$ atom_chars 1 *2'(Atom, Name),
	'@ prolog_name_to_c_string'(Name, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(+word, Term, Args, [Arg|Args], ArgCount0, ArgCount) :- !,
	'@ prolog_term_to_c_word'(Term, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(-integer, _Integer, Args, [Arg|Args], ArgCount0,
		      ArgCount) :- !,
	'@ reserve_c_integer'(X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(_, _, Args, Args, ArgCount, ArgCount).

:- mode('$ call_foreign'(A,B,C,D),(deref(A),deref(C),uninit(D)),
	((atom(A);structure(A)),list(B),ground(B),rderef(B),nonnegative(C)),
	(ground(D),rderef(D)),n).
'$ call_foreign'(Goal, Args, ArgCount, ReturnValue) :-
	atom(Goal),
	'# get_atom_block'(Goal, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       Databases),
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
				    Databases,
				    Code),
	'@ call_c'(Code, Args, ArgCount, X), ReturnValue = X.
'$ call_foreign'(Goal, Args, ArgCount, ReturnValue) :-
	structure(Goal),
	'# get_structure_functor'(Goal, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
				    Databases,
				    Code),
	'@ call_c'(Code, Args, ArgCount, X), ReturnValue = X.

:- mode('$ foreign_to_prolog'(I,A,B,C,D,E),
	(deref(I),deref(A),deref(B),deref(E)),
	(nonnegative(I),nonnegative(A),(atom(B);(structure(B),ground(B))),
	list(C),ground(C),rderef(C),ground(D),rderef(D),
	(atom(E);structure(E))),true,n).
'$ foreign_to_prolog'(I, A, _, _, _, _) :-
	I > A.
'$ foreign_to_prolog'(I, A, Specification, Args, ReturnValue, Goal) :-
	I =< A,
	'$ arg 1 2 *3'(I, Specification, ArgSpecification),
	'$ arg 1 2 *3'(I, Goal, Arg),
	'$ foreign_to_prolog_1'(ArgSpecification, Args, Args1, ReturnValue,
				Arg),
	I1 is I+1,
	'$ foreign_to_prolog'(I1, A, Specification, Args1, ReturnValue, Goal).

:- mode('$ foreign_to_prolog_1'(A,B,C,D,E),(uninit(C),deref(E)),
	(compound(A),ground(A),rderef(A),list(B),ground(B),rderef(B),
	ground(D),rderef(D)),
	(list(C),ground(C),rderef(C)),n).
'$ foreign_to_prolog_1'(+address(_), [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(+integer, [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(+string, [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(+word, [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(-integer, [Arg|Args], Args, _, Integer) :- !,
	'@ c_integer_output_to_prolog_integer'(Arg, X), Integer = X.
'$ foreign_to_prolog_1'([-address(_)], Args, Args, ReturnValue, Address) :- !,
	'@ c_address_to_prolog_address'(ReturnValue, X), Address = X.
'$ foreign_to_prolog_1'([-integer], Args, Args, ReturnValue, Integer) :- !,
	'@ c_integer_to_prolog_integer'(ReturnValue, X), Integer = X.
'$ foreign_to_prolog_1'([-strings_descriptor_address], Args, Args, ReturnValue,
			Names) :- !,
	'@ c_vector_descriptor_address_to_prolog_list'(ReturnValue, Strings),
	'$ c_strings_to_prolog_names'(Strings, Names).
'$ foreign_to_prolog_1'([-string], Args, Args, ReturnValue, Atom) :- !,
	'@ c_string_to_prolog_name'(ReturnValue, Name),
	'$ atom_chars *1 2'(X, Name), Atom = X.
'$ foreign_to_prolog_1'(_, Args, Args, _, _).

:- mode('$ c_strings_to_prolog_names'(A,B),deref(B),
	(list(A),ground(A),rderef(A)),true,n).
'$ c_strings_to_prolog_names'([], []).
'$ c_strings_to_prolog_names'([String|Strings], [Name|Names]) :-
	'@ c_string_to_prolog_name'(String, X), Name = X,
	'$ c_strings_to_prolog_names'(Strings, Names).
