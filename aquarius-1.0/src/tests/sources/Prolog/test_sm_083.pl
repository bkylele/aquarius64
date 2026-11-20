
:- entry((beautiful(A) :- atom(A))).

% Test of =../2 and call/1.
% From "Prolog by Example", page 32.

main :- satisfy_property([mary,anne,louise],beautiful),
        write(ok), nl, fail.
main :- satisfy_property([george],beautiful),
        write(wrong1), nl, fail.
main :- satisfy_property([mary,george,anne],beautiful),
        write(wrong2), nl, fail.
main.

satisfy_property([], _).
satisfy_property([X|L], P) :-
        R=..[P,X],
        call(R),
        satisfy_property(L, P).

beautiful(mary).
beautiful(anne).
beautiful(louise).

