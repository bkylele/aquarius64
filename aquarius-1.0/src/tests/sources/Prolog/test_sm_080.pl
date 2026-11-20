
% This program needs 13 analysis passes for fixpoint.

main :- main(11), main(12).

main(Z) :- a(Z,a,B,C,D,E,F,G,H,I,J,K,L,M), numbervars(M,0,_), write(M), nl.

a(0,_,_,_,_,_,_,_,_,_,_,_,_,_).
a(Z,A,B,C,D,E,F,G,H,I,J,K,L,M) :- Z>0,
      Z1 is Z-1,
      a(Z1,B,C,D,E,F,G,H,I,J,K,L,M,A), A=B.
