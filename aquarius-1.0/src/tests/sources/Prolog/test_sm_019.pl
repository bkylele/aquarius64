main :- t_redex([7|fac],H_20).
main :- write(ok), nl.

t_redex([_y,_x|_op], _res) :-
	atom(_op),
	write(wrong), nl.
