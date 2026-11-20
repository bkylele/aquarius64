
% See factoring.bugs

main :- foo(X), numbervars(X,0,_), write(X), nl, fail.
main :- write(done), nl.

foo(a(X)).
foo(b(X)).
foo(a(c)).
