% This program was one of a set used to check the
% VLSI-PLM microcode.  It tries to cover as many 
% microstates as possible in as few cycles as possible.  
/* State tester */

main :- !,
	X=[C,B|A], Y=[A|X], p1(s(a,Y),A,A,P,S,Q), S=s(X),
	((true;true) -> true),
	p3(t(S),C,Q),
	p4([]),
        C=[a|b],
	numbervars(v(S,X,C,Q),0,_),
        write(S), nl,
        write(X), nl,
        write(C), nl,
        write(Q), nl.

p1(s(a,M),_,_,_,s(N),Q) :- M=[_,_|P], N=[_|P]. 

p4([]).
p4(b).

/* p3(w,Q,_,_). */
p3(u(_),Q,_).
p3(t(_),Q,_).
/* p3(t(_,_,_),Q,_,_). */
