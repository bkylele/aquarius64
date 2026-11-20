
:- mode((foo(A):-var(A))).

main :- foo(X), write(X), nl.
main :- write(wrong), nl.

foo(x):-bar(x).
foo(ok):-bar(ok).

bar(ok).
