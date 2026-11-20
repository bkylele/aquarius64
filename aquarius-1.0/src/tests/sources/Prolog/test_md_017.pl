% Mastermind
% From Prolog by Example, pg. 126
% Modified to get input from a predicate.

:- dynamic code/1, seed/1.
:- dynamic read_input/1.

:- op(300, xfy, '.').
:- op(150, fy,  's').

main :-
	abolish(code, 1),
	abolish(seed, 1),
	write('Mastermind at your service.'), nl,
	make_seed(X), assert(seed(X)),
	write('Colors: black, green, white, blue, red, yellow'), nl,
	write('Example format for entering code: '),
	write('[yellow,blue,white,black].'), nl,
	repeat, play1.

read_input(make).
read_input([yellow,blue,yellow,red]).
read_input(no).

read_next(X) :- retract(read_input(X)), !.

play1 :-
	write('Do you want to make or to break codes (make/break)?'), nl,
	read_next(X), start(X).

ask :-	write('Do you want another game (yes/no)?'), nl,
	read_next(X), answer(X).

answer(yes) :- !, fail.
answer(no) :-
	retract(seed(_)), nl,
	write('Mastermind was pleased to serve you.'),
	nl, nl.

% User performs the codemaker.

start(make) :-
	write('Enter code;  I promise not to look.'), nl,
	read_next(C), assert(code(C)),
	generate_code(P), score(P, S),
	write('My first probe is : '), write(P), nl,
	write('Score : '), write_score(S), nl,
	extendable((P.S).[], s s s s s 0),
	retract(code(_)),
	!, ask.

extendable((P.(s s s s _._))._, _) :-
	write('The code must be: '), write(P), nl.
extendable(Cs, Ns) :-
	can_code(Cs, Cc),
	write('My next probe is: '), write(Cc), nl,
	write('Score: '),
	score(Cc, S), write_score(S), nl,
	extendable((Cc.S).Cs, N).

can_code([], _).
can_code((P1.S1).Ps, P) :- mm(P1, P, S1), can_code(Ps, P).

% User performs the codebreaker.

start(break) :-
	generate_code(C),
	assert(code(C)),
	write('Enter first probe.'), nl,
	read_next(P), score(P, S), continue_break(S),
	!, ask.

continue_break(s s s s _._) :-
	write('You got it.'), nl,
	retract(code(_)).
continue_break(S) :-
	write('Your score: '), write_score(S), nl,
	write('Enter next probe or type stop.'), nl,
	read_next(X), respond_to(X).

respond_to(stop) :- !,
	write('I assume you give up; '),
	write('the code is: '),
	retract(code(C)), write(C), nl.
respond_to(P) :-
	score(P, S), continue_break(S).

% Score function.

score(Probe, Score) :- code(C), mm(Probe, C, Score).

mm(P, C, S1.S2.[]) :-
	blacks(P, C, P1, C1, S1),
	whites(P1, C1, S2, C1).

blacks([], [], [], [], 0).
blacks(U.P, U.C, P1, C1, s S) :- blacks(P, C, P1, C1, S).
blacks(U.P, V.C, U.P1, V.C1, S) :-
	diff(U, V),
	blacks(P, C, P1, C1, S).

whites([], C, 0, Ms) :- tuple(C, Ms).
whites(U.P, C, s S, Ms1.Ms) :-
	del(U, C, C1, Ms),
	whites(P, C1, S, Ms).
whites(U.P, C, S, Ms) :- nonmem(U, C, Ms), whites(P, C, S, Ms).

% Code generator.

generate_code(U.V.W.X.[]) :-
	random_color(U),
	random_color(V),
	random_color(W),
	random_color(X).

random_color(X) :-
	random_number(R),
	N is R mod 6,
	N1 is N+1,
	color(N1, X).

random_number(R1) :-
	retract(seed(R)), X is R*125,
	Y is X+1, R1 is Y mod 165,
	assert(seed(R1)).

color(1, black).
color(2, green).
color(3, white).
color(4, blue).
color(5, red).
color(6, yellow).

% Miscellaneous.

% del(U,Y,Y1) is the result of deleting U from list Y.
del(U, U.Y, Y, Ms) :- tuple(Y, Ms).
del(U, V.Y, V.Y1, Ms1.Ms) :- diff(U, V), del(U, Y, Y1, Ms).

% nonmem(U,V) if U is not a member of list V.
nonmem(_, [], []).
nonmem(U, V1.V, W1.W) :- diff(U, V1), nonmem(U, V, W).

tuple([], []).
tuple(U1.U, V1.V) :- color(_, U1), tuple(U, V).

diff(C1, C2) :- color(_, C1), color(_, C2), C1\==C2.

write_score([B,W]) :-
	wnum(B), write(' black and '), wnum(W), write(' white.'), nl.

wnum(B) :- wnum(B, 0).

wnum(0, N) :- !, write(N).
wnum(s B, N) :- N1 is N+1, wnum(B, N1).

% Fixed seed.
make_seed(57).

% Get a seed number through the Unix "date" utility.
% make_seed(N) :-
% 	system("date | awk '{ print $4 }' > /tmp/mas"),
% 	see('/tmp/mas'),
% 	checksum(8, 0, X),
% 	seen,
% 	N is X mod 165.

checksum(0, N, N) :- !.
checksum(M, N, X) :- M>0, !,
	get(C),
	N1 is N+C,
	M1 is M-1,
	checksum(M1, N1, X).
