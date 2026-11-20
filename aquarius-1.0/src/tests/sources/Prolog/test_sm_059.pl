
main :- functor(a, X, Y), b(X, Y, Z), write(Z), nl.

b(a, 0, ok) :- !.
b(_, _, wrong).
