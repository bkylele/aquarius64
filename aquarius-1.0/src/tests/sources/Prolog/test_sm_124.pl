% Test based on part of PLM compiler:

main :-
	objcode([[get(variable,x(1),x(1))|A]-A,B-B,
		 ([[put(value,x(1),x(1)),call('b/1',_)|C]-C]
		 ;[[put(variable,_,x(1)),call('c/1',_)|D]-D]
		 ;[[put(value,x(1),x(1)),call('d/1',_)|E]-E]
		 )
		],
		Ans
	       ),
	inst(Ans, 0),
	write_4(Ans), nl.

inst([], _).
inst([I|L], N) :- inst_one(I, N), !, N1 is N+1, inst(L, N1).
inst([_|L], N) :- N1 is N+1, inst(L, N1).

inst_one(call(_,N),  N).
inst_one(label(N),   N).
inst_one(put(_,N,_), N).

write_4([]) :- !.
write_4([A,B]) :- !, write(A), c, write(B).
write_4([A,B,C]) :- !, write(A), c, write(B), c, write(C).
write_4([A,B,C,D]) :- !, write(A), c, write(B), c, write(C), c, write(D).
write_4([A,B,C,D,E|L]) :- write(A), c, write(B), c, write(C), c, write(D), nl,
	write_4([E|L]).

c :- write(',').

% Turn partial object code, which still contains the
% hierarchy of goals and disjunctions, into a uniform list.
% The control instructions for disjunctions are compiled and
% the labels for the cut instructions are instantiated.
objcode(PartObj, ObjCode) :-
	xobjcode(PartObj, ObjCode-[], proc, _), !.

xobjcode([], Link-Link, _, _).
xobjcode([cutd|RestCode], [cutd(CutLbl)|C]-Link, CutLbl, yes) :-
	xobjcode(RestCode, C-Link, CutLbl, _).
xobjcode([Code-L|RestCode], Code-Link, CutLbl, IsCut) :-
	xobjcode(RestCode, L-Link, CutLbl, IsCut).
xobjcode([(X;Choices)|RestCode], [try(disj,L1)|ChCode]-Link, CutLbl, IsCut) :-
	xobjcode(X, ChCode-ChLink, L1, _),
	ChLink=[execute(EndLbl),label(L1)|C3],
	xdiscode(Choices, C3-L, EndLbl),
	xobjcode(RestCode, L-Link, CutLbl, IsCut).

xdiscode((X;Choices), [retry(disj,L2)|ChCode]-Link, EndLbl) :-
	xobjcode(X, ChCode-ChLink, L2, _),
	ChLink=[execute(EndLbl),label(L2)|C3],
	xdiscode(Choices, C3-Link, EndLbl).
xdiscode(LastChoice, Code-Link, EndLbl) :-
	xobjcode(LastChoice, ChCode-ChLink, CutLbl, IsCut),
	lastchoice(IsCut,CutLbl,EndLbl,Code,ChCode,ChLink,L),
	L=[label(EndLbl)|Link].

% Handle case of cut in last choice:
lastchoice(IsCut,CutLbl,EndLbl,Code,ChCode,ChLink,L) :-
	IsCut==yes, !,
	Code=[retry(disj,CutLbl)|ChCode],
	ChLink=[execute(EndLbl),label(CutLbl),trust(disj,fail),fail/0|L].
lastchoice(IsCut,CutLbl,EndLbl,Code,ChCode,ChLink,L) :-
	Code=[trust(disj,fail)|ChCode],
	ChLink=L.
