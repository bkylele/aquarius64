/* comparisons and list processing: qsort */
main :-
	list1(X),
	qsort(X,Y),
	write(Y), nl.

qsort([],[]) :- !.
qsort([A|As], B) :-
	filter(A, As, Smaller, Greater),
	qsort(Smaller, SmallerSorted),
	qsort(Greater, GreaterSorted),
	append(SmallerSorted, [A|GreaterSorted], B).

filter(A,[],[],[]) :- !.
filter(A, [B|Bs], [B|Cs], Ds) :-
	A > B,
	filter(A, Bs, Cs, Ds).
filter(A, [B|Bs], Cs, [B|Ds]) :-
	A =< B,
	filter(A, Bs, Cs, Ds).

append([], X, X) :- !.
append([X|Xs], Y, [X|Zs]) :-
	append(Xs, Y, Zs).

list1([23,8,4,0,45,98]).


