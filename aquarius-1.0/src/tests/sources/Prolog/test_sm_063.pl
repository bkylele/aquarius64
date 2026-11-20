
main :- a(b, X), write(X), nl.

a(A, B) :- (A\==a -> b(B); c(B)).

b(ok).

c(wrong).
