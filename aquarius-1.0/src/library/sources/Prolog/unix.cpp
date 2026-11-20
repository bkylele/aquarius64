/*
 * library/sources/Prolog/unix.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

% unix/1

:- entry(unix(A),deref(A),true,true,n).
unix(Specifier) :-
#if NOFOREIGN
	write('*** unix access unavailable ***'), nl,
	abort.
#else
	var(Specifier), !,
	'$ handle_error'(500, [], unix(Specifier)).
unix(argv(Args)) :- !,
	( is_list(Args) ->
	    '$ call_foreign'('! prolog_arg_names'(Names)),
	    '$ names_to_args'(Names, Args)
	; '$ handle_error'(175, [Args], unix(argv(Args)))
	).
unix(cd) :- !,
	( '$ call_foreign'('! change_directory'(~, yes)) ->
	    true
	; '$ handle_error'(690, ~, unix(cd))
	).
unix(cd(Directory)) :- !,
	( nonvar(Directory) ->
	    ( atom(Directory) ->
		( '$ call_foreign'('! change_directory'(Directory, yes)) ->
		    true
		; '$ handle_error'(690, Directory, unix(cd(Directory)))
		)
	    ; '$ handle_error'(160, [Directory], unix(cd(Directory)))
	    )
	; '$ handle_error'(500, [], unix(cd(Directory)))
	).
unix(shell) :- !,
	'$ call_foreign'('! execute_shell_command'('', yes)).
unix(shell(Command)) :- !,
	( nonvar(Command) ->
	    ( atom(Command) ->
		'$ call_foreign'('! execute_shell_command'(Command, yes))
	    ; '$ handle_error'(160, [Command], unix(shell(Command)))
	    )
	; '$ handle_error'(500, [], unix(shell(Command)))
	).
unix(system(Command)) :- !,
	( nonvar(Command) ->
	    ( atom(Command) ->
		'$ call_foreign'('! execute_sh_command'(Command, yes))
	    ; '$ handle_error'(160, [Command], unix(system(Command)))
	    )
	; '$ handle_error'(500, [], unix(system(Command)))
	).
unix(Specifier) :-
	'$ handle_error'(410, [Specifier], unix(Specifier)).

:- mode('$ names_to_args'(A,B),deref(B),(list(A),ground(A),rderef(A)),true,n).
'$ names_to_args'([], []).
'$ names_to_args'([Name|Names], [Arg|Args]) :-
	'$ name *1 2'(X, Name), Arg = X,
	'$ names_to_args'(Names, Args).
#endif
