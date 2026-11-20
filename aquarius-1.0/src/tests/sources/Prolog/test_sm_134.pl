% Date: Mon, 20 May 91 16:51:49 PDT
% From: carlton@aldebaran.Berkeley.EDU (Mike Carlton)
% To: vanroy@aldebaran.Berkeley.EDU
% Subject: prolog string program

% Peter, 

% Below is the string program I was talking about earlier.
% Running main(4,[1,2,3,4]) uses 323400 global stack, 805452 local stack
% and about 3.85 sec runtime.  Or, running main(3,[1,2,3]) uses only 17416 
% local stack, 7388 global stack and 0.13 sec.  

% This is a quick hack, so I haven't tried to write particularly 
% efficient code.  And, it has concat in it's inner loop, so I hope you 
% have your concat optimizer running.

% Cheers,
% --mike

% Generate a minimal string containing all length Len combinations of Digits
% main(3, [1,2,3]) produces:
% 	[1,1,1,2,1,1,3,1,2,2,1,2,3,1,3,2,1,3,3,2,2,2,3,2,3,3,3,1,1]
%	Length of string: 29

% For correct dataflow analysis:
:- entry((comb(_,_,_) :- true)).

main :- main(3, [1,2,3]).

main(Len, Digits) :-
	bagof(X, comb(Len, Digits, X), Set), 
	cover(Set, String),
	write(String), nl,
	length(String, Count), 
	write('Length of string: '), write(Count), nl.

cover([[Head|Tail]|Rest], String) :-
	cover(Rest, Tail, TailString),
	concat([Head|Tail], TailString, String).

cover([], _, []).
cover(Set, Head, [N|Tail]) :-
	member(S, Set),
	head_match(Head, S),
	delete(S, Set, NewSet),
	last(S, N),
	concat(Head, [N], [_|NewHead]),
	cover(NewSet, NewHead, Tail).

comb(0, _, []).
comb(L, Digits, [H|T]) :-
	L > 0,
	L1 is L-1,
	member(H, Digits),
	comb(L1, Digits, T).

member(S, [S|_]).
member(S, [_|Tail]) :-
	member(S, Tail).

concat([], X, X).
concat([H|T], X, [H|L]) :-
	concat(T, X, L).

delete(S, [S|Set], Set).
delete(S, [Other|Set], [Other|Tail]) :-
	delete(S, Set, Tail).

head_match([], _).
head_match([H|Partial], [H|Set]) :-
	head_match(Partial, Set).

last([N], N).
last([_|Tail], N) :-
	last(Tail, N).

