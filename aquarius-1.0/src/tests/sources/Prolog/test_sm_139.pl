% generated: 17 November 1989
% option(s): SOURCE_TRANSFORM_1
%
%   tak
%
%   Evan Tick (from Lisp version by R. P. Gabriel)
%
%   (almost) Takeuchi function (recursive arithmetic)

main :-
	write( 'Computing tak(18,12,6)' ), nl,
	tak(18,12,6,R),
	write( 'Answer = ' ), write(R), nl.

tak(X,Y,Z,A) :-
        X =< Y,
	!, % Added or else this will not work consulted.
	   % Actually, it works.  It just takes a long time and a LOT
	   % of memory (maximum break exceeded on the HP 9000/425).
        Z = A.
tak(X,Y,Z,A) :-
	X > Y,
        X1 is X - 1,
        tak(X1,Y,Z,A1),
        Y1 is Y - 1,
        tak(Y1,Z,X,A2),
        Z1 is Z - 1,
        tak(Z1,X,Y,A3),
        tak(A1,A2,A3,A).
