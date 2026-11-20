
% Inspired by Bruce's test16.pl:
main :- X = [_|_], a(Z), b(X,Q), c(Z), d(X,S), write(Q), write(S), fail.
main :- nl.
 
a([]).
a([a,b,c]).

b([_],     a).
b([_,_],   b).
b([_,_,_], c).

c([_|_]).

d([_,X,_], d) :- var(X), !.
d(_,       e).
