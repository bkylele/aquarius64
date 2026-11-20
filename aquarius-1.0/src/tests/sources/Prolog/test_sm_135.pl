% Benchmark based on arbitrary factorial function.

% Some more precise input modes, to get better performance:
:- mode((fact(A,B,C) :- integer(A),list(B))).
:- mode((bigmul(A,B,C,D) :- integer(A),list(B),integer(C))).

main :-
	print_fact(0),
	print_fact(1),
	print_fact(2),
	print_fact(3),
	print_fact(10),
	print_fact(20),
	print_fact(100),
	nl.

print_fact(N) :-
	factorial(N, F),
	reverse(F, [Head|Tail]),
        write(Head),
        write_fact(Tail),
	nl.

factorial(N, F) :- fact(N, [1], F).

% Factorial function:
fact(0, F, F) :- !.
fact(N, F1, F) :- N>0,
    N1 is N-1,
    bigmul(N, F1, 0, F2),
    fact(N1, F2, F).

% Multiply and add: (integer*bignum)+integer -> bignum
bigmul(Mul, [], 0, []) :- !.
bigmul(Mul, [], Add, [Add]) :- Add>0, !.
bigmul(Mul, [L|BigIn], Add, [Lo|BigOut]) :-
    X is (L*Mul)+Add,
    Lo is X mod 10000,
    Hi is X // 10000,
    bigmul(Mul, BigIn, Hi, BigOut).

write_fact([]).
write_fact([N|L]) :-
        write_four(N),
        write_fact(L).

write_four(N) :- N<10, !, write('000'), write(N).
write_four(N) :- N<100, !, write('00'), write(N).
write_four(N) :- N<1000, !, write('0'), write(N).
write_four(N) :- write(N).

reverse(A, B) :- reverse(A, [], B).

reverse([X|A], L, B) :- reverse(A, [X|L], B).
reverse([], B, B).

