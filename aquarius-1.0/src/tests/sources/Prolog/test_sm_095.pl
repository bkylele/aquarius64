
% Check parameter passing and built-ins.
% See closure.bug.

main :- my_compare(0, 2, a, b, X1), write(X1), nl, fail.
main :- my_compare(s(c,d), 1, 1, 2, X2), write(X2), nl, fail.
main :- my_compare(s(c,d), 1, 2, 1, X2), write(X2), nl, fail.
main.

my_compare(Key, Order, X, Y, R) :-
        ( Key == 0 ->
            compare(R0, X, Y)
        ; arg(X, Key, AX),
          arg(Y, Key, AY),
          compare(R0, AX, AY)
        ),
        combine(Order, R0, R).

% Optional inversion:
combine(1, R, R).
combine(2, <, >).
combine(2, >, <).
combine(2, =, =).
