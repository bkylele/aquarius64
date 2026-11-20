% Bug found by Ralph on Jan. 21, 1991.
% See file unify_order.bug.
% test(X,1) incorrectly instantiated X to 1.
% This version is extended by multiple specialization to test the analyzer.

main :- test(X, 1), write(X), nl, fail.
main :- test(X, Y), Y=b, write([X,Y]), nl, fail.
main :- test(0, Y), Y=c, write(Y), nl, fail.
main :- test(Y, 0), write(Y), nl, fail.
main :- test(a, Y), write(Y), nl, fail.
main :- test1(X, 1), write(X), nl, fail.
main :- test2(X, Y), Y=b, write([X,Y]), nl, fail.
main :- test3(0, Y), Y=c, write(Y), nl, fail.
main :- test4(Y, 0), write(Y), nl, fail.
main :- test5(a, Y), write(Y), nl, fail.
main.

test(X, X) :- var(X), !.
test(0, _).

test1(X, X) :- var(X), !.
test1(0, _).

test2(X, X) :- var(X), !.
test2(0, _).

test3(X, X) :- var(X), !.
test3(0, _).

test4(X, X) :- var(X), !.
test4(0, _).

test5(X, X) :- var(X), !.
test5(0, _).
