main :-
        a(`(b)), write(ok), nl.
main :- write(wrong), nl.

a(b(X)).
a(`(X)).
