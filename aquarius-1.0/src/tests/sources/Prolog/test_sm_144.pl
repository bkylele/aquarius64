% Break a list into all sublists (con6)

main :-
	concat(X,Y,[a,b,c,d,e]),
	write(X), write(' '), write(Y), nl,
	fail.
main.

concat([],L,L).
concat([X|L1],L2,[X|L3]) :- concat(L1,L2,L3).
