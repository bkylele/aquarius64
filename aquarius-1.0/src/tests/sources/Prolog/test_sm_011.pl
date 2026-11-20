:- entry((a(X,Y) :- true)).

main :- X = a(Y,Z), Y = 3, call(X).

a(1,2) :- write(wrong), nl.
a(1,3) :- write(wrong), nl.
a(3,4) :- write(ok), nl.


% With :- entry((a(X,Y) :- nonvar(X),var(Y))).
% it does not execute correctly under Aquarius.
