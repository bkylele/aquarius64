% Prolog by Example, pg. 104

main :- ans(M), write(M), nl.

% What number ending in 5 can be multiplied by 5 by moving the last 5
% to the front?
ans(M) :- append(M, [5,0], L10), L5 = [0,5|M], half(L10, L5).

half(X, Y) :- half(0, X, [], Y, []).

half(0, U, U, V, V).
half(C, [A|X], U, [B|Y], V) :- h(C,A,B,D), half(D, X, U, Y, V).

h(0,0,0,0).
h(0,1,0,1).
h(0,2,1,0).
h(0,3,1,1).
h(0,4,2,0).
h(0,5,2,1).
h(0,6,3,0).
h(0,7,3,1).
h(0,8,4,0).
h(0,9,4,1).
h(1,0,5,0).
h(1,1,5,1).
h(1,2,6,0).
h(1,3,6,1).
h(1,4,7,0).
h(1,5,7,1).
h(1,6,8,0).
h(1,7,8,1).
h(1,8,9,0).
h(1,9,9,1).

%%%%%%%%%%%%%

proper_list([]).
proper_list([_|L]) :- proper_list(L).

append([], L, L).
append([X|L1], L2, [X|L3]) :- append(L1, L2, L3).

zero([]).
zero([0|L]) :- zero(L).
