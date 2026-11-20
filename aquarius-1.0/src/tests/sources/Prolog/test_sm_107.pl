
% See varlist_unify.bug

main :- bad(a,X), numbervars(X,0,_), write(X), nl.

bad(X,[p(X)|_]).
