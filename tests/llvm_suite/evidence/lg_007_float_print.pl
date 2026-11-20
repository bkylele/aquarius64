% Evidence for tests/llvm_suite/expected_differences.md, test_lg_007.
% Replays library/sources/Prolog/terms.cpp '$ float_to_chars_1'/4 (default
% style, 1.0e-03 =< F < 1.0e+05), '$ fraction_to_chars'/5,
% '$ rounding_direction'/3 and '$ integer_to_digit_with_rounding'/4 under
% SWI-Prolog, rounding every float operation with an arithmetic model:
%   m32: Aquarius 1.0 on 32-bit machines: the IEEE single result of each
%        operation, then manager Assembly/support.cpp MIPS single_to_29,
%        which rounds the 23-bit fraction to 20 bits, ties to even.
%        (tests/aquarius_suite/aquarius_arith.pl f20/2 rounds halves up;
%        it reproduces test_lg_001, which has no ties, but not this case.)
%   m64: the 64-bit configuration (IEEE double, 49 bits; aq_box/2).
% Usage: swipl --traditional -q -g main -t halt lg_007_float_print.pl
:- use_module('../../../aquarius64/folding').
r(m32, X, Y) :- Q is rational(X), round_bits(Q, 24, S), round_bits(S, 21, R), Y is float(R).
r(m64, X, Y) :- F is float(X), aq_box(F, Y).

print_float(M, F, Text) :-
    I0 is truncate(F), digits(I0, SD), P is 6-SD,
    r(M, float(I0), FI), r(M, F-FI, Fr),
    fraction(M, Fr, P, Up, Ds),
    ( Up == yes -> I is I0+1 ; I = I0 ),
    strip(Ds, Ds1), atomic_list_concat(Ds1, D), format(atom(Text), '~d.~w', [I, D]).
fraction(M, Fr, P, Up, [D|Ds]) :-
    r(M, Fr*10.0, F), I is truncate(F), r(M, F-float(I), Fr1), P1 is P-1,
    ( P1 =:= 0 -> rounding(M, Fr1, 4, Up0), Ds = []
    ; fraction(M, Fr1, P1, Up0, Ds) ),
    digit(Up0, I, D, Up).
rounding(_, _, 0, no) :- !.
rounding(M, Fr, K, Up) :-
    r(M, Fr*10.0, F), I is truncate(F),
    ( I >= 5 -> Up = yes
    ; I =:= 4 -> r(M, F-float(I), Fr1), K1 is K-1, rounding(M, Fr1, K1, Up)
    ; Up = no ).
% Round a rational to Bits significant bits, ties to even (normal range).
round_bits(Q, _, Q) :- Q =:= 0, !.
round_bits(Q, Bits, R) :-
    A is abs(Q), N is numerator(A), D is denominator(A),
    E0 is msb(N) - msb(D), ( A >= 2**E0 -> E = E0 ; E is E0-1 ),
    Shift is Bits-1-E, K is A * 2**Shift, F is floor(K), Fr is K-F,
    ( Fr > 1r2 -> M is F+1 ; Fr < 1r2 -> M = F ; M is F + (F /\ 1) ),
    R is sign(Q) * M / 2**Shift.

digit(yes, 9, 0, yes) :- !.
digit(yes, I, D, no) :- !, D is I+1.
digit(no, I, I, no).
digits(0, 0) :- !.
digits(I, N) :- I1 is I // 10, digits(I1, N1), N is N1+1.
strip(Ds, S) :- reverse(Ds, R), drop0(R, R1), reverse(R1, S0), (S0 == [] -> S = [0] ; S = S0).
drop0([0|T], R) :- !, drop0(T, R).
drop0(T, T).

% Raw speed-up and average parallelism of the second run: Total / Time.
main :-
    set_prolog_flag(prefer_rationals, true),
    forall(member(M, [m32, m64]),
      ( r(M, 953/543, V), print_float(M, V, T),
        format("~w: 953/543 prints as ~w~n", [M, T]) )).
