% Compile-time arithmetic for the hosted 1.0 compiler.
% Replaces the evaluation in compiler/sources/Prolog/expression.cpp
% arith_one_tab/2. That table folds constant subexpressions with the host
% Prolog's is/2; under Quintus or native Aquarius the host arithmetic was
% Aquarius-like, under SWI-Prolog it is not (10/2 is 5, mod takes the sign of
% the divisor, integer/1 rounds, integers are unbounded). aq_fold/2 folds
% exactly as the generated code computes at run time, or fails, in which case
% arith_one/2 keeps the expression and it is evaluated at run time:
% - integers are representation.h payloads and wrap (developer decision:
%   overflow wraps, as in 1.0);
% - '/' always yields a float; '//' truncates; mod is MIPS rem (sign of the
%   dividend); integer/1 truncates (arithmetic.cpp div/rem, f2i);
% - floats are rounded after every operation, as each run-time float result
%   is boxed (manager support.cpp single_to_29, widened; translator
%   aq_box_float), integer operands are converted and boxed first (i2f);
% - no fold for division by zero, invalid or out-of-range float-to-integer
%   conversion, non-finite float results, or shift counts outside
%   0..word width-1 (the run-time negative-count rules are not folded).
:- module(aq_folding, [aq_fold/2, aq_box/2, aq_wrap/2]).
:- use_module('../translator/config').

aq_fold([A], A).
aq_fold(float(A), R) :- number(A), aq_float(A, R).
aq_fold(integer(A), R) :- integer(A), aq_wrap(A, R).
aq_fold(integer(A), R) :- float(A), float_to_integer(A, R).
aq_fold(A+B, R) :- binary(A, B, +, R).
aq_fold(A-B, R) :- binary(A, B, -, R).
aq_fold(A*B, R) :- binary(A, B, *, R).
aq_fold(A/B, R) :-
    number(A), number(B), aq_float(A, X), aq_float(B, Y), Y =\= 0,
    float_result(X/Y, R).
aq_fold(A//B, R) :- ints(A, B, X, Y), Y =\= 0, Q is X // Y, aq_wrap(Q, R).
aq_fold(A mod B, R) :- ints(A, B, X, Y), Y =\= 0, aq_wrap(X rem Y, R).
aq_fold(A /\ B, R) :- ints(A, B, X, Y), aq_wrap(X /\ Y, R).
aq_fold(and(A, B), R) :- ints(A, B, X, Y), aq_wrap(X /\ Y, R).
aq_fold(A \/ B, R) :- ints(A, B, X, Y), aq_wrap(X \/ Y, R).
aq_fold(or(A, B), R) :- ints(A, B, X, Y), aq_wrap(X \/ Y, R).
aq_fold(A xor B, R) :- ints(A, B, X, Y), aq_wrap(X xor Y, R).
aq_fold(-(A), R) :- integer(A), aq_wrap(A, X), aq_wrap(-X, R).
aq_fold(\(A), R) :- integer(A), aq_wrap(A, X), aq_wrap(\X, R).
aq_fold(A << B, R) :- shift(A, B, X, N), aq_wrap(X << N, R).
aq_fold(A >> B, R) :- shift(A, B, X, N), aq_wrap(X >> N, R).

ints(A, B, X, Y) :- integer(A), integer(B), aq_wrap(A, X), aq_wrap(B, Y).
shift(A, B, X, B) :-
    ints(A, B, X, _), parameter('AQ_WORD_BITS', W), B >= 0, B < W.

% Integer operands stay integer arithmetic; any float operand makes the
% operation a float operation on boxed operands (arithmetic.cpp i2f).
binary(A, B, Op, R) :-
    integer(A), integer(B), !,
    aq_wrap(A, X), aq_wrap(B, Y), E =.. [Op, X, Y], aq_wrap(E, R).
binary(A, B, Op, R) :-
    number(A), number(B), aq_float(A, X), aq_float(B, Y),
    E =.. [Op, X, Y], float_result(E, R).

float_result(E, R) :- catch(F is E, _, fail), aq_box(F, R).
aq_float(A, R) :- catch(F is float(A), _, fail), aq_box(F, R).

% f2i: truncation toward zero; the native guard rejects NaN and values
% outside the word, then the result is tagged (wrapping the payload).
float_to_integer(F, R) :-
    parameter('AQ_WORD_BITS', W), F =:= F,
    F >= -(2.0**(W-1)), F < 2.0**(W-1),
    I is truncate(F), aq_wrap(I, R).

% Signed payload of AQ_WORD_BITS - AQ_ATOMIC_TAG_BITS bits.
aq_wrap(E, R) :-
    parameter('AQ_WORD_BITS', W), parameter('AQ_ATOMIC_TAG_BITS', T),
    N is W - T, X is E, M is 1 << N,
    Y is X mod M, ( Y >= M >> 1 -> R is Y - M ; R = Y ).

% Round a double to the immediate float format: clear the low
% AQ_FLOAT_TAG_BITS fraction bits, rounding to nearest, ties to even, on the
% IEEE bit pattern (equivalently: to 2^tag-bit units of the double's ulp,
% including subnormals). Fails if the result is not finite.
aq_box(F, R) :-
    float(F), F =:= F, abs(F) =\= inf,
    ( F =:= 0.0 -> R = F
    ; parameter('AQ_FLOAT_TAG_BITS', B), parameter('AQ_FLOAT_FRACTION_BITS', Frac),
      parameter('AQ_FLOAT_EXPONENT_BITS', Exp),
      Bias is (1 << (Exp-1)) - 1, MinExp is 1 - Bias - Frac,
      Q is rational(F), A is abs(Q),
      exponent(A, E0), UnitExp is max(E0 - Frac, MinExp) + B,
      pow2(UnitExp, Unit), K is A rdiv Unit, Fl is floor(K), D is K - Fl,
      Half is 1 rdiv 2,
      ( D > Half -> N is Fl+1 ; D < Half -> N = Fl ; N is Fl + (Fl /\ 1) ),
      S is sign(Q), catch(R0 is float(S * N * Unit), _, fail),
      abs(R0) =\= inf, R = R0 ).

% floor(log2(A)) for a positive rational A.
exponent(A, E) :-
    N is numerator(A), D is denominator(A),
    E0 is msb(N) - msb(D),
    pow2(E0, P), ( A >= P -> E = E0 ; E is E0 - 1 ).
pow2(E, P) :- E >= 0, !, P is 1 << E.
pow2(E, P) :- P is 1 rdiv (1 << -E).
