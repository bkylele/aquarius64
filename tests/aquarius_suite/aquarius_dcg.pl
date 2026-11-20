% DCG translation as done by Aquarius Prolog 1.0
% (aquarius-1.0/src/library/sources/Prolog/grammar.cpp), installed as a
% term_expansion/2 hook so it is used both when a file is loaded and by
% expand_term/2 calls made by the program.  Unlike SWI-Prolog, terminals in
% the body become 'C'/3 calls instead of being folded into head unification.

:- multifile user:term_expansion/2.
:- dynamic user:term_expansion/2.
user:term_expansion((Head --> Body), Clause) :-
	aq_dcg_rule((Head --> Body), Clause).

'C'([X|S], X, S).

aq_dcg_rule((Head --> Body), (Head1 :- Body1)) :-
	aq_expand_head(Head, S0, S1, Head1, A), !,
	aq_expand_body(Body, S0, S1, B, F),
	(   F = false
	->  ( B = true -> B1 = (S1 = S0) ; B1 = (B, S1 = S0) )
	;   B1 = B
	),
	( A = true -> Body1 = B1 ; Body1 = (B1, A) ).

aq_expand_head(Head, _, _, _, _) :-
	var(Head), !, fail.
aq_expand_head((Head, Xs), S0, S1, Head1, A) :-
	is_list(Xs), !,
	aq_expand_terminals(Xs, S, S1, A, _),
	aq_expand_head1(Head, S0, S, Head1).
aq_expand_head(Head, S0, S, Head1, true) :-
	aq_expand_head1(Head, S0, S, Head1).

aq_expand_head1(Head, _, _, _) :-
	var(Head), !, fail.
aq_expand_head1(Head, _, _, Head) :-
	number(Head), !.
aq_expand_head1(Head, S0, S, Head1) :-
	aq_extend(Head, S0, S, Head1).

aq_extend(Goal, S0, S, Goal1) :-
	Goal =.. L0, append(L0, [S0, S], L1), Goal1 =.. L1.

aq_expand_body(Goal, S0, S, phrase(Goal, S0, S), true) :-
	var(Goal), !.
aq_expand_body((A, B), S0, S, Goals, F) :- !,
	aq_expand_body(A, S0, S1, A1, FA),
	aq_expand_body(B, S1, S,  B1, FB),
	(   FA = false, FB = false
	->  (   A1 = true, B1 = true -> Goals = true
	    ;   A1 = true -> Goals = B1
	    ;   B1 = true -> Goals = A1
	    ;   Goals = (A1, B1)
	    )
	;   FA = false
	->  F = true, S0 = S1,
	    ( A1 = true -> Goals = B1 ; Goals = (A1, B1) )
	;   FB = false
	->  F = true, S1 = S,
	    ( B1 = true -> Goals = A1 ; Goals = (A1, B1) )
	;   F = true, Goals = (A1, B1)
	).
aq_expand_body((A ; B), S0, S, Goals, true) :- !,
	aq_expand_body(A, S0, SA, A1, FA),
	aq_expand_body(B, S0, SB, B1, FB),
	(   FA = false, FB = false
	->  ( A1 = true -> A2 = (S = S0) ; A2 = (A1, S = S0) ),
	    ( B1 = true -> B2 = (S = S0) ; B2 = (B1, S = S0) ),
	    Goals = (A2 ; B2)
	;   FA = false
	->  SB = S,
	    ( A1 = true -> Goals = ((S = S0) ; B1) ; Goals = ((A1, S = S0) ; B1) )
	;   FB = false
	->  SA = S,
	    ( B1 = true -> Goals = (A1 ; (S = S0)) ; Goals = (A1 ; (B1, S = S0)) )
	;   SA = S, SB = S, Goals = (A1 ; B1)
	).
aq_expand_body((A -> B), S0, S, Goals, true) :- !,
	aq_expand_body(A, S0, S1, A1, FA),
	aq_expand_body(B, S1, S,  B1, FB),
	(   FA = false, FB = false
	->  ( B1 = true -> Goals = (A1 -> (S = S0)) ; Goals = (A1 -> (B1, S = S0)) )
	;   FA = false
	->  S0 = S1, Goals = (A1 -> B1)
	;   FB = false
	->  S1 = S,
	    ( B1 = true -> Goals = (A1 -> (S = S0)) ; Goals = (A1 -> (B1, S = S0)) )
	;   Goals = (A1 -> B1)
	).
aq_expand_body(\+ A, S0, S, Goals, true) :- !,
	aq_expand_body(A, S0, _, A1, _),
	Goals = (A1 -> fail ; (S = S0)).
aq_expand_body(Goal, S0, S, Goals, F) :-
	aq_expand_goal(Goal, S0, S, Goals, F).

aq_expand_goal(Goal, _, _, Goal, _) :-
	number(Goal), !.
aq_expand_goal(!, _, _, !, _) :- !.
aq_expand_goal({Goals}, _, _, Goals, _) :- !.
aq_expand_goal(Xs, S0, S, Goals, F) :-
	is_list(Xs), !,
	aq_expand_terminals(Xs, S0, S, Goals, F).
aq_expand_goal(Goal, S0, S, Goal1, true) :-
	aq_extend(Goal, S0, S, Goal1).

aq_expand_terminals([], _, _, true, _).
aq_expand_terminals([X], S0, S, 'C'(S0, X, S), true) :- !.
aq_expand_terminals([X|Xs], S0, S, ('C'(S0, X, S1), Goals), true) :-
	aq_expand_terminals(Xs, S1, S, Goals, _).
