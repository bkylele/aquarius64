
% See varlist.bug

main :- foo(a+b,X), numbervars(X,0,_), write(X), nl, fail.
main :- foo(Y+b,X), numbervars([X|Y],0,_), write(X), write(Y), nl, fail.
main.

foo(_,d).
foo(a+_,c).
