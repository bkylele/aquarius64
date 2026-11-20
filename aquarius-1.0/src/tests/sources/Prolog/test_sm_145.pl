main :- write('Solve "Towers of Hanoi" for eight disks.'), nl, hanoi(8).

hanoi(N) :- move(N,a,c,b).

% move(D,F,T,V) - move disk D from F to T, via V
move(0,_,_,_) :- !.
move(N,A,B,C) :-
	M is N-1,
	move(M,A,C,B),
	write('Move disk '), write(N), write(' from tower '), write(A),
	    write(' to tower '), write(B), nl,
	move(M,C,B,A).
