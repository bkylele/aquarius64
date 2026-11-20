
% Test of arithmetic parsing and compilation of non-linearly-recursive
% predicate.

main :- '$ int_is'(X, (23+34)*(45//5-3)), write(X), nl, fail.
main :- '$ int_is'(X, (123 mod (2 \/ 4))), write(X), nl, fail.
main :- '$ int_is'(X, (7 /\ 12 + (1<<7))), write(X), nl, fail.
main :- '$ int_is'(X, (\(100) + -(25))), write(X), nl, fail.
main :- '$ int_is'(X, ([[3004]-10]>>3)), write(X), nl, fail.
main.

'$ int_is'(X, X) :-
        integer(X).
'$ int_is'(X, -Y) :-
        '$ int_is'(Y1, Y),
        X is -Y1.
'$ int_is'(X, Y+Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        X is Y1+Z1.
'$ int_is'(X, Y-Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        X is Y1-Z1.
'$ int_is'(X, Y*Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        X is Y1*Z1.
'$ int_is'(X, Y//Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        Z1 =\= 0,
        X is Y1//Z1.
'$ int_is'(X, Y mod Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        Z1 =\= 0,
        X is Y1 mod Z1.
'$ int_is'(X, integer(Y)) :-
        '$ int_is'(X, Y).
'$ int_is'(X, \(Y)) :-
        '$ int_is'(Y1, Y),
        X is \(Y1).
'$ int_is'(X, Y/\Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        X is Y1/\Z1.
'$ int_is'(X, Y\/Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        X is Y1\/Z1.
'$ int_is'(X, Y<<Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        X is Y1<<Z1.
'$ int_is'(X, Y>>Z) :-
        '$ int_is'(Y1, Y),
        '$ int_is'(Z1, Z),
        X is Y1>>Z1.
'$ int_is'(X, [Y]) :-
        '$ int_is'(X, Y).
