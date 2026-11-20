/* from Evan Tick */

main :- make_board(Board),
	initialize(Board, Pieces),
	play(Board, Pieces, Board).

initialize([Spot|_],[[b,c,d,e,f,g,h,i,j,k,l,m],[n,o,p],[q],[r]]) :-
	recorda(incr, 1, _),
	% writecell(1),
	p1(a,Spot).

play([],_,Board) :-
	recorded(incr, N, _),
	% readcell(N),
	write('Success in '),
	write(N),
	write(' trials.'), nl.
play([s(V,_,_,_)|Rest],Pieces,Board) :-
	nonvar(V), !,
	play(Rest,Pieces,Board).
play([Spot|Rest],Pieces,Board) :-
	fill(Spot,Pieces,NewPieces),
	incr,
	play(Rest,NewPieces,Board).
	
incr :-
	recorded(incr, I, Ref),
	erase(Ref),
	I1 is I+1,
	recorda(incr, I1, _).
% 	readcell(Count),
% 	NCount is Count + 1,
%	write(Count), nl,
% 	writecell(NCount).

fill(Spot,[[Mark|P1]|T],[P1|T]) :- p1(Mark,Spot).
fill(Spot,[P1,[Mark|P2]|T],[P1,P2|T]) :- p2(Mark,Spot).
fill(Spot,[P1,P2,[Mark|P3]|T],[P1,P2,P3|T]) :- p3(Mark,Spot).
fill(Spot,[P1,P2,P3,[Mark|P4]|T],[P1,P2,P3,P4|T]) :- p4(Mark,Spot).

% 4-2-1
p1(M,s(M,s(M,s(M,s(M,_,C13,_),C12,_),C11,_),s(M,C11,_,_),_)) :-
	C13 = s(M,_,_,_),
	C12 = s(M,C13,_,_),
	C11 = s(M,C12,_,_).
% 2-1-4
p1(M,s(M,s(M,_,_,C11),_,s(M,C11,_,s(M,C12,_,s(M,C13,_,_))))) :-
	C13 = s(M,_,_,_),
	C12 = s(M,_,_,C13),
	C11 = s(M,_,_,C12).
% 1-4-2
p1(M,s(M,_,s(M,_,s(M,_,s(M,_,_,C13),C12),C11),s(M,_,C11,_))) :-
	C13 = s(M,_,_,_),
	C12 = s(M,_,C13,_),
	C11 = s(M,_,C12,_).
% 2-4-1
p1(M,s(M,s(M,_,C11,_),s(M,C11,s(M,C12,s(M,C13,_,_),_),_),_)) :-
	C13 = s(M,_,_,_),
	C12 = s(M,_,C13,_),
	C11 = s(M,_,C12,_).
% 4-1-2
p1(M,s(M,s(M,s(M,s(M,_,_,C13),_,C12),_,C11),_,s(M,C11,_,_))) :-
	C13 = s(M,_,_,_),
	C12 = s(M,C13,_,_),
	C11 = s(M,C12,_,_).
% 1-2-4
p1(M,s(M,_,s(M,_,_,C11),s(M,_,C11,s(M,_,C12,s(M,_,C13,_))))) :-
	C13 = s(M,_,_,_),
	C12 = s(M,_,_,C13),
	C11 = s(M,_,_,C12).

p2(M,s(M,s(M,s(M,_,_,_),_,_),_,_)).
p2(M,s(M,_,s(M,_,s(M,_,_,_),_),_)).
p2(M,s(M,_,_,s(M,_,_,s(M,_,_,_)))).

p3(M,s(M,s(M,_,C,_),s(M,C,_,_),_)) :-
	C = s(M,_,_,_).
p3(M,s(M,s(M,_,_,C),_,s(M,C,_,_))) :-
	C = s(M,_,_,_).
p3(M,s(M,_,s(M,_,_,C),s(M,_,C,_))) :-
	C = s(M,_,_,_).

p4(M,s(M,s(M,_,C110,C101),s(M,C110,_,s(M,C111,_,_)),s(M,C101,C011,_))) :-
	C110 = s(M,_,_,C111),
	C101 = s(M,_,C111,_),
	C011 = s(M,C111,_,_),
	C111 = s(M,_,_,_).

make_board(Level0) :-
	make_level(Level0-Level1,Level1-_),
	make_level(Level1-Level2,Level2-_),
	make_level(Level2-Level3,Level3-_),
	make_level(Level3-Level4,Level4-_),
	make_level(Level4-[],X-[]),
	X = [z,z,z,z,z, z,z,z,z,z, z,z,z,z,z, z,z,z,z,z, z,z,z,z,z].

make_level(C-Link,Z-L) :-
	C = [C00,C10,C20,C30,C40,
		C01,C11,C21,C31,C41,
		C02,C12,C22,C32,C42,
		C03,C13,C23,C33,C43,
		C04,C14,C24,C34,C44|Link],
	Z = [Z00,Z10,Z20,Z30,Z40,
		Z01,Z11,Z21,Z31,Z41,
		Z02,Z12,Z22,Z32,Z42,
		Z03,Z13,Z23,Z33,Z43,
		Z04,Z14,Z24,Z34,Z44|L],

	C00 = s(_,C10,C01,Z00),
	C10 = s(_,C20,C11,Z10),
	C20 = s(_,C30,C21,Z20),
	C30 = s(_,C40,C31,Z30),
	C40 = s(_,  z,C41,Z40),

	C01 = s(_,C11,C02,Z01),
	C11 = s(_,C21,C12,Z11),
	C21 = s(_,C31,C22,Z21),
	C31 = s(_,C41,C32,Z31),
	C41 = s(_,  z,C42,Z41),

	C02 = s(_,C12,C03,Z02),
	C12 = s(_,C22,C13,Z12),
	C22 = s(_,C32,C23,Z22),
	C32 = s(_,C42,C33,Z32),
	C42 = s(_,  z,C43,Z42),

	C03 = s(_,C13,C04,Z03),
	C13 = s(_,C23,C14,Z13),
	C23 = s(_,C33,C24,Z23),
	C33 = s(_,C43,C34,Z33),
	C43 = s(_,  z,C44,Z43),

	C04 = s(_,C14,  z,Z04),
	C14 = s(_,C24,  z,Z14),
	C24 = s(_,C34,  z,Z24),
	C34 = s(_,C44,  z,Z34),
	C44 = s(_,  z,  z,Z44).

% readcell(N) :- retract(cell(N)).
% writecell(N) :- assert(cell(N)).
