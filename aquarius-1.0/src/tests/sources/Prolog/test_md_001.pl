
% Test compilation of uninit arguments in various combinations:

:- mode(utn(A), uninit(A), true, true, n).
% :- mode(uty(A), uninit(A), true, true, y).
:- mode(udn(A), uninit(A), true, deref(A), n).
% :- mode(udy(A), uninit(A), true, deref(A), y).

main :- utn(A), test_utn1(A), write(1), fail.
main :- utn(A), test_utn2(A), write(2), fail.
main :- test_utn3, write(3), fail.
main :- test_utn4, write(4), fail.
% main :- uty(A), test_uty1(A), write(5), fail.
% main :- uty(A), test_uty2(A), write(6), fail.
% main :- test_uty3, write(7), fail.
% main :- test_uty4, write(8), fail.
main :- udn(A), test_udn1(A), write(9), fail.
main :- udn(A), test_udn2(A), write(a), fail.
main :- test_udn3, write(b), fail.
main :- test_udn4, write(c), fail.
% main :- udy(A), test_udy1(A), write(d), fail.
% main :- udy(A), test_udy2(A), write(e), fail.
% main :- test_udy3, write(f), fail.
% main :- test_udy4, write(g), fail.
main :- nl.

utn(a).
% uty(b).
udn(c).
% udy(d).

test_utn1(A) :- utn(B), A=B.
test_utn2(A) :- utn(A).
test_utn3 :- utn(A), utn(B), A=B.
test_utn4 :- utn(A), utn(A).

% test_uty1(A) :- uty(B), A=B.
% test_uty2(A) :- uty(A).
% test_uty3 :- uty(A), uty(B), A=B.
% test_uty4 :- uty(A), uty(A).

test_udn1(A) :- udn(B), A=B.
test_udn2(A) :- udn(A).
test_udn3 :- udn(A), udn(B), A=B.
test_udn4 :- udn(A), udn(A).

% test_udy1(A) :- udy(B), A=B.
% test_udy2(A) :- udy(A).
% test_udy3 :- udy(A), udy(B), A=B.
% test_udy4 :- udy(A), udy(A).
