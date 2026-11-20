
% See foobar.bug

main :- foo([A|B]), numbervars([A|B],0,_), write(A), write(B), nl, fail.
main :- foo([1|B]), numbervars(B,0,_), write(B), nl, fail.
main.

:- mode((foo(X) :- nonvar(X))).

foo([X,_]) :- var(X), !.
