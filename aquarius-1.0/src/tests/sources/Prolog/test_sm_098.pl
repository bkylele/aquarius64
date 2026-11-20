
% See deref_link.bug
:- mode(initread(A),uninit(A),true,true,n).
:- mode(readrest(A,B),uninit(B),ground(A),(ground(A),ground(B)),n).

main :- initread(X), write(X), nl, fail.
main.

initread([K1,K2|U]) :- my_get(K1), my_get0(K2), readrest(K2,U).

my_get(48).
my_get0(49).

readrest(49, "2").
readrest(50, "3").
