main :- a, b.
main :- write(wrong), nl.

a :- [X,Y] =.. [A|B], numbervars([A|B],0,_), write(A), write(B), nl.
b :- [] =.. [A|B], numbervars([A|B],0,_), write(A), write(B), nl.
