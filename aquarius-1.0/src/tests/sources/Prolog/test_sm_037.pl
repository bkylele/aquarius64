main :- a, b.
main :- write(wrong), nl.

a :- functor([X,Y], A, B), write(A), write(B), nl.
b :- functor([], A, B), write(A), write(B), nl.
