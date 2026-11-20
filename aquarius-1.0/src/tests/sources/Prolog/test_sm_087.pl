
% A state machine in Prolog:
% From "Prolog by Example", page 85.

main :- s([2|10]).

s(X) :- w1(X,Y), p(Y,Z), write(Z), nl.

p(X,Y) :- v0(X,Y).
p(X,Z) :- uv(X,Y), p(Y,Z).
p(X,Z) :- vw(X,Y), p(Y,Z).

w1([U|V],[U|[V|1]]).

v0([U|[0|W]],W).

even(V) :- V1 is V mod 2, V1==0.

uv([U|[V|W]], [U1|[V1|W]]) :-
	even(V), U1 is U*U, V1 is V//2.

vw([U|[V|W]], [U|[V1|W1]]) :-
	V1 is V-1, W1 is U*W.
