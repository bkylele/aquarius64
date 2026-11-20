main :- a(X), write(wrong), nl.
main :- write(ok_if_no_fault), nl.

a(X) :- !, V = [a|X], B =.. V, write(B), write(V), nl.

