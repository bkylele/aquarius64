main :- a, b.
main :- write(wrong), nl.

a :- functor(a(X), Y, Z), write(Y), write(Z), nl.

b :- functor(X, b, 4), b(X), write(X), nl.

b(b(1,2,3,4)).
