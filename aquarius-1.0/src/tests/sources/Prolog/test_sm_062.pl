
main :- B=s(X,X,Y,Y), a(X, Y).

a(X, Y) :- functor(a, X, Y), b(X, Y, Z), write(Z), nl.

b(a, 0, ok) :- !.
b(_, _, wrong).
