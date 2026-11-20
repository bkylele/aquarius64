
% Tests list manipulation and backtracking:

main :- slowsort([4,2,5,3,1], S), write(S), nl, fail.
main.

slowsort(InList, OutList) :-
        permute(InList, OutList),
        ordered(OutList).
 
permute([], []). 
permute(InList, [X|OutList]) :- 
        delete(InList, X, Del),
        permute(Del, OutList). 
 
delete([X|List], X, List). 
delete([X|List], Y, [X|Del]) :- 
        delete(List, Y, Del). 
 
ordered([]). 
ordered([_]). 
ordered([A,B|List]) :- A=<B, ordered([B|List]).
