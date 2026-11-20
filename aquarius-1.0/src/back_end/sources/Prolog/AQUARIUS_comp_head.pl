/*
 * back_end/sources/Prolog/AQUARIUS_comp_head.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

:- option(analyze).
:- option(float).
:- notoption(comment).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Don't complain about output format from listing/0.
%:- no_style_check(single_var).
:- prolog_flag(character_escapes, _, on).

% Entry points for correct dataflow analysis:
:- entry((save_registers(A):-var(A))).
:- entry((call(A,B,C):-var(C))).
:- entry((restore_registers(A):-var(A))).

% Operator declarations:

% The dynamic predicates: (needed for Quintus only)
:- dynamic i/1, o/1, xi/1, xo/1, library/0, intermediate_output/0, dbx/0,
	   verbose/0, intermediate_input/0, noexpand/0, peep/0, profile/0,
	   macro/2, etrace/0.

% Top level loop: (must be first predicate for Aquarius)
main :- back_end, halt.
main :- write( 'Unrecoverable error occurred in the back-end' ), nl, halt.

i(user_input).   % default code input is standard input	
o(user_output).  % default code output is standard output
xi(user_input).  % default chain input is standard input
xo(user_output). % default chain output is standard output

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Define Prolog Implementation-dependent predicates

append([], L, L).
append([H|L1], L2, [H|L3]) :- append(L1, L2, L3).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
