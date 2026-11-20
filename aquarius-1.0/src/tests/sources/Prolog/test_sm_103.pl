
% See rderef.bug

main :- A = [a|Y], f(X,Y), B=[a|X], A=[a,[b]], write(A), nl,
        write(B), nl, concat(B,[c],Z), write(Z), nl.
f(X,X).

concat([],L,L).
concat([X|L1],L2,[X|L3]) :- concat(L1,L2,L3).

