
% Parameter passing, compare/3, and reified variable test:
main :- sort([A,B,C],L), main(L).

main([A,B,C]) :- main(A,B,C).

main(A, B, C) :- excludev(A, [A,B,C], S), check([B,C], S), write(a), fail.
main(A, B, C) :- excludev(B, [A,B,C], S), check([A,C], S), write(b), fail.
main(A, B, C) :- excludev(C, [A,B,C], S), check([A,B], S), write(c), fail.
main(A, B, C) :- excludev(A, [B,C], S), check([B,C], S), write(d), fail.
main(A, B, C) :- excludev(B, [A,C], S), check([A,C], S), write(e), fail.
main(A, B, C) :- excludev(C, [A,B], S), check([A,B], S), write(f), fail.
main(_, _, _) :- nl.

% Efficient definition of set exclusion:
excludev(A, S1, S) :- excludev_2(S1, A, S, S1).
 
excludev_2([], _, [], _).
excludev_2([B|S1], A, S, BS1) :-
        compare(Order, A, B),
        excludev_3(Order, A, B, S1, S, BS1).
 
excludev_3(<, A, B, S1,    BS1, BS1). 
excludev_3(=, _, _, S1,     S1,   _).    
excludev_3(>, A, B, S1,  [B|S],   _) :- excludev_2(S1, A, S, S1).

% Check for the equivalence of two lists:
check([], []).
check([A|L], [B|M]) :- A==B, check(L, M).
