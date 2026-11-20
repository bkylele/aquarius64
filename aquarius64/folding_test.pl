% Constant folding must agree with run-time arithmetic. For each expression,
% fK/1 evaluates the constant expression (folded by the compiler) and rK/N
% evaluates the same expression with every constant passed as an argument
% (computed at run time by the generated code). main/0 compares them with
% ==/2. The program is compiled by the hosted 1.0 compiler and linked
% natively with the shipped library (aquarius64/folding_test.sh).
:- module(aq_folding_test, [write_folding_program/1, folding_case/1]).

% Division and remainder signs, conversions, wrapping at the 60-bit payload,
% float rounding per operation, nested and mixed folds, shifts.
folding_case(10/2).
folding_case(7/2).
folding_case(1/3).
folding_case(-7 mod 2).
folding_case(7 mod -2).
folding_case(-7 // 2).
folding_case(7 // -2).
folding_case(integer(2.5)).
folding_case(integer(-2.5)).
folding_case(integer(1.0e10)).
folding_case(float(3)).
folding_case(float(576460752303423487)).
folding_case(3 + 4 * 5).
folding_case(0.1 + 0.2).
folding_case(0.1 * 3).
folding_case(2.0 * (1/3)).
folding_case(2.5 * 4).
folding_case(576460752303423487 + 1).
folding_case((1 << 59) + (1 << 59)).
folding_case(-(-576460752303423488)).
folding_case(123456789 * 987654321 * 1000).
folding_case(\ 5).
folding_case(5 xor 3).
folding_case(12 /\ 10).
folding_case(12 \/ 3).
folding_case(1 << 62).
folding_case(12 >> 2).
folding_case(-12 >> 2).
folding_case(1.0e300 * 1.0e10).
folding_case(1 / 0).

write_folding_program(Path) :-
    setup_call_cleanup(open(Path, write, S), program(S), close(S)).

program(S) :-
    % The test suite's options (tests/sources/misc/check_engine.cpp); with
    % arithmetic_error_check, xor would call the undefined '$ xor_error'/2
    % (docs/source-disagreements.md item 7).
    format(S, ':- notoption(analyze).~n:- notoption(arithmetic_error_check).~n', []),
    findall(E, folding_case(E), Es),
    % 1.0 programs start at their first procedure (output.cpp initialize).
    format(S, 'main :- ', []),
    forall(nth1(K, Es, E), call_case(S, K, E)),
    format(S, 'true.~n', []),
    forall(nth1(K, Es, E), clauses(S, K, E)),
    format(S, 'check(K, X, Y) :- X == Y, !, write(K), write('' same''), nl.~n', []),
    format(S, 'check(K, X, Y) :- write(K), write('' differs: ''), write(X), write('' ''), write(Y), nl.~n', []).

clauses(S, K, E) :-
    % Canonical form: the hosted compiler reads with the Aquarius operator
    % table, which has no prefix \ operator.
    format(S, 'f~d(X) :- X is ', [K]), canonical(S, E), format(S, '.~n', []),
    template(E, T, Vs, []), append(Vs, [X], Args),
    atom_concat(r, K, Name), H =.. [Name|Args],
    numbervars(H-T, 0, _),
    write_term(S, H, [quoted(true), numbervars(true)]),
    format(S, ' :- ~w is ', [X]), canonical(S, T), format(S, '.~n', []).
canonical(S, T) :- write_term(S, T, [quoted(true), ignore_ops(true), numbervars(true)]).
call_case(S, K, E) :-
    constants(E, Cs), atom_concat(r, K, Name),
    format(S, 'f~d(F~d), ~q(', [K, K, Name]),
    forall(member(C, Cs), format(S, '~q, ', [C])),
    format(S, 'R~d), check(~d, F~d, R~d),~n  ', [K, K, K, K]).

% Replace each number by a fresh variable.
template(N, V, [V|Vs], Vs) :- number(N), !.
template(T, U, Vs0, Vs) :- compound(T), !,
    T =.. [F|As], foldl(template_arg, As, Bs, Vs0, Vs), U =.. [F|Bs].
template(T, T, Vs, Vs).
template_arg(A, B, V0, V) :- template(A, B, V0, V).
constants(N, [N]) :- number(N), !.
constants(T, Cs) :- compound(T), !, T =.. [_|As], maplist(constants, As, Css), append(Css, Cs).
constants(_, []).
