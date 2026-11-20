
% det/1 gets uninit(reg), say/1 gets uninit(mem).

main :- det(X), write(X), nl.

det(A) :- say(A), !.

say(A) :- p(A,A).

p(ok,ok).
