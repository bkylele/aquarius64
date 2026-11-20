main :- a(1), write(ok), nl.
main :- write(wrong), nl.

a('1') :- b.
a(1).
a(b).

b :- fail.
