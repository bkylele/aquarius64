
% Simple backtrack & parameter check:
% See choice_uninit.bug.

main :- foo(X), numbervars(X,0,_), write(X), nl, fail.
main :- write(done), nl.

foo(a).
foo(_).
