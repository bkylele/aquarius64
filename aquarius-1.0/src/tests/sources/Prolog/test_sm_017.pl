main :- e(Y), built_list(4,Y,X), f(Y), write(X), nl.

built_list(0,_,[]).
built_list(N, Y, [[Y]|[Z]]) :- N1 is N - 1, built_list(N1, Y, Z).

e(Y).

f(z).
