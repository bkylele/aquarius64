main :- a(X,_), numbervars(X,0,_), write(X), nl.

a([X|Y],[X,Y]) :- c, b(Y,_).
b(X,[a|X]).
c.
