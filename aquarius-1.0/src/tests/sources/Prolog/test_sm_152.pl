% test_sm_152
%
% This demonstrates a bug dealing with floating point in the compiler and
% runtime.  The compiler wants to convert the arguments to the division into
% floating point before doing the division.  After the first division, it
% thinks B is floating point and goes ahead and uses it.  That's fine if it
% saves the floating point version of B and uses that, but it doesn't.  It
% uses the original version, which in this case is integer.  The result is
% a floating point NaN (Not-a-Number), which causes the write/1 builtin to
% go into an infinite loop (somewhere).  In general, I think the runtime
% does not do a good job of dealing with floating point exceptions.

:- option(float).

main :- write_stats( 10, 2, 5 ).

write_stats(A, B, C) :-
   X is A / B,
   write(X), nl,
   Y is C / B,
   write(Y), nl.
