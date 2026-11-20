% Simple concat example (con1)

main :-
	concat([a,b,c],[d,e],X),
	write(X), nl.

concat([],L,L).
concat([X|L1],L2,[X|L3]) :- concat(L1,L2,L3).
