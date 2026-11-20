
main :- X=s(A,B,C), varset(X, S), numbervars(S,0,_), write(S), nl, fail.
main :- X=s(B,C,A,D), varset(r(s(A),b(X),[C,B]), S), numbervars(S,0,_), write(S), nl, fail.
main.

% *** Gather all variables used in a term: (in a set or a bag)
varset(Term, VarSet) :- write('A'), varbag(Term, VB),
        write('B'), sort(VB, VarSet).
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
