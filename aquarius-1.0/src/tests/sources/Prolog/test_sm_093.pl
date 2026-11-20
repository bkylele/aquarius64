
% Simple test of property of unification:
% See chat.bug.

main :- a(X, X, ok).

a(X, Y, Y) :- write(X), nl.
