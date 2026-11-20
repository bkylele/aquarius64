/*
 * library/sources/Prolog/comparison.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

% == /2

:- entry(A==B,(deref(A),deref(B)),true,(A==B,deref(A),deref(B)),n).
Term1 == Term2 :- '$ compare 1'(=, Term1, Term2).



% \== /2

:- entry(A\==B,(deref(A),deref(B)),true,(A\==B,deref(A),deref(B)),n).
Term1 \== Term2 :- \+ '$ compare 1'(=, Term1, Term2).



% @< /2

:- entry(A@<B,(deref(A),deref(B)),true,(A@<B,deref(A),deref(B)),n).
Term1 @< Term2 :- '$ compare 1'(<, Term1, Term2).



% @>= /2

:- entry(A@>=B,(deref(A),deref(B)),true,(A@>=B,deref(A),deref(B)),n).
Term1 @>= Term2 :- \+ '$ compare 1'(<, Term1, Term2).



% @> /2

:- entry(A@>B,(deref(A),deref(B)),true,(A@>B,deref(A),deref(B)),n).
Term1 @> Term2 :- '$ compare 1'(>, Term1, Term2).



% @=< /2

:- entry(A@=<B,(deref(A),deref(B)),true,(A@=<B,deref(A),deref(B)),n).
Term1 @=< Term2 :- \+ '$ compare 1'(>, Term1, Term2).



% compare/3

:- entry(compare(A,B,C),(deref(A),deref(B),deref(C)),true,((A== >;A== <;A== =),
	 deref(B),deref(C)),n).
compare(Relation, Term1, Term2) :-
	var(Relation), !,
	'$ compare *1'(X, Term1, Term2), Relation = X.
compare(>, Term1, Term2) :- !,
	'$ compare 1'(>, Term1, Term2).
compare(<, Term1, Term2) :- !,
	'$ compare 1'(<, Term1, Term2).
compare(=, Term1, Term2) :- !,
	'$ compare 1'(=, Term1, Term2).
compare(Relation, Term1, Term2) :-
	'$ handle_error'(210, [Relation], compare(Relation, Term1, Term2)).

:- entry('$ compare *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	 ((A== >;A== <;A== =),deref(A),deref(B),deref(C)),n).
'$ compare *1'(Relation, Term1, Term2) :-
	'# type_number'(Term1, TypeNumber1),
	'# type_number'(Term2, TypeNumber2),
	( TypeNumber1 > TypeNumber2 ->
	    Relation = >
	; TypeNumber1 < TypeNumber2 ->
	    Relation = <
	; '# compare'(TypeNumber1, Relation, Term1, Term2)
	).

:- entry('$ compare 1'(A,B,C),(deref(A),deref(B),deref(C)),(A== >;A== <;A== =),
	 (deref(B),deref(C)),n).
'$ compare 1'(Relation, Term1, Term2) :-
	'# type_number'(Term1, TypeNumber1),
	'# type_number'(Term2, TypeNumber2),
	( TypeNumber1 > TypeNumber2 ->
	    Relation == >
	; TypeNumber1 < TypeNumber2 ->
	    Relation == <
	; '# compare'(TypeNumber1, X, Term1, Term2), Relation = X
	).



/*
 * This code for sort/2, msort/2 and keysort/2 derives from code for these
 * predicates by Richard A. O'Keefe.
 */

% sort/2

:- entry(sort(A,B),(deref(A),deref(B)),true,list(B),n).
sort(List, Sorted) :-
	is_proper_list(List), !,
	'$ sort 1'(List, Sorted).
sort(List, Sorted) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], sort(List, Sorted)).
sort(List, Sorted) :-
	'$ handle_error'(185, [List], sort(List, Sorted)).

:- mode('$ sort 1'(A,B),(deref(A),deref(B)),list(A),list(B),n).
'$ sort 1'(List, Sorted) :-
	is_list(Sorted), !,
	'$ sort 1 *2'(List, X), Sorted = X.
'$ sort 1'(List, Sorted) :-
	'$ handle_error'(175, [Sorted], sort(List, Sorted)).

:- entry('$ sort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).
'$ sort *2'(List, Sorted) :-
	is_proper_list(List), !,
	'$ sort 1 *2'(List, Sorted).
'$ sort *2'(List, _) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], sort(List, _)).
'$ sort *2'(List, _) :-
	'$ handle_error'(185, [List], sort(List, _)).

:- mode('$ sort 1 *2'(A,B),(deref(A),uninit(B)),list(A),list(B),n).
'$ sort 1 *2'(List, Sorted) :-
	'$ sort'(0, <, List, Sorted).



% msort/2

:- entry(msort(A,B),(deref(A),deref(B)),true,list(B),n).
msort(List, Sorted) :-
	is_proper_list(List), !,
	'$ msort 1'(List, Sorted).
msort(List, Sorted) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], msort(List, Sorted)).
msort(List, Sorted) :-
	'$ handle_error'(185, [List], msort(List, Sorted)).

:- mode('$ msort 1'(A,B),(deref(A),deref(B)),list(A),list(B),n).
'$ msort 1'(List, Sorted) :-
	is_list(Sorted), !,
	'$ msort 1 *2'(List, X), Sorted = X.
'$ msort 1'(List, Sorted) :-
	'$ handle_error'(175, [Sorted], msort(List, Sorted)).

:- entry('$ msort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).
'$ msort *2'(List, Sorted) :-
	is_proper_list(List), !,
	'$ msort 1 *2'(List, Sorted).
'$ msort *2'(List, _) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], msort(List, _)).
'$ msort *2'(List, _) :-
	'$ handle_error'(185, [List], msort(List, _)).

:- mode('$ msort 1 *2'(A,B),(deref(A),uninit(B)),list(A),list(B),n).
'$ msort 1 *2'(List, Sorted) :-
	'$ sort'(0, =<, List, Sorted).



% keysort/2

:- entry(keysort(A,B),(deref(A),deref(B)),true,list(B),n).
keysort(List, Sorted) :-
	'$ is_proper_key-value_list'(List), !,
	'$ keysort 1'(List, Sorted).
keysort(List, Sorted) :-
	'$ is_partial_key-value_list'(List), !,
	'$ handle_error'(500, [], keysort(List, Sorted)).
keysort(List, Sorted) :-
	'$ handle_error'(220, [List], keysort(List, Sorted)).

:- mode('$ keysort 1'(A,B),(deref(A),deref(B)),list(A),list(B),n).
'$ keysort 1'(List, Sorted) :-
	is_list(Sorted), !,
	'$ keysort 1 *2'(List, X), Sorted = X.
'$ keysort 1'(List, Sorted) :-
	'$ handle_error'(175, [Sorted], keysort(List, Sorted)).

:- entry('$ keysort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).
'$ keysort *2'(List, Sorted) :-
	'$ is_proper_key-value_list'(List), !,
	'$ keysort 1 *2'(List, Sorted).
'$ keysort *2'(List, _) :-
	'$ is_partial_key-value_list'(List), !,
	'$ handle_error'(500, [], keysort(List, _)).
'$ keysort *2'(List, _) :-
	'$ handle_error'(220, [List], keysort(List, _)).

:- mode('$ keysort 1 *2'(A,B),(deref(A),uninit(B)),list(A),list(B),n).
'$ keysort 1 *2'(List, Sorted) :-
	'$ sort'(1, =<, List, Sorted).


:- mode('$ is_key-value_list'(A),deref(A),true,((list(A);var(A)),deref(A)),n).
'$ is_key-value_list'(X) :-
        var(X), !.
'$ is_key-value_list'([]).
'$ is_key-value_list'([X|Xs]) :-
	var(X), !,
	'$ is_key-value_list'(Xs).
'$ is_key-value_list'([_-_|Xs]) :-
	'$ is_key-value_list'(Xs).

:- mode('$ is_partial_key-value_list'(A),deref(A),true,
	((cons(A);var(A)),deref(A)),n).
'$ is_partial_key-value_list'(X) :-
        var(X), !.
'$ is_partial_key-value_list'([X|Xs]) :-
	var(X), !,
	'$ is_key-value_list'(Xs).
'$ is_partial_key-value_list'([_-_|Xs]) :-
	'$ is_partial_key-value_list'(Xs).

:- mode('$ is_proper_key-value_list'(A),deref(A),true,(list(A),deref(A)),n).
'$ is_proper_key-value_list'(X) :-
	var(X), !,
	fail.
'$ is_proper_key-value_list'([]).
'$ is_proper_key-value_list'([X|_]) :-
	var(X), !,
	fail.
'$ is_proper_key-value_list'([_-_|Xs]) :-
        '$ is_proper_key-value_list'(Xs).



:- mode('$ sort'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(nonnegative(A),atom(B),list(C),ground(C)),list(D),n).
/*
 * ground(C) is a small fib which removes a superfluous choice point.
 * It assures the compiler that none of C's cdrs is var.
 */
'$ sort'(_, _, [], []).
'$ sort'(_, _, [X], [X]).
'$ sort'(KeyPosition, Order, [X1,X2|L], S) :-
	'$ halve'(L, [X2|L], F0, B0),
	'$ sort'(KeyPosition, Order, [X1|F0], F),
	'$ sort'(KeyPosition, Order, B0, B),
	'# merge'(KeyPosition, Order, F, B, S).

:- mode('$ halve'(A,B,C,D),(uninit(C),uninit(D)),(list(A),ground(A),
	list(B),ground(B)),(list(C),deref(C),list(D)),n).
/*
 * ground(A) and ground(B) similarly remove a superfluous choice point.
 */
'$ halve'([], B, [], B).
'$ halve'([_], B, [], B).
'$ halve'([_,_|L], [X|T], [X|F], B) :-
	'$ halve'(L, T, F, B).

:- entry('$ sense'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	 ((A== >;A== <;A== >=;A== =<),(B== >;B== <;B== =)),
	 ((C=:=0;C=:=1;C=:=2),deref(C)),n).
'$ sense'(>,  >, 1).
'$ sense'(>,  <, 2).
'$ sense'(>,  =, 0).
'$ sense'(<,  >, 2).
'$ sense'(<,  <, 1).
'$ sense'(<,  =, 0).
'$ sense'(>=, >, 1).
'$ sense'(>=, <, 2).
'$ sense'(>=, =, 1).
'$ sense'(=<, >, 2).
'$ sense'(=<, <, 1).
'$ sense'(=<, =, 1).
