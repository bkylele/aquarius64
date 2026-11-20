
% Semi-exhaustive test of type checking predicates:

% The answer is:
% bcdzzg
% acdzz
% abczzg
% abdzzg
% abcdz
% abcdzg
% abcdzg
% zzzefz
% zzzef
% zzzefz
% zzzefz
% zzzzf
% zzzzez
% zzzzfz
% bcdzzg
% zcdzz
% zbczzg
% zbdzzg
% zbcdz
% zbcdzg
% zbcdzg
% zcdzzz
% zcdzz
% zzczzz
% zzdzzz
% zzcdz
% zzcdzz
% zzcdzz

% The simple definition:
main :- nl,         a11(x,b),a11(1,c),a11(-1,d),
	a11([_|_],e),a11(s(_),f),a11([],g),fail.
main :- nl,a12(_,a),         a12(1,c),a12(-1,d),
	a12([_|_],e),a12(s(_),f),          fail.
main :- nl,a13(_,a),a13(x,b),a13(1,c),
	a13([_|_],e),a13(s(_),f),a13([],g),fail.
main :- nl,a14(_,a),a14(x,b),         a14(-1,d),
	a14([_|_],e),a14(s(_),f),a14([],g),fail.
main :- nl,a15(_,a),a15(x,b),a15(1,c),a15(-1,d),
	             a15(s(_),f),          fail.
main :- nl,a16(_,a),a16(x,b),a16(1,c),a16(-1,d),
	a16([_|_],e),            a16([],g),fail.
main :- nl,a17(_,a),a17(x,b),a17(1,c),a17(-1,d),
	             a17(s(_),f),a17([],g),fail.

% The compound definition:
main :- nl,         b11(x,b),b11(1,c),b11(-1,d),
	b11([_|_],e),b11(s(_),f),b11([],g),fail.
main :- nl,b12(_,a),         b12(1,c),b12(-1,d),
	b12([_|_],e),b12(s(_),f),          fail.
main :- nl,b13(_,a),b13(x,b),b13(1,c),
	b13([_|_],e),b13(s(_),f),b13([],g),fail.
main :- nl,b14(_,a),b14(x,b),         b14(-1,d),
	b14([_|_],e),b14(s(_),f),b14([],g),fail.
main :- nl,b15(_,a),b15(x,b),b15(1,c),b15(-1,d),
	             b15(s(_),f),          fail.
main :- nl,b16(_,a),b16(x,b),b16(1,c),b16(-1,d),
	b16([_|_],e),            b16([],g),fail.
main :- nl,b17(_,a),b17(x,b),b17(1,c),b17(-1,d),
	             b17(s(_),f),b17([],g),fail.

% The atomic definition:
main :- nl,         c11(x,b),c11(1,c),c11(-1,d),
	c11([_|_],e),c11(s(_),f),c11([],g),fail.
main :- nl,c12(_,a),         c12(1,c),c12(-1,d),
	c12([_|_],e),c12(s(_),f),          fail.
main :- nl,c13(_,a),c13(x,b),c13(1,c),
	c13([_|_],e),c13(s(_),f),c13([],g),fail.
main :- nl,c14(_,a),c14(x,b),         c14(-1,d),
	c14([_|_],e),c14(s(_),f),c14([],g),fail.
main :- nl,c15(_,a),c15(x,b),c15(1,c),c15(-1,d),
	             c15(s(_),f),          fail.
main :- nl,c16(_,a),c16(x,b),c16(1,c),c16(-1,d),
	c16([_|_],e),            c16([],g),fail.
main :- nl,c17(_,a),c17(x,b),c17(1,c),c17(-1,d),
	             c17(s(_),f),c17([],g),fail.

% The integer definition:
main :- nl,         d11(x,b),d11(1,c),d11(-1,d),
	d11([_|_],e),d11(s(_),f),d11([],g),fail.
main :- nl,d12(_,a),         d12(1,c),d12(-1,d),
	d12([_|_],e),d12(s(_),f),          fail.
main :- nl,d13(_,a),d13(x,b),d13(1,c),
	d13([_|_],e),d13(s(_),f),d13([],g),fail.
main :- nl,d14(_,a),d14(x,b),         d14(-1,d),
	d14([_|_],e),d14(s(_),f),d14([],g),fail.
main :- nl,d15(_,a),d15(x,b),d15(1,c),d15(-1,d),
	             d15(s(_),f),          fail.
main :- nl,d16(_,a),d16(x,b),d16(1,c),d16(-1,d),
	d16([_|_],e),            d16([],g),fail.
main :- nl,d17(_,a),d17(x,b),d17(1,c),d17(-1,d),
	             d17(s(_),f),d17([],g),fail.
main :- nl.

:-mode((a11(A,B):-nonvar(A))).
a11(A,B) :- simple(A), !, write(B).
a11(_,_) :- write(z).
:-mode((a12(A,B):-not(atom(A)))).
a12(A,B) :- simple(A), !, write(B).
a12(_,_) :- write(z).
:-mode((a13(A,B):-not(negative(A)))).
a13(A,B) :- simple(A), !, write(B).
a13(_,_) :- write(z).
:-mode((a14(A,B):-not(nonnegative(A)))).
a14(A,B) :- simple(A), !, write(B).
a14(_,_) :- write(z).
:-mode((a15(A,B):-not(list(A)))).
a15(A,B) :- simple(A), !, write(B).
a15(_,_) :- write(z).
:-mode((a16(A,B):-not(structure(A)))).
a16(A,B) :- simple(A), !, write(B).
a16(_,_) :- write(z).
:-mode((a17(A,B):-not(cons(A)))).
a17(A,B) :- simple(A), !, write(B).
a17(_,_) :- write(z).

:-mode((b11(A,B):-nonvar(A))).
b11(A,B) :- compound(A), !, write(B).
b11(_,_) :- write(z).
:-mode((b12(A,B):-not(atom(A)))).
b12(A,B) :- compound(A), !, write(B).
b12(_,_) :- write(z).
:-mode((b13(A,B):-not(negative(A)))).
b13(A,B) :- compound(A), !, write(B).
b13(_,_) :- write(z).
:-mode((b14(A,B):-not(nonnegative(A)))).
b14(A,B) :- compound(A), !, write(B).
b14(_,_) :- write(z).
:-mode((b15(A,B):-not(list(A)))).
b15(A,B) :- compound(A), !, write(B).
b15(_,_) :- write(z).
:-mode((b16(A,B):-not(structure(A)))).
b16(A,B) :- compound(A), !, write(B).
b16(_,_) :- write(z).
:-mode((b17(A,B):-not(cons(A)))).
b17(A,B) :- compound(A), !, write(B).
b17(_,_) :- write(z).

:-mode((c11(A,B):-nonvar(A))).
c11(A,B) :- atomic(A), !, write(B).
c11(_,_) :- write(z).
:-mode((c12(A,B):-not(atom(A)))).
c12(A,B) :- atomic(A), !, write(B).
c12(_,_) :- write(z).
:-mode((c13(A,B):-not(negative(A)))).
c13(A,B) :- atomic(A), !, write(B).
c13(_,_) :- write(z).
:-mode((c14(A,B):-not(nonnegative(A)))).
c14(A,B) :- atomic(A), !, write(B).
c14(_,_) :- write(z).
:-mode((c15(A,B):-not(list(A)))).
c15(A,B) :- atomic(A), !, write(B).
c15(_,_) :- write(z).
:-mode((c16(A,B):-not(structure(A)))).
c16(A,B) :- atomic(A), !, write(B).
c16(_,_) :- write(z).
:-mode((c17(A,B):-not(cons(A)))).
c17(A,B) :- atomic(A), !, write(B).
c17(_,_) :- write(z).

:-mode((d11(A,B):-nonvar(A))).
d11(A,B) :- integer(A), !, write(B).
d11(_,_) :- write(z).
:-mode((d12(A,B):-not(atom(A)))).
d12(A,B) :- integer(A), !, write(B).
d12(_,_) :- write(z).
:-mode((d13(A,B):-not(negative(A)))).
d13(A,B) :- integer(A), !, write(B).
d13(_,_) :- write(z).
:-mode((d14(A,B):-not(nonnegative(A)))).
d14(A,B) :- integer(A), !, write(B).
d14(_,_) :- write(z).
:-mode((d15(A,B):-not(list(A)))).
d15(A,B) :- integer(A), !, write(B).
d15(_,_) :- write(z).
:-mode((d16(A,B):-not(structure(A)))).
d16(A,B) :- integer(A), !, write(B).
d16(_,_) :- write(z).
:-mode((d17(A,B):-not(cons(A)))).
d17(A,B) :- integer(A), !, write(B).
d17(_,_) :- write(z).

% Definitions for Quintus and C-Prolog:
compound(X)  :- nonvar(X), \+atomic(X).
 
simple(X) :- var(X), !.
simple(X) :- atomic(X), !.
