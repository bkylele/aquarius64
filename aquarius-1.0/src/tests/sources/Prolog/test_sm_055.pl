
main :- type([b,c|X]), write(X), nl.
main :- write(wrong), nl.

type([b|c]).
type([b|X]) :- X=[c|ok].
type([b,c]).
