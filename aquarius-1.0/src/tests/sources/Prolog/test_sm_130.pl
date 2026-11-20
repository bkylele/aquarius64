% Ingenious N-Queens problem
% By Thom Fruehwirth

% Version with successor arithmetic working bidirectionally:
% See also test_sm_120.pl

% -------- Meaning of Variables ------
% N, M  ... Size of the board
% I, J  ... Number of the row current queen is on
% Qs, L ... List of length N used to represent the solution
% Cs ... Column as a list of fields of length N
% Us ... Up-Diagonal as an open list of fields
% Ds ... Down-Diagonal as an open list of fields

% queens(8, [A+1,A+4,A|B]).
main :- queens(s(s(s(s(s(s(s(s(0)))))))), [s(A),s(s(s(s(A)))),A|B]),
	write(A), nl,
	write(B), nl, nl,
	fail.
main.
 
queens(N,Qs):- gen_list(N,Qs), place_queens(N,Qs,_,_).
 
gen_list(0,[]).
gen_list(s(M),[_|L]):-
        gen_list(M,L).
 
place_queens(0,_,_,_).
place_queens(s(J),Cs,Us,[_|Ds]):-
        place_queens(J,Cs,[_|Us],Ds),
        place_queen(s(J),Cs,Us,Ds).

% place_queen(Queen,Column,Updiagonal,Downdiagonal) places a single queen
place_queen(I,[I|_],[I|_],[I|_]).
place_queen(I,[_|Cs],[_|Us],[_|Ds]):-
        place_queen(I,Cs,Us,Ds).
 
