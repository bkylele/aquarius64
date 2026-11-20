

main :-
	sort([], X0),
	sort([a|X0], X1),
	sort([c|X1], X2),
	sort([b|X2], X3),
	x(X0, X1, X2, X3, Z), write(Z), nl.

x([], [a], [a,c], [a,b,c], ok) :- !.
x(_, _, _, _, wrong).
