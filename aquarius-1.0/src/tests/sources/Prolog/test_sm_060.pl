
main :- sort([], X), b(X, Z), write(Z), nl.

b([], ok) :- !.
b( _, wrong).
