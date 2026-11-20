
% Same as tesu22.pl, but uses my_sort instead of sort.
% However, it does use keysort.

main :- X=s(A,B,C), varset(X, S), numbervars(S,0,_), write(S), nl, fail.
main :- X=s(B,C,A,D), varset(r(s(A),b(X),[C,B]), S), numbervars(S,0,_), write(S), nl, fail.
main.

% *** Gather all variables used in a term: (in a set or a bag)
varset(Term, VarSet) :- write('A'), varbag(Term, VB),
        write('B'), copy_term(VB,VBC), numbervars(VBC,0,_), write(VBC), nl,
	my_sort(VB, VarSet).
varbag(Term, VarBag) :- varbag(Term, VarBag, []).
 
varbag(Var) --> {var(Var)}, !, {write('C')}, [Var].
varbag(Str) --> {nonvar(Str)}, !, {write('D')},
        {functor(Str,_,Arity)}, varbag(Str, 1, Arity).
 
varbag(_Str, N, Arity) --> {N>Arity}, !.
varbag(Str, N, Arity) --> {N=<Arity}, !,
        {write('E')},
        {arg(N, Str, Arg)},
        {write('F')},
        varbag(Arg),
        {write('G')},
        {N1 is N+1},
        varbag(Str, N1, Arity).

% Return the set of entries with duplicate entries listed only once.
% This code does *not* unify variables (like the compiler's version 
% of filter_uniq does, of which this is a derivative).
my_sort(Bag, Uniq) :-
        list_to_key(Bag, KeyBag),
        keysort(KeyBag, KeySet),
	skip_dups(KeySet, Uniq).

skip_dups([], []).
skip_dups([X], [A]) :- X=(A-_).
skip_dups([X,Y|L], SD) :- X==Y, !, skip_dups([Y|L], SD).
skip_dups([X,Y|L], [A|SD]) :- X=(A-_), skip_dups([Y|L], SD).

% Convert a list into a keylist, ready for keysort:
list_to_key([], []).
list_to_key([V|Bag], [V-V|KeyBag]) :- list_to_key(Bag, KeyBag).
