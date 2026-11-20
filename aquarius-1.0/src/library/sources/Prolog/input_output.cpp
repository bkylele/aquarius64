/*
 * library/sources/Prolog/input_output.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */


#include "config.h"

/*
 * This code for read/1 derives from code for this predicate by David H. D.
 * Warren as modified by Richard A. O'Keefe and Alan Mycroft.
 */

% read/1, read/2

:- entry(read(A),deref(A),true,true,n).
read(Term) :-
	'$ current_input *1'(Stream),
	'$ read_1'(Stream, Term, read(Term)).

:- entry(read(A,B),(deref(A),deref(B)),true,true,n).
read(Stream, Term) :-
	'$ current_input *1'(Input),
	Goal = read(Stream, Term),
	'$ set_input'(Stream, Goal),
	'$ read_1'(Stream, Term, Goal),
	'$ set_input 1'(Input).

:- mode('$ read_1'(A,B,C),deref(A),ground(A),true,n).
'$ read_1'(Stream, Term, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    '$ prompt'(Prompt),
	    ( LinePosition =:= 0 ->
		display(Prompt)
	    ; true
	    ),
	    '$ read'(Prompt, Prompt, X, _), Term = X
	; '$ read'(_, _, X, _), Term = X
	).



/*
 * '$ read'(?PromptA, ?PromptB, -Term, -Vars)
 * returns a Term from the current input stream and a list of Atom=Var
 * pairs. If PromptA is instantiated, it is written after each carriage
 * return until a nonlayout character has been read; subsequently, if
 * PromptB is instantiated, it is written after each carriage return.
 */

:- mode('$ read'(A,B,C,D),uninit(C),true,(rderef(C),list(D)),n).
'$ read'(PromptA, PromptB, Term, Vars) :-
	'# repeat',
	    '$ read_tokens'(PromptA, PromptB, Tokens, Vars),
	    ( '$ parse_expression'(Tokens, 1200, Term, LeftOver),
	      '$ check_expression'(LeftOver)
	    ; '$ handle_syntax_error'(Tokens)
	    ),
	!.


/*
 * '$ parse_expression'(+Tokens, +MaxPrec, -Term, -LeftOver)
 * parses Tokens to generate Term, whose precedence may not exceed MaxPrec,
 * and returns any LeftOver unparsed tokens.
 */

:- mode('$ parse_expression'(A,B,C,D),(deref(B),uninit(C),uninit(D)),
	(list(A),rderef(A),nonnegative(B)),(rderef(C),list(D),rderef(D)),n).
'$ parse_expression'([Token|Tokens], MaxPrec, Term, LeftOver) :-
	'$ parse_expression'(Token, Tokens, MaxPrec, Term, LeftOver).
'$ parse_expression'([], _, _, _) :-
	'$ handle_syntax_error'(200, [], []).


/*
 * '$ parse_expression'(+Token, +Tokens, +MaxPrec, -Term, -LeftOver)
 */

:- mode('$ parse_expression'(A,B,C,D,E),(deref(C),uninit(D),uninit(E)),
	((atom(A);structure(A)),rderef(A),list(B),rderef(B),nonnegative(C)),
	true,n).
'$ parse_expression'(var(Var,_), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Var, 0, Term, LeftOver).
'$ parse_expression'(number(Number), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Number, 0, Term, LeftOver).
'$ parse_expression'(atom(-), [number(Number)|Tokens1], MaxPrec, Term,
		     LeftOver) :- !,
	Negative is -Number,
	'$ complete_expression'(Tokens1, MaxPrec, Negative, 0, Term, LeftOver).
'$ parse_expression'(atom(Symbol), ['('|Tokens1], MaxPrec, Term, LeftOver) :-
!,	'$ parse_expression'(Tokens1, 999, Arg, Tokens2),
	'$ parse_args'(Tokens2, Args, Tokens3), !,
	% Following returns len(Args)+1, to include the 1st arg (not in Args)
	'$ length 1 *2'(Args, 1, Arity),
	( Arity > 255 ->
	    '$ handle_syntax_error'(280, Arity, [atom(Symbol), '('|Tokens1])
	; '$ =.. *1 2'(Term0, Symbol, [Arg|Args], Arity)
	),
	'$ complete_expression'(Tokens3, MaxPrec, Term0, 0, Term, LeftOver).
'$ parse_expression'(atom(Atom), Tokens, MaxPrec, Term, LeftOver) :-
	'$ prefix_op'(Atom, OpPrec, MaxRightPrec), !,
	'$ parse_prefix_op_expression'(Atom, OpPrec, MaxRightPrec, Tokens,
				       MaxPrec, Term, LeftOver).
'$ parse_expression'(atom(Atom), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Atom, 0, Term, LeftOver).
'$ parse_expression'(string(Name), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Name, 0, Term, LeftOver).
'$ parse_expression'('[', [']'|Tokens1], MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens1, MaxPrec, [], 0, Term, LeftOver).
'$ parse_expression'('[', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 999, Head, Tokens1),
	'$ parse_tail'(Tokens1, Tail, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, [Head|Tail], 0, Term,
				LeftOver).
'$ parse_expression'('{', ['}'|Tokens1], MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens1, MaxPrec, {}, 0, Term, LeftOver).
'$ parse_expression'('{', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 1200, Term0, Tokens1),
	'$ expect_token'('}', Tokens1, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, {}(Term0), 0, Term,
				LeftOver).
'$ parse_expression'(' (', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 1200, Term0, Tokens1),
	'$ expect_token'(')', Tokens1, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, Term0, 0, Term, LeftOver).
'$ parse_expression'('(', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 1200, Term0, Tokens1),
	'$ expect_token'(')', Tokens1, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, Term0, 0, Term, LeftOver).
'$ parse_expression'(Token, Tokens, _, _, _) :-
	'$ handle_syntax_error'(210, Token, [Token|Tokens]).


/*
 * '$ complete_expression'(+Tokens, +MaxPrec, +Term0, +Term0Prec, -Term,
 *			   -LeftOver)
 */

:- mode('$ complete_expression'(A,B,C,D,E,F),(deref(B),deref(D),uninit(E),
	uninit(F)),(list(A),rderef(A),nonnegative(B),rderef(C),nonnegative(D)),
	true,n).
'$ complete_expression'([Token|Tokens], MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ complete_expression'(Token, Tokens, MaxPrec, Term0, Term0Prec, Term,
				LeftOver).
'$ complete_expression'([], _, Term, _, Term, []).


/*
 * '$ complete_expression'(+Token, +Tokens, +MaxPrec, +Term0, +Term0Prec,
 *			   -Term, -LeftOver)
 */

:- mode('$ complete_expression'(A,B,C,D,E,F,G),(deref(C),deref(E),uninit(F),
	uninit(G)),((atom(A);structure(A)),rderef(A),list(B),rderef(B),
	nonnegative(C),rderef(D),nonnegative(E)),true,n).
'$ complete_expression'(atom(Atom), Tokens, MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ infix_op'(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec),
	'$ postfix_op'(Atom, MaxPostLeftPrec, PostOpPrec), !,
	( Token1 = infix_op(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec),
	  '$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				    Term, LeftOver)
	; Token1 = postfix_op(Atom, MaxPostLeftPrec, PostOpPrec),
	  '$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				    Term, LeftOver)
	).
'$ complete_expression'(atom(Atom), Tokens, MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec), !,
	Token1 = infix_op(Atom, MaxLeftPrec, OpPrec, MaxRightPrec),
	'$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				  Term, LeftOver).
'$ complete_expression'(atom(Atom), Tokens, MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ postfix_op'(Atom, MaxLeftPrec, OpPrec), !,
	Token1 = postfix_op(Atom, MaxLeftPrec, OpPrec),
	'$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				  Term, LeftOver).
/*
 * , is a punctuation mark, but it may also be an operator, a possibility which
 * requires a special clause.
 */
'$ complete_expression'(',', Tokens, MaxPrec, Term0, Term0Prec, Term, LeftOver)
:-	'$ infix_op'(',', MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens, MaxRightPrec, Term1, Tokens1),
	'$ complete_expression_1'(Tokens1, MaxPrec, (Term0,Term1), OpPrec,
				  Term, LeftOver).
'$ complete_expression'(',', Tokens, _, Term, _, Term, [','|Tokens]) :- !.
/*
 * | is a punctuation mark, but it may also be an operator, a possibility which
 * requires a special clause; in this context it is a synonym for ;.
 */
'$ complete_expression'('|', Tokens, MaxPrec, Term0, Term0Prec, Term, LeftOver)
:-	'$ infix_op'(;, MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens, MaxRightPrec, Term1, Tokens1),
	'$ complete_expression_1'(Tokens1, MaxPrec, (Term0;Term1), OpPrec,
				  Term, LeftOver).
'$ complete_expression'('|', Tokens, _, Term, _, Term, ['|'|Tokens]) :- !.
'$ complete_expression'(']', Tokens, _, Term, _, Term, [']'|Tokens]) :- !.
'$ complete_expression'('}', Tokens, _, Term, _, Term, ['}'|Tokens]) :- !.
'$ complete_expression'(')', Tokens, _, Term, _, Term, [')'|Tokens]) :- !.
'$ complete_expression'(Token, Tokens, _, _, _, _, _) :-
	'$ handle_syntax_error'(220, Token, [Token|Tokens]).


/*
 * '$ complete_expression_1'(+Tokens, +MaxPrec, +Term0, +Term0Prec, -Term,
 *			     -LeftOver)
 */

:- mode('$ complete_expression_1'(A,B,C,D,E,F),(deref(B),deref(D),uninit(E),
	uninit(F)),(list(A),rderef(A),nonnegative(B),rderef(C),nonnegative(D)),
	true,n).
'$ complete_expression_1'([Token|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	Token = infix_op(Atom, MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens1, MaxRightPrec, Term1, Tokens2),
	'$ =.. *1 2'(Term2, Atom, [Term0,Term1], 2),
	'$ complete_expression_1'(Tokens2, MaxPrec, Term2, OpPrec, Term,
				  LeftOver).
'$ complete_expression_1'([Token|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	Token = postfix_op(Atom, MaxLeftPrec, OpPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ =.. *1 2'(Term1, Atom, [Term0], 1),
	'$ complete_expression'(Tokens1, MaxPrec, Term1, OpPrec, Term,
				LeftOver).
/*
 * , is a punctuation mark, but it may also be an operator, a possibility which
 * requires a special clause.
 */
'$ complete_expression_1'([','|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	'$ infix_op'(',', MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens1, MaxRightPrec, Term1, Tokens2),
	'$ complete_expression_1'(Tokens2, MaxPrec, (Term0,Term1), OpPrec,
				  Term, LeftOver).
/*
 * | is a punctuation mark, but it may also be an operator, a possibility which
 * requires a special clause; in this context it is a synonym for ;.
 */
'$ complete_expression_1'(['|'|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	'$ infix_op'(;, MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens1, MaxRightPrec, Term1, Tokens2),
	'$ complete_expression_1'(Tokens2, MaxPrec, (Term0;Term1), OpPrec,
				  Term, LeftOver).
'$ complete_expression_1'(LeftOver, _, Term, _, Term, LeftOver).


/*
 * '$ parse_prefix_op_expression'(+Atom, +OpPrec, +MaxRightPrec, +Tokens,
 *				  +MaxPrec, -Term, -LeftOver)
 */

:- mode('$ parse_prefix_op_expression'(A,B,C,D,E,F,G),
	(deref(A),deref(B),deref(C),deref(E),uninit(F),uninit(G)),
	(atom(A),nonnegative(B),integer(C),list(D),rderef(D),nonnegative(E)),
	true,n).
'$ parse_prefix_op_expression'(Atom, OpPrec, _, Tokens, MaxPrec, _, _) :-
	OpPrec > MaxPrec, !,
	'$ handle_syntax_error'(230, Atom, Tokens).
'$ parse_prefix_op_expression'(Atom, OpPrec, _, Tokens, MaxPrec, Term,
			       LeftOver) :-
	'$ prefix_op_may_parse_as_atom'(Tokens, OpPrec, Tokens1),
	'$ complete_expression_1'(Tokens1, MaxPrec, Atom, OpPrec, Term,
				  LeftOver).
'$ parse_prefix_op_expression'(Atom, OpPrec, MaxRightPrec, Tokens, MaxPrec,
			       Term, LeftOver) :-
	'$ parse_expression'(Tokens, MaxRightPrec, Term0, Tokens1),
	'$ =.. *1 2'(Term1, Atom, [Term0], 1),
	'$ complete_expression_1'(Tokens1, MaxPrec, Term1, OpPrec, Term,
				  LeftOver).


/*
 * '$ prefix_op_may_parse_as_atom'(+Tokens, +OpPrec, -Tokens1)
 */

:- mode('$ prefix_op_may_parse_as_atom'(A,B,C),(deref(B),uninit(C)),
	(list(A),rderef(A),nonnegative(B)),(list(C),rderef(C)),n).
'$ prefix_op_may_parse_as_atom'([Token|Tokens], OpPrec, Tokens1) :-
	'$ prefix_op_may_parse_as_atom'(Token, Tokens, OpPrec, Tokens1).
'$ prefix_op_may_parse_as_atom'([], _, []).


/*
 * '$ prefix_op_may_parse_as_atom'(+Token, +Tokens, +OpPrec, -Tokens1)
 */

:- mode('$ prefix_op_may_parse_as_atom'(A,B,C,D),(deref(C),uninit(D)),
	((atom(A);structure(A)),rderef(A),list(B),rderef(B),nonnegative(C)),
	true,n).
'$ prefix_op_may_parse_as_atom'(atom(_), ['('|_], _, _) :- !,
	fail.
'$ prefix_op_may_parse_as_atom'(atom(Atom), Tokens, OpPrec, [Token1|Tokens]) :-
	'$ infix_op'(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec),
	OpPrec =< MaxInLeftPrec,
	Token1 = infix_op(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec).
'$ prefix_op_may_parse_as_atom'(atom(Atom), Tokens, OpPrec, [Token1|Tokens]) :-
	'$ postfix_op'(Atom, MaxPostLeftPrec, PostOpPrec),
	OpPrec =< MaxPostLeftPrec,
	Token1 = postfix_op(Atom, MaxPostLeftPrec, PostOpPrec).
'$ prefix_op_may_parse_as_atom'(',', Tokens, OpPrec, [','|Tokens]) :-
	'$ infix_op'(',', MaxLeftPrec, _, _),
	OpPrec =< MaxLeftPrec.
'$ prefix_op_may_parse_as_atom'('|', Tokens, OpPrec, ['|'|Tokens]) :-
	'$ infix_op'(;, MaxLeftPrec, _, _),
	OpPrec =< MaxLeftPrec.
'$ prefix_op_may_parse_as_atom'(']', Tokens, _, [']'|Tokens]).
'$ prefix_op_may_parse_as_atom'('}', Tokens, _, ['}'|Tokens]).
'$ prefix_op_may_parse_as_atom'(')', Tokens, _, [')'|Tokens]).


/*
 * '$ parse_args'(+Tokens, -Args, -LeftOver)
 * ',' expression(999) ')'
 */

:- mode('$ parse_args'(A,B,C),(uninit(B),uninit(C)),(list(A),rderef(A)),
	(list(B),rderef(B),list(C),rderef(C)),n).
'$ parse_args'([','|Tokens1], [Arg|Args], LeftOver) :- !,
	'$ parse_expression'(Tokens1, 999, Arg, Tokens2),
	'$ parse_args'(Tokens2, Args, LeftOver).
'$ parse_args'([')'|LeftOver], [], LeftOver) :- !.
'$ parse_args'(Tokens, _, _) :-
	'$ handle_syntax_error'(240, [], Tokens).


/*
 * '$ parse_tail'(+Tokens, -Args, -LeftOver)
 * ',' expression(999) ['|' expression(999)] ']'
 */

:- mode('$ parse_tail'(A,B,C),(uninit(B),uninit(C)),(list(A),rderef(A)),
	(list(B),rderef(B),list(C),rderef(C)),n).
'$ parse_tail'([','|Tokens1], [Arg|Args], LeftOver) :- !,
	'$ parse_expression'(Tokens1, 999, Arg, Tokens2),
	'$ parse_tail'(Tokens2, Args, LeftOver).
'$ parse_tail'(['|'|Tokens1], Args, LeftOver) :- !,
	'$ parse_expression'(Tokens1, 999, Args, Tokens2),
	'$ expect_token'(']', Tokens2, LeftOver).
'$ parse_tail'([']'|LeftOver], [], LeftOver) :- !.
'$ parse_tail'(Tokens, _, _) :-
	'$ handle_syntax_error'(250, [], Tokens).


/*
 * '$ expect_token'(+Token, +Tokens, -LeftOver)
 */

:- mode('$ expect_token'(A,B,C),(deref(A),uninit(C)),
	(atom(A),list(B),rderef(B)),(list(C),rderef(C)),n).
'$ expect_token'(Token, [Token|LeftOver], LeftOver) :- !.
'$ expect_token'(Token, Tokens, _) :-
	'$ handle_syntax_error'(260, Token, Tokens).


/*
 * '$ check_expression'(+LeftOver)
 */

:- mode('$ check_expression'(A),true,(list(A),rderef(A)),true,n).
'$ check_expression'([]) :- !.
'$ check_expression'(LeftOver) :-
	'$ handle_syntax_error'(270, [], LeftOver).


/*
 * '$ prefix_op'(+Atom, -OpPrec, -MaxRightPrec)
 */

:- mode('$ prefix_op'(A,B,C),(deref(A),uninit(B),uninit(C)),atom(A),
	(nonnegative(B),deref(B),integer(C),deref(C)),n).
'$ prefix_op'(Atom, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, fx, Atom), !, OpPrec = X,
	MaxRightPrec is OpPrec-1.
'$ prefix_op'(Atom, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, fy, Atom), OpPrec = X,
	MaxRightPrec = OpPrec.


/*
 * '$ infix_op'(+Atom, -MaxLeftPrec, -OpPrec, -MaxRightPrec)
 */

:- mode('$ infix_op'(A,B,C,D),(deref(A),uninit(B),uninit(C),uninit(D)),atom(A),
	(integer(B),deref(B),nonnegative(C),deref(C),integer(D),deref(D)),n).
'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, xfx, Atom), !, OpPrec = X,
	MaxLeftPrec is OpPrec-1,
	MaxRightPrec = MaxLeftPrec.
'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, xfy, Atom), !, OpPrec = X,
	MaxLeftPrec is OpPrec-1,
	MaxRightPrec = OpPrec.
'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, yfx, Atom), OpPrec = X,
	MaxLeftPrec = OpPrec,
	MaxRightPrec is OpPrec-1.


/*
 * '$ postfix_op'(+Atom, -MaxLeftPrec, -OpPrec)
 */

:- mode('$ postfix_op'(A,B,C),(deref(A),uninit(B),uninit(C)),atom(A),
	(integer(B),deref(B),nonnegative(C),deref(C)),n).
'$ postfix_op'(Atom, MaxLeftPrec, OpPrec) :-
	'$ current_op *1 2 3'(X, xf, Atom), !, OpPrec = X,
	MaxLeftPrec is OpPrec-1.
'$ postfix_op'(Atom, MaxLeftPrec, OpPrec) :-
	'$ current_op *1 2 3'(X, yf, Atom), OpPrec = X,
	MaxLeftPrec = OpPrec.


/*
 * '$ handle_syntax_error'(+ErrorNumber, +Blank, +LeftOver)
 * records syntax errors detected during parsing.
 */

:- mode('$ handle_syntax_error'(A,B,C),deref(A),
	(nonnegative(A),rderef(B),list(C),rderef(C)),true,n).
'$ handle_syntax_error'(ErrorNumber, Blank, LeftOver) :-
	'$ length 1 *2'(LeftOver, 0, AfterError),
	'$ record 1 *3'(a, '$ syntax_error', (ErrorNumber, Blank, AfterError),
			_),
	fail.


/*
 * '$ handle_syntax_error'(+Tokens)
 * reports syntax errors detected during parsing.
 */

:- mode('$ handle_syntax_error'(A),true,(list(A),rderef(A)),true,n).
'$ handle_syntax_error'(Tokens) :-
	'# recorded 1 *2 *3'('$ syntax_error', ErrorSpecification, RefId),
	ErrorSpecification = (ErrorNumber, Blank, AfterError),
	'$ erase 1'(RefId),
	'$ syntax_error_data'(ErrorNumber, DetailTemplate),
	'$ detokenise'(Blank, Blank1),
	'$ length 1 *2'(Tokens, 0, Total),
	BeforeError is Total-AfterError,
	'$ current_output *1'(Output),
	'$ set_output 1'(user_error),
	'$ format'("~N[SYNTAX ERROR: ", [], _),
	'$ format 1'(DetailTemplate, Blank1, _),
	'$ format'("...~n", [], _),
	'$ write_token_sequence'(Tokens, BeforeError, layout),
	'$ set_output 1'(Output),
	fail.


/*
 * '$ detokenise'(+Blank, -Blank1)
 */

:- mode('$ detokenise'(A,B),uninit(B),((atom(A);structure(A)),rderef(A)),
	(atom(B),deref(B)),n).
'$ detokenise'(var(_,_),  variable) :- !.
'$ detokenise'(number(_), number  ) :- !.
'$ detokenise'(atom(_),	  atom    ) :- !.
'$ detokenise'(string(_), string  ) :- !.
'$ detokenise'(' (',	  '('     ) :- !.
'$ detokenise'(Blank1,	  Blank1  ).


/*
 * '$ write_token_sequence'(+Tokens, +BeforeError, +Class)
 */

:- mode('$ write_token_sequence'(A,B,C),deref(B),
	(list(A),rderef(A),nonnegative(B),ground(C),rderef(C)),true,n).
'$ write_token_sequence'(Tokens, BeforeError, _) :-
	BeforeError =:= 0,
	'$ format'("~N ...HERE:~n", [], _),
	'$ write_token_sequence'(Tokens, layout).
'$ write_token_sequence'([Token|Tokens1], BeforeError, Class) :-
	BeforeError =\= 0,
	'$ write_token'(Token, Class, Class1),
	BeforeError1 is BeforeError-1,
	'$ write_token_sequence'(Tokens1, BeforeError1, Class1).

:- mode('$ write_token_sequence'(A,B),true,
	(list(A),rderef(A),ground(B),rderef(B)),true,n).
'$ write_token_sequence'([Token|Tokens1], Class) :-
	'$ write_token'(Token, Class, Class1),
	'$ write_token_sequence'(Tokens1, Class1).
'$ write_token_sequence'([], _) :-
	'$ format'("]~n", [], _).

:- mode('$ write_token'(A,B,C),uninit(C),
	((atom(A);structure(A)),rderef(A),ground(B),rderef(B)),
	(ground(C),rderef(C)),n).
'$ write_token'(' (', Class0, punctuation) :- !,
	(  Class0 = _/prefix_op,
	   '@ put'(0' ),
	   '@ put'(0'()
	;  '@ put'(0'()
	), !.
'$ write_token'(string(Name), Class0, quote) :- !,
	'$ maybe_space'(Class0, quote),
	'@ put'(0'"),
	'$ write_name'(Name, _),
	'@ put'(0'").
'$ write_token'(atom(Atom), Class0, Class) :- !,
	'$ write_atom'(Atom, writeq, _, Class0, Class1),
	(  ( '$ current_op *1 2 3'(_, fx, Atom)
	   ; '$ current_op *1 2 3'(_, fy, Atom)
	   ),
	   Class = Class1/prefix_op
	;  Class = Class1
	), !.
'$ write_token'(number(Number), Class0, alpha) :-
	Number < 0, !,
	'$ maybe_space'(Class0, symbol),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write_token'(number(Number), Class0, alpha) :- !,
	'$ maybe_space'(Class0, alpha),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write_token'(var(_,Name), Class0, alpha) :- !,
	'$ maybe_space'(Class0, alpha),
	'$ write_name'(Name).
'$ write_token'(Token, Class0, Class) :-
	'$ write_atom'(Token, write,  _, Class0, Class).



/*
 * This code for '$ read_tokens'/2 derives from code for this predicate
 * by Richard A. O'Keefe.
 */

/*
 * '$ read_tokens'(?PromptA, ?PromptB, -Tokens, -Vars)
 * returns a list of tokens from the current input stream and a list of
 * Atom=Var pairs.  If PromptA is instantiated, it is written after each
 * carriage return until a nonlayout character has been read; subsequently,
 * if PromptB is instantiated, it is written after each carriage return.
 */

:- mode('$ read_tokens'(A,B,C,D),uninit(C),true,(list(C),rderef(C),list(D)),n).
'$ read_tokens'(PromptA, PromptB, Tokens, Vars) :-
	'$ read_tokens'(0' , _, PromptA, PromptB, Tokens, VarTable), !,
	'$ table_to_list'(VarTable, Vars).
'$ read_tokens'(_, _, [atom(end_of_file)], []).


/*
 * '$ read_tokens'(+Char, ?Escapes, ?PromptA, ?PromptB, -Tokens, -VarTable)
 */

:- mode('$ read_tokens'(A,B,C,D,E,F),(deref(A),uninit(E)),integer(A),true,n).
'$ read_tokens'(-1, _, _, _, _, _) :- !,			% EOF
	fail.
'$ read_tokens'(10, Escapes, PromptA, PromptB, Tokens, VarTable) :- !,
	'$ maybe_prompt'(PromptA, PromptB),			% newline
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, PromptA, PromptB, Tokens, VarTable).
'$ read_tokens'(Char, Escapes, PromptA, PromptB, Tokens, VarTable) :-
	Char < 0'!, !,						% layout char
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, PromptA, PromptB, Tokens, VarTable).
'$ read_tokens'(Char, Escapes, PromptA, PromptB, Tokens, VarTable) :-
	Char > 0'~, !,						% layout char
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, PromptA, PromptB, Tokens, VarTable).
'$ read_tokens'(0'%, Escapes, _, PromptB, Tokens, VarTable) :- !, % % comment
	'# repeat',
	    '@ get0'(Char1),
	    ( Char1 =:= -1, !, fail
	    ; Char1 =:= 10
	    ),
	!,
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens, VarTable).
'$ read_tokens'(0'/, Escapes, _, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),					% / * comment ?
	'$ read_after_/'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'., Escapes, _, PromptB, Tokens, VarTable) :- !, % full stop ?
	'@ get0'(Char1),
	'$ read_after_.'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'[, Escapes, _, PromptB, Tokens, VarTable) :- !, % [] ?
	'@ get0'(Char1),
	'$ read_after_['(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'|, Escapes, _, PromptB, ['|'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'], Escapes, _, PromptB, [']'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'{, Escapes, _, PromptB, Tokens, VarTable) :- !, % {} ?
	'@ get0'(Char1),
	'$ read_after_{'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'}, Escapes, _, PromptB, ['}'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'(, Escapes, _, PromptB, [' ('|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'), Escapes, _, PromptB, [')'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0',, Escapes, _, PromptB, [','|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'_, Escapes, _, PromptB, [var(Var,Name)|Tokens1], VarTable) :-
!,	'$ read_alphanumeric'(0'_, Name, Char1),		% var
	( '# compare_names'(X, Name, "_"), X == = ->
	    true
	; '$ atom_chars *1 2'(Atom, Name),
	  '$ var_table'(Name, Atom, Var, VarTable)
	),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [var(Var,Name)|Tokens1], VarTable)
:-	Char >= 0'A, Char =< 0'Z, !,				% var
	'$ read_alphanumeric'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, Name),
	'$ var_table'(Name, Atom, Var, VarTable),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [number(Number)|Tokens1], VarTable)
:-	Char >= 0'0, Char =< 0'9, !,				% number
#if FLOAT
	'$ read_number'(Char, Escapes, 0, 0.0, Number, Char1),
#else
	'$ read_number'(Char, Escapes, 0, Number, Char1),
#endif
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'", Escapes, _, PromptB, [string(Name)|Tokens1], VarTable) :-
!,	'@ get0'(Char1),					% "string"
	'$ read_quoted'(Char1, 0'", Escapes, Name, Char2),
	'$ read_tokens'(Char2, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'', Escapes, _, PromptB, [atom(Atom)|Tokens1], VarTable) :- !,
	'@ get0'(Char1),					% 'atom'
	'$ read_quoted'(Char1, 0'', Escapes, Name, Char2),
	'$ atom_chars *1 2'(Atom, Name),
	'$ read_after_atom'(Char2, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	Char >= 0'a, Char =< 0'z, !,				% atom
	'$ read_alphanumeric'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, Name),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'!, Escapes, _, PromptB, [atom(!)|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(0';, Escapes, _, PromptB, [atom(;)|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	'@ get0'(Char1),					% symbol atom
	'$ read_symbol'(Char1, Name, Char2),
	'$ atom_chars *1 2'(Atom, [Char|Name]),
	'$ read_after_atom'(Char2, Escapes, PromptB, Tokens1, VarTable).


/*
 * '$ read_after_atom'(+Char, ?Escapes, ?PromptB, -Tokens, -VarTable)
 * differs from '$ read_tokens'/5 only in what it does when Char is 0'(,
 * namely, it returns '(' instead of ' (', which enables the parser to
 * distinguish whether <atom> <parenthesis> is a function symbol or an
 * operator application.
 */

:- mode('$ read_after_atom'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_atom'(0'(, Escapes, PromptB, ['('|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_after_atom'(Char, Escapes, PromptB, Tokens, VarTable) :-
	'$ read_tokens'(Char, Escapes, _, PromptB, Tokens, VarTable).


/*
 * '$ read_after_/'(+Char, ?Escapes, ?PromptB, -Tokens, -VarTable)
 * checks whether Char is 0'*.  If so, it calls '$ skip_comment'/2;
 * if not, it calls '$ read_symbol'/3.
 */

:- mode('$ read_after_/'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_/'(0'*, Escapes, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),
	'$ skip_comment'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_after_/'(Char, Escapes, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	'$ read_symbol'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, [0'/|Name]),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).

:- mode('$ skip_comment'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ skip_comment'(-1, _, _, _, _) :- !,
	'$ handle_syntax_error'(100, []).
'$ skip_comment'(0'*, Escapes, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),
	'$ skip_comment_1'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ skip_comment'(10, Escapes, PromptB, Tokens, VarTable) :- !,
	'$ maybe_prompt'(_, PromptB),
	'@ get0'(Char1),
	'$ skip_comment'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ skip_comment'(_, Escapes, PromptB, Tokens, VarTable) :-
	'@ get0'(Char1),
	'$ skip_comment'(Char1, Escapes, PromptB, Tokens, VarTable).

:- mode('$ skip_comment_1'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ skip_comment_1'(0'/, Escapes, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens, VarTable).
'$ skip_comment_1'(Char, Escapes, PromptB, Tokens, VarTable) :-
	'$ skip_comment'(Char, Escapes, PromptB, Tokens, VarTable).


/*
 * '$ read_after_.'(+Char, ?Escapes, ?PromptB, -Tokens, -VarTable)
 * examines the next character after a period.  We distinguish three cases:
 * (1) The next character is EOF.  SICStus Prolog considers this a syntax
 *     error, but we, like Quintus Prolog, accept it.  The period is then
 *     the full-stop, and we unget the EOF for the next call to read.
 * (2) The next character is a layout character.  The period with the next
 *     character is then the full-stop.
 * (3) The next character is something else.  The period is then the first
 *     character of a symbol atom.
 */

:- mode('$ read_after_.'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_.'(-1, _, _, [], _) :- !,
	'@ unget'(-1).
'$ read_after_.'(Char, _, _, [], _) :-
	( Char < 0'! ; Char > 0'~ ), !.
'$ read_after_.'(Char, Escapes, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	'$ read_symbol'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, [0'.|Name]),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).


/*
 * '$ read_after_['(+Char, ?Escapes, ?PromptB, -Tokens, -VarTable)
 * checks whether Char is 0'].  If so, it returns atom([]);
 * if not, it returns '['.
 */

:- mode('$ read_after_['(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_['(0'], Escapes, PromptB, [atom([])|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_after_['(Char, Escapes, PromptB, ['['|Tokens1], VarTable) :-
	'$ read_tokens'(Char, Escapes, _, PromptB, Tokens1, VarTable).


/*
 * '$ read_after_{'(+Char, ?Escapes, ?PromptB, -Tokens, -VarTable)
 * checks whether Char is 0'}.  If so, it returns atom({});
 * if not, it returns '{'.
 */

:- mode('$ read_after_{'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_{'(0'}, Escapes, PromptB, [atom({})|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_after_{'(Char, Escapes, PromptB, ['{'|Tokens1], VarTable) :-
	'$ read_tokens'(Char, Escapes, _, PromptB, Tokens1, VarTable).


/*
 * '$ read_alphanumeric'(+Char0, -Name, -Char)
 * reads a sequence of underscores, digits and letters.
 */

:- mode('$ read_alphanumeric'(A,B,C),(deref(A),uninit(B),uninit(C)),integer(A),
	(cons(B),ground(B),rderef(B),integer(C),deref(C)),n).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 =:= 0'_, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 >= 0'A, Char0 =< 0'Z, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 >= 0'a, Char0 =< 0'z, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char, [], Char).


/*
 * '$ read_number'(+Char0, ?Escapes, +Integer0, -Number, -Char)
 * reads a (nonnegative) number.  There exist three forms of integer
 * (1) <digits>
 * (2) <digits>'<digits>
 * (3) 0'<char>
 * and three forms of float
 * (1) <digits>.<digits>
 * (2) <digits>.<digits><e|E><digits>
 * (3) <digits>.<digits><e|E><+|-><digits>
 */

:- mode('$ read_number'(A,B,C,
#if FLOAT
	D,
#endif
	E,F),(deref(A),deref(C),
#if FLOAT
	deref(D),
#endif
	uninit(E),uninit(F)),(integer(A),
#if FLOAT
	float(D),
#endif
	nonnegative(C)),
	(number(E),deref(E),integer(F),deref(F)),n).
'$ read_number'(0'', Escapes, Integer0, 
#if FLOAT
		_,
#endif
		Integer, Char) :- !,
	( Integer0 =:= 0 ->
	    '@ get0'(Char1),
	    ( Char1 =\= -1 ->
		( Char1 =\= 0'\ ->
		    Integer = Char1,
		    '@ get0'(Char)
		; '@ get0'(Char2),
		  '$ read_integer'(Char2, Escapes, Integer, Char)
		)
	    ; '$ handle_syntax_error'(110, [])
	    )
	; Integer0 >= 2, Integer0 =< 10 ->
	    '@ get0'(Char1),
	    ( Char1 =\= -1 ->
		MaxDigit is 0'0+(Integer0-1),
		( Char1 >= 0'0, Char1 =< MaxDigit ->
		    '$ read_integer'(Char1, MaxDigit, Integer0, 0, Integer,
				     Char)
		; Integer = 0,
		  Char = Char1
		)
	    ; '$ handle_syntax_error'(110, [])
	    )
	; Integer0 >= 11, Integer0 =< 36 ->
	    '@ get0'(Char1),
	    ( Char1 =\= -1 ->
		MaxLowerCaseDigit is 0'a+(Integer0-11),
		MaxUpperCaseDigit is 0'A+(Integer0-11),
		( ( Char1 >= 0'0, Char1 =< 0'9
		  ; Char1 >= 0'a, Char1 =< MaxLowerCaseDigit
		  ; Char1 >= 0'A, Char1 =< MaxUpperCaseDigit ) ->
		    '$ read_integer'(Char1, MaxLowerCaseDigit,
				     MaxUpperCaseDigit, Integer0, 0, Integer,
				     Char)
		; Integer = 0,
		  Char = Char1
		)
	    ; '$ handle_syntax_error'(110, [])
	    )
	; Integer = Integer0,
	  Char = 0''
	).
'$ read_number'(0'., _, Integer0,
#if FLOAT
		Float0,
#endif
		Number, Char) :- !,
	'@ get0'(Char1),
	( Char1 >= 0'0, Char1 =< 0'9 ->
#if FLOAT
	    '$ read_fraction'(Char1, -1, 0.0, Fraction, Char2),
	    ( ( Char2 =:= 0'e
	      ; Char2 =:= 0'E ) ->
		'@ get0'(Char3),
		( Char3 =\= -1 ->
		    ( Char3 =:= 0'- ->
			'@ get0'(Char4),
			( Char4 =\= -1 ->
			    ( Char4 >= 0'0, Char4 =< 0'9 ->
				'$ read_integer'(Char4, 0'9, 10, 0, Exponent,
						 Char),
				Float1 is Float0+Fraction,
				Exponent1 is -Exponent,
				'$ scale_float'(Float1, Exponent1, Number)
			    ; '@ unget'(Char4),
			      '@ unget'(Char3),
			      Number is Float0+Fraction,
			      Char = Char2
			    )
			; '$ handle_syntax_error'(115, [])
			)
		    ; Char3 =:= 0'+ ->
			'@ get0'(Char4),
			( Char4 =\= -1 ->
			    ( Char4 >= 0'0, Char4 =< 0'9 ->
				'$ read_integer'(Char4, 0'9, 10, 0, Exponent,
						 Char),
				Float1 is Float0+Fraction,
				'$ scale_float'(Float1, Exponent, Number)
			    ; '@ unget'(Char4),
			      '@ unget'(Char3),
			      Number is Float0+Fraction,
			      Char = Char2
			    )
			; '$ handle_syntax_error'(115, [])
			)
		    ; Char3 >= 0'0, Char3 =< 0'9 ->
			'$ read_integer'(Char3, 0'9, 10, 0, Exponent, Char),
			Float1 is Float0+Fraction,
			'$ scale_float'(Float1, Exponent, Number)
		    ; '@ unget'(Char3),
		      Number is Float0+Fraction,
		      Char = Char2
		    )
		; '$ handle_syntax_error'(115, [])
		)
	    ; Number is Float0+Fraction,
	      Char = Char2
	    )
#else
	    write('*** floats unavailable ***'), nl,
	    abort
#endif
	; '@ unget'(Char1),
	  Number = Integer0,
	  Char = 0'.
	).
'$ read_number'(Char0, Escapes, Integer0,
#if FLOAT
		Float0,
#endif
		Number, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	I is Char0-0'0,
	Integer1 is (Integer0*10)+I,
#if FLOAT
	Float1 is (Float0*10.0)+I,
#endif
	'@ get0'(Char1),
	'$ read_number'(Char1, Escapes, Integer1,
#if FLOAT
		Float1,
#endif
		Number, Char).
'$ read_number'(Char, _, Integer,
#if FLOAT
		_,
#endif
		Integer, Char).

:- mode('$ read_integer'(A,B,C,D),(deref(A),uninit(C),uninit(D)),integer(A),
	true,n).
'$ read_integer'(Char0, Escapes, Integer, Char) :-
	'$ read_escaped'(Char0, Escapes, X, Char1),
	( nonvar(X) ->
	    Integer = X,
	    Char = Char1
	; Char1 =:= -1 ->
	    '$ handle_syntax_error'(110, [])
	; Char1 =:= 0'\ ->
	    '@ get0'(Char2),
	    '$ read_integer'(Char2, Escapes, Integer, Char)
	; Integer = Char1,
	  '@ get0'(Char)
	).

:- mode('$ read_integer'(A,B,C,D,E,F),(deref(A),deref(B),deref(C),
	deref(D),uninit(E),uninit(F)),(integer(A),nonnegative(B),
	nonnegative(C),nonnegative(D)),(nonnegative(E),deref(E),
	integer(F),deref(F)),n).
'$ read_integer'(Char0, MaxDigit, Base, Integer0, Integer, Char) :-
	Char0 >= 0'0, Char0 =< MaxDigit, !,
	Integer1 is (Integer0*Base)+(Char0-0'0),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxDigit, Base, Integer1, Integer, Char).
'$ read_integer'(Char, _, _, Integer, Integer, Char).

:- mode('$ read_integer'(A,B,C,D,E,F,G),(deref(A),deref(B),deref(C),
	deref(D),deref(E),uninit(F),uninit(G)),(integer(A),nonnegative(B),
	nonnegative(C),nonnegative(D),nonnegative(E)),true,n).
'$ read_integer'(Char0, MaxLowerCaseDigit, MaxUpperCaseDigit, Base, Integer0,
		 Integer, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	Integer1 is (Integer0*Base)+(Char0-0'0),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxLowerCaseDigit, MaxUpperCaseDigit, Base,
			 Integer1, Integer, Char).
'$ read_integer'(Char0, MaxLowerCaseDigit, MaxUpperCaseDigit, Base, Integer0,
		 Integer, Char) :-
	Char0 >= 0'a, Char0 =< MaxLowerCaseDigit, !,
	Integer1 is (Integer0*Base)+(Char0-0'a+10),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxLowerCaseDigit, MaxUpperCaseDigit, Base,
			 Integer1, Integer, Char).
'$ read_integer'(Char0, MaxLowerCaseDigit, MaxUpperCaseDigit, Base, Integer0,
		 Integer, Char) :-
	Char0 >= 0'A, Char0 =< MaxUpperCaseDigit, !,
	Integer1 is (Integer0*Base)+(Char0-0'A+10),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxLowerCaseDigit, MaxUpperCaseDigit, Base,
			 Integer1, Integer, Char).
'$ read_integer'(Char, _, _, _, Integer, Integer, Char).

#if FLOAT
:- mode('$ read_fraction'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(D),uninit(E)),(integer(A),integer(B),float(C)),
	(float(D),deref(D),integer(E),deref(E)),n).
'$ read_fraction'(Char0, Exponent, Fraction0, Fraction, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	Float0 is float(Char0-0'0),
	'$ scale_float'(Float0, Exponent, Float),
	Exponent1 is Exponent-1,
	Fraction1 is Fraction0+Float,
	'@ get0'(Char1),
	'$ read_fraction'(Char1, Exponent1, Fraction1, Fraction, Char).
'$ read_fraction'(Char, _, Fraction, Fraction, Char).
#endif


/*
 * '$ read_quoted'(+Char0, +Quote, ?Escapes, -Name, -Char)
 * reads a token delimited by quote character Quote.  A complication is that
 * when we encounter a Quote, we must look ahead one character in case it is
 * doubled.  If we encounter an EOF after a Quote, we succeed and return EOF
 * in Char.
 */

:- mode('$ read_quoted'(A,B,C,D,E),(deref(A),deref(B),uninit(D),uninit(E)),
	(integer(A),nonnegative(B)),(list(D),ground(D),rderef(D),integer(E),
	deref(E)),n).
'$ read_quoted'(-1, _, _, _, _) :- !,
	'$ handle_syntax_error'(120, []).
'$ read_quoted'(Quote, Quote, Escapes, Name, Char) :- !,
	'@ get0'(Char1),
	'$ read_quoted_1'(Char1, Quote, Escapes, Name, Char).
'$ read_quoted'(0'\, Quote, Escapes, Name, Char) :- !,
	'@ get0'(Char1),
	'$ read_escaped'(Char1, Escapes, X, Char2),
	( nonvar(X) ->
	    Name = [X|Name1],
	    '$ read_quoted'(Char2, Quote, Escapes, Name1, Char)
	; '$ read_quoted'(Char2, Quote, Escapes, Name, Char)
	).
'$ read_quoted'(Char0, Quote, Escapes, [Char0|Name1], Char) :-
	'@ get0'(Char1),
	'$ read_quoted'(Char1, Quote, Escapes, Name1, Char).

:- mode('$ read_quoted_1'(A,B,C,D,E),(deref(A),deref(B),uninit(D),uninit(E)),
	(integer(A),nonnegative(B)),(list(D),ground(D),rderef(D),integer(E),
	deref(E)),n).
'$ read_quoted_1'(Quote, Quote, Escapes, [Quote|Name1], Char) :- !,
	'@ get0'(Char1),
	'$ read_quoted'(Char1, Quote, Escapes, Name1, Char).
'$ read_quoted_1'(Char, _, _, [], Char).


/*
 * '$ read_escaped'(+Char0, ?Escapes, -X, -Char)
 * interprets Char0 and possibly subsequent characters as an escape sequence
 * if character escapes are on.  It returns the character so designated as X,
 * unless no character is designated (\c or \<layout char>), in which case it
 * returns X uninstantiated.
 */

:- mode('$ read_escaped'(A,B,C,D),(deref(A),uninit(C),uninit(D)),integer(A),
	((var(C);nonnegative(C)),deref(C),integer(D),deref(D)),n).
'$ read_escaped'(Char0, Escapes, X, Char) :-
	( nonvar(Escapes) -> true
	; '$ prolog_flag 1'(character_escapes, Escapes)
	),
	( Escapes == on ->
	    '$ read_escaped'(Char0, X, Char)
	; % Escapes == off ->
	    X = 0'\,
	    Char = Char0
	).

:- mode('$ read_escaped'(A,B,C),(deref(A),uninit(B),uninit(C)),integer(A),true,
	n).
'$ read_escaped'(-1, _, _) :- !,
	'$ handle_syntax_error'(130, []).
'$ read_escaped'(0'c, _, Char) :- !,
	'# repeat',
	    '@ get0'(Char),
	    ( Char =:= -1, !, '$ handle_syntax_error'(130, [])
	    ; Char >= 0'!,
	      Char =< 0'~
	    ),
	!.
'$ read_escaped'(Char0, _, Char) :-
	( Char0 < 0'! ; Char0 > 0'~ ), !,
	'@ get0'(Char).
'$ read_escaped'(Char0, X, Char) :-
	'$ escape_substitution'(Char0, X), !,
	'@ get0'(Char).
'$ read_escaped'(0'^, X, Char) :- !,
	'@ get0'(Char1),
	( Char1 =\= -1 ->
	    X is Char1 mod 32,
	    '@ get0'(Char)
	; '$ handle_syntax_error'(130, [])
	).
'$ read_escaped'(Char0, X, Char) :-
	Char0 >= 0'0, Char0 =< 0'7, !,
	X0 is Char0-0'0,
	'@ get0'(Char1),
	'$ read_octal_2'(Char1, X0, X, Char).
'$ read_escaped'(X, X, Char) :-
	'@ get0'(Char).

:- mode('$ escape_substitution'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(deref(A),nonnegative(B),deref(B)),n).
'$ escape_substitution'(0'b,   8).
'$ escape_substitution'(0't,   9).
'$ escape_substitution'(0'n,  10).
'$ escape_substitution'(0'v,  11).
'$ escape_substitution'(0'f,  12).
'$ escape_substitution'(0'r,  13).
'$ escape_substitution'(0'e,  27).
'$ escape_substitution'(0'd, 127).

:- mode('$ read_octal_2'(A,B,C,D),(deref(A),deref(B),uninit(C),uninit(D)),
	(integer(A),nonnegative(B)),true,n).
'$ read_octal_2'(Char0, X0, X, Char) :-
	Char0 >= 0'0, Char0 =< 0'7, !,
	X1 is (X0*8)+(Char0-0'0),
	'@ get0'(Char1),
	'$ read_octal_3'(Char1, X1, X, Char).
'$ read_octal_2'(Char, X, X, Char).

:- mode('$ read_octal_3'(A,B,C,D),(deref(A),deref(B),uninit(C),uninit(D)),
	(integer(A),nonnegative(B)),true,n).
'$ read_octal_3'(Char0, X0, X, Char) :-
	Char0 >= 0'0, Char0 =< 0'7, !,
	X is ((X0*8)+(Char0-0'0)) /\ 127,
	'@ get0'(Char).
'$ read_octal_3'(Char, X, X, Char).


/*
 * '$ read_symbol'(+Char0, -Name, -Char)
 * returns a sequence of symbol characters.  Note that it may read no
 * characters.
 */

:- mode('$ read_symbol'(A,B,C),(deref(A),uninit(B),uninit(C)),integer(A),
	(list(B),ground(B),rderef(B),integer(C),deref(C)),n).
'$ read_symbol'(Char0, [Char0|Name1], Char) :-
	'$ symbol_char'(Char0), !,
	'@ get0'(Char1),
	'$ read_symbol'(Char1, Name1, Char).
'$ read_symbol'(Char, [], Char).


/*
 * '$ maybe_prompt'(?PromptA, ?PromptB)
 */

:- mode('$ maybe_prompt'(A,B),true,true,true,n).
'$ maybe_prompt'(PromptA, _) :-
	nonvar(PromptA), !,
	display(PromptA).
'$ maybe_prompt'(_, PromptB) :-
	nonvar(PromptB), !,
	display(PromptB).
'$ maybe_prompt'(_, _).


/*
 * '$ var_table'(+Name, +Atom, ?Var, -VarTable)
 */

:- mode('$ var_table'(A,B,C,D),(deref(B),uninit(C)),
	(list(A),ground(A),rderef(A),atom(B)),(var(C),structure(D)),n).
'$ var_table'(Name, Atom, Var, VarTable) :-
	'$ hash_name'(Name, 1023, 0, I),
	Hi is (I >> 5)+1,
	Lo is (I /\ 31)+1,
	'$ functor 2 3'(VarTable, tree_32, 32),
	'$ arg 1 2 *3'(Hi, VarTable, SubTable),
	'$ functor 2 3'(SubTable, tree_32, 32),
	'$ arg 1 2 *3'(Lo, SubTable, Bucket),
	'$ var_table'(Bucket, Atom, Var).

:- mode('$ var_table'(A,B,C),(deref(B),uninit(C)),atom(B),(cons(A),var(C)),n).
'$ var_table'([Atom=Var|_], Atom, Var) :- !.
'$ var_table'([_|Rest], Atom, Var) :-
	'$ var_table'(Rest, Atom, Var).

:- mode('$ hash_name'(A,B,C,D),(deref(B),deref(C),uninit(D)),
	(list(A),ground(A),rderef(A),nonnegative(B),nonnegative(C)),
	(nonnegative(D),deref(D)),n).
'$ hash_name'([], _, I, I).
'$ hash_name'([C|Cs], Mask, I0, I) :-
	I1 is ((I0 << 3)+I0+C) /\ Mask,
	'$ hash_name'(Cs, Mask, I1, I).


/*
 * '$ table_to_list'(?Table, ?List)
 */

:- mode('$ table_to_list'(A,B),true,true,list(B),n).
'$ table_to_list'(Table, []) :-
	var(Table), !.
'$ table_to_list'(Table, List) :-
	'$ table_to_list'(0, Table, List).

:- mode('$ table_to_list'(A,B,C),(deref(A),deref(B)),
	(nonnegative(A),nonvar(B)),list(C),n).
'$ table_to_list'(Done, _, []) :-
	Done =:= 32.
'$ table_to_list'(Done, Table, List) :-
	Done =\= 32,
	Next is Done+1,
	'$ arg 1 2 *3'(Next, Table, SubTable),
	'$ table_to_list_1'(SubTable, List, List1),
	'$ table_to_list'(Next, Table, List1).
	
:- mode('$ table_to_list_1'(A,B,C),true,true,true,n).
'$ table_to_list_1'(SubTable, List, List) :-
	var(SubTable), !.
'$ table_to_list_1'(SubTable, List, List1) :-
	'$ table_to_list_1'(0, SubTable, List, List1).

:- mode('$ table_to_list_1'(A,B,C,D),(deref(A),deref(B)),
	(nonnegative(A),nonvar(B)),true,n).
'$ table_to_list_1'(Done, _, List, List) :-
	Done =:= 32.
'$ table_to_list_1'(Done, SubTable, List, List2) :-
	Done =\= 32,
	Next is Done+1,
	'$ arg 1 2 *3'(Next, SubTable, Bucket),
	'$ table_to_list_2'(Bucket, List, List1),
	'$ table_to_list_1'(Next, SubTable, List1, List2).

:- mode('$ table_to_list_2'(A,B,C),true,true,true,n).
'$ table_to_list_2'(Bucket, List, List) :-
	var(Bucket), !.
'$ table_to_list_2'([Entry|Rest], [Entry|List1], List2) :-
	'$ table_to_list_2'(Rest, List1, List2).


/*
 * '$ handle_syntax_error'(+ErrorNumber, +Blanks)
 * reports syntax errors detected during tokenising.
 */

:- mode('$ handle_syntax_error'(A,B),deref(A),(nonnegative(A),rderef(B)),true,
	n).
'$ handle_syntax_error'(ErrorNumber, Blanks) :-
	'$ syntax_error_data'(ErrorNumber, DetailTemplate),
	'$ current_output *1'(Output),
	'$ set_output 1'(user_error),
	'$ format'("~N[SYNTAX ERROR: ", [], _),
	'$ format 1'(DetailTemplate, Blanks, _),
	'$ format'("]~n", [], _),
	'$ set_output 1'(Output),
	fail.



/*
 * '$ syntax_error_data'(+ErrorNumber, -DetailTemplate)
 */

:- mode('$ syntax_error_data'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(cons(B),ground(B),rderef(B)),n).

% syntax errors detected during tokenising
'$ syntax_error_data'(100, "end of file in comment").
'$ syntax_error_data'(110, "end of file in integer").
'$ syntax_error_data'(115, "end of file in float").
'$ syntax_error_data'(120, "end of file in quoted sequence").
'$ syntax_error_data'(130, "end of file in escape sequence").

% syntax errors detected during parsing
'$ syntax_error_data'(200, "expression should follow").
'$ syntax_error_data'(210, "~a cannot begin expression").
'$ syntax_error_data'(220, "~a cannot follow expression").
'$ syntax_error_data'(230, "prefix operator ~a used improperly").
'$ syntax_error_data'(240, ", or ) should follow").
'$ syntax_error_data'(250, ", | or ] should follow").
'$ syntax_error_data'(260, "~a should follow").
'$ syntax_error_data'(270, "operator should follow").
'$ syntax_error_data'(280, "arity ~d exceeds 255").




/*
 * This code for write/1, writeq/1, write_canonical/1, print/1 and display/1
 * derives from code for write/1, writeq/1, print/1 and display/1 by Richard
 * A. O'Keefe.
 */

% write/1, write/2

:- entry(write(A),deref(A),true,true,n).
write(Term) :-
	'$ write'(Term, write, _, 1200, unknown, _).

:- entry(write(A,B),(deref(A),deref(B)),true,true,n).
write(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, write(Stream, Term)),
	'$ write'(Term, write, _, 1200, unknown, _),
	'$ set_output 1'(Output).



% writeq/1, writeq/2

:- entry(writeq(A),deref(A),true,true,n).
writeq(Term) :-
	'$ write'(Term, writeq, _, 1200, unknown, _).

:- entry(writeq(A,B),(deref(A),deref(B)),true,true,n).
writeq(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, writeq(Stream, Term)),
	'$ write'(Term, writeq, _, 1200, unknown, _),
	'$ set_output 1'(Output).



% write_canonical/1, write_canonical/2

:- entry(write_canonical(A),deref(A),true,true,n).
write_canonical(Term) :-
	'$ write'(Term, write_canonical, _, 1200, unknown, _).

:- entry(write_canonical(A,B),(deref(A),deref(B)),true,true,n).
write_canonical(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, write_canonical(Stream, Term)),
	'$ write'(Term, write_canonical, _, 1200, unknown, _),
	'$ set_output 1'(Output).



% print/1, print/2

:- entry(print(A),deref(A),true,true,n).
print(Term) :-
	'$ write'(Term, print, _, 1200, unknown, _).

:- entry(print(A,B),(deref(A),deref(B)),true,true,n).
print(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, print(Stream, Term)),
	'$ write'(Term, print, _, 1200, unknown, _),
	'$ set_output 1'(Output).



% display/1

:- entry(display(A),deref(A),true,true,n).
display(Term) :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	'$ write'(Term, display, _, 1200, unknown, _),
	'$ set_output 1'(Output).



/*
 * '$ write'(?Term, +Style, ?Escapes, +MaxPrec, +Class0, -Class)
 * writes Term to the current output stream in style Style with or without
 * Escapes, if Style is writeq or write_canonical, in a context of maximum
 * precedence MaxPrec (terms of higher precedence must be enclosed in
 * parentheses), where the character just written is of class Class0.
 * The last character it writes is of class Class.
 */

:- mode('$ write'(A,B,C,D,E,F),(deref(A),deref(B),deref(D),uninit(F)),
	(atom(B),nonnegative(D),ground(E),rderef(E)),(ground(F),rderef(F)),n).
'$ write'(Var, _, _, _, Class0, alpha) :-
	var(Var), !,
	'$ maybe_space'(Class0, alpha),
	'$ write_var'(Var).
'$ write'(Term, print, _, _, _, unknown) :-
	( '$ current_predicate *1 2'(_, print_hook(_)) ->
	    call(print_hook(Term)), !
	; '$ current_predicate *1 2'(_, portray(_)) ->
	    call(portray(Term)), !
	).
'$ write'(Number, _, _, _, Class0, alpha) :-
	number(Number), Number < 0, !,
	'$ maybe_space'(Class0, symbol),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write'(Number, _, _, _, Class0, alpha) :-
	number(Number), !,
	'$ maybe_space'(Class0, alpha),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write'(Atom, Style, Escapes, MaxPrec, Class0, Class) :-
	atom(Atom),
	(  '$ current_op *1 2 3'(OpPrec, fx, Atom)
	;  '$ current_op *1 2 3'(OpPrec, fy, Atom)
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ write_atom'(Atom, Style, Escapes, Class1, Class2),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class2, Class).
'$ write'(Atom, Style, Escapes, _, Class0, Class) :-
	atom(Atom), !,
	'$ write_atom'(Atom, Style, Escapes, Class0, Class).
'$ write'(Term, write_canonical, Escapes, _, Class0, punctuation) :- !,
	'$ functor 1 *2 *3'(Term, Atom, Arity),
	'$ write_atom'(Atom, write_canonical, Escapes, Class0, _),
	'$ write_args'(0, Arity, Term, 0'(, write_canonical, Escapes).
'$ write'(Term, display, _, _, Class0, punctuation) :- !,
	'$ functor 1 *2 *3'(Term, Atom, Arity),
	'$ write_atom'(Atom, display, _, Class0, _),
	'$ write_args'(0, Arity, Term, 0'(, display, _).
'$ write'('$VAR'(N), _, _, _, Class0, alpha) :-
	nonnegative(N), !,
	'$ maybe_space'(Class0, alpha),
	Letter is (N mod 26)+0'A,
	'@ put'(Letter),
	( N < 26 -> true
	; Rest is N//26,
	  '$ number_chars 1 *2'(Rest, Name),
	  '$ write_name'(Name)
	).
'$ write'([Head|Tail], Style, Escapes, _, _, punctuation) :- !,
	'@ put'(0'[),
	'$ write'(Head, Style, Escapes, 999, punctuation, _),
	'$ write_tail'(Tail, Style, Escapes).
'$ write'({Term}, Style, Escapes, _, _, punctuation) :- !,
	'@ put'(0'{),
	'$ write'(Term, Style, Escapes, 1200, punctuation, _),
	'@ put'(0'}).
'$ write'(Term, Style, Escapes, MaxPrec, Class0, Class) :-
	'$ functor 1 *2 *3'(Term, Atomic, Arity),
	'$ write'(Arity, Atomic, Term, Style, Escapes, MaxPrec, Class0, Class).


/*
 * '$ write_var'(?Var)
 */

:- mode('$ write_var'(A),deref(A),var(A),true,n).
'$ write_var'(Var) :-
#if NOFOREIGN
	'@ put'(0'_).
#else
	'@ put'(0'_),
	'$ call_foreign'('! var_number'(Var, Number)),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
#endif


/*
 * '$ write_atom'(+Atom, +Style, ?Escapes, +Class0, -Class)
 */

:- mode('$ write_atom'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_atom'([], _, _, _, punctuation) :- !,
	'@ put'(0'[), '@ put'(0']).
'$ write_atom'({}, _, _, _, punctuation) :- !,
	'@ put'(0'{), '@ put'(0'}).
'$ write_atom'(Atom, Style, Escapes, Class0, Class) :-
	'$ write'(Atom, Style, Escapes, Class0, Class).


/*
 * '$ write_prefix_op'(+Op, +Style, ?Escapes, +Class0, -Class)
 */

:- mode('$ write_prefix_op'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_prefix_op'([], _, _, _, punctuation) :- !,
	'@ put'(0'[), '@ put'(0']).
'$ write_prefix_op'({}, _, _, _, punctuation) :- !,
	'@ put'(0'{), '@ put'(0'}).
'$ write_prefix_op'(Op, Style, Escapes, Class0, Class) :-
	'$ write'(Op, Style, Escapes, Class0, Class).


/*
 * '$ write_postfix_op'(+Op, +Style, ?Escapes, +Class0, -Class)
 */

:- mode('$ write_postfix_op'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_postfix_op'(Op, Style, Escapes, Class0, Class) :-
	'$ write'(Op, Style, Escapes, Class0, Class).


/*
 * '$ write_infix_op'(+Op, +Style, ?Escapes, +Class0, -Class)
 */

:- mode('$ write_infix_op'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_infix_op'(',', _, _, _, punctuation) :- !,
	'@ put'(0',).
'$ write_infix_op'(Op, Style, Escapes, Class0, Class) :-
	'$ write'(Op, Style, Escapes, Class0, Class).


/*
 * '$ write'(+Atom, +Style, ?Escapes, +Class0, -Class)
 */

:- mode('$ write'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),true,n).
'$ write'(;, _, _, _, solo) :- !,
	'@ put'(0';).
'$ write'(!, _, _, _, solo) :- !,
	'@ put'(0'!).
'$ write'(., Style, _, Class0, Class) :- !,
	(  ( Style == writeq ; Style == write_canonical ),
	   Class = quote,
	   '$ maybe_space'(Class0, quote),
	   '@ put'(0''),
	   '@ put'(0'.),
	   '@ put'(0'')
	;  Class = symbol,
	   '$ maybe_space'(Class0, symbol),
	   '@ put'(0'.)
	), !.
'$ write'(Atom, Style, Escapes, Class0, Class) :-
	'$ atom_chars 1 *2'(Atom, Name),
	(  '$ classify_name'(Name, Class),
	   '$ maybe_space'(Class0, Class),
	   '$ write_name'(Name)
	;  ( Style == writeq ; Style == write_canonical ),
	   Class = quote,
	   '$ maybe_space'(Class0, Class),
	   '@ put'(0''),
	   '$ write_name'(Name, Escapes),
	   '@ put'(0'')
	;  '$ classify_first_and_last'(Name, Class1, Class),
	   '$ maybe_space'(Class0, Class1),
	   '$ write_name'(Name)
	;  Class = Class0
	), !.


/*
 * '$ classify_name'(+Name, -Class)
 * determines whether Name is a sequence of alpha characters starting with
 * a lowercase letter (Class = alpha) or symbol characters like #, $ and &
 * (Class = symbol) other than one beginning with the comment delimiter /*.
 * It fails if Name is neither, which means Name must be quoted to be read
 * back.
 */

:- mode('$ classify_name'(A,B),uninit(B),(list(A),ground(A),rderef(A)),
	(atom(B),deref(B)),n).
'$ classify_name'([Char|Name], alpha) :-
	Char >= 0'a, Char =< 0'z, !,
	'$ classify_alpha_tail'(Name).
'$ classify_name'([0'/, 0'*|_], _) :- !,
	fail.
'$ classify_name'([Char|Name], symbol) :-
	'$ symbol_char'(Char),
	'$ classify_symbol_tail'(Name).

:- mode('$ classify_alpha_tail'(A),true,(list(A),ground(A),rderef(A)),true,n).
'$ classify_alpha_tail'([]).
'$ classify_alpha_tail'([Char|Name]) :-
	(  Char >= 0'a, Char =< 0'z
	;  Char >= 0'A, Char =< 0'Z
	;  Char >= 0'0, Char =< 0'9
	;  Char =:= 0'_
	), !,
	'$ classify_alpha_tail'(Name).

:- mode('$ classify_symbol_tail'(A),true,(list(A),ground(A),rderef(A)),true,n).
'$ classify_symbol_tail'([]).
'$ classify_symbol_tail'([Char|Name]) :-
	'$ symbol_char'(Char),
	'$ classify_symbol_tail'(Name).


/*
 * '$ classify_first_and_last'(+Name, -Class1, -Class)
 * determines the classes of the first and last characters of Name.
 * It fails if Name is [].
 */

:- mode('$ classify_first_and_last'(A,B,C),(uninit(B),uninit(C)),
	(list(A),ground(A),rderef(A)),(atom(B),deref(B),atom(C),deref(C)),n).
'$ classify_first_and_last'([Char1|Name], Class1, Class) :-
	( '$ symbol_char'(Char1) ->
	    Class1 = symbol
	; ( Char1 =:= 0'; ; Char1 =:= 0'! ) ->
	    Class1 = solo
	; ( Char1 =:= 0'" ; Char1 =:= 0'' ) ->
	    Class1 = quote
	; '$ punctuation_char'(Char1) ->
	    Class1 = punctuation
	; ( Char1 < 0'! ; Char1 > 0'~ ) ->
	    Class1 = layout
	; Class1 = alpha
	),
	(  '$ classify_last'(Name, Class)
	;  Class = Class1
	), !.

:- mode('$ classify_last'(A,B),uninit(B),(list(A),ground(A),rderef(A)),
	(atom(B),deref(B)),n).
'$ classify_last'([Char], Class) :- !,
	( '$ symbol_char'(Char) ->
	    Class = symbol
	; ( Char =:= 0'; ; Char =:= 0'! ) ->
	    Class = solo
	; ( Char =:= 0'" ; Char =:= 0'' ) ->
	    Class = quote
	; '$ punctuation_char'(Char) ->
	    Class = punctuation
	; ( Char < 0'! ; Char > 0'~ ) ->
	    Class = layout
	; Class = alpha
	).
'$ classify_last'([_|Name], Class) :-
	'$ classify_last'(Name, Class).


/*
 * '$ write_name'(+Name)
 */

:- mode('$ write_name'(A),true,(list(A),ground(A)),true,n).
'$ write_name'([]).
'$ write_name'([Char|Name]) :-
	'@ put'(Char),
	'$ write_name'(Name).


/*
 * '$ write_name'(+Name, ?Escapes)
 */

:- mode('$ write_name'(A,B),true,(list(A),ground(A)),true,n).
'$ write_name'([], _).
'$ write_name'([0|_], _) :- !.
'$ write_name'([0''|Name], Escapes) :- !,
	'@ put'(0''), '@ put'(0''),
	'$ write_name'(Name, Escapes).
'$ write_name'([Char|Name], Escapes) :-
	'$ is_escape_candidate'(Char, Escape), !,
	( nonvar(Escapes) -> true
	; '$ prolog_flag 1'(character_escapes, Escapes)
	),
	( Escapes == on ->
	    '$ write_name'(Escape)
	; % Escapes == off ->
	    '@ put'(Char)
	),
	'$ write_name'(Name, Escapes).
'$ write_name'([Char|Name], Escapes) :-
	'@ put'(Char),
	'$ write_name'(Name, Escapes).

:- mode('$ is_escape_candidate'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(deref(A),list(B),ground(B),rderef(B)),n).
'$ is_escape_candidate'(1,  "\^A").
'$ is_escape_candidate'(2,  "\^B").
'$ is_escape_candidate'(3,  "\^C").
'$ is_escape_candidate'(4,  "\^D").
'$ is_escape_candidate'(5,  "\^E").
'$ is_escape_candidate'(6,  "\^F").
'$ is_escape_candidate'(7,  "\^G").
'$ is_escape_candidate'(8,  "\b" ).
'$ is_escape_candidate'(10, "\n" ).
'$ is_escape_candidate'(11, "\v" ).
'$ is_escape_candidate'(12, "\f" ).
'$ is_escape_candidate'(13, "\r" ).
'$ is_escape_candidate'(14, "\^N").
'$ is_escape_candidate'(15, "\^O").
'$ is_escape_candidate'(16, "\^P").
'$ is_escape_candidate'(17, "\^Q").
'$ is_escape_candidate'(18, "\^R").
'$ is_escape_candidate'(19, "\^S").
'$ is_escape_candidate'(20, "\^T").
'$ is_escape_candidate'(21, "\^U").
'$ is_escape_candidate'(22, "\^V").
'$ is_escape_candidate'(23, "\^W").
'$ is_escape_candidate'(24, "\^X").
'$ is_escape_candidate'(25, "\^Y").
'$ is_escape_candidate'(26, "\^Z").
'$ is_escape_candidate'(27, "\e" ).
'$ is_escape_candidate'(28, "\^\").
'$ is_escape_candidate'(29, "\^]").
'$ is_escape_candidate'(30, "\^^").
'$ is_escape_candidate'(31, "\^_").
'$ is_escape_candidate'(127, "\d").
'$ is_escape_candidate'(0'\, "\\").


/*
 * '$ write_tail'(+Tail, +Style, ?Escapes)
 */

:- mode('$ write_tail'(A,B,C),(deref(A),deref(B)),atom(B),true,n).
'$ write_tail'(Var, _, _) :-
	var(Var), !,					% |Var]
	'@ put'(0'|),
	'$ write_var'(Var),
	'@ put'(0']).
'$ write_tail'([], _, _) :- !,				% ]
	'@ put'(0']).
'$ write_tail'([Head|Tail], Style, Escapes) :- !,	% ,Head
	'@ put'(0',),
	'$ write'(Head, Style, Escapes, 999, punctuation, _),
	'$ write_tail'(Tail, Style, Escapes).
'$ write_tail'(Term, Style, Escapes) :-			% |Term]
	'@ put'(0'|),
	'$ write'(Term, Style, Escapes, 999, punctuation, _),
	'@ put'(0']).


/*
 * '$ write_args'(+Done, +Arity, +Term, +Separator, +Style, ?Escapes)
 * writes the arguments of Term with Arity arguments in Style given that
 * Done arguments have been written already.  Separator is 0'( initially
 * and 0', subsequently.
 */

:- mode('$ write_args'(A,B,C,D,E,F),(deref(A),deref(B),deref(C),deref(D),
	deref(E)),(nonnegative(A),nonnegative(B),compound(C),nonnegative(D),
	atom(E)),true,n).
'$ write_args'(Done, Arity, _, _, _, _) :-
	Done =:= Arity,
	'@ put'(0')).
'$ write_args'(Done, Arity, Term, Separator, Style, Escapes) :-
	Done =\= Arity,
	'@ put'(Separator),
	Next is Done+1,
	'$ arg 1 2 *3'(Next, Term, Arg),
	'$ write'(Arg, Style, Escapes, 999, punctuation, _),
	'$ write_args'(Next, Arity, Term, 0',, Style, Escapes).


/*
 * '$ write'(+Arity, +Atom, +Term, +Style, ?Escapes, +MaxPrec, +Class0, -Class)
 */

:- mode('$ write'(A,B,C,D,E,F,G,H),(deref(A),deref(B),deref(C),deref(D),
	deref(F),uninit(H)),(nonnegative(A),atom(B),structure(C),atom(D),
	nonnegative(F),ground(G),rderef(G)),true,n).
'$ write'(1, Atom, Term, Style, Escapes, MaxPrec, Class0, Class) :-
	(  '$ current_op *1 2 3'(OpPrec, fx, Atom),
	   MaxRightPrec is OpPrec-1
	;  '$ current_op *1 2 3'(OpPrec, fy, Atom),
	   MaxRightPrec = OpPrec
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ write_prefix_op'(Atom, Style, Escapes, Class1, Class2),
	'$ arg 1 2 *3'(1, Term, Arg),
	'$ write'(Arg, Style, Escapes, MaxRightPrec, Class2/prefix_op, Class3),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class3, Class).
'$ write'(2, Atom, Term, Style, Escapes, MaxPrec, Class0, Class) :-
	(  '$ current_op *1 2 3'(OpPrec, xfx, Atom),
	   MaxLeftPrec is OpPrec-1,
	   MaxRightPrec = MaxLeftPrec
	;  '$ current_op *1 2 3'(OpPrec, xfy, Atom),
	   MaxLeftPrec is OpPrec-1,
	   MaxRightPrec = OpPrec
	;  '$ current_op *1 2 3'(OpPrec, yfx, Atom),
	   MaxLeftPrec = OpPrec,
	   MaxRightPrec is OpPrec-1
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ arg 1 2 *3'(1, Term, Arg1),
	'$ write'(Arg1, Style, Escapes, MaxLeftPrec, Class1, Class2),
	'$ write_infix_op'(Atom, Style, Escapes, Class2, Class3),
	'$ arg 1 2 *3'(2, Term, Arg2),
	'$ write'(Arg2, Style, Escapes, MaxRightPrec, Class3, Class4),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class4, Class).
'$ write'(1, Atom, Term, Style, Escapes, MaxPrec, Class0, Class) :-
	(  '$ current_op *1 2 3'(OpPrec, xf, Atom),
	   MaxLeftPrec is OpPrec-1
	;  '$ current_op *1 2 3'(OpPrec, yf, Atom),
	   MaxLeftPrec = OpPrec
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ arg 1 2 *3'(1, Term, Arg),
	'$ write'(Arg, Style, Escapes, MaxLeftPrec, Class1, Class2),
	'$ write_postfix_op'(Atom, Style, Escapes, Class2, Class3),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class3, Class).
'$ write'(Arity, Atom, Term, Style, Escapes, _, Class0, punctuation) :-
	'$ write_atom'(Atom, Style, Escapes, Class0, _),
	'$ write_args'(0, Arity, Term, 0'(, Style, Escapes).


/*
 * '$ maybe_space'(+Class0, +Class)
 * writes spaces as needed to assure that successive tokens do not run into
 * each other.
 */

:- mode('$ maybe_space'(A,B),deref(B),(ground(A),rderef(A),atom(B)),true,n).
%'$ maybe_space'(punctuation/_, _) :- !. % RCH 2/7/93
'$ maybe_space'(alpha/_, _) :- !, % RCH 3/23/93
	'@ put'(0' ).
'$ maybe_space'(Class/_, Class) :- !,
	'@ put'(0' ).
%'$ maybe_space'(_/_, _) :- !. % RCH 2/7/93
'$ maybe_space'(punctuation, _) :- !.
'$ maybe_space'(Class, Class) :- !,
	'@ put'(0' ).
'$ maybe_space'(_, _).


/*
 * '$ maybe_open_parenthesis'(+OpPrec, +MaxPrec, +Class0, -Class)
 * writes a space and/or an opening parenthesis if the context requires it.
 */

:- mode('$ maybe_open_parenthesis'(A,B,C,D),(deref(A),deref(B),uninit(D)),
        (nonnegative(A),nonnegative(B),ground(C),rderef(C)),
        (ground(D),rderef(D)),n).
'$ maybe_open_parenthesis'(OpPrec, MaxPrec, _/prefix_op, punctuation) :-
        OpPrec > MaxPrec, !,
        '@ put'(0' ),
        '@ put'(0'().
'$ maybe_open_parenthesis'(_, _, Class/prefix_op, Class/prefix_op) :- !.
'$ maybe_open_parenthesis'(OpPrec, MaxPrec, _, punctuation) :-
        OpPrec > MaxPrec, !,
        '@ put'(0'().
'$ maybe_open_parenthesis'(_, _, Class, Class).


/*
 * '$ maybe_close_parenthesis'(+OpPrec, +MaxPrec, +Class0, -Class)
 * writes a closing parenthesis if the context requires it.
 */

:- mode('$ maybe_close_parenthesis'(A,B,C,D),(deref(A),deref(B),uninit(D)),
	(nonnegative(A),nonnegative(B),ground(C),rderef(C)),true,n).
:- mode('$ maybe_close_parenthesis'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit(D)),(A>0,nonnegative(B),atom(C)),(atom(D),deref(D)),n).
'$ maybe_close_parenthesis'(OpPrec, MaxPrec, _, punctuation) :-
	OpPrec > MaxPrec, !,
	'@ put'(0')).
'$ maybe_close_parenthesis'(_, _, Class, Class).




/*
 * '$ symbol_char'(+C)
 */

:- mode('$ symbol_char'(A),deref(A),nonnegative(A),true,n).
'$ symbol_char'(0'#).
'$ symbol_char'(0'$).
'$ symbol_char'(0'&).
'$ symbol_char'(0'*).
'$ symbol_char'(0'+).
'$ symbol_char'(0'-).
'$ symbol_char'(0'.).
'$ symbol_char'(0'/).
'$ symbol_char'(0':).
'$ symbol_char'(0'<).
'$ symbol_char'(0'=).
'$ symbol_char'(0'>).
'$ symbol_char'(0'?).
'$ symbol_char'(0'@).
'$ symbol_char'(0'\).
'$ symbol_char'(0'^).
'$ symbol_char'(0'`).
'$ symbol_char'(0'~).



/*
 * '$ punctuation_char'(+C)
 */

:- mode('$ punctuation_char'(A),deref(A),nonnegative(A),true,n).
'$ punctuation_char'(0'().
'$ punctuation_char'(0')).
'$ punctuation_char'(0',).
'$ punctuation_char'(0'[).
'$ punctuation_char'(0']).
'$ punctuation_char'(0'{).
'$ punctuation_char'(0'|).
'$ punctuation_char'(0'}).




% portray_clause/1

:- entry(portray_clause(A),deref(A),true,true,n).
portray_clause(Clause) :-
	'@ make_copy'(Clause, Copy),
	'$ numbervars 2 *3'(Copy, 0, _),
	'$ prolog_clause'(Copy, Head, Body),
	'$ portray_clause'(Head, Body).

:- mode('$ portray_clause'(A,B),true,(ground(A),ground(B)),true,n).
'$ portray_clause'(Head, true) :- !,
	'$ write'(Head, writeq, _, 1200, unknown, Class),
	'$ maybe_space'(Class, symbol),
	'@ put'(0'.),
	nl.
'$ portray_clause'(Head, !) :- !,
	'$ write'(Head, writeq, _, 1200, unknown, _),
	'$ write_name'(" :- !."),
	nl.
'$ portray_clause'(Head, (!, Body1)) :- !,
	'$ write'(Head, writeq, _, 1200, unknown, _),
	'$ write_name'(" :- !,"),
	nl,
	'$ tab'(8),
	'$ portray_body'(Body1, 1000, 8, Class),
	'$ maybe_space'(Class, symbol),
	'@ put'(0'.),
	nl.
'$ portray_clause'(Head, Body) :-
	'$ write'(Head, writeq, _, 1200, unknown, _),
	'$ write_name'(" :-"),
	nl,
	'$ tab'(8),
	'$ portray_body'(Body, 1000, 8, Class),
	'$ maybe_space'(Class, symbol),
	'@ put'(0'.),
	nl.

:- mode('$ portray_body'(A,B,C,D),(deref(B),deref(C),uninit(D)),
	(ground(A),nonnegative(B),nonnegative(C)),(ground(D),rderef(D)),n).
'$ portray_body'((A, B), MaxPrec, Indent, Class) :- !,
	( 1000 > MaxPrec ->
	    Indent1 is Indent+2,
	    '$ write_name'("( "),
	    '$ portray_body'(A, 999, Indent1, _),
	    '@ put'(0',),
	    nl,
	    '$ tab'(Indent1),
	    '$ portray_body'(B, 1000, Indent1, _),
	    nl,
	    '$ tab'(Indent),
	    '@ put'(0')),
	    Class = punctuation
	; '$ portray_body'(A, 999, Indent, _),
	  '@ put'(0',),
	  nl,
	  '$ tab'(Indent),
	  '$ portray_body'(B, 1000, Indent, Class)
	).
'$ portray_body'((A ; B), MaxPrec, Indent, Class) :- !,
	( 1100 > MaxPrec ->
	    Indent1 is Indent+2,
	    '$ write_name'("( "),
	    '$ portray_body'(A, 1099, Indent1, _),
	    nl,
	    '$ tab'(Indent),
	    '$ write_name'("; "),
	    '$ portray_body'(B, 1100, Indent1, _),
	    nl,
	    '$ tab'(Indent),
	    '@ put'(0')),
	    Class = punctuation
	; Indent1 is Indent-2,
	  '$ portray_body'(A, 1099, Indent, _),
	  nl,
	  '$ tab'(Indent1),
	  '$ write_name'("; "),
	  '$ portray_body'(B, 1100, Indent, Class)
	).
'$ portray_body'((A -> B), MaxPrec, Indent, Class) :- !,
	( 1050 > MaxPrec ->
	    Indent1 is Indent+2,
	    Indent2 is Indent+4,
	    '$ write_name'("( "),
	    '$ portray_body'(A, 1049, Indent1, _),
	    '$ write_name'(" ->"),
	    nl,
	    '$ tab'(Indent2),
	    '$ portray_body'(B, 1050, Indent2, _),
	    nl,
	    '$ tab'(Indent),
	    '@ put'(0')),
	    Class = punctuation
	; Indent1 is Indent+2,
	  '$ portray_body'(A, 1049, Indent, _),
	  '$ write_name'(" ->"),
	  nl,
	  '$ tab'(Indent1),
	  '$ portray_body'(B, 1050, Indent1, Class)
	).
'$ portray_body'(A, MaxPrec, _, Class) :-
	'$ write'(A, writeq, _, MaxPrec, layout, Class).




% format/2, format/3

:- entry(format(A,B),(deref(A),deref(B)),true,true,n).
format(Control, Args) :-
	'$ format_1'(Control, Args, format(Control, Args)).

:- entry(format(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
format(Stream, Control, Args) :-
	'$ current_output *1'(Output),
	Goal = format(Stream, Control, Args),
	'$ set_output'(Stream, Goal),
	( '$ format_1'(Control, Args, Goal) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).

:- mode('$ format_1'(A,B,C),(deref(A),deref(B)),true,true,n).
'$ format_1'(Control, Args, Goal) :-
	atom(Control), !,
	'$ atom_chars 1 *2'(Control, ControlString),
	'$ format 1'(ControlString, Args, Goal).
'$ format_1'(Control, Args, Goal) :-
	'$ is_proper_chars'(Control), !,
	'$ format 1'(Control, Args, Goal).
'$ format_1'(Control, _, Goal) :-
	'$ is_partial_chars'(Control), !,
	'$ handle_error'(500, [], Goal).
'$ format_1'(Control, _, Goal) :-
	'$ handle_error'(190, [Control], Goal).

:- mode('$ format 1'(A,B,C),(deref(A),deref(B)),(list(A),ground(A)),true,n).
'$ format 1'(ControlString, Args, Goal) :-
	list(Args), !,
	'$ format'(ControlString, Args, Goal).
'$ format 1'(ControlString, Args, Goal) :-
	'$ format'(ControlString, [Args], Goal).

:- mode('$ format'(A,B,C),(deref(A),deref(B)),(list(A),ground(A),list(B)),true,
	n).
'$ format'([], [], _) :- !.
'$ format'([], _, Goal) :- !,
	'$ handle_error'(325, [], Goal).
'$ format'([0'~|Cs], Args, Goal) :- !,
	'$ control_option'(Cs, Args, Goal).
'$ format'([C|Cs], Args, Goal) :-
	'@ put'(C),
	'$ format'(Cs, Args, Goal).

:- mode('$ control_option'(A,B,C),(deref(A),deref(B)),
	(list(A),ground(A),list(B)),true,n).
'$ control_option'([0'~|Cs], Args, Goal) :- !,
	'@ put'(0'~),
	'$ format'(Cs, Args, Goal).
'$ control_option'([0'N|Cs], Args, Goal) :- !,
	'$ current_output *1'(Output),
	'$ stream_property 1 *2'(Output, line_position, LinePosition),
	( LinePosition =\= 0 ->
	    nl
	; true
	),
	'$ format'(Cs, Args, Goal).
'$ control_option'([0'a|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    ( atom(A) ->
		write(A),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(160, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'i|Cs], Args, Goal) :- !,
	( Args = [_|As] ->
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'k|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    write_canonical(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'p|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    print(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'q|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    writeq(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'w|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    write(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'*|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    ( nonnegative(A) ->
		'$ control_option_with_arg_?'(A, Cs, As, Goal, [0'~, 0'*])
	    ; '$ handle_error'(110, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'(ControlString, Args, Goal) :-
	'$ control_option'(_, ControlString, Args, Goal, Rest, [0'~|Rest]).

:- mode('$ control_option'(A,B,C,D,E,F),(deref(A),deref(B),deref(C)),
	(list(B),ground(B),list(C)),true,n).
'$ control_option'(I, [C|Cs], Args, Goal, [C|Rest], Prefix) :-
	C >= 0'0, C =< 0'9, !,
	( nonnegative(I) ->
	    J is (I*10)+(C-0'0)
	; J is C-0'0
	),
	'$ control_option'(J, Cs, Args, Goal, Rest, Prefix).
'$ control_option'(I, ControlString, Args, Goal, [], Prefix) :-
	'$ control_option_with_arg_?'(I, ControlString, Args, Goal, Prefix).

:- mode('$ control_option_with_arg_?'(A,B,C,D,E),(deref(A),deref(B),deref(C)),
	(list(B),ground(B),list(C)),true,n).
'$ control_option_with_arg_?'(I, [0'n|Cs], Args, Goal, _) :- !,
	( nonnegative(I) ->
	    ( I =\= 0,
	      '$ between'(1, I, _),
	      nl,
	      fail
	    ; true
	    )
	; % default I is 1
	  nl
	),
	'$ format'(Cs, Args, Goal).
'$ control_option_with_arg_?'(I, [0'c|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( nonnegative(A), A =< 127 ->
		( nonnegative(I) ->
		    ( I =\= 0,
		      '$ between'(1, I, _),
		      '@ put'(A),
		      fail
		    ; true
		    )
		; % default I is 1
		  '@ put'(A)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(130, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'd|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    '$ integer_to_chars'(A, d(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 0
		  '$ integer_to_chars'(A, d(0), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'D|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    '$ integer_to_chars'(A, 'D'(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 0
		  '$ integer_to_chars'(A, 'D'(0), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'e|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( float(A) ->
#if FLOAT
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A, e(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A, e(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A, e(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; integer(A) ->
#if FLOAT
		A1 is float(A),
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A1, e(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A1, e(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A1, e(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; '$ handle_error'(150, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'E|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( float(A) ->
#if FLOAT
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A, 'E'(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A, 'E'(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A, 'E'(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; integer(A) ->
#if FLOAT
		A1 is float(A),
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A1, 'E'(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A1, 'E'(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A1, 'E'(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; '$ handle_error'(150, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'f|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( float(A) ->
#if FLOAT
		( nonnegative(I) ->
		    '$ float_to_chars'(A, f(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A, f(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; integer(A) ->
#if FLOAT
		A1 is float(A),
		( nonnegative(I) ->
		    '$ float_to_chars'(A1, f(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A1, f(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; '$ handle_error'(150, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'r|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    ( I >= 2, I =< 36 ->
			'$ integer_to_chars'(A, r(I), [], Name),
			'$ write_name'(Name)
		    ; '$ handle_error'(315, I, Goal)
		    )
		; % default I is 8
		  '$ integer_to_chars'(A, r(8), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'R|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    ( I >= 2, I =< 36 ->
			'$ integer_to_chars'(A, 'R'(I), [], Name),
			'$ write_name'(Name)
		    ; '$ handle_error'(315, I, Goal)
		    )
		; % default I is 8
		  '$ integer_to_chars'(A, 'R'(8), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0's|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( '$ is_proper_chars'(A) ->
		( nonnegative(I) ->
		    '$ write_prefix'(I, A)
		; % default I is length of string
		  '$ write_name'(A)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(195, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(_, [C|_], _, Goal, Prefix) :- !,
	'$ handle_error'(310, [Prefix, 1, C], Goal).
'$ control_option_with_arg_?'(_, _, _, Goal, Prefix) :-
	'$ handle_error'(310, [Prefix, 0, 0], Goal).

:- mode('$ write_prefix'(A,B),(deref(A),deref(B)),
	(nonnegative(A),list(B),ground(B)),true,n).
'$ write_prefix'(0, _) :- !.
'$ write_prefix'(_, []).
'$ write_prefix'(I, [C|Cs]) :-
	I1 is I-1,
	'@ put'(C),
	'$ write_prefix'(I1, Cs).




% get0/1, get0/2, ttyget0/1

:- entry(get0(A),deref(A),true,integer(A),n).
get0(Char) :-
	'$ current_input *1'(Stream),
	'$ get0'(Stream, Char, get0(Char)).

:- entry(get0(A,B),(deref(A),deref(B)),true,integer(B),n).
get0(Stream, Char) :-
	'$ current_input *1'(Input),
	Goal = get0(Stream, Char),
	'$ set_input'(Stream, Goal),
	( '$ get0'(Stream, Char, Goal) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).

:- entry(ttyget0(A),deref(A),true,integer(A),n).
ttyget0(Char) :-
	'$ current_input *1'(Input),
	'$ set_input 1'(user_input),
	( '$ get0'(Stream, Char, ttyget0(Char)) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).

:- mode('$ get0'(A,B,C),deref(A),ground(A),integer(B),n).
'$ get0'(Stream, Char, Goal) :-
	var(Char), !,
	'$ get0 *1'(Stream, X, Goal), Char = X.
'$ get0'(Stream, Char, Goal) :-
	integer(Char), Char >= -1, Char =< 127, !,
	'$ get0 *1'(Stream, X, Goal), Char =:= X.
'$ get0'(_, Char, Goal) :-
	'$ handle_error'(130, [Char], Goal).

:- mode('$ get0 *1'(A,B,C),(deref(A),uninit(B)),ground(A),
	(integer(B),deref(B)),n).
'$ get0 *1'(Stream, Char, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    ( LinePosition =:= 0 ->
		'$ prompt'(Prompt),
		display(Prompt)
	    ; true
	    ),
	    '@ get0'(Char)
	; '@ get0'(Char)
	).
	



% get/1, get/2, ttyget/1

:- entry(get(A),deref(A),true,integer(A),n).
get(Char) :-
	'$ current_input *1'(Stream),
	'$ get'(Stream, Char, get(Char)).

:- entry(get(A,B),(deref(A),deref(B)),true,integer(B),n).
get(Stream, Char) :-
	'$ current_input *1'(Input),
	Goal = get(Stream, Char),
	'$ set_input'(Stream, Goal),
	( '$ get'(Stream, Char, Goal) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).

:- entry(ttyget(A),deref(A),true,integer(A),n).
ttyget(Char) :-
	'$ current_input *1'(Input),
	'$ set_input 1'(user_input),
	( '$ get'(Stream, Char, ttyget(Char)) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).

:- mode('$ get'(A,B,C),deref(A),ground(A),integer(B),n).
'$ get'(Stream, Char, Goal) :-
	var(Char), !,
	'$ get *1'(Stream, X, Goal), Char = X.
'$ get'(Stream, Char, Goal) :-
	integer(Char), Char >= -1, Char =< 127, !,
	'$ get *1'(Stream, X, Goal), Char =:= X.
'$ get'(_, Char, Goal) :-
	'$ handle_error'(130, [Char], Goal).

:- mode('$ get *1'(A,B,C),(deref(A),uninit(B)),ground(A),(integer(B),deref(B)),
	n).
'$ get *1'(Stream, Char, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    '$ prompt'(Prompt),
	    ( LinePosition =:= 0 ->
		display(Prompt)
	    ; true
	    ),
	    '$ get'(Prompt, Char)
	; '$ get'(_, Char)
	).

:- mode('$ get'(A,B),uninit(B),true,(integer(B),deref(B)),n).
'$ get'(Prompt, Char) :-
	'# repeat',
	    '@ get0'(Char),
	    ( Char >= 0'!, Char =< 0'~
	    ; Char =:= -1
	    ; Char =:= 10,
	      nonvar(Prompt),
	      display(Prompt),
	      fail
	    ),
	!.




% skip/1, skip/2, ttyskip/1

:- entry(skip(A),deref(A),true,true,n).
skip(Number) :-
	'$ current_input *1'(Stream),
	'$ skip'(Stream, Number, skip(Number)).

:- entry(skip(A,B),(deref(A),deref(B)),true,true,n).
skip(Stream, Number) :-
	'$ current_input *1'(Input),
	Goal = skip(Stream, Number),
	'$ set_input'(Stream, Goal),
	( '$ skip'(Stream, Number, Goal) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).

:- entry(ttyskip(A),deref(A),true,true,n).
ttyskip(Number) :-
	'$ current_input *1'(Input),
	'$ set_input 1'(user_input),
	( '$ skip'(Stream, Number, ttyskip(Number)) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).

:- mode('$ skip'(A,B,C),deref(A),ground(A),integer(B),n).
'$ skip'(Stream, Number, Goal) :-
	ground(Number), !,
	'$ skip_1'(Stream, Number, Goal).
'$ skip'(_, _, Goal) :-
	'$ handle_error'(500, [], Goal).

:- mode('$ skip_1'(A,B,C),(deref(A),deref(B)),(ground(A),ground(B)),true,n).
'$ skip_1'(Stream, Number, Goal) :-
	'$ integer_is'(Char, Number), nonnegative(Char), Char =< 127, !,
	'$ skip 1'(Stream, Char, Goal).
'$ skip_1'(_, Number, Goal) :-
	'$ handle_error'(105, [Number], Goal).

:- mode('$ skip 1'(A,B,C),(deref(A),deref(B)),(ground(A),nonnegative(B)),true,
	n).
'$ skip 1'(Stream, Char, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    '$ prompt'(Prompt),
	    ( LinePosition =:= 0 ->
		display(Prompt)
	    ; true
	    ),
	    '$ skip_2'(Prompt, Char, Goal)
	; '$ skip_2'(_, Char, Goal)
	).

:- mode('$ skip_2'(A,B,C),deref(B),nonnegative(B),true,n).
'$ skip_2'(Prompt, Char, Goal) :-
	'# repeat',
	    '@ get0'(X),
	    ( X =:= Char
	    ; X =:= -1, '$ handle_error'(680, [], Goal)
	    ; X =:= 10,
	      nonvar(Prompt),
	      display(Prompt),
	      fail
	    ),
	!.




% prompt/2

:- entry(prompt(A,B),(deref(A),deref(B)),true,atom(A),n).
prompt(Old, New) :-
	var(New), !,
	( '$ compare 1'(=, New, Old) ->
	    '$ prompt'(X), Old = X
	; '$ handle_error'(500, [], prompt(Old, New))
	).
prompt(Old, New) :-
	atom(New), !,
	'$ prompt 2'(Old, New).
prompt(Old, New) :-
	'$ handle_error'(160, [New], prompt(Old, New)).

:- mode('$ prompt 2'(A,B),(deref(A),deref(B)),atom(B),true,n).
'$ prompt 2'(Old, New) :-
	'# recorded 1 *2 *3'('$ prompt', P, RefId), !, Old = P,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ prompt', New, _)
	).
'$ prompt 2'('|: ', '|: ') :- !.
'$ prompt 2'('|: ', New) :-
	'$ record 1 *3'(a, '$ prompt', New, _).

:- mode('$ prompt'(A),uninit(A),true,(atom(A),deref(A)),n).
'$ prompt'(Prompt) :-
	'# recorded 1 *2 *3'('$ prompt', Prompt, _), !.
'$ prompt'('|: ').




% put/1, put/2, ttyput/1

:- entry(put(A),deref(A),true,true,n).
put(Number) :-
	'$ put'(Number, put(Number)).

:- entry(put(A,B),(deref(A),deref(B)),true,true,n).
put(Stream, Number) :-
	'$ current_output *1'(Output),
	Goal = put(Stream, Number),
	'$ set_output'(Stream, Goal),
	( '$ put'(Number, Goal) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).

:- entry(ttyput(A),deref(A),true,true,n).
ttyput(Number) :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	( '$ put'(Number, ttyput(Number)) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).

:- mode('$ put'(A,B),deref(A),true,true,n).
'$ put'(Number, Goal) :-
	ground(Number), !,
	'$ put_1'(Number, Goal).
'$ put'(_, Goal) :-
	'$ handle_error'(500, [], Goal).

:- entry('$ put_1'(A,B),deref(A),ground(A),true,n).
'$ put_1'(Number, _) :-
	'$ integer_is'(Char, Number), nonnegative(Char), Char =< 127, !,
	'@ put'(Char).
'$ put_1'(Number, Goal) :-
	'$ handle_error'(135, [Number], Goal).




% nl/0, nl/1, ttynl/0

nl :-	'@ put'(10).

:- entry(nl(A),deref(A),true,true,n).
nl(Stream) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, nl(Stream)),
	'@ put'(10),
	'$ set_output 1'(Output).

ttynl :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	'@ put'(10),
	'$ set_output 1'(Output).




% tab/1, tab/2, ttytab/1

:- entry(tab(A),deref(A),true,true,n).
tab(Number) :-
	'$ tab'(Number, tab(Number)).

:- entry(tab(A,B),(deref(A),deref(B)),true,true,n).
tab(Stream, Number) :-
	'$ current_output *1'(Output),
	Goal = tab(Stream, Number),
	'$ set_output'(Stream, Goal),
	( '$ tab'(Number, Goal) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).

:- entry(ttytab(A),deref(A),true,true,n).
ttytab(Number) :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	( '$ tab'(Number, ttytab(Number)) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).

:- mode('$ tab'(A,B),deref(A),true,true,n).
'$ tab'(Number, Goal) :-
	ground(Number), !,
	'$ tab_1'(Number, Goal).
'$ tab'(_, Goal) :-
	'$ handle_error'(500, [], Goal).

:- entry('$ tab_1'(A,B),deref(A),ground(A),true,n).
'$ tab_1'(Number, _) :-
	'$ integer_is'(I, Number), !,
	'$ tab'(I).
'$ tab_1'(Number, Goal) :-
	'$ handle_error'(105, [Number], Goal).

:- mode('$ tab'(A),deref(A),integer(A),true,n).
'$ tab'(I) :- I =< 0.
'$ tab'(I) :- I > 0,
	'@ put'(0' ),
	I1 is I-1,
	'$ tab'(I1).
