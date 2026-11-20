/*
 * library/sources/Prolog/grammar.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

% This is definitely not beautiful.  But hopefully it yields the same results
% as SICStus.

#include "config.h"

% expand_term/2

:- entry(expand_term(A,B),(deref(A),deref(B)),true,true,n).
expand_term(Term, Term1) :-
	'$ current_predicate *1 2'(_, term_expansion(_, _)),
	call(term_expansion(Term, Term1)), !.
expand_term(Term, Term) :-
	var(Term), !.
expand_term((Head --> Body), Term1) :-
	G = expand_term((Head --> Body), Term1),
	'$ expand_head'(Head, S0, S1, Head1, A, G), !,
	'$ expand_body'(Body, S0, S1, B, F, G),
	( F = false ->
	    ( B = true ->
		B1 = (S1 = S0)
	    ; B1 = (B, S1 = S0)
	    )
	; B1 = B
	),
	( A = true ->
	    Body1 = B1
	; Body1 = (B1, A)
	),
	Term1 = (Head1 :- Body1).
expand_term(Term, Term).

:- mode('$ expand_head'(A,B,C,D,E,F),(deref(A),uninit(B),uninit(C),uninit(E)),
	true,true,n).
'$ expand_head'(Head, _, _, _, _, _) :-
	var(Head), !,
	fail.
'$ expand_head'((Head, Xs), S0, S1, Head1, A, G) :-
	is_proper_list(Xs), !,
	'$ expand_terminals'(Xs, S, S1, A, _),
	'$ expand_head'(Head, S0, S, Head1, G).
'$ expand_head'(Head, S0, S, Head1, true, G) :-
	'$ expand_head'(Head, S0, S, Head1, G).

:- mode('$ expand_head'(A,B,C,D,E),(deref(A),uninit(B)),true,true,n).
'$ expand_head'(Head, _, _, _, _) :-
	var(Head), !,
	fail.
'$ expand_head'(Head, _, _, Head, _) :-
	number(Head), !.
'$ expand_head'(Head, S0, S, Head1, _) :-
	'$ functor 1 *2 *3'(Head, Symbol, Arity),
	I1 is Arity+1,
	I2 is Arity+2,
	I2 =< 255, !,
	'$ functor *1 2 3'(X, Symbol, I2), Head1 = X,
	'$ unify_args'(Arity, Head, X),
	'$ arg 1 2'(I1, Head1, S0),
	'$ arg 1 2'(I2, Head1, S).
'$ expand_head'(Head, _, _, _, G) :-
	'$ functor 1 *2 *3'(Head, _, Arity),
	I2 is Arity+2,
	'$ handle_error'(510, [I2], G).

:- mode('$ expand_body'(A,B,C,D,E,F),(deref(A),uninit(D)),true,true,n).
'$ expand_body'(Goal, S0, S, phrase(Goal, S0, S), true, _) :-
	var(Goal), !.
'$ expand_body'((A, B), S0, S, Goals, F, G) :- !,
	'$ expand_body'(A, S0, S1, A1, FA, G),
	'$ expand_body'(B, S1, S,  B1, FB, G),
	( FA = false, FB = false ->
	    ( A1 = true, B1 = true ->
		Goals = true
	    ; A1 = true ->
		Goals = B1
	    ; B1 = true ->
		Goals = A1
	    ; Goals = (A1, B1)
	    )
	; FA = false ->
	    F = true,
	    S0 = S1,
	    ( A1 = true ->
		Goals = B1
	    ; Goals = (A1, B1)
	    )
	; FB = false ->
	    F = true,
	    S1 = S,
	    ( B1 = true ->
		Goals = A1
	    ; Goals = (A1, B1)
	    )
	; F = true,
	  Goals = (A1, B1)
	).
'$ expand_body'((A ; B), S0, S, Goals, true, G) :- !,
	'$ expand_body'(A, S0, SA, A1, FA, G),
	'$ expand_body'(B, S0, SB, B1, FB, G),
	( FA = false, FB = false ->
	    ( A1 = true ->
		A2 = (S = S0)
	    ; A2 = (A1, S = S0)
	    ),
	    ( B1 = true ->
		B2 = (S = S0)
	    ; B2 = (B1, S = S0)
	    ),
	    Goals = (A2 ; B2)
	; FA = false ->
	    SB = S,
	    ( A1 = true ->
		Goals = ((S = S0) ; B1)
	    ; Goals = ((A1, S = S0) ; B1)
	    )
	; FB = false ->
	    SA = S,
	    ( B1 = true ->
		Goals = (A1 ; (S = S0))
	    ; Goals = (A1 ; (B1, S = S0))
	    )
	; SA = S,
	  SB = S,
	  Goals = (A1 ; B1)
	).
'$ expand_body'((A -> B), S0, S, Goals, true, G) :- !,
	'$ expand_body'(A, S0, S1, A1, FA, G),
	'$ expand_body'(B, S1, S,  B1, FB, G),
	( FA = false, FB = false ->
	    ( B1 = true ->
		Goals = (A1 -> (S = S0))
	    ; Goals = (A1 -> (B1, S = S0))
	    )
	; FA = false ->
	    S0 = S1,
	    Goals = (A1 -> B1)
	; FB = false ->
	    S1 = S,
	    ( B1 = true ->
		Goals = (A1 -> (S = S0))
	    ; Goals = (A1 -> (B1, S = S0))
	    )
	; Goals = (A1 -> B1)
	).
'$ expand_body'(\+ A, S0, S, Goals, true, G) :- !,
	'$ expand_body'(A, S0, _, A1, _, G),
	Goals = (A1 -> fail ; (S = S0)).
'$ expand_body'(Goal, S0, S, Goals, F, G) :-
	'$ expand_goal'(Goal, S0, S, Goals, F, G).

:- mode('$ expand_goal'(A,B,C,D,E,F),(deref(A),uninit(D)),nonvar(A),true,n).
'$ expand_goal'(Goal, _, _, Goal, _, _) :-
        number(Goal), !.
'$ expand_goal'(!, _, _, !, _, _) :- !.
'$ expand_goal'({Goals}, _, _, Goals, _, _) :- !.
'$ expand_goal'(Xs, S0, S, Goals, F, _) :-
	is_proper_list(Xs), !,
	'$ expand_terminals'(Xs, S0, S, Goals, F).
'$ expand_goal'(Goal, S0, S, Goal1, true, _) :-
	'$ functor 1 *2 *3'(Goal, Symbol, Arity),
	I1 is Arity+1,
	I2 is Arity+2,
	I2 =< 255, !,
	'$ functor *1 2 3'(Goal1, Symbol, I2),
	'$ unify_args'(Arity, Goal, Goal1),
	'$ arg 1 2'(I1, Goal1, S0),
	'$ arg 1 2'(I2, Goal1, S).
'$ expand_goal'(Goal, _, _, _, _, G) :-
	'$ functor 1 *2 *3'(Goal, _, Arity),
	I2 is Arity+2,
	'$ handle_error'(510, [I2], G).

:- mode('$ expand_terminals'(A,B,C,D,E),deref(A),list(A),true,n).
'$ expand_terminals'([], _, _, true, _).
'$ expand_terminals'([X], S0, S, 'C'(S0, X, S), true) :- !.
'$ expand_terminals'([X|Xs], S0, S, ('C'(S0, X, S1), Goals), true) :-
	'$ expand_terminals'(Xs, S1, S, Goals, _).



% phrase/2, phrase/3

:- entry(phrase(A,B),(deref(A),deref(B)),true,true,n).
phrase(Form, List) :-
	var(Form), !,
	'$ handle_error'(500, [], phrase(Form, List)).
phrase(Form, List) :-
	'$ phrase'(Form, List, [], phrase(Form, List)).

:- entry(phrase(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
phrase(Form, List, Rest) :-
	var(Form), !,
	'$ handle_error'(500, [], phrase(Form, List, Rest)).
phrase(Form, List, Rest) :-
	'$ phrase'(Form, List, Rest, phrase(Form, List, Rest)).

:- mode('$ phrase'(A,B,C,D),(deref(A),deref(B),deref(C)),nonvar(A),true,n).
'$ phrase'([X], List, [X|List], _) :- !.
'$ phrase'(Form, List, Rest, _) :-
	'$ functor 1 *2 *3'(Form, Symbol, Arity),
	I1 is Arity+1,
	I2 is Arity+2,
	I2 =< 255, !,
	'$ functor *1 2 3'(Form1, Symbol, I2),
	'$ unify_args'(Arity, Form, Form1),
	'$ arg 1 2'(I1, Form1, List),
	'$ arg 1 2'(I2, Form1, Rest),
	'$ current_predicate *1 2'(_, Form1),
	call(Form1).
'$ phrase'(Form, _, _, G) :-
	'$ functor 1 *2 *3'(Form, Symbol, Arity),
	I2 is Arity+2,
	'$ handle_error'(510, [I2], G).



:- mode('$ unify_args'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonnegative(A),nonvar(B),nonvar(C)),_,n).
'$ unify_args'(I, _, _) :-
	I =:= 0.
'$ unify_args'(I, Goal, Goal1) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Goal, Arg),
	'$ arg 1 2'(I, Goal1, Arg),
	I1 is I-1,
	'$ unify_args'(I1, Goal, Goal1).
