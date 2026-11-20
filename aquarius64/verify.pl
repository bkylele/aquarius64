% Stage-2 checks against the shipped MIPS artifacts (checkpoint D).
% - verify_expansion/2: the EDCG/grammar expansion of the preprocessed
%   compiler sources equals the shipped compiler/preliminary/MIPS,ULTRIX/
%   compiler.pl clause by clause (as variants; Quintus portray_clause
%   prints H :- true as H).
% - verify_library/3: the compiled library equals the shipped library.b.Z as
%   Prolog terms, except for the differences listed in
%   aquarius64/library_differences.pl, each of which must still occur.
:- module(aq_verify, [verify_expansion/2, verify_library/3, verify_identical/2]).
:- use_module(compat).
:- use_module(compiler, [compiler_clauses/2]).
:- use_module(library(assoc)).

read_all(File, Terms) :-
    setup_call_cleanup(open(File, read, S), aq_read_terms(S, Terms), close(S)).

verify_expansion(Build, Shipped) :-
    aq_syntax, compiler_clauses(Build, Ours0),
    exclude(dynamic_directive, Ours0, Ours),
    read_all(Shipped, Theirs),
    length(Ours, N), length(Theirs, M),
    ( N =:= M -> true ; throw(error(clause_count(N, M), _)) ),
    foldl(same_clause, Ours, Theirs, 1, _),
    format("compiler expansion: ~d clauses equal to shipped compiler.pl~n", [N]).
dynamic_directive((:- dynamic _)).
same_clause(X, Y, I, I1) :-
    I1 is I+1,
    ( X =@= Y -> true
    ; X = (H :- true), H =@= Y -> true
    ; throw(error(expansion_differs(I, X, Y), _)) ).

verify_library(Shipped, Ours, DiffsFile) :-
    aq_syntax,
    load_files(aq_diffs:DiffsFile, [if(true)]),
    read_all(Shipped, A), read_all(Ours, B),
    procedures(A, PA), procedures(B, PB),
    pairs_keys(PA, KA), pairs_keys(PB, KB),
    ( KA == KB -> true ; throw(error(procedure_order_differs, _)) ),
    foldl(classify, PA, PB, [], Found0), sort(Found0, Found),
    findall(D, expected(D), Expected0), sort(Expected0, Expected),
    ( Found == Expected -> true
    ; subtract(Found, Expected, New), subtract(Expected, Found, Gone),
      throw(error(library_differences(unexplained(New), not_found(Gone)), _)) ),
    comments(Shipped, Ours),
    length(PA, NP), length(Found, ND),
    format("library: ~d procedures; ~d explained differences, no others~n", [NP, ND]).

expected(label_renaming(P)) :- aq_diffs:label_renaming(P).
expected(source_revision(P)) :- aq_diffs:source_revision(P, _, _).

classify(P-C1, P-C2, Found, Found) :- C1 == C2, !.
classify(P-C1, P-C2, Found, [label_renaming(P)|Found]) :-
    aq_diffs:label_renaming(P), relabel(C1, C2), !.
classify(P-C1, P-C2, Found, [source_revision(P)|Found]) :-
    aq_diffs:source_revision(P, Ours, Theirs),
    substitute(C2, tatm^Ours, tatm^Theirs, C3), C1 == C3, !.
classify(P-_, P-_, _, _) :- throw(error(unexplained_procedure_difference(P), _)).

procedures([], []).
procedures([T|Ts], [P-[T|Body]|Ps]) :-
    ( T = procedure(P) ; T = simple_procedure(P) ), !,
    body(Ts, Body, Rest), procedures(Rest, Ps).
procedures([_|Ts], Ps) :- procedures(Ts, Ps).
body([], [], []).
body([T|Ts], [], [T|Ts]) :- ( T = procedure(_) ; T = simple_procedure(_) ), !.
body([T|Ts], [T|B], R) :- body(Ts, B, R).

% Equal up to a one-to-one renaming of the procedure's numeric labels.
relabel(C1, C2) :- empty_assoc(E), rename(C1, C2, E-E, _).
rename(l(P,A), l(P,B), F0-R0, F-R) :- integer(A), integer(B), !,
    ( get_assoc(A, F0, B1) -> B1 == B, F = F0, R = R0
    ; \+ get_assoc(B, R0, _), put_assoc(A, F0, B, F), put_assoc(B, R0, A, R) ).
rename(X, Y, M, M) :- atomic(X), !, X == Y.
rename(X, Y, M0, M) :-
    compound(X), compound(Y), X =.. [F|As], Y =.. [F|Bs],
    same_length(As, Bs), foldl(rename, As, Bs, M0, M).

substitute(X, Old, New, New) :- X == Old, !.
substitute(X, _, _, X) :- atomic(X), !.
substitute(X, Old, New, Y) :- X =.. [F|As], maplist([A,B]>>substitute(A,Old,New,B), As, Bs), Y =.. [F|Bs].

% "% mode(...)" comment lines: equal as terms, except shipped lines listed
% as unreadable (Quintus writeq output that cannot be read back).
comments(Shipped, Ours) :-
    comment_lines(Shipped, A), comment_lines(Ours, B),
    ( same_length(A, B) -> true ; throw(error(comment_line_count_differs, _)) ),
    foldl(same_comment, A, B, 0, Unreadable),
    length(A, N),
    format("comments: ~d lines, equal as terms except ~d listed unreadable~n",
           [N, Unreadable]).
comment_lines(File, Lines) :-
    read_file_to_codes(File, Codes, []),
    phrase(lines(Ls), Codes),
    atom_codes('% mode(', Prefix),
    include([L]>>append(Prefix, _, L), Ls, Lines).
lines([L|Ls]) --> line(L), !, lines(Ls).
lines([]) --> [].
line([C|Cs]) --> [C], { C =\= 10 }, !, line(Cs).
line([]) --> [10].
same_comment([_,_|X], [_,_|Y], U0, U) :-
    catch(term_codes(TY, Y), _, throw(error(unreadable_compiled_comment(Y), _))),
    ( catch(term_codes(TX, X), _, fail) ->
        ( TX =@= TY -> U = U0 ; throw(error(comment_differs(TX, TY), _)) )
    ; TY = mode(Head, _, _, _, _), functor(Head, N, Ar),
      aq_diffs:unreadable_shipped_comment(N/Ar) -> U is U0+1
    ; throw(error(unexplained_unreadable_comment(X), _)) ).
term_codes(T, Codes) :- atom_codes(A, Codes), term_to_atom(T, A).

% Two BAM files equal as terms (no listed differences).
verify_identical(Shipped, Ours) :-
    aq_syntax, read_all(Shipped, A), read_all(Ours, B),
    ( A == B -> length(A, N), format("~w: ~d terms equal to the shipped BAM~n", [Ours, N])
    ; throw(error(bam_differs(Ours), _)) ).
