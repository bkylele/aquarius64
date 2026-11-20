
% Argument selection and unification of nested structures.
% See dead_code.bug

main :- lessp1(remainder(1,2), C, D), numbervars([C|D],0,_), write(C), write(D), nl, fail.
main :- lessp1(quotient(1,2), C, D), numbervars([C|D],0,_), write(C), write(D), nl, fail.
main :- lessp2(A, B, not(zerop(1))), numbervars([B|A],0,_), write(B), write(A), nl, fail.
main :- lessp2(A, B, and(not(zerop(2)),or(zerop(3),not(equal(3,1))))),
	numbervars([B|A],0,_), write(B), write(A), nl, fail.
main.

% These two clauses used to compile a jump to a non-existent destination:
lessp1(remainder(_,Y), Y, not(zerop(Y))) :- !.
lessp1(quotient(I,J), I, and(not(zerop(I)),or(zerop(J),not(equal(J,1))))) :- !.

lessp2(remainder(_,Y), Y, not(zerop(Y))) :- !.
lessp2(quotient(I,J), I, and(not(zerop(I)),or(zerop(J),not(equal(J,1))))) :- !.
