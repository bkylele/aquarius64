% generated: 19 July 1990
% option(s): 
%
%   (circuit) adder
%
%   Alvin M. Despain (despain@cse.usc.edu)
%
%   September 1986
%
%   design a (full) adder using 2-input NAND gates

main :- adder(A),
	write('Adder: '), write(A), nl,
	mux(M),
	write('Mux:   '), write(M), nl.

adder(Solution) :- circuit([0,0,0,1,0,1,1,1], Solution).
mux(Solution) :- circuit([0,1,0,1,0,0,1,1], Solution).

%   This is a program to design a 3-input digital circuit
%   using 2-input NAND gates given the truth table of the
%   desired circuit.  For example,
%
%   ?- circuit([0,1,0,1,0,0,1,1], Solution).
%
%   designs a 2 to 1 MUX.  ([0,1,0,1,0,0,1,1] means SAB =
%   000 <=> out = 0, SAB = 001 <=> out = 1, et cetera.)
%
%   The strategy is breadth-first search, where circuits
%   at level N of the search tree contain N gates.
%
%   (Clauses of signals/2 could be added to deal with
%   circuits having other than 3 inputs.)


circuit(Specification, Solution) :-
	num(Depth_limit),
	search(Depth_limit, 0, Specification, Solution), !.


search(_Depth_limit, _Depth, Table, Solution) :-
	signals(Solution, Table).

search(Depth_limit, Depth, Table, nand(Sl1,Sl2)) :-
	Depth < Depth_limit,
	D is Depth + 1,
	search(Depth_limit, D, Sp1, Sl1),
	ngate(Table, Sp1, Sp2),
	search(Depth_limit, D, Sp2, Sl2).


% Input signals are free and terminate the search.

signals( 0 , [0,1,0,1,0,1,0,1]).
signals( 1 , [0,0,1,1,0,0,1,1]).
signals( 2 , [0,0,0,0,1,1,1,1]).
signals( v , [1,1,1,1,1,1,1,1]). % Turn a NAND gate into an inverter.
signals(i0 , [1,0,1,0,1,0,1,0]).
signals(i1 , [1,1,0,0,1,1,0,0]).
signals(i2 , [1,1,1,1,0,0,0,0]).


% Optimized for "side" gate signal transformation.

ngate([], [], []).
ngate([1|T0], [0|T1], [_|T2]) :- ngate(T0, T1, T2).
ngate([1|T0], [1|T1], [0|T2]) :- ngate(T0, T1, T2).
ngate([0|T0], [1|T1], [1|T2]) :- ngate(T0, T1, T2).


num(0).
num(N) :- num(M), N is M + 1.
