
% Three backtracking loops.
% In C-Prolog m3 goes into an infinite loop because the scope of cut
% stays in the if-then-else.  In Quintus and Aquarius all is well.
% See deref.bug.

main :- m1, m2, m3.

m1 :- n(I), write(I), (I=:=9 -> nl ; fail).

m2 :- n(I), write(I), I=:=9, nl.

m3 :- mx.
m3 :- nl.

mx :- n(I), write(I), (I=:=9 -> !; true), fail.

n(0).
n(N) :- n(M), N is M+1.
