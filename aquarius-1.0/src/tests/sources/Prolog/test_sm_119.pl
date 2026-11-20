
% Testing unification combinations and if-then-else:
% Answer should be: bcaxbcbcbbcaxbc

main :- X=[b|_], a(X), d(X), fail.
main :- nl.

a(X) :- X=[_,_,a],
	(X=[b,_,Y], nonvar(Y) -> true ; X=[_,b,_]),
	X=[_,c,_].
	% (X=[Y,_,c], var(Y) -> Y=x ; X=[_,c,_]).

d([A,B,C]) :- write(A), write(B), write(C).
