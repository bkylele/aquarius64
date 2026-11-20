
% Test lists and backtracking:
% From "Prolog by Example", page 38.

main :- bubble_sort([5,2,7,8,3,0,9,1,4,6],SS),
	write(SS), nl, fail.
main.

bubble_sort(L,S) :-
	append1(U,[A,B|V],L),
	B<A, !,
	append2(U,[B,A|V],M),
	bubble_sort(M,S).
bubble_sort(L,L).

append1([],L,L).
append1([H|T],L,[H|V]) :- append1(T,L,V).

append2([],L,L).
append2([H|T],L,[H|V]) :- append2(T,L,V).
