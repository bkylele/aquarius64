
% See init_uninit.bug

main :- a1([a,s,d], 3), write(ok1), nl, fail.
main :- a([a,s,d], 3), write(ok2), nl, fail.
main :- a2(L, 3), L=[a,s,d], write(ok3), nl, a(L, 3), L=[a,s,d], write(ok4), nl.

a([], 0).
a([_|X], N) :- N1 is N - 1, a(X, N1).

a1([], 0).
a1([_|X], N) :- N1 is N - 1, a1(X, N1).

a2([], 0).
a2([_|X], N) :- N1 is N - 1, a2(X, N1).
