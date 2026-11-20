% Non-existent predicate:

main :- a(A), write(A), nl.
main :- write(ok), nl.

a(A) :-
        (  b(A)
        ;  c(A)
        ),
        d(A).

b(wrong1).

c(wrong2).

% The non-existent predicate must be declared in Aquarius:
% (either with dynamic or with fail)
d(_) :- fail.
