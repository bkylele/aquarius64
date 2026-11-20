
% Deref link test.

main :- a(A), X=[A,B,C], B=C, A=B,
	a(D), D=C, write(ok), nl.
main :- write(wrong), nl.

a(A) :- sort([1], A).
