% SWI-Prolog compatibility for running the Aquarius 1.0 compiler, which was
% built under Quintus Prolog 3 (compiler/sources/Prolog/QUINTUS3_comp_head.pl).
% No original source is changed; this module supplies Quintus behaviour that
% SWI-Prolog lacks or treats differently. Run SWI-Prolog with --traditional:
% the sources use '.'/2 lists and [] as an atom.
:- module(aq_compat, [aq_read_terms/2, aq_prolog_flag/3, aq_syntax/0]).

% Quintus reading defaults: "..." is a code list, no character escapes
% (library state.cpp also defaults character_escapes to off).
aq_syntax :-
    set_prolog_flag(double_quotes, codes),
    set_prolog_flag(back_quotes, codes),
    set_prolog_flag(character_escapes, false).
:- aq_syntax.

% Quintus 3 standard prefix operators missing from SWI-Prolog.
:- op(1150, fx, user:[mode, public]).
:- op(900, fy, user:[spy, nospy]).

aq_read_terms(S, Terms) :-
    read_term(S, T, [module(user)]),
    ( T == end_of_file -> Terms = []
    ; Terms = [T|Ts], aq_read_terms(S, Ts) ).

% Quintus prolog_flag/3: only the flags the compiler uses.
aq_prolog_flag(character_escapes, Old, New) :- !,
    current_prolog_flag(character_escapes, O), onoff(O, Old),
    onoff(N, New), set_prolog_flag(character_escapes, N).
aq_prolog_flag(Flag, _, _) :- throw(error(domain_error(quintus_flag, Flag), _)).
onoff(true, on).
onoff(false, off).

% Quintus arg/3 fails when the term is not compound; SWI-Prolog raises a
% type error. The compiler relies on failure.
:- redefine_system_predicate(user:arg(_,_,_)).
user:arg(N, T, A) :- compound(T), system:arg(N, T, A).

% Quintus accepts op(1000, xfy, ',') (library init.cpp re-declares the
% standard operators); SWI-Prolog forbids any op/3 on ','. Re-declaring its
% standard definition changes nothing, so drop exactly that case.
:- redefine_system_predicate(user:op(_,_,_)).
user:op(P, T, Names) :-
    ( is_list(Names) -> exclude(standard_comma(P, T), Names, Ns) ; Ns = Names ),
    ( standard_comma(P, T, Ns) -> true ; Ns == [] -> true ; system:op(P, T, user:Ns) ).
standard_comma(1000, xfy, ',').

% Quintus expand_term/2 translated grammar rules the DEC-10 way, and the
% compiler calls it on every clause it reads (compile.cpp read_expand/1,
% preamble.cpp, standard.cpp). Use the same translation as for building the
% compiler (dcg.pl, from the library's grammar.cpp), not SWI-Prolog's.
:- use_module(dcg).
:- redefine_system_predicate(user:expand_term(_,_)).
user:expand_term(T, E) :- nonvar(T), T = (_ --> _), aq_dcg_rule(T, E0), !, E = E0.
user:expand_term(T, T).
