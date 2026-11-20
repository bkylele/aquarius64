
% Test of dictionary updates:
main :-
	init_array(T),
	read_array(T),
	bonk_array(T),
	fail.
main.

init_array(T) :-
	get(T, fly, vlieg),
	get(T, cat, kat),
	get(T, dog, hond),
	get(T, mouse, muis),
	get(T, ape, aap),
	seal(T).

read_array(T) :-
	fget(T, cat, X2), write(X2), nl,
	fget(T, ape, X5), write(X5), nl,
	fget(T, mouse, X4), write(X4), nl,
	fget(T, fly, X1), write(X1), nl,
	fget(T, dog, X3), write(X3), nl.

bonk_array(T) :- get(T, chicken, kip), write(chicken), nl.
bonk_array(T) :- fget(T, F, vlieg), write(F), nl.
bonk_array(T) :- fget(T, A, B), write(A), write(B), nl.

% Table utilities:
% This code implements a mutable array, represented as a binary tree.
 
% Access a value in logarithmic time and constant space:
% This predicate can be used to create the array incrementally.
get(node(N,W,L,R), I, V) :- get(N, W, L, R, I, V).
 
get(N, V, _, _, I, V) :- I=N, !.
get(N, _, L, R, I, V) :- compare(Order, I, N), get(Order, I, V, L, R).
 
get(<, I, V, L, _) :- get(L, I, V).
get(>, I, V, _, R) :- get(R, I, V).
 
% Access a value:
% This predicate cannot be used to create the array incrementally,
% but it is faster than get/3.
fget(node(N,W,L,R), I, V) :- compare(Order, I, N), fget_2(Order, I, V, W, L, R).

fget_2(<, I, V, _, L, _) :- fget(L, I, V).
fget_2(=, _, V, W, _, _) :- V=W.
fget_2(>, I, V, _, _, R) :- fget(R, I, V).

% Prevent any further insertions in the array:
seal(leaf) :- !.
seal(node(_,_,L,R)) :- seal(L), seal(R).
