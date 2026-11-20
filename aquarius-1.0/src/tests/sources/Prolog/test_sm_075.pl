
% Simple test of mode updating in flatten:

main :- a(A), write(A), fail.
main :- nl.

a(A) :- ( b(B) ; c(B) ), d(A,B).
a(A) :- ( b(B) ; c(B) ), e(s(A),t(B)).

b(a).
b(b).

c(c).
c(d).

d(X,X).

e(s(X),t(X)).
