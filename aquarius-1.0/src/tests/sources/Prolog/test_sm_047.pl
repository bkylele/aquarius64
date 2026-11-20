
main :- a, write(ok), nl.
main :- write(wrong), nl.

a :- (b(C);c(C)), d(C).

b(b).

c(c).

d(c).
