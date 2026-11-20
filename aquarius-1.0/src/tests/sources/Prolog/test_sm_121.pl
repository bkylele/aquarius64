
% Apparent exponential size of compound terms with sharing.

main :- 
	exp(A, B), exp(B, C), exp(C, D), exp(D, E), E=x,
	size(A, 0, AA), write(AA), nl,
	size(B, 0, BB), write(BB), nl,
	size(C, 0, CC), write(CC), nl,
	size(D, 0, DD), write(DD), nl,
	size(E, 0, EE), write(EE), nl,
	fail.
main.

exp(A, B) :- A=[B|B].

% Calculate the size of T on the heap:
size(T) --> {structure(T)}, !,
	{functor(T, _, N)}, add(1), add(N), size_args(1, N, T).
size(T) --> {cons(T)}, !, add(2), size_args(1, 2, T).
size(T) --> {atomic(T)}, !.
size(T) --> {var(T)}, !.

size_args(I, N, _) -->  {I>N}, !.
size_args(I, N, T) --> {I=<N}, !,
	{arg(I, T, A)}, size(A), {I1 is I+1}, size_args(I1, N, T).

add(I, X, Y) :- Y is X+I.

cons(X) :- nonvar(X), X=[_|_].
structure(X) :- nonvar(X), \+atomic(X), \+X=[_|_].
