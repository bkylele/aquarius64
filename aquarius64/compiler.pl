% Load the Aquarius 1.0 compiler into SWI-Prolog (module user).
% Mirrors compiler/sources/misc/Makefile.m4: the cpp-preprocessed files
% (aquarius64/preprocess.sh) pass through the EDCG preprocessor
% (aquarius64/preprocessor.pl) and are loaded after
% compiler/sources/Prolog/QUINTUS3_comp_head.pl, as Quintus consulted
% "QUINTUS3_comp_head.pl + compiler.pl". Run with swipl --traditional.
:- module(aq_compiler, [load_compiler/1, compiler_clauses/2]).
:- use_module(compat).
:- use_module(preprocessor).
:- use_module(folding).

compiler_files(Build, Files) :-
    directory_file_path(Build, 'compiler/ORDER', Order),
    read_file_to_codes(Order, Codes, []),
    split_string(Codes, [10], [10], Names),
    findall(F, ( member(N, Names), N \== "",
                 atomic_list_concat([Build, '/compiler/', N, '.pl'], F) ), Files).

compiler_clauses(Build, Clauses) :-
    compiler_files(Build, Files),
    preprocess_files(Files, Clauses).

load_compiler(Build) :-
    aq_syntax,
    module_property(aq_compiler, file(Self)), file_directory_name(Self, Dir),
    atom_concat(Dir, '/../aquarius-1.0/src/compiler/sources/Prolog/QUINTUS3_comp_head.pl', Head),
    load_files(user:Head, [if(true)]),
    aq_aquarius_ops,
    compiler_clauses(Build, Clauses0),
    fold_with_runtime_semantics(Clauses0, Clauses1),
    exclude(peephole_set_clause, Clauses1, Clauses),
    install_clauses(Clauses),
    atom_concat(Dir, '/peephole_sets.pl', Sets),
    load_files(user:Sets, [if(true)]).

% expression.cpp arith_one_tab/2 folds constant subexpressions with the host
% Prolog's is/2. Under SWI-Prolog that differs from Aquarius run-time
% arithmetic (folding.pl), so its clauses are replaced by one that folds with
% run-time semantics or declines; arith_one/2 then keeps the expression.
fold_with_runtime_semantics(Clauses0, Clauses) :-
    exclude(fold_table_clause, Clauses0, Clauses1),
    length(Clauses0, N0), length(Clauses1, N1),
    ( N0 - N1 =:= 20 -> true ; throw(error(unexpected_fold_table(N0-N1), _)) ),
    append(Clauses1, [(arith_one_tab(Op, R) :- aq_folding:aq_fold(Op, R))], Clauses).
% peephole.cpp's dead-code pass, replaced by aquarius64/peephole_sets.pl
% (same result, set lookups instead of member/2 on growing lists).
peephole_set_clause(C) :-
    clause_head(C, H), functor(H, N, A),
    memberchk(N/A, [peep_dead/3, peep_dead/4, gather_closure/2, gather_closure/3,
                    gather_end_closure/4, gather_labels/3, next_code/4, to_next_label/4]).
fold_table_clause((arith_one_tab(_, _) :- _)).
fold_table_clause(arith_one_tab(_, _)).

% Clauses are compiled into module user, as by Quintus consult. Predicates
% the head declares dynamic stay dynamic; the rest become static. A compiler
% predicate with the name of an SWI-Prolog system predicate replaces it in
% module user, where only the compiler's definition is visible.
install_clauses(Clauses) :-
    findall(N/A, ( member(C, Clauses), clause_head(C, H), functor(H, N, A) ), PIs0),
    sort(PIs0, PIs),
    partition(is_dynamic, PIs, _, Static),
    forall(member(PI, Static), prepare(PI)),
    forall(member(C, Clauses), assertz(user:C)),
    forall(member(PI, Static), compile_predicates([user:PI])).
clause_head((H :- _), H) :- !.
clause_head(H, H).
is_dynamic(N/A) :- functor(H, N, A), predicate_property(user:H, dynamic).
prepare(N/A) :-
    functor(H, N, A),
    ( predicate_property(system:H, defined) -> redefine_system_predicate(user:H) ; true ),
    dynamic(user:N/A).
