% This program was one of a set used to check the
% VLSI-PLM microcode.  It tries to cover as many 
% microstates as possible in as few cycles as possible.  
/* State tester */

main :- !,
	X=[C,B|A], Y=[A|X],
	p1([a,Y],A,A,_,S,Q), S=s(X),
	((true;true) -> true),
	p2(t(S),C,Q),
	p3([]),
        C=[a|b],
	numbervars(v(S,X,C,Q),0,_),
        write(S), nl,
        write(X), nl,
        write(C), nl,
        write(Q), nl.

p1([a,M],_,_,_,s([_|P]),_) :- M=[_,P|_]. 

p2(u(_),_,_).
p2(t(_),_,_).

p3([]).
p3(b).
