main :- update_stack_off( st(r,[h+2]), h, 2, X), write(X), nl.

update_stack_off(st(R,[S+D]), S, Diff, st(R,[S+ND])) :- !,
	\+ S = R,
	ND is D+Diff,
	valid_offset(ND).

valid_offset(ND) :-
	ND >= -1024 << 2,
	ND  <  1024 << 2.
