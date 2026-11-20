
% Backtracking test:

main :- concat(A,B,[1,2,3,4,5,6,7,8,9,0]),
	write(A), write(B), nl,
	fail.
main :- write(ok), nl.

concat([], L, L).
concat([X|L1], L2, [X|L3]) :- concat(L1, L2, L3).
