
% From Tom Getzinger, 5 Nov 91:

% This illustrates a (fixed) analyzer bug.

% The output should be (and is from Quintus):
% q failed
% r failed
% f(g(_???))

:- notoption(analyze_uninit_reg).
:- notoption(factor).

main :- p(X,Y,Z).

p(X,Y,Z) :-
        X = f(Y),
        X = f(g(Z)),
        q(Y),
        fail.

p(X,Y,Z) :-
        X = f(W),
        X = f(g(Z)),
        r(W), numbervars(X,0,_), write(X), nl.

q(joe) :- write('q succeeded'), nl.
q(_)   :- write('q failed'), nl.

r(joe) :- write('r succeeded'), nl.
r(_)   :- write('r failed'), nl.

