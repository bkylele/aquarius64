% Helpers emulating Aquarius 1.0 immediate numbers on 32-bit machines
% (include/tags.h): integers have a 4-bit tag, leaving 28 bits; floats are IEEE
% single precision with the low 3 mantissa bits replaced by a 3-bit tag.

% wrap28(+X, -Y): X wrapped to a signed 28-bit integer.
wrap28(X, Y) :-
	Y0 is X /\ 0xFFFFFFF,
	( Y0 >= 0x8000000 -> Y is Y0 - 0x10000000 ; Y = Y0 ).

% f20(+X, -Y): X rounded to single precision, then to 20 mantissa bits.
f20(X, Y) :- X =:= 0, !, Y = 0.0.
f20(X, Y) :-
	S is sign(X), A is abs(X), E is floor(log(A)/log(2)), M is A / 2**E,
	M23 is round(M * 2**23), M20 is (M23 + 4) >> 3,
	Y is S * M20 * 2**(E-20).
