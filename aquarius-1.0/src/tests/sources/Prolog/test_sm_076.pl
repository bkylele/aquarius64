
% Test of disjunctions:

main :- a(A), ( b(A,B) -> c(B,C) ; (d(A);e(B)) ),
	( f(B,C) ; f(C,B) ),
	write(A), write(B), write(C), nl, fail.
main.

a(a).
a(c).
a(b).

b(a,c).
b(c,d).
b(a,e).

c(a,d).
c(b,c).
c(c,b).
c(d,a).

d(a).
d(c).

e(c).
e(b).
e(f).

f(a,b).
f(c,b).
f(c,d).
