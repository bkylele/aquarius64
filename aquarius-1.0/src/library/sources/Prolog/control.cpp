/*
 * library/sources/Prolog/control.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"



% call/1

:- entry(call(A),deref(A),true,deref(A),n).
call(Goal) :-
	'$ call'(Goal, Rest),
	( nonvar(Rest), !,
	  call(Rest)
	; true
	).

:- mode('$ call'(A,B),(deref(A),uninit(B)),true,(deref(A),deref(B)),n).
'$ call'(Goal, _) :-
	var(Goal), !,
	'$ handle_error'(500, [], call(Goal)).
'$ call'(Goal, _) :-
	number(Goal), !,
	'$ handle_error'(230, [Goal], call(Goal)).
'$ call'((A, B), Rest) :- !,
	'$ call'(A, Rest0),
	( nonvar(Rest0) ->
	    Rest = (Rest0, B)
	; '$ call'(B, Rest)
	).
'$ call'((A ; B), Rest) :- !,
	'$ call_disjunction'(A, B, Rest).
'$ call'((A -> B), Rest) :- !,
	'$ call_disjunction'((A -> B), fail, Rest).
'$ call'(\+ A, Rest) :- !,
	'$ call_disjunction'((A -> fail), true, Rest).
'$ call'(!, true) :- !.
'$ call'(op(Precedence, Type, Ops), _) :- !,
	op(Precedence, Type, Ops).
'$ call'(current_op(Precedence, Type, Op), _) :- !,
	current_op(Precedence, Type, Op).
'$ call'(error_data(ErrorNumber, ErrorPhrase, DetailTemplate, Action), _) :- !,
	error_data(ErrorNumber, ErrorPhrase, DetailTemplate, Action).
'$ call'(unknown_predicate_condition(ErrorNumber), _) :- !,
	unknown_predicate_condition(ErrorNumber).
'$ call'(type_failure_condition(ErrorNumber), _) :- !,
	type_failure_condition(ErrorNumber).
'$ call'(file_error_condition(ErrorNumber), _) :- !,
	file_error_condition(ErrorNumber).
'$ call'(consult(Files), _) :- !,
	consult(Files).
'$ call'(reconsult(Files), _) :- !,
	reconsult(Files).
'$ call'([File|Files], _) :- !,
	[File|Files].
'$ call'(ensure_loaded(Files), _) :- !,
	ensure_loaded(Files).
'$ call'(source_file(AbsoluteFile), _) :- !,
	source_file(AbsoluteFile).
'$ call'(source_file(Head, AbsoluteFile), _) :- !,
	source_file(Head, AbsoluteFile).
'$ call'(call(Goal), _) :- !,
	call(Goal).
'$ call'(true, _) :- !,
	true.
'$ call'(otherwise, _) :- !,
	otherwise.
'$ call'(fail, _) :- !,
	fail.
'$ call'(false, _) :- !,
	false.
'$ call'(repeat, _) :- !,
	repeat.
'$ call'(break, _) :- !,
	break.
'$ call'(abort, _) :- !,
	abort.
'$ call'(halt, _) :- !,
	halt.
'$ call'(read(Term), _) :- !,
	read(Term).
'$ call'(read(Stream, Term), _) :- !,
	read(Stream, Term).
'$ call'(write(Term), _) :- !,
	write(Term).
'$ call'(write(Stream, Term), _) :- !,
	write(Stream, Term).
'$ call'(writeq(Term), _) :- !,
	writeq(Term).
'$ call'(writeq(Stream, Term), _) :- !,
	writeq(Stream, Term).
'$ call'(write_canonical(Term), _) :- !,
	write_canonical(Term).
'$ call'(write_canonical(Stream, Term), _) :- !,
	write_canonical(Stream, Term).
'$ call'(print(Term), _) :- !,
	print(Term).
'$ call'(print(Stream, Term), _) :- !,
	print(Stream, Term).
'$ call'(display(Term), _) :- !,
	display(Term).
'$ call'(portray_clause(Clause), _) :- !,
	portray_clause(Clause).
'$ call'(format(Control, Args), _) :- !,
	format(Control, Args).
'$ call'(format(Stream, Control, Args), _) :- !,
	format(Stream, Control, Args).
'$ call'(get0(Char), _) :- !,
	get0(Char).
'$ call'(get0(Stream, Char), _) :- !,
	get0(Stream, Char).
'$ call'(get(Char), _) :- !,
	get(Char).
'$ call'(get(Stream, Char), _) :- !,
	get(Stream, Char).
'$ call'(skip(Number), _) :- !,
	skip(Number).
'$ call'(skip(Stream, Number), _) :- !,
	skip(Stream, Number).
'$ call'(put(Number), _) :- !,
	put(Number).
'$ call'(put(Stream, Number), _) :- !,
	put(Stream, Number).
'$ call'(nl, _) :- !,
	nl.
'$ call'(nl(Stream), _) :- !,
	nl(Stream).
'$ call'(tab(Number), _) :- !,
	tab(Number).
'$ call'(tab(Stream, Number), _) :- !,
	tab(Stream, Number).
'$ call'(prompt(Old, New), _) :- !,
	prompt(Old, New).
'$ call'(open(FileName, Mode, Stream), _) :- !,
	open(FileName, Mode, Stream).
'$ call'(open_null_stream(Stream), _) :- !,
	open_null_stream(Stream).
'$ call'(set_input(Stream), _) :- !,
	set_input(Stream).
'$ call'(set_output(Stream), _) :- !,
	set_output(Stream).
'$ call'(current_input(Stream), _) :- !,
	current_input(Stream).
'$ call'(current_output(Stream), _) :- !,
	current_output(Stream).
'$ call'(flush_output(Stream), _) :- !,
	flush_output(Stream).
'$ call'(close(FileNameOrStream), _) :- !,
	close(FileNameOrStream).
'$ call'(current_stream(AbsoluteFileName, Mode, Stream), _) :- !,
	current_stream(AbsoluteFileName, Mode, Stream).
'$ call'(character_count(Stream, CharacterCount), _) :- !,
	character_count(Stream, CharacterCount).
'$ call'(line_count(Stream, LineCount), _) :- !,
	line_count(Stream, LineCount).
'$ call'(line_position(Stream, LinePosition), _) :- !,
	line_position(Stream, LinePosition).
'$ call'(absolute_file_name(FileName, AbsoluteFileName), _) :- !,
	absolute_file_name(FileName, AbsoluteFileName).
'$ call'(see(FileNameOrStream), _) :- !,
	see(FileNameOrStream).
'$ call'(tell(FileNameOrStream), _) :- !,
	tell(FileNameOrStream).
'$ call'(seeing(FileNameOrStream), _) :- !,
	seeing(FileNameOrStream).
'$ call'(telling(FileNameOrStream), _) :- !,
	telling(FileNameOrStream).
'$ call'(seen, _) :- !,
	seen.
'$ call'(told, _) :- !,
	told.
'$ call'(ttyget0(Char), _) :- !,
	ttyget0(Char).
'$ call'(ttyget(Char), _) :- !,
	ttyget(Char).
'$ call'(ttyskip(Number), _) :- !,
	ttyskip(Number).
'$ call'(ttyput(Number), _) :- !,
	ttyput(Number).
'$ call'(ttynl, _) :- !,
	ttynl.
'$ call'(ttytab(Number), _) :- !,
	ttytab(Number).
'$ call'(ttyflush, _) :- !,
	ttyflush.
'$ call'('$ is'(X, Y), _) :- !,
	'$ is'(X, Y).
'$ call'('$ eq'(X, Y), _) :- !,
	'$ eq'(X, Y).
'$ call'('$ ne'(X, Y), _) :- !,
	'$ ne'(X, Y).
'$ call'('$ lt'(X, Y), _) :- !,
	'$ lt'(X, Y).
'$ call'('$ ge'(X, Y), _) :- !,
	'$ ge'(X, Y).
'$ call'('$ gt'(X, Y), _) :- !,
	'$ gt'(X, Y).
'$ call'('$ le'(X, Y), _) :- !,
	'$ le'(X, Y).
'$ call'('$ neg'(Y, X), _) :- !,
	'$ neg'(Y, X).
'$ call'('$ add'(Y, Z, X), _) :- !,
	'$ add'(Y, Z, X).
'$ call'('$ sub'(Y, Z, X), _) :- !,
	'$ sub'(Y, Z, X).
'$ call'('$ mul'(Y, Z, X), _) :- !,
	'$ mul'(Y, Z, X).
'$ call'('$ div'(Y, Z, X), _) :- !,
	'$ div'(Y, Z, X).
'$ call'('$ quo'(Y, Z, X), _) :- !,
	'$ quo'(Y, Z, X).
'$ call'('$ rem'(Y, Z, X), _) :- !,
	'$ rem'(Y, Z, X).
'$ call'('$ int'(Y, X), _) :- !,
	'$ int'(Y, X).
'$ call'('$ flt'(Y, X), _) :- !,
	'$ flt'(Y, X).
'$ call'('$ not'(Y, X), _) :- !,
	'$ not'(Y, X).
'$ call'('$ and'(Y, Z, X), _) :- !,
	'$ and'(Y, Z, X).
'$ call'('$ or'(Y, Z, X), _) :- !,
	'$ or'(Y, Z, X).
'$ call'('$ sll'(Y, Z, X), _) :- !,
	'$ sll'(Y, Z, X).
'$ call'('$ sra'(Y, Z, X), _) :- !,
	'$ sra'(Y, Z, X).
'$ call'(var(Term), _) :- !,
	var(Term).
'$ call'(nonvar(Term), _) :- !,
	nonvar(Term).
'$ call'(atom(Term), _) :- !,
	atom(Term).
'$ call'(atomic(Term), _) :- !,
	atomic(Term).
'$ call'(compound(Term), _) :- !,
	compound(Term).
'$ call'(cons(Term), _) :- !,
	cons(Term).
'$ call'(denumerable(Term), _) :- !,
	denumerable(Term).
'$ call'(float(Term), _) :- !,
	float(Term).
'$ call'(ground(Term), _) :- !,
	ground(Term).
'$ call'(integer(Term), _) :- !,
	integer(Term).
'$ call'(list(Term), _) :- !,
	list(Term).
'$ call'(negative(Term), _) :- !,
	negative(Term).
'$ call'(nil(Term), _) :- !,
	nil(Term).
'$ call'(nonnegative(Term), _) :- !,
	nonnegative(Term).
'$ call'(number(Term), _) :- !,
	number(Term).
'$ call'(simple(Term), _) :- !,
	simple(Term).
'$ call'(structure(Term), _) :- !,
	structure(Term).
'$ call'(is_list(Term), _) :- !,
	is_list(Term).
'$ call'(is_partial_list(Term), _) :- !,
	is_partial_list(Term).
'$ call'(is_proper_list(Term), _) :- !,
	is_proper_list(Term).
'$ call'(Term1 = Term2, _) :- !,
	Term1 = Term2.
'$ call'(functor(Term, Symbol, Arity), _) :- !,
	functor(Term, Symbol, Arity).
'$ call'(arg(Number, Term, Arg), _) :- !,
	arg(Number, Term, Arg).
'$ call'(setarg(Number, Term, Arg), _) :- !,
	setarg(Number, Term, Arg).
'$ call'(steparg(Number, Term, Arg), _) :- !,
	steparg(Number, Term, Arg).
'$ call'(step, _) :- !,
	step.
'$ call'(Term =.. List, _) :- !,
	Term =.. List.
'$ call'(length(List, Length), _) :- !,
	length(List, Length).
'$ call'(atom_chars(Atom, Chars), _) :- !,
	atom_chars(Atom, Chars).
'$ call'(number_chars(Number, Chars), _) :- !,
	number_chars(Number, Chars).
'$ call'(name(Constant, Chars), _) :- !,
	name(Constant, Chars).
'$ call'(numbervars(Term, FirstVar, LastVar), _) :- !,
	numbervars(Term, FirstVar, LastVar).
'$ call'(copy_term(Term, Copy), _) :- !,
	copy_term(Term, Copy).
'$ call'(Term1 == Term2, _) :- !,
	Term1 == Term2.
'$ call'(Term1 \== Term2, _) :- !,
	Term1 \== Term2.
'$ call'(Term1 @< Term2, _) :- !,
	Term1 @< Term2.
'$ call'(Term1 @>= Term2, _) :- !,
	Term1 @>= Term2.
'$ call'(Term1 @> Term2, _) :- !,
	Term1 @> Term2.
'$ call'(Term1 @=< Term2, _) :- !,
	Term1 @=< Term2.
'$ call'(compare(Relation, Term1, Term2), _) :- !,
	compare(Relation, Term1, Term2).
'$ call'(sort(List, Sorted), _) :- !,
	sort(List, Sorted).
'$ call'(msort(List, Sorted), _) :- !,
	msort(List, Sorted).
'$ call'(keysort(List, Sorted), _) :- !,
	keysort(List, Sorted).
'$ call'(current_atom(Atom), _) :- !,
	current_atom(Atom).
'$ call'(current_predicate(Symbol, Head), _) :- !,
	current_predicate(Symbol, Head).
'$ call'(predicate_property(Head, Property), _) :- !,
	predicate_property(Head, Property).
'$ call'(listing, _) :- !,
	listing.
'$ call'(listing(Predicates), _) :- !,
	listing(Predicates).
'$ call'(prolog_flag(Flag, Old, New), _) :- !,
	prolog_flag(Flag, Old, New).
'$ call'(prolog_flag(Flag, Value), _) :- !,
	prolog_flag(Flag, Value).
'$ call'(unknown(Old, New), _) :- !,
	unknown(Old, New).
'$ call'(fileerrors, _) :- !,
	fileerrors.
'$ call'(nofileerrors, _) :- !,
	nofileerrors.
'$ call'(erase(Ref), _) :- !,
	erase(Ref).
'$ call'(instance(Ref, Instance), _) :- !,
	instance(Ref, Instance).
'$ call'(assert(Clause), _) :- !,
	assert(Clause).
'$ call'(assert(Clause, Ref), _) :- !,
	assert(Clause, Ref).
'$ call'(asserta(Clause), _) :- !,
	asserta(Clause).
'$ call'(asserta(Clause, Ref), _) :- !,
	asserta(Clause, Ref).
'$ call'(assertz(Clause), _) :- !,
	assertz(Clause).
'$ call'(assertz(Clause, Ref), _) :- !,
	assertz(Clause, Ref).
'$ call'(clause(Head, Body), _) :- !,
	clause(Head, Body).
'$ call'(clause(Head, Body, Ref), _) :- !,
	clause(Head, Body, Ref).
'$ call'(retract(Clause), _) :- !,
	retract(Clause).
'$ call'(retractall(Head), _) :- !,
	retractall(Head).
'$ call'(abolish(Predicates), _) :- !,
	abolish(Predicates).
'$ call'(abolish(Symbol, Arity), _) :- !,
	abolish(Symbol, Arity).
'$ call'(recorda(Key, Term, Ref), _) :- !,
	recorda(Key, Term, Ref).
'$ call'(recordz(Key, Term, Ref), _) :- !,
	recordz(Key, Term, Ref).
'$ call'(recorded(Key, Term, Ref), _) :- !,
	recorded(Key, Term, Ref).
'$ call'(current_key(KeyName, KeyTerm), _) :- !,
	current_key(KeyName, KeyTerm).
'$ call'(setof(Template, Generator, Set), _) :- !,
	setof(Template, Generator, Set).
'$ call'(bagof(Template, Generator, Set), _) :- !,
	bagof(Template, Generator, Set).
'$ call'(findall(Template, Generator, List), _) :- !,
	findall(Template, Generator, List).
'$ call'(_^Goal, _) :- !,
	call(Goal).
'$ call'(expand_term(Term, Term1), _) :- !,
	expand_term(Term, Term1).
'$ call'(phrase(Form, List), _) :- !,
	phrase(Form, List).
'$ call'(phrase(Form, List, Rest), _) :- !,
	phrase(Form, List, Rest).
'$ call'('C'(S0, X, S1), _) :- !,
	S0 = [X|S1].
'$ call'(unix(Specifier), _) :- !,
	unix(Specifier).
'$ call'(garbage_collect, _) :- !,
	garbage_collect.
'$ call'(Goal, _) :-
	'$ predicate_property 1 *2'(Goal, Property),
	( Property == (dynamic), !,
	  '$ call_dynamic'(Goal)
	; Property == compiled, !,
	  '$ call_compiled'(Goal)
#if NOFOREIGN
#else
	; Property == foreign, !,
	  '$ call_foreign'(Goal)
#endif
	).
'$ call'(Goal, _) :-
	'$ functor 1 *2 *3'(Goal, Symbol, Arity),
	'$ handle_error'(0, Symbol/Arity, call(Goal)).

:- mode('$ call_disjunction'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(deref(A),deref(B),deref(C)),n).
'$ call_disjunction'((A -> B), _, Rest) :-
	'$ call'(A, Rest0), !,
	( nonvar(Rest0) ->
	    Rest = (Rest0 -> B)
	; '$ call'(B, Rest)
	).
'$ call_disjunction'((_ -> _), C, Rest) :- !,
	'$ call'(C, Rest).
'$ call_disjunction'(A, _, Rest) :-
	'$ call'(A, Rest).
'$ call_disjunction'(_, B, Rest) :-
	'$ call'(B, Rest).

:- mode('$ call_dynamic'(A),deref(A),(atom(A);structure(A)),true,n).
'$ call_dynamic'(Goal) :-
	'# clause 1 *2 *3'(Goal, Body, _),
	'$ call'(Body, Rest),
	( nonvar(Rest), !,
	  call(Rest)
	; true
	).

:- mode('$ call_compiled'(A),deref(A),(atom(A);compound(A)),true,n).
'$ call_compiled'(Goal) :-
	atom(Goal),
	'# get_atom_block'(Goal, AtomBlock),
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       Databases),
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
				    Databases,
				    Code),
	'# call_compiled'(Code).
'$ call_compiled'(Goal) :-
	structure(Goal),
	'# get_structure_functor'(Goal, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
				    Databases,
				    Code),
	'# call_compiled'(Code, Goal).
'$ call_compiled'(Goal) :-
	cons(Goal),
	'# make_functor'(., 2, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
				    Databases,
				    Code),
	'# call_compiled'(Code, Goal).



% repeat/0

repeat :-
    '# repeat'.



/*
 * This code for break/0 and '$ top_level'/0 derives from code for a DEC-10
 * Prolog compatible top level by Richard A. O'Keefe.
 */

% break/0

break :-
	( '# recorded 1 *2 *3'('$ break_level', I0, _) -> true ; I0 = 0 ),
	I is I0+1,
	'$ record 1 *3'(a, '$ break_level', I, RefId),
	'$ break'(I),
	'$ erase 1'(RefId).

:- mode('$ break'(A),deref(A),nonnegative(A),true,n).
'$ break'(Level) :-
	'# repeat',
	    ( '$ at_end_of_file'(user_input) ->
		'$ handle_error'(685, [], break)
	    ; '$ current_input *1'(Input),
	      '$ set_input 1'(user_input),
	      '$ display_break_prompt'(Level),
	      '$ read'('| ?- ', '     ', Raw, Vars),
	      '$ set_input 1'(Input)
	    ),
	    ( '$ prolog_flag 1'(arithmetic_expansion, on) ->
		'$ expand_arithmetic_1'(Raw, Term)
	    ; Term = Raw
	    ),
	    '$ break'(Term, Vars),
	    Term == end_of_file,
	!,
	ttynl.

:- mode('$ display_break_prompt'(A),deref(A),nonnegative(A),true,n).
'$ display_break_prompt'(Level) :-
	Level =:= 0,
	display('| ?- ').
'$ display_break_prompt'(Level) :-
	Level =\= 0,
	format(user_output, '[~d]~n~a', [Level, '| ?- ']).

:- mode('$ break'(A,B),true,list(B),true,n).
'$ break'(Term, _) :-
	var(Term), !,
	'$ handle_error'(500, [], break).
'$ break'((:- Command), _) :- !,
	( call(Command) -> true
	; '$ handle_error'(400, [(:- Command)], break)
	).
'$ break'((?- Query), []) :- !,
	(  call(Query),
	   format(user_output, '~nyes', [])
	;  format(user_output, '~nno~n', [])
	), !.
'$ break'((?- Query), Vars) :- !,
	(  call(Query),
	   '$ display_solution'(Vars, Vars)
	;  format(user_output, '~nno~n', [])
	), !.
'$ break'(end_of_file, _) :- !.
'$ break'(Query, []) :- !,
	(  call(Query),
	   format(user_output, '~nyes~n', [])
	;  format(user_output, '~nno~n', [])
	), !.
'$ break'(Query, Vars) :-
	(  call(Query),
	   '$ display_solution'(Vars, Vars)
	;  format(user_output, '~nno~n', [])
	), !.

:- mode('$ display_solution'(A),true,list(A),true,n).
'$ display_solution'([Atom=Var], QueryVars) :- !,
	format(user_output, '~n~a = ~q ', [Atom, Var]),
	( '$ at_end_of_file'(user_input) ->
	    '$ handle_error'(685, [], break)
	; '$ current_input *1'(Input),
	  '$ set_input 1'(user_input),
	  '# repeat',
	      '@ get0'(Char),
	      ( Char =:= 10
	      ; Char >= 0'!,
	        Char =< 0'~,
		( '# repeat',
		      '@ get0'(X),
		      ( X =:= 10
		      ; X =:= -1,
			'$ at_end_of_file'(user_input),
			'$ handle_error'(685, [], break)
		      )
		  -> true
		),
		( Char =:= 0';
		; display('action (; for more choices, otherwise <return>): '),
		  fail
		)
	      ; Char =:= -1,
		'$ at_end_of_file'(user_input),
		'$ handle_error'(685, [], break)
	      ),
	  !,
	  '$ set_input 1'(Input)
	),
	Char =:= 10,
	ttynl.
'$ display_solution'([Atom=Var|Vars], QueryVars) :-
	format(user_output, '~n~a = ~q,', [Atom, Var]),
	'$ display_solution'(Vars, QueryVars).



'$ top_level' :-
	'# repeat',
	    '@ get_choice_point'(TopLevelChoicePoint),
	    '# set_top_level_choice_point'(TopLevelChoicePoint),
	    '$ set_input 1'(user_input),
	    '$ set_output 1'(user_output),
	    '$ break'(0),
	!.



% abort/0

abort :-
	'@ abort'.

'$ reset' :-
	( '# recorded 1 *2 *3'('$ break_level', _, RefId),
	  '$ erase 1'(RefId),
	  fail
	; '# recorded 1 *2 *3'('$ reconsult_level', _, RefId),
	  '$ erase 1'(RefId),
	  fail
	; '# recorded 1 *2 *3'('$ reconsult_open', _, RefId),
	  '$ erase 1'(RefId),
	  fail
	; true
	).



% halt/0

halt :-
	'@ halt'.
