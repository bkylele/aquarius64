/*
 * library/sources/Prolog/errors.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

:- mode('$ handle_error'(A,B,C),(deref(A),deref(B)),(nonnegative(A),nonvar(B)),
	true,n).
'$ handle_error'(ErrorNumber, Blanks, Goal) :-
	'$ current_predicate *1 2'(_, handle_error(_, _, _)), !,
	call(handle_error(ErrorNumber, Blanks, Goal)).
'$ handle_error'(ErrorNumber, _, _) :-
	unknown_predicate_condition(ErrorNumber),
	'$ prolog_flag 1'(unknown_predicate, fail), !,
	fail.
'$ handle_error'(ErrorNumber, _, _) :-
	type_failure_condition(ErrorNumber),
	'$ prolog_flag 1'(type_failure, fail), !,
	fail.
'$ handle_error'(ErrorNumber, _, _) :-
	file_error_condition(ErrorNumber),
	'$ prolog_flag 1'(file_error, fail), !,
	fail.
'$ handle_error'(ErrorNumber, Blanks, Goal) :-
	'$ error_data'(ErrorNumber, ErrorPhrase, DetailTemplate, Action),
	'$ current_output *1'(Output),
	'$ set_output 1'(user_error),
	'$ format'("~N[~a: ", [ErrorPhrase], _),
	'$ format 1'(DetailTemplate, Blanks, _),
	'$ format'(":~n ~q]~n", [Goal], _),
	'$ set_output 1'(Output),
	call(Action).



% error_data/4

:- entry(error_data(A,B,C,D),(deref(A),deref(B),deref(C),deref(D)),true,
	 (nonnegative(A),atom(B),cons(C),ground(C),atom(D)),n).
error_data(ErrorNumber, ErrorPhrase, DetailTemplate, Action) :-
	'$ error_data'(ErrorNumber, X, Y, Z),
	ErrorPhrase = X,
	DetailTemplate = Y,
	Action = Z.


:- mode('$ error_data'(A,B,C,D),(deref(A),uninit(B),uninit(C),uninit(D)),true,
	(nonnegative(A),atom(B),deref(B),cons(C),ground(C),rderef(C),atom(D),
	deref(D)),n).

% unknown predicate failure
'$ error_data'(0, 'WARNING', "~q is unknown", fail).

% type failures
'$ error_data'(100, 'WARNING', "~q is not an integer", fail).
'$ error_data'(105, 'WARNING', "~q does not evaluate to an integer", fail).
'$ error_data'(110, 'WARNING', "~q is not a nonnegative integer", fail).
'$ error_data'(120, 'WARNING', "~q is not a positive integer", fail).
'$ error_data'(130, 'WARNING', "~q is not an ASCII character code", fail).
'$ error_data'(135, 'WARNING', 
	       "~q does not evaluate to an ASCII character code", fail).
'$ error_data'(140, 'WARNING', "~q is not a float", fail).
'$ error_data'(150, 'WARNING', "~q is not a number", fail).
'$ error_data'(155, 'WARNING', "~q does not evaluate to a number", fail).
'$ error_data'(160, 'WARNING', "~q is not an atom", fail).
'$ error_data'(165, 'WARNING', "~q is not an atomic term", fail).
'$ error_data'(175, 'WARNING', "~q is not a list", fail).
'$ error_data'(180, 'WARNING', "~q is not a nonempty list", fail).
'$ error_data'(185, 'WARNING', "~q is not a proper list", fail).
'$ error_data'(190, 'WARNING', "~q is not a list of ASCII character codes",
	       fail).
'$ error_data'(195, 'WARNING',
	       "~q is not a proper list of ASCII character codes", fail).
'$ error_data'(200, 'WARNING', "~q is a number", fail).
'$ error_data'(210, 'WARNING', "~q is not <, > or =", fail).
'$ error_data'(220, 'WARNING', "~q is not a proper list of Key-Value elements",
	       fail).
'$ error_data'(230, 'WARNING', "~q is not a legal goal", fail).
'$ error_data'(240, 'WARNING', "~q is not a legal clause head", fail).
'$ error_data'(250, 'WARNING', "~q is not a legal predicate specifier", fail).
'$ error_data'(260, 'WARNING', "~q is not an integer, atom or compound term",
	       fail).
'$ error_data'(270, 'WARNING', "~q is not a legal database reference", fail).
'$ error_data'(280, 'WARNING',
	       "~q is not built_in, dynamic, interpreted or compiled", fail).
'$ error_data'(290, 'WARNING', "~q is not an integer between 0 and 1200",
	       fail).
'$ error_data'(295, 'WARNING', "~q is not an integer between 1 and 1200",
	       fail).
'$ error_data'(300, 'WARNING', "~q is not fx, fy, xfx, xfy, yfx, xf or yf",
	       fail).
'$ error_data'(310, 'WARNING', "~s~*c is not a legal control option", fail).
'$ error_data'(315, 'WARNING', "~d is not between 2 and 36", fail).
'$ error_data'(320, 'WARNING', "too few arguments for control", fail).
'$ error_data'(325, 'WARNING', "too many arguments for control", fail).
'$ error_data'(330, 'WARNING', "~q is not a legal flag", fail).
'$ error_data'(335, 'WARNING', "~q is not a legal value for the ~a flag",
	       fail).
'$ error_data'(340, 'WARNING', "~q is not a legal file name", fail).
'$ error_data'(345, 'WARNING', "~q is not a legal absolute file name", fail).
'$ error_data'(350, 'WARNING', "~q is not a known library", fail).
'$ error_data'(360, 'WARNING', "~q is not a legal stream object", fail).
'$ error_data'(370, 'WARNING', "~q is not a legal file name or stream object",
	       fail).
'$ error_data'(380, 'WARNING', "~q is not read, write or append", fail).
'$ error_data'(390, 'WARNING', 
	       "~q is not the name of a file opened by see/1 or tell/1", true).
'$ error_data'(400, 'WARNING', "~q fails", fail).
'$ error_data'(410, 'WARNING', "~q is not a legal specifier", fail).

% instantiation fault
'$ error_data'(500, 'FAULT', "insufficient instantiation", abort).

% representation fault
'$ error_data'(510, 'FAULT', "arity ~d exceeds 255", abort).

% I/O errors
'$ error_data'(600, 'ERROR', "cannot open ~a", abort).
'$ error_data'(610, 'ERROR', "cannot find ~a", abort).
'$ error_data'(620, 'ERROR', "cannot read ~a", abort).
'$ error_data'(630, 'ERROR', "cannot write ~a", abort).
'$ error_data'(650, 'ERROR', "~q is not a current stream", abort).
'$ error_data'(660, 'ERROR', "~q is not a current input stream", abort).
'$ error_data'(670, 'ERROR', "~q is not a current output stream", abort).
'$ error_data'(680, 'ERROR', "cannot read past end of file", abort).
'$ error_data'(685, 'ERROR', "cannot read past end of file", halt).
'$ error_data'(690, 'ERROR', "cannot change directory to ~a", abort).
'$ error_data'(695, 'ERROR', "cannot expand ~a", abort).

% system restriction violations
'$ error_data'(700, 'ERROR', "~q is ~a", abort).



% unknown_predicate_condition/1

:- entry(unknown_predicate_condition(A),deref(A),true,nonnegative(A),n).
unknown_predicate_condition(0).



% type_failure_condition/1

:- entry(type_failure_condition(A),deref(A),true,nonnegative(A),n).
type_failure_condition(100).
type_failure_condition(105).
type_failure_condition(110).
type_failure_condition(120).
type_failure_condition(130).
type_failure_condition(135).
type_failure_condition(140).
type_failure_condition(150).
type_failure_condition(155).
type_failure_condition(160).
type_failure_condition(165).
type_failure_condition(175).
type_failure_condition(180).
type_failure_condition(185).
type_failure_condition(190).
type_failure_condition(195).
type_failure_condition(200).
type_failure_condition(210).
type_failure_condition(220).
type_failure_condition(230).
type_failure_condition(240).
type_failure_condition(250).
type_failure_condition(260).
type_failure_condition(270).
type_failure_condition(280).
type_failure_condition(290).
type_failure_condition(295).
type_failure_condition(300).
type_failure_condition(310).
type_failure_condition(315).
type_failure_condition(320).
type_failure_condition(330).
type_failure_condition(335).
type_failure_condition(340).
type_failure_condition(345).
type_failure_condition(350).
type_failure_condition(360).
type_failure_condition(370).
type_failure_condition(380).
type_failure_condition(390).
type_failure_condition(400).
type_failure_condition(410).



% file_error_condition/1

:- entry(file_error_condition(A),deref(A),true,nonnegative(A),n).
file_error_condition(600).
file_error_condition(610).
file_error_condition(620).
file_error_condition(630).
