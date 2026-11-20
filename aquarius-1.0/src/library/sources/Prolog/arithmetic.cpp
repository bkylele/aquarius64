/*
 * library/sources/Prolog/arithmetic.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"

/*
 * Calls to is/2, =:= /2, =\= /2, < /2, >= /2, > /2 and =< /2 in consulted
 * predicates and top level queries are expanded into arithmetic primitive
 * call sequences using the following predicates.
 */

:- mode('$ expand_arithmetic'(A,B),uninit(B),true,true,n).
'$ expand_arithmetic'(Term, Term) :-
	var(Term), !.
'$ expand_arithmetic'((Head :- Body), (Head :- Body1)) :- !,
	'$ expand_arithmetic_1'(Body, Body1).
'$ expand_arithmetic'(Term, Term).

:- mode('$ expand_arithmetic_1'(A,B),uninit(B),true,true,n).
'$ expand_arithmetic_1'(Goal, Goal) :-
	var(Goal), !.
'$ expand_arithmetic_1'((A, B), (A1, B1)) :- !,
	'$ expand_arithmetic_1'(A, A1),
	'$ expand_arithmetic_1'(B, B1).
'$ expand_arithmetic_1'((A ; B), (A1 ; B1)) :- !,
	'$ expand_arithmetic_1'(A, A1),
	'$ expand_arithmetic_1'(B, B1).
'$ expand_arithmetic_1'((A -> B), (A1 -> B1)) :- !,
	'$ expand_arithmetic_1'(A, A1),
	'$ expand_arithmetic_1'(B, B1).
'$ expand_arithmetic_1'(\+ A, \+ A1) :- !,
	'$ expand_arithmetic_1'(A, A1).
'$ expand_arithmetic_1'(Goal, Goals) :-
	'$ expand_goal'(Goal, Goals).

:- mode('$ expand_goal'(A,B),(deref(A),uninit(B)),nonvar(A),true,n).
'$ expand_goal'(X is Expression, Goals) :- !,
	'$ expand_expression'(Expression, Goals, Expression1, Last),
	Last = '$ is'(X, Expression1).
'$ expand_goal'(X =:= Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ eq'(X1, Y1).
'$ expand_goal'(X =\= Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ ne'(X1, Y1).
'$ expand_goal'(X < Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ lt'(X1, Y1).
'$ expand_goal'(X >= Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ ge'(X1, Y1).
'$ expand_goal'(X > Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ gt'(X1, Y1).
'$ expand_goal'(X =< Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ le'(X1, Y1).
'$ expand_goal'(Goal, Goal).

:- mode('$ expand_expression'(A,B,C,D),(deref(B),uninit(C),uninit(D)),var(B),
	(deref(C),var(D),deref(D)),n).
'$ expand_expression'(X, Last, X, Last) :-
	var(X), !.
'$ expand_expression'(-Y, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ neg'(Y1, X), Last).
'$ expand_expression'(Y+Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ add'(Y1, Z1, X), Last).
'$ expand_expression'(Y-Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ sub'(Y1, Z1, X), Last).
'$ expand_expression'(Y*Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ mul'(Y1, Z1, X), Last).
'$ expand_expression'(Y/Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ div'(Y1, Z1, X), Last).
'$ expand_expression'(Y//Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ quo'(Y1, Z1, X), Last).
'$ expand_expression'(Y mod Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ rem'(Y1, Z1, X), Last).
'$ expand_expression'(integer(Y), Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ int'(Y1, X), Last).
'$ expand_expression'(float(Y), Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ flt'(Y1, X), Last).
'$ expand_expression'(\(Y), Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ not'(Y1, X), Last).
'$ expand_expression'(Y /\ Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ and'(Y1, Z1, X), Last).
'$ expand_expression'(Y \/ Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ or'(Y1, Z1, X), Last).
'$ expand_expression'(Y << Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ sll'(Y1, Z1, X), Last).
'$ expand_expression'(Y >> Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ sra'(Y1, Z1, X), Last).
'$ expand_expression'([Y], Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, X, Last).
'$ expand_expression'(X, Last, X, Last).


:- mode('$ is'(A,B),(deref(A),deref(B)),true,true,n).
'$ is'(X, Y) :-
	( nonvar(Y) ->
	    ( number(Y) ->
		X is Y
	    ; '$ handle_error'(150, [Y], '$ is'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ is'(X, Y))
	).

:- mode('$ eq'(A,B),(deref(A),deref(B)),true,true,n).
'$ eq'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X =:= Y
	    ; '$ handle_error'(150, [Y], '$ eq'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ eq'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ eq'(X, Y))
	).

:- mode('$ ne'(A,B),(deref(A),deref(B)),true,true,n).
'$ ne'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X =\= Y
	    ; '$ handle_error'(150, [Y], '$ ne'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ne'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ne'(X, Y))
	).

:- mode('$ lt'(A,B),(deref(A),deref(B)),true,true,n).
'$ lt'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X < Y
	    ; '$ handle_error'(150, [Y], '$ lt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ lt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ lt'(X, Y))
	).

:- mode('$ ge'(A,B),(deref(A),deref(B)),true,true,n).
'$ ge'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X >= Y
	    ; '$ handle_error'(150, [Y], '$ ge'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ge'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ge'(X, Y))
	).

:- mode('$ gt'(A,B),(deref(A),deref(B)),true,true,n).
'$ gt'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X > Y
	    ; '$ handle_error'(150, [Y], '$ gt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ gt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ gt'(X, Y))
	).

:- mode('$ le'(A,B),(deref(A),deref(B)),true,true,n).
'$ le'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X =< Y
	    ; '$ handle_error'(150, [Y], '$ le'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ le'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ le'(X, Y))
	).


:- mode('$ neg'(A,B),(deref(A),deref(B)),true,true,n).
'$ neg'(Y, X) :-
	( nonvar(Y) ->
	    ( number(Y) ->
		X is -Y
	    ; '$ handle_error'(150, [Y], '$ neg'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ neg'(Y, X))
	).

:- mode('$ add'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ add'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
		X is Y+Z
	    ; '$ handle_error'(150, [Z], '$ add'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ add'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ add'(Y, Z, X))
	).

:- mode('$ sub'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ sub'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
		X is Y-Z
	    ; '$ handle_error'(150, [Z], '$ sub'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ sub'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ sub'(Y, Z, X))
	).

:- mode('$ mul'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ mul'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
		X is Y*Z
	    ; '$ handle_error'(150, [Z], '$ mul'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ mul'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ mul'(Y, Z, X))
	).

:- mode('$ div'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ div'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
	    ( Z =\= 0 ->
#if FLOAT
		X is Y/Z
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; '$ handle_error'(155, [Y/Z], '$ div'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Z], '$ div'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ div'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ div'(Y, Z, X))
	).

:- mode('$ quo'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ quo'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		X is Y//Z
	    ; '$ handle_error'(105, [Y//Z], '$ quo'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Z], '$ quo'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ quo'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ quo'(Y, Z, X))
	).

:- mode('$ rem'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ rem'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		X is Y mod Z
	    ; '$ handle_error'(105, [Y mod Z], '$ rem'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Z], '$ rem'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ rem'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ rem'(Y, Z, X))
	).

:- mode('$ int'(A,B),(deref(A),deref(B)),true,true,n).
'$ int'(Y, X) :-
	( nonvar(Y) ->
	    ( number(Y) ->
		X is integer(Y)
	    ; '$ handle_error'(150, [Y], '$ int'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ int'(Y, X))
	).

:- mode('$ flt'(A,B),(deref(A),deref(B)),true,true,n).
'$ flt'(Y, X) :-
	( nonvar(Y) ->
	    ( number(Y) ->
#if FLOAT
		X is float(Y)
#else
		write('*** floats unavailable ***'), nl,
		abort
#endif
	    ; '$ handle_error'(150, [Y], '$ flt'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ flt'(Y, X))
	).

:- mode('$ not'(A,B),(deref(A),deref(B)),true,true,n).
'$ not'(Y, X) :-
	( nonvar(Y) ->
	    ( integer(Y) ->
		X is \(Y)
	    ; '$ handle_error'(100, [Y], '$ not'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ not'(Y, X))
	).

:- mode('$ and'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ and'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y /\ Z
	    ; '$ handle_error'(100, [Z], '$ and'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ and'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ and'(Y, Z, X))
	).

:- mode('$ or'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ or'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y \/ Z
	    ; '$ handle_error'(100, [Z], '$ or'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ or'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ or'(Y, Z, X))
	).

:- mode('$ sll'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ sll'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y << Z
	    ; '$ handle_error'(100, [Z], '$ sll'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ sll'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ sll'(Y, Z, X))
	).

:- mode('$ sra'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ sra'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y >> Z
	    ; '$ handle_error'(100, [Z], '$ sra'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ sra'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ sra'(Y, Z, X))
	).



/*
 * '$ integer_is'/2 is necessary because of a blemish in conventional Prolog,
 * namely that several input and output predicates (skip/1, put/1, tab/1 and
 * relatives) accept as an argument not simply an integer but any expression
 * evaluating to an integer.
 */

:- mode('$ integer_is'(A,B),uninit(A),ground(B),integer(A),n).
'$ integer_is'(X, X) :-
	integer(X).
'$ integer_is'(X, -Y) :-
	'$ integer_is'(Y1, Y),
	X is -Y1.
'$ integer_is'(X, Y+Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1+Z1.
'$ integer_is'(X, Y-Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1-Z1.
'$ integer_is'(X, Y*Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1*Z1.
'$ integer_is'(X, Y//Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	Z1 =\= 0,
	X is Y1//Z1.
'$ integer_is'(X, Y mod Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	Z1 =\= 0,
	X is Y1 mod Z1.
'$ integer_is'(X, integer(Y)) :-
	'$ integer_is'(X, Y).
'$ integer_is'(X, \(Y)) :-
	'$ integer_is'(Y1, Y),
	X is \(Y1).
'$ integer_is'(X, Y /\ Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 /\ Z1.
'$ integer_is'(X, Y \/ Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 \/ Z1.
'$ integer_is'(X, Y << Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 << Z1.
'$ integer_is'(X, Y >> Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 >> Z1.
'$ integer_is'(X, [Y]) :-
	'$ integer_is'(X, Y).



/*
 * Calls to the following predicates are expanded in-line by the Aquarius
 * Prolog compiler or '$ expand_arithmetic'/2 except when they are passed
 * through call/1.  Entry points exist for this exception.
 */

% is/2

:- entry(A is B,(deref(A),deref(B)),true,true,n).
X is Expression :-
	var(X),
	'$ is *1'(X1, Expression), X = X1.
X is Expression :-
	number(X),
	'$ is *1'(X1, Expression), X =:= X1.

:- mode('$ is *1'(A,B),(uninit(A),deref(B)),true,true,n).
'$ is *1'(X, Expression) :-
	( ground(Expression) ->
	    ( '$ is_1'(X, Expression) ->
		true
	    ; '$ handle_error'(155, [Expression], _ is Expression)
	    )
	; '$ handle_error'(500, [], _ is Expression)
	).



% =:= /2

:- entry(A=:=B,(deref(A),deref(B)),true,true,n).
X =:= Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 =:= Y1
	    ; '$ handle_error'(155, [Y], X =:= Y)
	    )
	    ; '$ handle_error'(155, [X], X =:= Y)
	    )
	; '$ handle_error'(500, [], X =:= Y)
	).



% =\= /2

:- entry(A=\=B,(deref(A),deref(B)),true,true,n).
X =\= Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 =\= Y1
	    ; '$ handle_error'(155, [Y], X =\= Y)
	    )
	    ; '$ handle_error'(155, [X], X =\= Y)
	    )
	; '$ handle_error'(500, [], X =\= Y)
	).



% < /2

:- entry(A<B,(deref(A),deref(B)),true,true,n).
X < Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 < Y1
	    ; '$ handle_error'(155, [Y], X < Y)
	    )
	    ; '$ handle_error'(155, [X], X < Y)
	    )
	; '$ handle_error'(500, [], X < Y)
	).



% >= /2

:- entry(A>=B,(deref(A),deref(B)),true,true,n).
X >= Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 >= Y1
	    ; '$ handle_error'(155, [Y], X >= Y)
	    )
	    ; '$ handle_error'(155, [X], X >= Y)
	    )
	; '$ handle_error'(500, [], X >= Y)
	).



% > /2

:- entry(A>B,(deref(A),deref(B)),true,true,n).
X > Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 > Y1
	    ; '$ handle_error'(155, [Y], X > Y)
	    )
	    ; '$ handle_error'(155, [X], X > Y)
	    )
	; '$ handle_error'(500, [], X > Y)
	).



% =< /2

:- entry(A=<B,(deref(A),deref(B)),true,true,n).
X =< Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 =< Y1
	    ; '$ handle_error'(155, [Y], X =< Y)
	    )
	    ; '$ handle_error'(155, [X], X =< Y)
	    )
	; '$ handle_error'(500, [], X =< Y)
	).



:- mode('$ is_1'(A,B),uninit(A),ground(B),number(A),n).
'$ is_1'(X, X) :-
	number(X).
'$ is_1'(X, -Y) :-
	'$ is_1'(Y1, Y),
	X is -Y1.
'$ is_1'(X, Y+Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	X is Y1+Z1.
'$ is_1'(X, Y-Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	X is Y1-Z1.
'$ is_1'(X, Y*Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	X is Y1*Z1.
'$ is_1'(X, Y/Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	Z1 =\= 0,
#if FLOAT
	X is Y1/Z1.
#else
	write('*** floats unavailable ***'), nl,
	abort.
#endif
'$ is_1'(X, Y//Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	Z1 =\= 0,
	X is Y1//Z1.
'$ is_1'(X, Y mod Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	Z1 =\= 0,
	X is Y1 mod Z1.
'$ is_1'(X, integer(Y)) :-
	'$ is_1'(Y1, Y),
	X is integer(Y1).
'$ is_1'(X, float(Y)) :-
	'$ is_1'(Y1, Y),
#if FLOAT
	X is float(Y1).
#else
	write('*** floats unavailable ***'), nl,
	abort.
#endif
'$ is_1'(X, \(Y)) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	X is \(Y1).
'$ is_1'(X, Y /\ Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 /\ Z1.
'$ is_1'(X, Y \/ Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 \/ Z1.
'$ is_1'(X, Y << Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 << Z1.
'$ is_1'(X, Y >> Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 >> Z1.
'$ is_1'(X, [Y]) :-
	'$ is_1'(X, Y).
