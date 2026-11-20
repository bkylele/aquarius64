
% Both det/1 and say/1 get uninit(reg).

main :- det(X), write(X), nl.

det(A) :- say(A), !.

say(ok).
