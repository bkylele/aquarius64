% Branch-and-bound algorithm.
% Test of assert, retract, and backtracking.
% Also called lap.pl.

main :- main([p(1,2)], [p(3,4)]).

:- dynamic(cost/2).

cost(10000, no_solution).

% main(_, _) :-
% 	abolish(cost, 2),
% 	assert(cost(10000,no_solution)),
% 	fail.
main(ForcedYes, ForcedNo) :-
	perm([1,2,3,4,5],P2),
	checkyes(ForcedYes, [1,2,3,4,5], P2),
	checkno(ForcedNo, [1,2,3,4,5], P2),
	laplength([1,2,3,4,5], P2, Length),
	updatebound([1,2,3,4,5], P2, Length),
	fail.
main(_, _) :-
	cost(Value, Solution),
	write('Value: '), write(Value),
	write('  Solution: '), write(Solution),nl.

checkyes([p(A,B)|RestYes], P1, P2) :-
	pairmember(A,B, P1, P2),
	checkyes(RestYes, P1, P2).
checkyes([], _, _).

checkno([p(A,B)|RestNo], P1, P2) :-
	\+(pairmember(A,B, P1, P2)),
	checkno(RestNo, P1, P2).
checkno([], _, _).

pairmember(A,B,[A|_],[B|_]).
pairmember(A,B,[_|P1],[_|P2]) :- pairmember(A,B,P1,P2).

laplength([], [], 0).
laplength([A|P1], [B|P2], Len) :-
	element(A,B,L1),
	laplength(P1, P2, L2),
	Len is L1+L2 .

element(1,1,99999).
element(1,2,12).
element(1,3,17).
element(1,4,22).
element(1,5,14).

element(2,1,7).
element(2,2,99999).
element(2,3,5).
element(2,4,10).
element(2,5,8).

element(3,1,22).
element(3,2,19).
element(3,3,99999).
element(3,4,15).
element(3,5,16).

element(4,1,16).
element(4,2,11).
element(4,3,9).
element(4,4,99999).
element(4,5,4).

element(5,1,11).
element(5,2,14).
element(5,3,7).
element(5,4,14).
element(5,5,99999).


perm(Set, [X|Perm]) :-
	delete(Set, X, Rest),
	perm(Rest, Perm).
perm([], []).

delete([X|Rest], X, Rest).
delete([S|Set], X, [S|Rest]) :-
	delete(Set, X, Rest).

updatebound(P1, P2, Length) :-
	cost(OldLen, _),
	Length<OldLen, !,
	retract(cost(_,_)),
	assert(cost(Length, [P1,P2])),
	write('New length = '),write(Length),nl, !.
updatebound(_, _, _).
