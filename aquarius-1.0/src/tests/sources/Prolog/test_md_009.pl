
% Mergesort of qsort's 50 elements:

:-mode((msort(A,B,C,D,_,_):-list(A),ground(A),integer(B),uninit(C),uninit(D))).
:-mode((merge(A,B,C,_,_):-list(A),ground(A),list(B),ground(B),uninit(C))).

% This version counts the number of inferences.
main :-
	msort([27,74,17,33,94,18,46,83,65, 2,
               32,53,28,85,99,47,28,82, 6,11,
               55,29,39,81,90,37,10, 0,66,51,
                7,21,85,27,31,63,75, 4,95,99,
               11,28,61,74,18,92,40,53,59, 8],50,S,_,0,N),
	write(N), nl,
	write(S), nl.

% msort(List, N, Sort, Rest, InN, OutN) 
% Sort is a sorted list of the first N elements of List. 
% Rest contains the remaining elements. 
msort(List, 0, [], List) --> add(1).
msort([X|List], 1, [X], List) --> add(1).
msort(List, N, Sort, Rest) -->
        {N>1}, 
	add(4),
        {NL is N>>1}, 
        {NR is N-NL}, 
	% Correctness requires that NL=<NR
        msort(List, NL, Sort1, Mid),
        msort(Mid,  NR, Sort2, Rest), 
        merge(Sort1, Sort2, Sort). 
 
% merge(L1, L2, L, InN, OutN) 
% L is the merging of L1 and L2  
% (Assumes that L1 is no longer than L2)
merge([], L, L) --> add(1).
merge([X|L1], [Y|L2], [X|L]) --> {X<Y}, !, 
	add(2),
        merge(L1, [Y|L2], L). 
merge([X|L1], [Y|L2], [Y|L]) --> {X>=Y}, !, 
	add(2),
        merge(L2, [X|L1], L).

add(N,A,B) :- B is A+N.
