% Test choice instruction peephole optimization

main :- nat( x, 2 ), nat( '.', 2 ), nat( _, _ ).

nat( A, B ) :- name_arity_type( A, B, C ), write(C), nl.
nat( _, _ ) :- write(failure), nl.

name_arity_type(_,B,negative   ) :- fail, B=:=0.
name_arity_type(_,B,nonnegative) :- fail, B=:=0.
name_arity_type(A,B,structure  ) :- integer(B), B>0, \+ (A='.',B=:=2).
name_arity_type(A,B,cons       ) :- integer(B), A=='.', B=:=2.
