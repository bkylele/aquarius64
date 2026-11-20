% Program due to Tom Getzinger, Nov. 1991

% This program illustrates two things:
%   1) The analyzer retains rderef modes more often than it should (it should
%      have dropped rderef for W in p4 after the second unification).
%   2) The clause compiler has its own mode propagation (formula update)
%      mechanism, which retains information throughout the compilation of
%      the clause.  I have shown a case where the modes in the clause compiler
%      seem to describe a larger set of possible run-time values (W doesn't
%      need to be rderef). It turns out in this case the clause compiler was
%      right and the analyzer was wrong, but in other cases, the clause
%      compiler might just be less accurate (I don't know that this will
%      happen - only that it is a possibility).  This is okay, since it only
%      means we'll generate code that isn't the most efficient.  What happens
%      if the clause compiler information describes a smaller set of possible
%      run-time values than the analyzer?  As long as this information is also
%      correct, this seems to be okay.  I wonder if we couldn't re-use part
%      of the analyzer to propagate modes through a clause during compilation?
%      Another possibility would be for the analyzer to keep intermediate
%      information.  This seems to be a space/time trade-off.  In either case,
%      it seems that whenever we fix a bug in the analyzer, we need to check
%      the formula update mechanism in the clause compiler to ensure it
%      doesn't have the smae bug.

:- notoption(analyze_uninit_reg).
:- notoption(factor).

main :- p1(X1,Y1,Z1), p2(X2,Y2,Z2), p3(X3,Y3,Z3), p4(X4,Y4,Z4).

p1(X,Y,Z) :-
        X = f(Y),
        X = f(g(Z)),
        % At this point, both the analyzer and the compiler think Y is not
        %  rderef (right!).  Therefore, the clause compiler generates a deref
        % instruction before accessing Y, and the unification fails (as it
        % should).
        Y = joe,
        write('Y=joe succeeded'),nl.
p1(X,Y,Z) :-
        write('Y=joe failed'),nl.

p2(X,Y,Z) :-
        X = f(W),
        X = f(g(Z)),
        % At this point, the analyzer thinks W is rderef (wrong!) and the
        % clause compiler thinks it is not (right!).  Therefore, the clause
        % compiler generates a deref instruction before accessing W, and the
        % unification fails (as it should).
        W = joe,
        write('W=joe succeeded'),nl,
        write('X = '),write(X), nl.
p2(X,Y,Z) :-
        write('W=joe failed'),nl.

p3(X,Y,Z) :-
        X = f(Y),
        X = f(g(Z)),
        % At this point, the analyzer and the clause compiler both think Y
        % is not rderef, which is correct.  This is reflected in the entry
        % mode for q/1.  Therefore, q/1 deref's its argument before unifying
        % with 'joe' and the unification fails (as it should).
        q(Y),
        write('q(Y) succeeded'),nl,
        write('X = '),write(X),nl.
p3(X,Y,Z) :-
        write('q(Y) failed'),nl.

p4(X,Y,Z) :-
        X = f(W),
        X = f(g(Z)),
        % At this point, the analyzer thinks W is rderef (wrong!).  This is
        % reflected in the entry mode for r/1.  Therefore, the clause compiler
        % doesn't deref W either before calling r/1 or inside r/1.  r/1 then
        % tries unifying its argument with 'joe'.  This succeeds, even though
        % its argument is bound to g(Z), because r(0) contains a tvar pointer
        % to a tstr pointer to g(Z).  Therefore, the unification operation
        % believes this value to be unbound.  On return, W has ben changed
        % to 'joe' and this is reflected in the value for X, which is
        % written out as f(joe) instead of f(g(Z)).
        r(W),
        write('r(W) succeeded'),nl,
        write('X = '),write(X), nl.

p4(X,Y,Z) :-
        write('r(W) failed'),nl.

q(joe).
r(joe).

