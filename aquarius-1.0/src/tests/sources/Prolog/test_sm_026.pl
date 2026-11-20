main :- a(b).

a(a) :- write(wrong), nl.
a(c) :- write(wrong), nl.
a(b) :- write(ok), nl.
a(d) :- write(wrong), nl.
