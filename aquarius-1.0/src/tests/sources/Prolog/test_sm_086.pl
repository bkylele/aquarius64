

% Hamilton cycle and spanning tree:
% From "Prolog by Example", page 51.

% Answers:
% hamilton 1:
% hamilton 2:
% [a,c,e,d,b]
% stree1 1:
% [a-b,b-c,b-d]
% stree2 1:
% [b-d,b-c,a-b]
% stree1 2:
% [a-b,b-d,b-c,d-e]
% stree2 2:
% [d-e,b-c,b-d,a-b]

main :- write('hamilton 1:'), nl, fail.
main :- g1(G), hamilton(G,C), write(C), nl, fail.
main :- write('hamilton 2:'), nl, fail.
main :- g2(G), hamilton(G,C), write(C), nl, fail.
main :- write('stree1 1:'), nl, fail.
main :- g1(G), stree1(G,T), write(T), nl, fail.
main :- write('stree2 1:'), nl, fail.
main :- g1(G), stree2(G,T), write(T), nl, fail.
main :- write('stree1 2:'), nl, fail.
main :- g2(G), stree1(G,T), write(T), nl, fail.
main :- write('stree2 2:'), nl, fail.
main :- g2(G), stree2(G,T), write(T), nl, fail.
main.

% Hamiltonian cycle in a graph:
hamilton(G,C) :-
	edge(U-V,G),  path(U,V,G,C),
	\+uncovered(C,G), !.

uncovered(C,G) :- node(V,G), \+member(V,C).

% Spanning tree: version 1 (declarative)
stree1(G,T) :-
	sublist(G,T), tree(T),
	\+graphuncovered(T,G), !.

sublist(G,[]).
sublist([E|G],[E|T]) :- sublist(G,T).
sublist([E|G],T) :- sublist(G,T).

tree(T) :- \+unconnected(T), \+hascycle(T).

unconnected(T) :- node(U,T), node(V,T), \+path(U,V,T,P).

hascycle(T) :- edge(U-V,T), path(U,V,T,[U,X,Y|P]).

graphuncovered(T,G) :- node(V,G), \+node(V,T).

% Spanning tree: version 2 (procedural)
stree2(G,T) :-
	member(E,G), spread([E],T,G),
	\+spread(T,T1,G), !.

spread(T,T1,G) :- addedge(T,T1,G).
spread(T,T2,G) :- addedge(T,T1,G), spread(T1,T2,G).

addedge(T,[V-W|T],G) :-
	member(V-W,G),
	( node(V,T), \+node(W,T)
	; node(W,T), \+node(V,T)
	).

% Utility predicates

path(U,V,G,P) :- path1(U,[V],G,P).

path1(U,[U|P],G,[U|P]).
path1(U,[W|P2],G,P) :-
	edge(V-W,G), \+member(V,P2),
	path1(U,[V,W|P2],G,P).

edge(V-W,[V-W|G]).
edge(W-V,[V-W|G]).
edge(V-W,[E|G]) :- edge(V-W,G).

node(V,G) :- edge(V-W,G).

member(X, [X|_]).
member(X, [_|L]) :- member(X, L).

% Some graphs:

g1([a-b,b-c,b-d]).

g2([a-b,b-d,b-c,d-e,c-e,a-c]).
