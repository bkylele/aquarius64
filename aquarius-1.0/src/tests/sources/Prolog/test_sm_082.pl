

% Test of name/2 and \==/2.
% From "Prolog by Example", page 30.

% Answer:
% alligatortue
% caribours
% chevalligator
% chevalapin
% vacheval

main :- mutation(X), name(Nn,X), write(Nn), nl, fail.
main.

mutation(X) :-
	animal(Y), animal(Z), Y\==Z,
	name(Y,Ny), name(Z,Nz),
	append(Y1,Y2,Ny),Y1\==[],
	append(Y2,Z2,Nz),Y2\==[],
	append(Y1,Nz,X).

append([],X,X).
append([A|X],Y,[A|Z]) :- append(X,Y,Z).

animal(alligator).
animal(tortue).
animal(caribou).
animal(ours).
animal(cheval).
animal(vache).
animal(lapin).
