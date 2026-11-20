% Mr. S and Mr. P problem.
% Solution by David Warren (Prolog by Example, pg. 137)

main :- answer(S, P), write(S), nl, write(P), nl.

% Needed to ensure correctness of dataflow analysis:
:- entry((compatible(A,B) :- true)).
:- entry((sumvalue(A) :- true)).
 
:- entry((statement1(A) :- true)).
:- entry((statement2(A) :- true)).
:- entry((statement3(A,B) :- true)).
 
:- entry((one(A,B,C) :- true)). 
:- entry((several(A,B) :- true)).
:- entry((every(A,B,C) :- true)).

% Mr. S: I don't know the numbers.
statement1(P) :- several(S, compatible(S,P)).

% Mr. P: I knew you didn't know them; I don't know them either.
statement2(S) :- every(P, compatible(S,P), statement1(P)),
		 several(P, compatible(S,P)).

% Mr. S: Now I know the numbers!
statement3(P, S1) :-
		 one(S,
		     (sumvalue(S), statement2(S), compatible(S,P)),
		     S1).

% Mr. P: Now I know them too!
statement4(S, P1) :-
		 one(P,
		     (statement3(P,S), compatible(S,P)),
		     P1).

% Question: What are the numbers?
answer(S, P) :- statement4(S, P).

%%%%%% Definitions of the quantifiers.

% These definitions can be made more efficient by not collecting all
% solutions, but only enough to check their truth or falsity.

one(X, P, X1) :- setof(X, P, [X1]).
several(X, P) :- setof(X, P, Xs), length(Xs, N), N>1.
every(X, P, Q) :- \+ (P, \+(Q)).

%%%%%% Supporting definitions.

% Sum values range from 4 to 198.
sumvalue(S) :- range(S, 4, 198).

compatible(S, P) :- nonvar(S), !,
	Mmax is S//2, S99 is S-99, max(2, S99, Mmin),
	range(M, Mmin, Mmax),
	P is M*(S-M).
compatible(S, P) :- nonvar(P), !,
	sqroot(P, Mmax), P99 is P//99, max(2, P99, Mmin),
	range(M, Mmin, Mmax),
	N is P//M, P is M*N,
	S is M+N.
compatible(S, P) :-
	range(M, 2, 99),
	range(N, 2, 99),
	S is M+N,
	P is M*N.

%%%%%% Utility predicates.

range(I, L, M) :- nonvar(I), !, L=<I, I=<M.
range(I, I, _).
range(I, L, M) :- L<M, L1 is L+1, range(I, L1, M).

max(X, Y, X) :- X>=Y, !.
max(X, Y, Y) :- X<Y, !.

% sqroot(N, RN) :- RN is floor(sqrt(N)).

% This definition of square root may be used if the Prolog system does
% not support the above.
sqroot(N, RN) :- N<181, !,
	N1 is N*4, N2 is N*2,
	sqroot(N1, RN1, 0, N2),
	RN is RN1//2.
sqroot(N, RN) :- N<32768, !,
	N1 is N*4,
	sqroot(N1, RN1, 0, 363),
	RN is RN1//2.
sqroot(N, RN) :-
	sqroot(N, RN, 0, 363).

% sqroot expanded to include upper and lower limits.
sqroot(N, RN, RN, _) :- N=:=RN*RN, !.
sqroot(N, RN, RN, RN1) :- RN1-RN<2, !.
sqroot(N, RN, LL, UL) :-
	ML is (LL+UL+1)//2, M is ML*ML,
	sqrootn(N, RN, LL, UL, ML, M).

% sqrootn sets up for next invocation of sqroot.
sqrootn(N, RN, LL, UL, ML, M) :- M>N,  !, sqroot(N, RN, LL, ML).
sqrootn(N, RN, LL, UL, ML, M) :- M=<N,    sqroot(N, RN, ML, UL).


