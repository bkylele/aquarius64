
% Infinite loop during compilation.
% See inf_loop.bug

main :- type([a,b], A, B), write(A), write(B), nl, fail.
main :- type([a|b], A, B), write(A), write(B), nl, fail.
main :- type([b,c|d], A, B), write(A), write(B), nl, fail.
main :- type(s(_),  A, B), write(A), write(B), nl, fail.
main :- type(s(_,_),A, B), write(A), write(B), nl, fail.
main :- type(const, A, B), write(A), write(B), nl, fail.
main :- type(100,   A, B), write(A), write(B), nl, fail.
main :- type(101,   A, B), write(A), write(B), nl, fail.
main.

% This predicate used to give an out-of-memory error in the compiler:
type([a,b], l, 1).
type([a|b], l, 2).
type([b|X], l, 3) :- X=[c|d].
type([b,c|d], l, 4).
type(s(_),  s, 1).
type(s(_,_),s, 2).
type(const, c, 1).
type(100,   c, 2).
type(101,   c, 3).
