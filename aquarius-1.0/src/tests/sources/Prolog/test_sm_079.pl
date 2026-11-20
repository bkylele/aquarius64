
% Related to test48, this one also tests compilation
% of small databases.

main :- a(A), write(A), nl, fail.
main :- write(done), nl.

a(A) :-
        (  b(A, C)
        ;  c(A, C)
        ),
        d(A, C).

b(1, 1).
b(1, 2).
b(2, 3).
b(3, 4).

c(1, 1).
c(2, 2).
c(2, 3).
c(3, 4).

d(1, 1).
d(2, 2).
d(3, 3).
d(3, 4).
