
:- notoption(analyze_uninit_reg).
:- notoption(factor).

% This program illustrates former bugs in the handling of built-ins
% with analysis.
% From Tom Getzinger, Tue, 26 Nov 91

main :- o(X,Y),
        % X and Y are rderef.  Y points to X
        p(Y),
        % the analyzer says Y is gnddrf because it was rderef at start and
        % end of p/1.  In actuality, Y is ground (but not rderef).
        q(Y).

o(X,X).

p(X) :- X=5,
        % X is ground (but not rderef)
        W is X + 1.
        % a deref copy of X is made for the addition.  The analysis says
        % X is rderef (which it is inside this routine).  But this causes
        % a problem when leaving the routine, since the argument isn't rderef.
        % There are two ways to solve this problem: 1) Use a different
        % variable to represent this rderef'ed copy of X - This requires
        % modifying the code.  2) Adding a new 'temp-rderef' mode, which
        % indicates the variable is rderef inside this clause, but this
        % doesn't propagate outside the predicate.

q(5) :- write('q succeeded (which it should)'), nl.
q(_) :- write('q failed (which it shouldn''t)'), nl.

% Note: when run, this program prints: q failed (which it shouldn't)
