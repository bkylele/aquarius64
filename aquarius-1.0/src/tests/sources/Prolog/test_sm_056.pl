
:- mode((a(A) :- nonvar(A))).

main :- a(b), write(ok), nl.
main :- write(wrong), nl.

a(a).
a(b).
a(a).
