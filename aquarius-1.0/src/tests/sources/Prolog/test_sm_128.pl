% Date: Mon, 2 Jul 90 20:08:06 PDT
% From: langen%pollux.usc.edu@usc.edu (Anno Langen)
% To: vanroy@pisces.Berkeley.EDU
% Subject: qsort on arrays

% Hi Peter,
% you mentioned Prolog vs. C benchmarks in your presentation.  With
% present compiler technology we cannot expect an in-array sort
% algorithm to be compiled from a Logic Program.  We can, however, avoid
% dealing with twice the data size, which results from using lists
% instead of arrays.  I would be interested how the following (very
% little logical) qsort algorithm performs in comparison to the ones you
% tested.  Be warned: The code is fairly ugly.

% 	Anno

% Date: Tue, 3 Jul 90 23:27:03 PDT
% From: langen%pollux.usc.edu@usc.edu (Anno Langen)

% It doesn't run under Quintus?  How odd.  I tested the code before I
% sent it, and just tested it some more (Quintus 2.0 and 2.4.2).  Please
% mail me the case which doesn't work.  In case mailing introduced a
% typo I repeat the file below.

% You are right!  The current select_pivot is not only naive it is also
% only pseudo general.  A select_pivot that can be made less naive
% without incurring tremendous cost would leave the array unchanged and
% return the pivot position.  In the body of qsort the pivot position
% would then have to be skipped when Low/High are
% incremented/decremented to it.

main :- qsort(s(31,41,59,26,53,58,97), Q),
	write(Q), nl, fail.
main :- qsort(s(27,74,17,33,94,18,46,83,65, 2,
                32,53,28,85,99,47,28,82, 6,11,
                55,29,39,81,90,37,10, 0,66,51,
                 7,21,85,27,31,63,75, 4,95,99,
                11,28,61,74,18,92,40,53,59, 8),Q),
	write(Q), nl.

%%% qsort on arrays (not very logical)

qsort(A, S) :- same_functor(A, S, N), qsort(1, N, A, _ScratchList, S).

% qsort(Low, High, Array, ScratchList, SortedArray) SortedArray
% contains the part of the Array between Low and High in sorted form
% (between Low and High).  The ScratchList allows sharing of temporary
% arrays.  This way O(log n) temporary arrays are used rather than O(n). 

qsort(L, L, A, _, S) :- arg(L, A, X), arg(L, S, X).
qsort(L, H, _, _, _) :- H < L.
qsort(L, H, A, [Sx|SL], S) :- L < H,
	select_pivot(L, H, A, B, P),
	M is L+1, same_functor(A, Sx, _),
	split(M, L, H, P, B, Sx, J),
	arg(J, S, P),
	K is J+1, I is J-1, 
	qsort(L, I, Sx, SL, S), qsort(K, H, Sx, SL, S).

% split(I, Low, High, Pivot, Array, SplitArray, SplitIndex)
% SplitArray contains between Low and High elements from Array after I.
% The elements before/after SplitIndex are smaller/larger than Pivot.

split(_, L, L, _, _, _, L) :- !.
split(I, L, H, P, A, S, SI) :- arg(I, A, X), J is I+1,
	( X < P -> arg(L, S, X), M is L+1, split(J, M, H, P, A, S, SI)
	; arg(H, S, X), G is H-1, split(J, L, G, P, A, S, SI)).

% select_pivot(Low, High, Array, NewArray, Pivot) NewArray is like Array with
% Pivot at Low position.  Current implementation is naive.

select_pivot(L, _, A, A, P) :- arg(L, A, P).
	
same_functor(A, B, N) :- functor(A, F, N), functor(B, F, N).


