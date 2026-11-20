
% Tests hashing with various combinations of variables.
% Tests compilation with a directive inside the code.

:- option(hash_size(2)).

main :- a1(a), a1(b), a1(c),
	a2(a), a2(b), a2(c),
	a3(a), a3(b), a3(c),
	write(ok), fail.
main :- nl, a4(a), write(aok), fail.
main :- nl, a4(b), write(bok), fail.
main :- nl, a4(c), write(cok), fail.
main :- nl, a4(d), write(dok), fail.
main :- nl, a4(e), write(eok), fail.
main :- nl, a1(X), write(X), fail.
main :- nl, a2(X), write(X), fail.
main :- nl, a3(X), write(X), fail.
main :- nl, a4(X), write(X), fail.
main :- nl.

a1(X) :- b(X).
a1(a).
a1(b).

a2(a).
a2(X) :- b(X).
a2(b).

a3(a).
a3(b).
a3(X) :- b(X).

a4(X) :- b(X).
a4(a).
a4(b).
a4(X) :- b(X).
a4(d).
a4(e).
a4(X) :- b(X).

b(z) :- fail.
b(c).
b(w) :- fail.
