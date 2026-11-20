
% Long dereference chains:

main :-
	ml(50, L, X),
	X=3,
	sl(L, 1, S),
	write(S), nl.

% Delayed binding creates a long chain:
ml(0, [], _).
ml(N, [X|L], Y) :- N>0, N1 is N-1, ml(N1, L, X), X=Y.

sl([], N, N).
sl([X|L], N, M) :- N1 is N+X, sl(L, N1, M).
