
% Backtracking and a list predicate:
% From "Prolog by Example", page 32.
% Due to van Emden.

main :- combinations(s(s(0)), [a,b,c,d,e], SS),
	write(SS), nl, fail.
main.

combinations(s(N),[H|T],[H|U]) :- combinations(N,T,U).
combinations(s(N),[_|T],U) :- combinations(s(N),T,U).
combinations(0,_,[]).
