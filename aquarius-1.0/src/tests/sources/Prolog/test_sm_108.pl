
% Based on Bruce's test57.pl which
% exposed a bug in rderef mode derivation.

main :- a(X), b(X), numbervars(X,0,_), write(X), nl, fail.
main :- write(done), nl.

a(_).
a(a).
a(b).
a(c).
a(a(a)).
a(a(_)).
a(c(a)).
a(a(b)).
a(b(b)).
a([b|a]).
a([a|b]).
a(b(a)).

b(X) :- nonvar(X).
b(a).
b(a(a)).
b([a|b]).
b(b).
b(b(a)).
b([b|a]).
