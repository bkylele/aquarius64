
% From a series of quicksort variations by Udi Shapiro, used to check
% scheduling optimizations that can be done by source transformations.

% Top level call for Aquarius Prolog:
main :- list(10000, L), main(L).

main(L) :- picksort(0,L,S), write_list(S), nl, fail.
main(L) :- picksort(1,L,S), write_list(S), nl, fail.
main(L) :- picksort(2,L,S), write_list(S), nl, fail.
main(L) :- picksort(3,L,S), write_list(S), nl, fail.
main(L) :- picksort(4,L,S), write_list(S), nl, fail.
main(_).

write_list([]) :- nl.
write_list([H|T]) :- write(H), nl, write_list(T).

% Top level call for Quintus Prolog:
% (intentionally not called!)
time(Alg) :-
        % statistics(runtime,_),
	list(10000,L), picksort(Alg, L, S),
        % statistics(runtime,[_,Time]),
        write(Time), nl.

% (intentionally not called!)
repeat(N) :- N>=1.
repeat(N) :- N>1, N1 is N-1, repeat(N1).

picksort(0,L,S) :- L=S.
picksort(1,L,S) :- quicksort(L, S).
picksort(2,L,S) :-   seqsort(L, S).
picksort(3,L,S) :-  seqsort1(L, S).
picksort(4,L,S) :-      sort(L, S). % The only one that removes duplicates.

%append([], L, L).
%append([X|L1], L2, [X|L3]) :- append(L1, L2, L3).

%----------------------------------------------------------------------------

quicksort(In,Out) :-
	qsort(In,Out,End), End=[].

qsort([X|In],Out,Out2) :-
	partition(In,X,Smaller,Larger),
	qsort(Smaller,Out,End), End=[X|Out1],
	qsort(Larger,Out1,Out2).
qsort([],Out,Out).
	       
partition([Y|In],X,[Y|Smaller],Larger) :-
	X>=Y, !, partition(In,X,Smaller,Larger).
partition([Y|In],X,Smaller,[Y|Larger]) :-
	X<Y, !, partition(In,X,Smaller,Larger).
partition([],X,[],[]).

%----------------------------------------------------------------------------

seqsort(In,Out) :-
	seqsort(In,Out,End), End=[].

seqsort([],Out,Out).
seqsort([X|In],Out,Out1) :-
	seqpart(In,X,Sm,La,Sm,La,Out,Out1).
	       
seqpart([Y|In],X,[Y|Smaller],Larger,Sm,La,Out,Out1) :-
	X>=Y, !, seqpart(In,X,Smaller,Larger,Sm,La,Out,Out1).
seqpart([Y|In],X,Smaller,[Y|Larger],Sm,La,Out,Out1) :-
	X<Y, !, seqpart(In,X,Smaller,Larger,Sm,La,Out,Out1).
seqpart([],X,[],[],Sm,La,Out,Out2) :-
	seqsort(Sm,Out,End), End=[X|Out1],
	seqsort(La,Out1,Out2).

%----------------------------------------------------------------------------

seqsort1(In,Out) :-
	seqsort1(In,End1,Out,End2), End1=[], End2=[].

seqsort1([],[],Out,Out) :- !.
seqsort1([],[{La,Out1,Out2}|LLs],Out,Out) :- !,
	seqsort1(La,LLs,Out1,Out2).
seqsort1([X|In],LLs,Out,Out1) :-
	seqpart1(In,X,Sm,La,Sm,La,LLs,Out,Out1).

	       
seqpart1([Y|In],X,[Y|Smaller],Larger,Sm,La,LLs,Out,Out1) :-
	X>=Y, !, seqpart1(In,X,Smaller,Larger,Sm,La,LLs,Out,Out1).
seqpart1([Y|In],X,Smaller,[Y|Larger],Sm,La,LLs,Out,Out1) :-
	X<Y, !, seqpart1(In,X,Smaller,Larger,Sm,La,LLs,Out,Out1).
seqpart1([],X,[],[],Sm,La,LLs,Out,Out2) :-
	seqsort1(Sm,[{La,Out1,Out2}|LLs],Out,[X|Out1]).

%----------------------------------------------------------------------------

% Deterministic pseudo-random list generator
% that doesn't rely on built-in random number generation:
list(N,Ls) :-
	integer(N),
	list_2(N,Ls).

list_2(0,[]).
list_2(N,[X|Ns]) :-
	N>0,
	next(N, A,   41,    89,  1991),
	next(N, B,  457,   109,  4449),
	next(N, C, 1009, 10101,  5521),
	X is (A+B+C) mod 10000,
	N1 is N-1, list_2(N1,Ns).

next(N, B, I, J, K) :-
	A is (N*I+J) mod K,
	B is (N*A+J) mod K.

%----------------------------------------------------------------------------

