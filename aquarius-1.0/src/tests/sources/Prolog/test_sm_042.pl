main :- a(Y), b([Y],Y), write(wrong), nl.
main :- write(ok), nl.

a(_).
b([1],2).
