% Water pouring puzzle.
% Peter Van Roy, Feb. 17, 1991

% Given two containers of given size, this program finds the minimal sequence
% of states to go from a given beginning state (e.g. both containers empty) to 
% a given ending state (e.g. first container has a given contents).

main :- search(0, 0, 0, 4, Ans), write(Ans), nl.

:- dynamic m/1, n/1.

m(3).
n(5).

sizes(M, N) :-
	retract(m(_)), asserta(m(M)),
	retract(n(_)), asserta(n(N)).

search(MI, NI, MG, NG, Ans) :- iter_search(0, MI, NI, MG, NG, Ans).

% Iterative deepening to find shortest path.
iter_search(D, MI, NI, MG, NG, Ans) :-
	write('Depth '), write(D), nl,
	path_search(D, MI, NI, MG, NG, [], Ans).
iter_search(D, MI, NI, MG, NG, Ans) :-
	D1 is D+1,
	iter_search(D1, MI, NI, MG, NG, Ans).

% Search the state space without repeating states, up to a given depth.
path_search(_, MI, NI, MG, NG, Path, Path) :- MI=MG, NI=NG.
path_search(D, MI, NI, MG, NG, Path, Ans) :-
	D>0, D1 is D-1,
	step(MI, NI, MO, NO), % Single operation.
	S = state(MO,NO),
	\+member(S, Path), % Don't repeat any states.
	path_search(D1, MO, NO, MG, NG, [S|Path], Ans).

% A single step of the search.
% This predicate is optimized to avoid zero states and some identical states.
% 1. Pour M into N.
step(MI, NI, MO, NO) :- /* 1a. M is not empty. */
	MI>0,
	m(M), n(N),
	MO is MI-(N-NI),
	mtest(MO),
	NO = N.
step(MI, NI, MO, NO) :- /* 1b. M becomes empty. */
	MI>0,
	MO = 0,
	NO is MI+NI,
	ntest(NO).
% 2. Pour N into M.
step(MI, NI, MO, NO) :- /* 2a. N is not empty. */
	NI>0,
	m(M), n(N),
	NO is NI-(M-MI),
	ntest(NO),
	MO = M.
step(MI, NI, MO, NO) :- /* 2b. N becomes empty. */
	NI>0,
	NO = 0,
	MO is MI+NI,
	mtest(MO).
% 3. Fill M.
step(MI, NI,  M, NI) :- m(M), MI=\=M.
% 4. Fill N.
step(MI, NI, MI,  N) :- n(N), NI=\=N.
% 5. Pour M out.
step(MI, NI,  0, NI) :- MI=\=0.
% 6. Pour N out.
step(MI, NI, MI,  0) :- NI=\=0.

% Consistency checks.
mtest(X) :- X>=0, m(M), X=<M.
ntest(X) :- X>=0, n(N), X=<N.

member(X, [X|_]).
member(X, [_|L]) :- member(X, L).
