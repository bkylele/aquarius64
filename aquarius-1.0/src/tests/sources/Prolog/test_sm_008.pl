
% SDDA example of non-tail recursion
% Example modified from an original due to Mike Carlton

main :- write('Match:'), nl, fail.
main :- write('23 123 123 123 23 123 123 123 '), nl, fail.
main :- int(N), binder(A,B,C,N), check(A,B,C,D), write(D), write(' '), fail.
main :- int(N),  dummy(A,B,C,N), check(A,B,C,D), write(D), write(' '), fail.
main :- nl.

int(0).
int(1).
int(2).
int(3).

binder(A,B,C,0) :- B=C.
binder(A,B,C,N) :- N>0, N1 is N-1, dummy(A,B,C,N1), A=B.

dummy(A,B,C,N) :- binder(A,B,C,N).

check(A,B,C,123) :- A==B, B==C, !.
check(A,B,C,12) :- A==B, !.
check(A,B,C,23) :- B==C, !.
check(A,B,C,13) :- A==C, !.
check(A,B,C,0).
