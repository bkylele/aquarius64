% SWI-Prolog port of the Aquarius 1.0 source preprocessor driver,
% aquarius-1.0/src/preprocessor/sources/Prolog/preprocessor.pl (process_files,
% process_line, accumulator_cleanup). Copyright (C) 1992 Peter Van Roy,
% Thomas W. Getzinger. The extended DCG translation itself is the unchanged
% preprocessor/sources/Prolog/accumulator.pl, loaded into module user.
% The original wrote each expanded clause with Quintus portray_clause/1;
% this port returns the clauses so they can be compared with the shipped
% compiler.pl or loaded directly. Output formatting is not reproduced.
:- module(aq_preprocessor, [preprocess_files/2]).
:- use_module(compat).
:- use_module(dcg).

:- prolog_load_context(directory, Dir),
   atom_concat(Dir, '/../aquarius-1.0/src/preprocessor/sources/Prolog/accumulator.pl', A),
   load_files(user:A, [if(not_loaded)]).

:- dynamic user:pass_info/1, user:pass_info/2, user:acc_info/5,
   user:acc_info/7, user:pred_info/3.

preprocess_files(Files, Clauses) :-
    foldl(process_file, Files, Clauses, []).

process_file(File, Clauses, Tail) :-
    accumulator_cleanup,
    setup_call_cleanup(open(File, read, S),
        aq_read_terms(S, Terms), close(S)),
    foldl(process_line, Terms, Clauses, Tail).

process_line((:- dynamic _), C, C) :- !.
process_line((:- op(X,Y,Z)), C, C) :- !, op(X,Y,user:Z).
process_line((:- prolog_flag(Flag, _, Setting)), C, C) :- !,
    aq_prolog_flag(Flag, _, Setting).
process_line(pass_info(P), C, C) :- !, assertz(user:pass_info(P)).
process_line(pass_info(P,A), C, C) :- !, assertz(user:pass_info(P,A)).
process_line(acc_info(A,B,D,E,F), C, C) :- !, assertz(user:acc_info(A,B,D,E,F)).
process_line(acc_info(A,B,D,E,F,G,H), C, C) :- !, assertz(user:acc_info(A,B,D,E,F,G,H)).
process_line(pred_info(F,N,A), C, C) :- !, assertz(user:pred_info(F,N,A)).
process_line(Clause, [Expanded|C], C) :-
    ( user:term_expansion(Clause, Expanded0) -> Expanded = Expanded0
    ; Clause = (_ --> _) -> aq_dcg_rule(Clause, Expanded)
    ; Expanded = Clause ).

accumulator_cleanup :-
    retractall(user:pass_info(_)), asserta(user:pass_info('_dummy')),
    retractall(user:pass_info(_,_)), asserta(user:pass_info('_dummy',_)),
    retractall(user:acc_info(_,_,_,_,_)), asserta(user:acc_info('_dummy',_,_,_,_)),
    retractall(user:acc_info(_,_,_,_,_,_,_)), asserta(user:acc_info('_dummy',_,_,_,_,_,_)),
    retractall(user:pred_info(_,_,_)), asserta(user:pred_info('_dummy',_,_)).
