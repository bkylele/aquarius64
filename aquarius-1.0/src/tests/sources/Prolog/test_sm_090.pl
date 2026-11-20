
% Test absence of double indirection:
% This test from a bug that resulted in a double
% indirection in the output.

:- mode(m(A),uninit(A),true,(compound(A),rderef(A)),n).

main :- m(A), A=[B|C], n(A,B,C), fail.
main :- m(X), X=A, A=[B|C], n(A,B,C), fail.
main :- m(A), A=s(B,C), n(A,B,C), fail.
main :- m(X), X=A, A=s(B,C), n(A,B,C), fail.
main :- o(A), A=[B|C], n(A,B,C), fail.
main :- o(X), X=A, A=[B|C], n(A,B,C), fail.
main :- o(A), A=s(B,C), n(A,B,C), fail.
main :- o(X), X=A, A=s(B,C), n(A,B,C), fail.
main.

n(A,B,C) :- write(A), write(B), write(C), nl.

m([1|2]).
m(s(3,4)).

o([1|2]).
o(s(3,4)).
