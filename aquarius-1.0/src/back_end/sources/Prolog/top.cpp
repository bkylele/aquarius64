/*
 * back_end/sources/Prolog/back_end.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"
#include "back_end.h"

:- prolog_flag(character_escapes, _, on).

back_end :-
	% Disable input prompting
	prompt(_, ''),
	% Process the command line arguments
	process_command_line_arguments,
	o(Output_Stream),
	set_output(Output_Stream),
	% Get the first line of input
	i(Input_Stream),
	set_input(Input_Stream),
	read( First ),
	% Process the input file
	back_end( First, _Chain0, Chain, FirstProcedure ),
	% Save the chain information (if any)
	( nonvar(Chain) ->
	    ( library ->
	 	output_chain(Chain)
	    ;
		encode_chain(Chain, FirstProcedure)
	    )
	;
	    true
	),
	close(Input_Stream),
	close(Output_Stream),
	xi(Chain_Input), close(Chain_Input),
	xo(Chain_Output), close(Chain_Output).
back_end :-
	fatal('unrecoverable failure in back-end').

%%wso(X) :- telling(Y),tell(user_output),write(X),nl,tell(Y).

back_end( end_of_file, Chain, Chain, _FirstProcedure ) :- !.
back_end( FirstLine, Chain0, Chain, FirstProcedure ) :-
	% Read the input and convert it to intermediate form (if needed)
	( intermediate_input ->
	    input_code(FirstLine, I3_items, LastLine)
	;    
	    input_code(FirstLine, B_items, LastLine),
	    % Translate BAM code to naive target code
%%	    wso(' # b_to_i1'),
	    b_to_i1(B_items, I1_items),
	    % perform some simple optimizations and assign temporary registers
%%	    wso(' # i1_to_i2'),
	    i1_to_i2(I1_items, I2_items),
	    % peephole optimize move/load/store instructions
%%	    wso(' # i2_to_i3'),
	    i2_to_i3(I2_items, I3_items)
	),
	% Convert to output form and generate output
	( intermediate_output ->
	    output_intermediate(I3_items),
	    Chain1 = Chain0
	;
	    % Initialize the chain information
	    ( var(Chain0) ->
#ifdef CHAIN_FILE
		( library ->
		    input_chain(Chain0)
		;
		    chain(Chain0)
		)
#else
		input_chain(Chain0)
#endif
	    ;
		true
	    ),
	    % perform macro expansion and normalize operands
%%	    wso(' # i3_to_i4'),
	    i3_to_i4(I3_items, I4_items, Chain0, Chain1, FirstProcedure),
	    % peephole optimize arithmetics, branches, and numeric labels
%%	    wso(' # i4_to_i5'),
	    i4_to_i5(I4_items, I5_items),
	    % general peephole optimization
	    i5_to_i6(I5_items, I6_items),
	    % Output the assembly code
	    output_assembly(I6_items)
	),
	% Make sure we don't leave any garbage.
	!,
	% And process the rest of the input
	back_end( LastLine, Chain1, Chain, FirstProcedure ).


% Command line processing

process_command_line_arguments :-
	nofileerrors,
	unix(argv(Argv)),
	process_command_line_arguments(Argv).

process_command_line_arguments([]).
process_command_line_arguments(['-i', File|Rest]) :- !,
	( open(File, read, New) ->
	    retract(i(Old)),
	    close(Old),
	    assert(i(New))
	; fatal('cannot read file', File)
	),
	process_command_line_arguments(Rest).
#if VERSION_bud
process_command_line_arguments(['-debug'|Rest]) :- !,
	trace,
	process_command_line_arguments(Rest).
#endif
process_command_line_arguments(['-o', File|Rest]) :- !,
	( open(File, write, New) ->
	    retract(o(Old)),
	    close(Old),
	    assert(o(New))
	; fatal('cannot write file', File)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-xi', File|Rest]) :- !,
	( open(File, read, New) ->
	    retract(xi(Old)),
	    close(Old),
	    assert(xi(New))
	; fatal('cannot read file', File)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-xo', File|Rest]) :- !,
	( open(File, write, New) ->
	    retract(xo(Old)),
	    close(Old),
	    assert(xo(New))
	; fatal('cannot write file', File)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-library'|Rest]) :- !,
	( library ->
	    true
	; assert(library)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-program'|Rest]) :- !,
	retractall(library),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-intermediate_output'|Rest]) :- !,
	( intermediate_output ->
	    true
	; assert(intermediate_output)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-assembly_output'|Rest]) :- !,
	retractall(intermediate_output),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-dbx'|Rest]) :- !,
	( dbx ->
	    true
	; assert(dbx)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-nodbx'|Rest]) :- !,
	retractall(dbx),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-verbose'|Rest]) :- !,
	( verbose ->
	    true
	; assert(verbose)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-noverbose'|Rest]) :- !,
	retractall(verbose),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-trace'|Rest]) :- !,
	( etrace ->
	    true
	; assert(etrace)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-notrace'|Rest]) :- !,
	retractall(etrace),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-intermediate_input'|Rest]) :- !,
	( intermediate_input ->
	    true
	; assert(intermediate_input)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-bam_input'|Rest]) :- !,
	retractall(intermediate_input),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-noexpand'|Rest]) :- !,
	( noexpand ->
	    true
	; assert(noexpand)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-expand'|Rest]) :- !,
	retractall(noexpand),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-nopeep'|Rest]) :- !,
	retractall(peep),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-peep'|Rest]) :- !,
	( peep ->
	    true
	; assert(peep)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-noprofile'|Rest]) :- !,
	retractall(profile),
	process_command_line_arguments(Rest).
process_command_line_arguments(['-profile'|Rest]) :- !,
	( profile ->
	    true
	; assert(profile)
	),
	process_command_line_arguments(Rest).
process_command_line_arguments([Arg|Rest]) :-
	error('invalid argument', Arg),
	process_command_line_arguments(Rest).


% Chain = AC+ST+IL
% AC is atom count
% ST is symbol table
% IL is initializer list

#ifdef CHAIN_FILE
#include CHAIN_FILE
#endif

input_chain( AC+ST+IL ) :-
	xi(Stream),
	set_input(Stream),
	read( Atom_Count_Line ),
	( Atom_Count_Line = end_of_file ->
	    symbol_table([], 0, (0, _), ST),
	    AC=1
	    % Leave IL unbound
	; Atom_Count_Line = chain_ac(AC) ->
	    functor( ST, tree_32, 32 ),
	    read(Line),
	    input_chain( Line, ST, IL )
	; fatal( 'invalid chain file', Atom_Count_Line )
	).

input_chain( chain_st(I,J,STE), ST, IL ) :-
	arg( I, ST, STI ),
	functor( STI, tree_32, 32 ),
	arg( J, STI, STE ),
	read( Line ),
	input_chain( Line, ST, IL ).
input_chain( chain_il(IL), _, IL ).

output_chain( AC+ST+IL ) :-
	xo( Stream ),
	set_output( Stream ),
	format( "~q.\n", chain_ac(AC) ),
	output_chain( 1, ST ),
	numbervars(IL, 0, _),
	format( "~q.\n", chain_il(IL) ).

output_chain( 33, _ ) :- !.
output_chain( I, ST ) :-
	arg( I, ST, STE ),
	(
	    var(STE)
	;
	    output_chain( 1, I, STE )
	),
	I1 is I + 1,
	output_chain( I1, ST ).

output_chain( 33, _, _ ) :- !.
output_chain( J, I, ST ) :-
	arg( J, ST, STE ),
	(
	    var(STE)
	;
	    numbervars(STE, 0, _),
	    format( "~q.\n", chain_st(I,J,STE) )
	),
	J1 is J + 1,
	output_chain( J1, I, ST ).


% BAM (.b) or intermediate 3 (.i) input

input_code(First, Items, Last) :-
	i(Stream),
	set_input(Stream),
	input_code(First, 1, Last, Items, []).

% If we change languages, stop reading and setup flag for next time
input_code((:-intermediate_input), Count, Last) --> !,
	( {intermediate_input} ->
	    {read(Item1)},
	    input_code(Item1, Count, Last)
	;
	    {assert(intermediate_input)},
	    {read(Last)}
	).
input_code((:-bam_input), Count, Last) --> !,
	( {\+intermediate_input} ->
	    {read(Item1)},
	    input_code(Item1, Count, Last)
	;
	    {retractall(intermediate_input)},
	    {read(Last)}
	).
input_code(end_of_file, _, end_of_file) --> !.
input_code(procedure(P), Count, procedure(P)) -->
	{Count > MAX_BE_INPUT}, !.
input_code(Item, Count, Last) -->
	[Item],
	{Count1 is Count + 1},
	{read(Item1)},
	input_code(Item1, Count1, Last).


% utility predicates

member(X, [X|_]) :- !.
member(X, [_|Xs]) :-
	member(X, Xs).

specified_member(_, []) :- !,
	fail.
specified_member(X, [X|_]) :- !.
specified_member(X, [_|Xs]) :-
	member(X, Xs).

insert_element(Xs, X, [X|Xs]).

search_element([X|_], X) :- !.
search_element([_|Xs], X) :-
	search_element(Xs, X).

remove_element([X|Ys], X, Ys) :- !.
remove_element([Y|Ys0], X, [Y|Ys]) :-
	remove_element(Ys0, X, Ys).

delete(_, [], _) :- !.
delete(X, [X|Xs], Xs) :- !.
delete(X, [Y|Ys0], [Y|Ys]) :-
        delete(X, Ys0, Ys).

nonnegative(X) :-
	integer(X), X >= 0.

positive(X) :-
	integer(X), X > 0.

error(Type, Term) :-
	current_output(Stream),
	set_output(user_error),
	format("[ERROR: ~a: ~q]\n", [Type, Term]),
	set_output(Stream).

fatal(Type) :-
	set_output(user_error),
	format("[FATAL: ~a]\n", Type),
	halt.

fatal(Type, Term) :-
	set_output(user_error),
	format("[FATAL: ~a: ~q]\n", [Type, Term]),
	halt.
