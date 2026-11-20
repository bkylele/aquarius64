
% Test of variable creation in unification:
% This program checks that after the unifications A=[B|C],A=[D,E|F],C=[G|H],
% the variables G & E and H & F are identical.
main :- ma1n, ma2n, ma3n.

% All six unification orders are checked:
ma1n :- A=[B|C], A=[D,E|F], C=[G|H], G==E, F==H, write(a1), fail.
ma1n :- A=[D,E|F], A=[B|C], C=[G|H], G==E, F==H, write(a2), fail.
ma1n :- A=[D,E|F], C=[G|H], A=[B|C], G==E, F==H, write(a3), fail.
ma1n :- C=[G|H], A=[D,E|F], A=[B|C], G==E, F==H, write(a4), fail.
ma1n :- C=[G|H], A=[B|C], A=[D,E|F], G==E, F==H, write(a5), fail.
ma1n :- A=[B|C], C=[G|H], A=[D,E|F], G==E, F==H, write(a6), fail.
ma1n :- nl.

% Same test, with predicates doing the unifications:
% This checks initialized and uninitialized argument passing.
ma2n :- a(A,B,C), b(A,D,E,F), d(C,G,H), G==E, F==H, write(b1), fail.
ma2n :- b(A,D,E,F), a(A,B,C), d(C,G,H), G==E, F==H, write(b2), fail.
ma2n :- b(A,D,E,F), d(C,G,H), a(A,B,C), G==E, F==H, write(b3), fail.
ma2n :- d(C,G,H), b(A,D,E,F), a(A,B,C), G==E, F==H, write(b4), fail.
ma2n :- d(C,G,H), a(A,B,C), b(A,D,E,F), G==E, F==H, write(b5), fail.
ma2n :- a(A,B,C), d(C,G,H), b(A,D,E,F), G==E, F==H, write(b6), fail.
ma2n :- nl.

% Same test, with multiple specialization:
ma3n :- a1(A,B,C), b1(A,D,E,F), c1(C,G,H), G==E, F==H, write(c1), fail.
ma3n :- b2(A,D,E,F), a2(A,B,C), c2(C,G,H), G==E, F==H, write(c2), fail.
ma3n :- b3(A,D,E,F), c3(C,G,H), a3(A,B,C), G==E, F==H, write(c3), fail.
ma3n :- c4(C,G,H), b4(A,D,E,F), a4(A,B,C), G==E, F==H, write(c4), fail.
ma3n :- c5(C,G,H), a5(A,B,C), b5(A,D,E,F), G==E, F==H, write(c5), fail.
ma3n :- a6(A,B,C), c6(C,G,H), b6(A,D,E,F), G==E, F==H, write(c6), fail.
ma3n :- nl.

a(A,B,C) :- A=[B|C].
b(A,D,E,F) :- A=[D,E|F].
d(C,G,H) :- C=[G|H].

a1(A,B,C) :- A=[B|C].
b1(A,D,E,F) :- A=[D,E|F].
c1(C,G,H) :- C=[G|H].

a2(A,B,C) :- A=[B|C].
b2(A,D,E,F) :- A=[D,E|F].
c2(C,G,H) :- C=[G|H].

a3(A,B,C) :- A=[B|C].
b3(A,D,E,F) :- A=[D,E|F].
c3(C,G,H) :- C=[G|H].

a4(A,B,C) :- A=[B|C].
b4(A,D,E,F) :- A=[D,E|F].
c4(C,G,H) :- C=[G|H].

a5(A,B,C) :- A=[B|C].
b5(A,D,E,F) :- A=[D,E|F].
c5(C,G,H) :- C=[G|H].

a6(A,B,C) :- A=[B|C].
b6(A,D,E,F) :- A=[D,E|F].
c6(C,G,H) :- C=[G|H].
