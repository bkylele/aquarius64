
% Test backtracking & uninit. register variables.

main :- a(A), write(A), nl.

a(A) :-
        (  b(A, C)
        ;  c(A, C)
        ),
        d(A, C).

b(wrong, 1).

c(ok, _).

d(ok, 1).
