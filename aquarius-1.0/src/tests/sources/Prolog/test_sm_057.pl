
:- mode((test(A):-nonvar(A))).
:- option(hash_size(2)).

main :- test(b(_)), write(ok), nl.
main :- write(wrong), nl.

test(a(_)):-a.
test(b(_)):-b.
test(-1).

a :- write(a), fail.

b :- write(b).
