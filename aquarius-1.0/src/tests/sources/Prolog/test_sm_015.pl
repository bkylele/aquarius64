% Same as test06.pl, except reverse order of population/2 arguments.
main :-
	write(population_of_china_is_),
	population(Y, china),
	write(Y), nl, !,
	population(Y, X),
	write(X), write('-->'), write(Y), nl.

population(54,   france).
population(61,   italy).
population(54,   vietnam).
population(220,  usa).
population(250,  ussr).
population(1000, china).
population(120,  japan).

