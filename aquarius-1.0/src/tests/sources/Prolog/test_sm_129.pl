
main :- a(ok,'YES'), nl.
main :- a2(A,B).
main :- a3(A,B).

d(A,B) :- write(A), write(B), nl.

a(A,B) :- c, !, d(A,B).
a(A,B) :- a(B,A).

a2(A,B) :- a2(B,A).

a3(A,B) :- a3(A,B).

c.
