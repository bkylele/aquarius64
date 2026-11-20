main :- unify([a(X,Y)], [Z,T]), write(wrong), nl.
main :- write(ok), nl.

unify(Left, Left) :- !.				% Try standard unify first
unify(Left, g) :-				% else, is it special case
	atomic(Left), !,			
	\+(Left=[]).
unify(g, Right) :-				
	atomic(Right), !,
	\+(Right=[]).
unify([LeftHead|LeftTail], [RightHead|RightTail]) :-	% or list
	!, unify(LeftHead, RightHead),
	unify(LeftTail, RightTail).
unify(Left, Right) :-					% or structure
	Left =.. [Functor|LeftArgs],
	Right =.. [Functor|RightArgs],
	unify(LeftArgs, RightArgs).
