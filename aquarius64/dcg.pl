% Grammar rule translation for building the 1.0 compiler under SWI-Prolog.
% Adapted from aquarius-1.0/src/library/sources/Prolog/grammar.cpp
% (expand_term/2 for -->, '$ expand_head'/5,6, '$ expand_body'/6,
% '$ expand_goal'/6, '$ expand_terminals'/5, '$ unify_args'/3).
% Copyright (C) 1992 Ralph Clarke Haygood.
% The 1.0 preprocessor ran under Quintus Prolog, whose expand_term/2
% translated grammar rules; grammar.cpp reproduces that DEC-10 style
% translation (terminals through 'C'/3, transparent goals aliasing their
% input and output). SWI-Prolog's own translation differs in form, so it is
% not used. Library built-ins are replaced by their SWI equivalents; the
% error path for arity > 253 (error 510) becomes an exception.
:- module(aq_dcg, [aq_dcg_rule/2]).

aq_dcg_rule((Head --> Body), (Head1 :- Body1)) :-
    expand_head(Head, S0, S1, Head1, A), !,
    expand_body(Body, S0, S1, B, F),
    ( F = false ->
        ( B = true -> B1 = (S1 = S0) ; B1 = (B, S1 = S0) )
    ; B1 = B
    ),
    ( A = true -> Body1 = B1 ; Body1 = (B1, A) ).

expand_head(Head, _, _, _, _) :- var(Head), !, fail.
expand_head((Head, Xs), S0, S1, Head1, A) :-
    is_list(Xs), !,
    expand_terminals(Xs, S, S1, A, _),
    expand_head(Head, S0, S, Head1).
expand_head(Head, S0, S, Head1, true) :-
    expand_head(Head, S0, S, Head1).

expand_head(Head, _, _, _) :- var(Head), !, fail.
expand_head(Head, _, _, Head) :- number(Head), !.
expand_head(Head, S0, S, Head1) :-
    extend(Head, S0, S, Head1).

extend(Goal, S0, S, Goal1) :-
    functor(Goal, Symbol, Arity),
    I1 is Arity+1, I2 is Arity+2,
    ( I2 =< 255 -> true ; throw(error(representation_error(max_arity), Goal)) ),
    functor(Goal1, Symbol, I2),
    unify_args(Arity, Goal, Goal1),
    arg(I1, Goal1, S0),
    arg(I2, Goal1, S).

expand_body(Goal, S0, S, phrase(Goal, S0, S), true) :- var(Goal), !.
expand_body((A, B), S0, S, Goals, F) :- !,
    expand_body(A, S0, S1, A1, FA),
    expand_body(B, S1, S, B1, FB),
    ( FA = false, FB = false ->
        ( A1 = true, B1 = true -> Goals = true
        ; A1 = true -> Goals = B1
        ; B1 = true -> Goals = A1
        ; Goals = (A1, B1)
        )
    ; FA = false ->
        F = true, S0 = S1,
        ( A1 = true -> Goals = B1 ; Goals = (A1, B1) )
    ; FB = false ->
        F = true, S1 = S,
        ( B1 = true -> Goals = A1 ; Goals = (A1, B1) )
    ; F = true, Goals = (A1, B1)
    ).
expand_body((A ; B), S0, S, Goals, true) :- !,
    expand_body(A, S0, SA, A1, FA),
    expand_body(B, S0, SB, B1, FB),
    ( FA = false, FB = false ->
        ( A1 = true -> A2 = (S = S0) ; A2 = (A1, S = S0) ),
        ( B1 = true -> B2 = (S = S0) ; B2 = (B1, S = S0) ),
        Goals = (A2 ; B2)
    ; FA = false ->
        SB = S,
        ( A1 = true -> Goals = ((S = S0) ; B1) ; Goals = ((A1, S = S0) ; B1) )
    ; FB = false ->
        SA = S,
        ( B1 = true -> Goals = (A1 ; (S = S0)) ; Goals = (A1 ; (B1, S = S0)) )
    ; SA = S, SB = S, Goals = (A1 ; B1)
    ).
expand_body((A -> B), S0, S, Goals, true) :- !,
    expand_body(A, S0, S1, A1, FA),
    expand_body(B, S1, S, B1, FB),
    ( FA = false, FB = false ->
        ( B1 = true -> Goals = (A1 -> (S = S0)) ; Goals = (A1 -> (B1, S = S0)) )
    ; FA = false ->
        S0 = S1, Goals = (A1 -> B1)
    ; FB = false ->
        S1 = S,
        ( B1 = true -> Goals = (A1 -> (S = S0)) ; Goals = (A1 -> (B1, S = S0)) )
    ; Goals = (A1 -> B1)
    ).
expand_body(\+ A, S0, S, Goals, true) :- !,
    expand_body(A, S0, _, A1, _),
    Goals = (A1 -> fail ; (S = S0)).
expand_body(Goal, S0, S, Goals, F) :-
    expand_goal(Goal, S0, S, Goals, F).

expand_goal(Goal, _, _, Goal, _) :- number(Goal), !.
expand_goal(!, _, _, !, _) :- !.
expand_goal({Goals}, _, _, Goals, _) :- !.
expand_goal(Xs, S0, S, Goals, F) :-
    is_list(Xs), !,
    expand_terminals(Xs, S0, S, Goals, F).
expand_goal(Goal, S0, S, Goal1, true) :-
    extend(Goal, S0, S, Goal1).

expand_terminals([], _, _, true, _).
expand_terminals([X], S0, S, 'C'(S0, X, S), true) :- !.
expand_terminals([X|Xs], S0, S, ('C'(S0, X, S1), Goals), true) :-
    expand_terminals(Xs, S1, S, Goals, _).

unify_args(0, _, _) :- !.
unify_args(I, Goal, Goal1) :-
    arg(I, Goal, Arg), arg(I, Goal1, Arg),
    I1 is I-1, unify_args(I1, Goal, Goal1).
