
% A simple template matcher. This is not likely to be of much interest to
% Prolog wizards, but some beginners might find it interesting.
% See examples for how it works. Arg1 to match/2 is a template, arg2 is
% a piece of text, and the object of the code is to instantiate variables
% in the template so that it `matches' the text.
% Ken Johnson, July 1990, comp.lang.prolog

main :- test1, write(ok), nl, fail.
main :- test2(X), write(X), nl, fail.
main :- test3(X), write(X), nl, fail.
main :- test4(X), write(X), nl, fail.
main :- test5(X), write(X), nl, fail.
main :- test6(X), write(X), nl, fail.
main.

test1 :-
	match([the,quick,brown,fox],[the,quick,brown,fox]).

test2(X) :-					% X = [quick]
	match([the,X,brown,fox],[the,quick,brown,fox]).

test3(X) :-					% X = [quick,brown]
	match([the,X,fox],[the,quick,brown,fox]).

test4(X) :-						% X is null
	match([the,quick,brown,X,fox],[the,quick,brown,fox]).

test5(X) :-						% X = [a,rose]
	match([X,is,X,is,X],[a,rose,is,a,rose,is,a,rose]).

test6(X) :-						% FAILS correctly
	match([X,is,X,is,X],[fat,'freddy''s',cat,is,a,rose,is,a,rose]).

match([],[]).
match([X1|T1],Text) :-
	matchv(X1,A-A,T1,Text).
match([X1|T1],[X2|T2]) :-	% The nonvar avoids extra solutions in
	nonvar(X1),		% cases like match([X,b,c],[a,b,c])
	match(T1,T2),		% by avoiding the solution X=a
	X1 = X2.		% (X=[a] is the only solution intended)

matchv(Stuff,Stuff-[],Template,Text) :-
	match(Template,Text).
matchv(X,Stuff-[Word|A],Template,[Word|Text]) :-
	matchv(X,Stuff-A,Template,Text).
