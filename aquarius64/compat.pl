% SWI-Prolog compatibility for running the Aquarius 1.0 compiler, which was
% built under Quintus Prolog 3 (compiler/sources/Prolog/QUINTUS3_comp_head.pl).
% No original source is changed; this module supplies Quintus behaviour that
% SWI-Prolog lacks or treats differently. Run SWI-Prolog with --traditional:
% the sources use '.'/2 lists and [] as an atom.
:- module(aq_compat, [aq_read_terms/2, aq_prolog_flag/3, aq_syntax/0, aq_aquarius_ops/0]).

% Quintus reading defaults: "..." is a code list, no character escapes
% (library state.cpp also defaults character_escapes to off).
aq_syntax :-
    set_prolog_flag(double_quotes, codes),
    set_prolog_flag(back_quotes, symbol_char), % Quintus: ` is a symbol char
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
% Quintus also accepts '|' as an operator below priority 1001
% (test_lg_007: op(740,xfy,'|')); SWI-Prolog does not, but it reads a
% parenthesized (A | B) as '|'(A,B), the same term. Such a declaration is
% skipped by the hosted compiler only; the compiled program still executes
% it at run time with the Aquarius library's op/3.
:- redefine_system_predicate(user:op(_,_,_)).
user:op(P, T, Names) :-
    ( is_list(Names) -> exclude(unsupported(P, T), Names, Ns) ; Ns = Names ),
    ( unsupported(P, T, Ns) -> true ; Ns == [] -> true ; system:op(P, T, user:Ns) ).
unsupported(1000, xfy, ',').
unsupported(P, _, '|') :- P < 1001.

% Quintus expand_term/2 translated grammar rules the DEC-10 way, and the
% compiler calls it on every clause it reads (compile.cpp read_expand/1,
% preamble.cpp, standard.cpp). Use the same translation as for building the
% compiler (dcg.pl, from the library's grammar.cpp), not SWI-Prolog's.
:- use_module(dcg).
:- redefine_system_predicate(user:expand_term(_,_)).
user:expand_term(T, E) :- nonvar(T), T = (_ --> _), aq_dcg_rule(T, E0), !, E = E0.
user:expand_term(T, T).

% Operator table for reading programs. The 1.0 compiler that compiled the
% library and the test programs was itself an Aquarius executable: its
% reader used the library's standard operators (library/sources/Prolog/
% init.cpp) overridden by the compiler's own (QUINTUS3_comp_head.pl:
% -->>, ':' 850 xfx, \=, and/or/xor, init_directive). SWI-Prolog's table has
% extra operators (as, $, rdiv, table, ...) and other priorities (mod,
% prefix - and \). Replace the operators visible in module user by exactly
% that table; ',' and '|' cannot be changed in SWI-Prolog.
aquarius_op(1200, xfx, ':-').   aquarius_op(1200, xfx, '-->').
aquarius_op(1200, fx, ':-').    aquarius_op(1200, fx, '?-').
aquarius_op(1150, fx, dynamic). aquarius_op(1150, fx, meta_predicate).
aquarius_op(1150, fx, mode).    aquarius_op(1150, fx, multifile).
aquarius_op(1150, fx, public).  aquarius_op(1100, xfy, ';').
aquarius_op(1050, xfy, '->').   aquarius_op(900, fy, '\+').
aquarius_op(900, fy, nospy).    aquarius_op(900, fy, spy).
aquarius_op(700, xfx, Op) :-
    member(Op, [=, is, =.., ==, \==, @<, @>, @=<, @>=, =:=, =\=, <, >, =<, >=]).
aquarius_op(500, yfx, Op) :- member(Op, [+, -, \/, /\]).
aquarius_op(500, fx, Op) :- member(Op, [+, -]).
aquarius_op(400, yfx, Op) :- member(Op, [*, /, //, <<, >>]).
aquarius_op(300, xfx, mod).     aquarius_op(200, xfy, ^).
% QUINTUS3_comp_head.pl
aquarius_op(1200, xfx, '-->>'). aquarius_op(850, xfx, ':').
aquarius_op(700, xfx, '\=').    aquarius_op(1150, fx, init_directive).
aquarius_op(500, yfx, Op) :- member(Op, [and, or, xor]).

op_class(T, prefix) :- memberchk(T, [fx, fy]), !.
op_class(T, postfix) :- memberchk(T, [xf, yf]), !.
op_class(_, infix).

aq_aquarius_ops :-
    forall(( current_op(P, T, user:N), N \== ',', N \== '|',
             \+ aquarius_op(P, T, N) ),
           ( op_class(T, C), \+ ( aquarius_op(_, T2, N), op_class(T2, C) )
           -> system:op(0, T, user:N) ; true )),
    forall(aquarius_op(P, T, N), system:op(P, T, user:N)).
