
main :- write('Match:'), nl, fail.
main :- write('a b b b c d e f f f g g h h i j'), nl, fail.
main :- overlap(1, 3, 2, 4), write(a), write(' '), fail.
main :- overlap(1, 4, 2, 3), write(b), write(' '), fail.
main :- overlap(2, 3, 1, 4), write(c), write(' '), fail.
main :- overlap(2, 4, 1, 3), write(d), write(' '), fail.
main :- overlap(3, 3, 2, 4), write(e), write(' '), fail.
main :- overlap(2, 4, 3, 3), write(f), write(' '), fail.
main :- overlap(2, 4, 4, 4), write(g), write(' '), fail.
main :- overlap(2, 4, 2, 2), write(h), write(' '), fail.
main :- overlap(4, 4, 2, 4), write(i), write(' '), fail.
main :- overlap(2, 2, 2, 4), write(j), nl, fail.
main :- overlap(1, 2, 3, 4), write(wrong1), nl, fail.
main :- overlap(3, 4, 1, 2), write(wrong2), nl, fail.
main :- overlap(1, 2, 2, 4), write(wrong3), nl, fail.
main :- overlap(2, 4, 1, 2), write(wrong4), nl, fail.
main.

overlap(A, B, C, D) :- A=<C,  C<B.
overlap(A, B, C, D) :-  A<D, D=<B.
overlap(A, B, C, D) :- A=<C, D=<B.
overlap(A, B, C, D) :- C=<A, B=<D.
