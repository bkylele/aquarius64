
main :- my_ground((ground(a),write(b),fail)), write(1), fail.
main :- my_ground((ground(_),write(b),fail)), write(2), fail.
main :- my_ground((ground(a),write(_),fail)), write(3), fail.
main :- my_ground((ground(a),write(b),_)), write(4), fail.
main :- my_ground(function(4,[3,5,6,7],[0,1,2,4],[],[],[],[],[])),
	write(5), fail.
main :- my_ground(function(4,[3,5,6,7],[0,1,_,4],[],[],[],[])),
	write(6), fail.
main :- nl.

% Succeed if argument is my_ground:
my_ground(A) :- nonvar(A), functor(A, _, N), my_ground(N, A).
 
my_ground(N, A) :-
	( N=0
	-> true
	;  N>0,
	   arg(N, A, X),
           N1 is N-1,
	   ( N1=0
	   -> true
	   ;  N1>0,
	      arg(N1, A, Y),
              N2 is N1-1,
	      ( N2=0
	      -> true
	      ;  N2>0,
	         arg(N2, A, Z),
                 N3 is N2-1,
                 my_ground(N3, A),
	         !,
                 my_ground(Z)
	      ),
	      !,
              my_ground(Y)
	   ),
	   !,
           my_ground(X)
	).
