/*
 * compiler/sources/Prolog/tables.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Peter Van Roy, Tom Getzinger.  All rights reserved.
 */

#include "config.h"
#include "compile_options.h"

% Tables of information about predicates:

% The information that these tables provide is given through predicates
% that make user-defined procedures and builtins indistinguishable.  Modes
% of user-defined predicates are used to give the information where this
% is possible.

% This table contains four flags for each predicate:
% 1. Whether the predicate lets registers survive across it;
% 2. Whether the predicate can use any registers as arguments
%    (as opposed to only specific ones);
% 3. Whether the predicate is a built-in, i.e. it is not defined by the
%    programmer.
% 4. Whether the predicate may be expanded into simple instructions
%    instead of being compiled as a call.

% Later improvements to this table:
% 1. Use sets of registers instead of yes-no flags.

% It is presently assumed that all non-builtin predicates (1) do not let
% registers survive and (2) have to be called with fixed argument registers.
% All builtins currently have deref required modes for all their arguments.

% The unify goal A=B is handled specially in the compiler; the entry given here
% only scratches the surface of what is done with it.  The special handling
% is necessary because A=B kills its temporary registers only when a call to the
% general unifier is necessary.  Look at clause_code.pl, unify.pl, and
% regalloc.pl to see how unify goals are handled.

survive(Goal,  y) :-   survive(Goal), !.
survive(Goal,  n) :- \+survive(Goal), !.

% See expansion of ==/2 and \==/2:
survive_form( A==B, Form) :- !, implies(Form, (simple(A);simple(B))).
survive_form(A\==B, Form) :- !, implies(Form, (simple(A);simple(B))).
survive_form(Goal, _) :- survive(Goal).

anyregs(Goal,  y) :-   anyregs(Goal), !.
anyregs(Goal,  n) :- \+anyregs(Goal), !.

builtin(Goal,  y) :-   builtin(Goal), !.
builtin(Goal,  n) :- \+builtin(Goal), !.

expanded(Goal, y) :-   expanded(Goal), !.
expanded(Goal, n) :- \+expanded(Goal), !.

fixregs(Goal) :- \+anyregs(Goal).
fixregs(Goal) :- \+builtin(Goal).

survive(Goal)  :- info(Goal, y, _, _, _), !.
survive(not(Goal))  :- info(Goal, y, _, _, _), !.

anyregs(Goal)  :- info(Goal, _, y, _, _), !.
builtin(Goal)  :- info(Goal, _, _, y, _).
expanded(Goal) :- info(Goal, _, _, _, y), !.
compmodes(Goal,F) :- info(Goal, _, _, _, _, _, _, F), !.

% This routine does not take the mode formula into account, so it
% gives a conservative answer.
% In conditions.pl is a generalization of this routine which does take
% the mode formula into account.
bindset(Goal, S) :- bindbag(Goal, B), sort(B, S).

bindbag(Goal, B) :- info(Goal, _, _, _, _, BArgs, _, _), !, varbag(BArgs, B).
bindbag(Goal, B) :- varbag(Goal, B), !. % No mode information known.

binds(Goal) :- bindbag(Goal, S), cons(S).

require(Goal,    S) :- info(Goal,_,_,_,_,_,Req,_), !, logical_simplify(Req, S).
require(Goal, true) :- \+info(Goal), !.

after(Goal,    S) :-   info(Goal,_,_,_,_,_,_,Aft), !, logical_simplify(Aft, S).
after(Goal,    S) :- \+info(Goal),   test(Goal), !, logical_simplify(Goal, S).
after(Goal, true) :- \+info(Goal), \+test(Goal), !.

% Only for user-defined predicates:
before(Goal, S) :- mode_option(Goal,_,Bef,_,_), !, logical_simplify(Bef, S).
before(Goal, true) :- \+mode_option(Goal,_,_,_,_), !.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% The master table:

% Predicate  Survive?  AnyRegs?  Builtin?  Expanded?  Bindbag  Require  After
% Survive  = y iff temporaries live across it.
% AnyRegs  = y iff any registers can be arguments.
% Builtin  = y iff not user-defined, i.e. part of the standard system.
% Expanded = y iff it may be expanded instead of compiled as a call.
% Bindbag  = list of arguments that may be bound by the goal.
%            Must use varset, not sort, to convert this into a set.
% Require  = mode formula required for correct execution.
% After    = mode formula true after execution (usually most of Require remains
%            true as well; After only gives the additional truths.)
info(P) :- info(P, _, _, _, _).
info(P, S, A, B, E) :- info(P, S, A, B, E, _, _, _).

% User-defined predicates:
info(UserPred, Surv, n, n, n, Bindbag, Require, After) :-
	mode_option(UserPred,Require,_Before,After,Surv), !,
	UserPred=..[_|Bindbag].

% Built-in predicates handled specially:
info(   '$cut_load'(X), y, y, y, y, [X], uninit_reg(X), true).
info(   '$cut_deep'(_), y, y, y, y, [], true, true).
info('$cut_shallow'(_), y, y, y, y, [], true, true).
info(     '$if2f'(A,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, C, Re, Af).
info(     '$if2i'(A,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, C, Re, Af).
info(    '$add'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, B, C, Re, Af).
info(    '$sub'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, B, C, Re, Af).
info(    '$mul'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, B, C, Re, Af).
info(   '$fdiv'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, B, C, Re, Af).
info(   '$idiv'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, B, C, Re, Af).
info(    '$mod'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_mf(A, B, C, Re, Af).
info(    '$and'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_m(A, B, C, Re, Af).
info(     '$or'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_m(A, B, C, Re, Af).
info(    '$xor'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_m(A, B, C, Re, Af).
info(    '$sll'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_m(A, B, C, Re, Af).
info(    '$sra'(A,B,C), y, y, y, y, [C], Re, Af) :- ar_m(A, B, C, Re, Af).
info(      '$not'(A,C), y, y, y, y, [C], Re, Af) :- ar_m(A, C, Re, Af).
info(             A@<B, n, n, y, n, [], Re,  A@<B) :- d_m([A,B], Re).
info(             A@>B, n, n, y, n, [], Re,  A@>B) :- d_m([A,B], Re).
info(            A@=<B, n, n, y, n, [], Re, A@=<B) :- d_m([A,B], Re).
info(            A@>=B, n, n, y, n, [], Re, A@>=B) :- d_m([A,B], Re).
info(             A==B, n, n, y, y, [], Re,  A==B) :- d_m([A,B], Re).
info(            A\==B, n, n, y, y, [], Re, A\==B) :- d_m([A,B], Re).
info(              A<B, y, y, y, y, [], Re,   (Af,A<B)) :- rel_mf(A, B, Re, Af).
info(              A>B, y, y, y, y, [], Re,   (Af,A>B)) :- rel_mf(A, B, Re, Af).
info(             A=<B, y, y, y, y, [], Re,  (Af,A=<B)) :- rel_mf(A, B, Re, Af).
info(             A>=B, y, y, y, y, [], Re,  (Af,A>=B)) :- rel_mf(A, B, Re, Af).
info(            A=\=B, y, y, y, y, [], Re, (Af,A=\=B)) :- rel_mf(A, B, Re, Af).
info(            A=:=B, y, y, y, y, [], Re, (Af,A=:=B)) :- rel_mf(A, B, Re, Af).
% The following two goals' survive flags must agree:
% This entry's Re entry used in choice_block:
info(              A=B, y, y, y, y, [A,B], Re, (A==B,coupled([A,B]))) :- d_m([A,B], Re).
% This entry's Survive entry used in general unify for register allocation:
info('$unify'(A,B),y, y, y, n, [A,B], Re, (A==B,coupled([A,B]))) :- d_m([A,B], Re).
info(        A\=B, n, n, y, y, [], Re,         A\=B) :- d_m([A,B], Re).
info('$test'(A,B), y, y, y, y, [], Re, ('$test'(A,B),Re)) :- d_m([A], Re).
info('$equal'(A,B), y, y, y, y, [], Re, (A==B,Af)) :- rd_m([A,B], Re, Af).
info(      var(A), y, y, y, y, [], Re,       (var(A),Af)) :- rd_m([A], Re, Af).
info(   nonvar(A), y, y, y, y, [], Re,    (nonvar(A),Re)) :- d_m([A], Re).
info(     atom(A), y, y, y, y, [], Re,      (atom(A),Af)) :- rd_m([A], Re, Af).
info('$atom_nonnil'(A), y, y, y, y, [], Re,
     ('$atom_nonnil'(A),Af)) :- rd_m([A], Re, Af).
info(   atomic(A), y, y, y, y, [], Re,    (atomic(A),Af)) :- rd_m([A], Re, Af).
info(denumerable(A), y, y, y, y, [], Re,
     (denumerable(A),Af)) :- rd_m([A], Re, Af).
info(      nil(A), y, y, y, y, [], Re,       (nil(A),Af)) :- rd_m([A], Re, Af).
info(     cons(A), y, y, y, y, [], Re,      (cons(A),Re)) :- d_m([A], Re).
info(     list(A), y, y, y, y, [], Re,      (list(A),Re)) :- d_m([A], Re).
info(structure(A), y, y, y, y, [], Re, (structure(A),Re)) :- d_m([A], Re).
info( compound(A), y, y, y, y, [], Re,  (compound(A),Re)) :- d_m([A], Re).
info(   simple(A), y, y, y, y, [], Re,    (simple(A),Af)) :- rd_m([A], Re, Af).
info(   ground(A), n, n, y, y, [], Re,    (ground(A),Re)) :- d_m([A], Re).
info(   number(A), y, y, y, y, [], Re,    (number(A),Af)) :- rd_m([A], Re, Af).
info(    float(A), y, y, y, y, [], Re,     (float(A),Af)) :- rd_m([A], Re, Af).
info(  integer(A), y, y, y, y, [], Re,   (integer(A),Af)) :- rd_m([A], Re, Af).
info( negative(A), y, y, y, y, [], Re,  (negative(A),Af)) :- rd_m([A], Re, Af).
info(nonnegative(A), y, y, y, y,[],Re,(nonnegative(A),Af)):- rd_m([A], Re, Af).
info(functor(A,B,C), n, n, y, y, [A,B,C], Re,
     ('$name_arity'(A,B,C),atomic(B),integer(C))) :- d_m([A,B,C], Re).
info('$name_arity'(A,B,C), y, y, y, y, [], Re,
     ('$name_arity'(A,B,C),Re)) :- d_m([A], Re).
info(  arg(A,B,C), n, n, y, y, [A,B,C], Re,
     (integer(A),nonvar(B),coupled([B,C]))) :- d_m([A,B,C], Re).
% info(    c(A,B,C), y, y, y, true). % <- Handled in preamble.
info(      A is B, n, n, y, y, [A], (deref(A),deref(B)), integer(A)).
info(       A=..B, n, n, y, n, [A,B], (deref(A),deref(B)), (nonvar(A),cons(B),coupled([A,B]))).
info(           !, y, y, y, y, [], true, true).
info(        true, y, y, y, y, [], true, true).
info(   otherwise, y, y, y, y, [], true, true).
info(        fail, y, y, y, y, [], true, fail).
info(       false, y, y, y, y, [], true, fail).

% Standard builtins:
info(copy_term(A,B), n, n, y, n, [B], (deref(A),deref(B)), true).
info(     call(P), n, n, y, n, [P], deref(P), nonvar(P)).
info(length(L,N), n, n, y, n, [L,N], (deref(L),deref(N)), (list(L),integer(N))).
info(compare(C,X,Y), n, n, y, n, [C], (deref(C),deref(X),deref(Y)), atom(C)).
info(expand_term(T,X), n, n, y, n, [T,X], (deref(T),deref(X)), coupled([T,X])).
info(   sort(L,S), n, n, y, n, [S], (deref(L),deref(S)), (list(L),list(S),coupled([L,S]))).
info(keysort(L,S), n, n, y, n, [S], (deref(L),deref(S)), (list(L),list(S),coupled([L,S]))).
info(  msort(L,S), n, n, y, n, [S], (deref(L),deref(S)), (list(L),list(S),coupled([L,S]))).
info(   name(A,L), n, n, y, n, [A,L], (deref(A),deref(L)),
    (atomic(A),list(L))).
info(atom_chars(A,L), n, n, y, n, [A,L], (deref(A),deref(L)),
    (atom(A),list(L))).
info(number_chars(A,L), n, n, y, n, [A,L], (deref(A),deref(L)),
    (number(A),list(L))).
info(numbervars(T,F,L), n, n, y, n, [T,L], (deref(T),deref(F),deref(L)),
    (integer(F),integer(L))).
info(      repeat, n, n, y, n, [], true, true).

% Recursive list predicates:
info(        is_list(A), n, n, y, n, [], deref(A), (var(A);list(A))).
info( is_proper_list(A), n, n, y, n, [], deref(A), list(A)).
info(is_partial_list(A), n, n, y, n, [], deref(A), (var(A);cons(A))).

% Program database builtins:
info(  abolish(P), n, n, y, n, [], deref(P), ground(P)).
info(abolish(F,N), n, n, y, n, [], (deref(F),deref(N)), (atomic(F),integer(N))).
info(   assert(C), n, n, y, n, [], deref(C), nonvar(C)).
info( assert(C,R), n, n, y, n, [R], (deref(C),deref(R)), (nonvar(C),ground(R))).
info(  asserta(C), n, n, y, n, [], deref(C), nonvar(C)).
info(asserta(C,R), n, n, y, n, [R], (deref(C),deref(R)), (nonvar(C),ground(R))).
info(  assertz(C),   n, n, y, n, [], deref(C), nonvar(C)).
info('$ assertz'(C), n, n, y, n, [], true, nonvar(C)).
info(assertz(C,R),   n, n, y, n, [R], (deref(C),deref(R)), (nonvar(C),ground(R))).
info(  retract(C), n, n, y, n, [C], deref(C), nonvar(C)).
info(retractall(C), n, n, y, n, [], deref(C), nonvar(C)).
info(         X^P, n, n, y, n, [X,P], (deref(X),deref(P)), true).
info(bagof(X,P,B), n, n, y, n, [B], (deref(X),deref(P),deref(B)),
    (nonvar(P),cons(B))).
info(setof(X,P,B), n, n, y, n, [B], (deref(X),deref(P),deref(B)),
    (nonvar(P),cons(B))).
info(findall(X,P,B), n, n, y, n, [B], (deref(X),deref(P),deref(B)),
    (nonvar(P),cons(B))).
info( clause(P,Q), n, n, y, n, [P,Q], (deref(P),deref(Q)),
    (nonvar(P),nonvar(Q),coupled([P,Q]))).
info(clause(P,Q,R), n, n, y, n, [P,Q,R], (deref(P),deref(Q),deref(R)),
    (nonvar(P),nonvar(Q),ground(R),coupled([P,Q]))).
info('$ declare_dynamic'(_), n, n, y, n, [], true, true).
info(   '$ call_dynamic'(C), n, n, y, n, [], (deref(C),nonvar(C)), true).

% System & debugging support:
info(       abort, n, n, y, n, [], true, true).
info(       break, n, n, y, n, [], true, true).
info(        halt, n, n, y, n, [], true, true).
info(       trace, n, n, y, n, [], true, true).
info(error_data(A,B,C,D), n, n, y, n, [A,B,C,D],
    (deref(A),deref(B),deref(C),deref(D)), true).
info(file_error_condition(A), n, n, y, n, [A], deref(A), true).
info(type_failure_condition(A), n, n, y, n, [A], deref(A), true).
info(unknown_predicate_condition(A), n, n, y, n, [A], deref(A), true).
info(unknown(A,B), n, n, y, n, [A], (deref(A),deref(B)), (atom(A),atom(B))).
info(     nodebug, n, n, y, n, [], true, true).
info(       debug, n, n, y, n, [], true, true).
info(    leash(M), n, n, y, n, [], deref(M), true).
info(   debugging, n, n, y, n, [], true, true).
info(nofileerrors, n, n, y, n, [], true, true).
info(  fileerrors, n, n, y, n, [], true, true).
info(    nospy(P), n, n, y, n, [], deref(P), nonvar(P)).
info(      spy(P), n, n, y, n, [], deref(P), nonvar(P)).
info(   op(P,T,A), n, n, y, n, [], (deref(P),deref(T),deref(A)), true).
info( prompt(A,B), n, n, y, n, [A], (deref(A),deref(B)), (atom(A),atom(B))).
% info(  statistics, n, n, y, n, [], true, true).
% info(          sh, n, n, y, n, [], true, true).
% info(   system(S), n, n, y, n, [], deref(S), ground(S)).

info(     listing, n, n, y, n, [], true, true).
info(  listing(P), n, n, y, n, [], deref(P), ground(P)).
info(current_atom(A), n, n, y, n, [A], deref(A), atom(A)).
info(current_functor(A,T), n, n, y, n, [A,T], (deref(A),deref(T)),
    (atomic(A),nonvar(T))).
info(current_predicate(A,P), n, n, y, n, [A,P], (deref(A),deref(P)),
    (atomic(A),nonvar(P))).
info(current_op(A,B,C), n, n, y, n, [A,B,C], (deref(A),deref(B),deref(C)),
    (integer(A),atom(B),atom(C))).
info(current_key(N,T), n, n, y, n, [N,T], (deref(N),deref(T)),
    (atomic(N),nonvar(T))).
info(predicate_property(S,P), n, n, y, n, [S,P], (deref(S),deref(P)), true).
info(prolog_flag(F,O,N), n, n, y, n, [O], (deref(F),deref(O),deref(N)),
    (atom(F),ground(O),ground(N))).
info(prolog_flag(F,V), n, n, y, n, [F,V], (deref(F),deref(V)),
    (atom(F),ground(V))).
info(         unix(A), n, n, y, n, [A],   deref(A), true).

% Program files:
info(       [F|R], n, n, y, y, [], (deref(F),deref(R)), (ground(F),ground(R))).
info(  consult(F), n, n, y, n, [], deref(F), ground(F)).
info(ensure_loaded(F), n, n, y, n, [], deref(F), ground(F)).
info(    close(F), n, n, y, n, [], deref(F), ground(F)).
info(   exists(F), n, n, y, n, [], deref(F), ground(F)).
info(reconsult(F), n, n, y, n, [], deref(F), ground(F)).
info( rename(F,G), n, n, y, n, [], (deref(F),deref(G)), (ground(F),ground(G))).
info(     save(F), n, n, y, n, [], deref(F), ground(F)).
info(      see(A), n, n, y, n, [], deref(A), ground(A)).
info(   seeing(A), n, n, y, n, [A], deref(A), ground(A)).
info(        seen, n, n, y, n, [], true, true).
info(     tell(A), n, n, y, n, [], deref(A), ground(A)).
info(  telling(A), n, n, y, n, [A], deref(A), ground(A)).
info(        told, n, n, y, n, [], true, true).

% Character I/O:
info(      get(C), n, n, y, n, [C], deref(C), integer(C)).
info(     get0(C), n, n, y, n, [C], deref(C), integer(C)).
info(     skip(C), n, n, y, n,  [], deref(C), integer(C)).
info(     read(A), n, n, y, n, [A], deref(A), true).
info(          nl, n, n, y, n, [], true, true).
info(      tab(N), n, n, y, n, [], deref(N), integer(N)).
info(      put(C), n, n, y, n, [], deref(C), integer(C)).
info(    print(A), n, n, y, n, [], deref(A), true).
info(    write(A), n, n, y, n, [], deref(A), true).
info(   writeq(A), n, n, y, n, [], deref(A), true).
info(write_canonical(A), n, n, y, n, [], deref(A), true).
info(  display(A), n, n, y, n, [], deref(A), true).
info( format(C,A), n, n, y, n, [], (deref(C),deref(A)), ground(C)).
info(portray_clause(C), n, n, y, n, [], deref(C), true).

% File I/O:
info(current_output(A), n, n, y, n, [A], deref(A), ground(A)).
info(      open(F,M,S), n, n, y, n, [S], (deref(F),deref(M),deref(S)),
	                                 ground(S)).
info(     set_input(A), n, n, y, n, [],  deref(A), true).
info(    set_output(A), n, n, y, n, [],  deref(A), true).

% Internal database:
info(recorda(K,T,R), n, n, y, n, [T,R], (deref(K),deref(T),deref(R)),ground(R)).
info(recordz(K,T,R), n, n, y, n, [T,R], (deref(K),deref(T),deref(R)),ground(R)).
info(recorded(K,T,R),n, n, y, n,[K,T,R],(deref(K),deref(T),deref(R)),ground(R)).
info(erase(R), n, n, y, n, [], deref(R), ground(R)).
info(current_key(N,T), n, n, y, n, [N,T], (deref(N),deref(T)),
    (atomic(N),nonvar(T))).
info(instance(R,T), n, n, y, n, [T], (deref(R),deref(T)), ground(R)).

% The following two predicates are used for the VLSI-BAM:

% For add, sub, mul, div, and all comparisons this is modified in conditions.pl
% to take possible floating point After modes into account.

% Modes for arithmetic predicates:
ar_m(A, B, C, Require, After) :-
	Require=(deref(A),deref(B),uninit_reg(C)),
	After=(integer(A),integer(B),integer(C),rderef(A),rderef(B),rderef(C)).
ar_m(A, C, Require, After) :-
	Require=(deref(A),uninit_reg(C)),
	After=(integer(A),integer(C),rderef(A),rderef(C)).

% Modes for arithmetic predicates that have both float and integer use:
% The 'integer' or 'float' types that are true after the predicate exits
% are added in expand(G,NG,VG) which is defined in conditions.pl and called
% in the_call in clause_code.pl.
% Note: the 'number' types are the best that are known without knowing whether
% integers or floats are used.
ar_mf(A, B, C, Require, After) :-
	Require=(deref(A),deref(B),uninit_reg(C)),
	After=(number(A),number(B),number(C),rderef(A),rderef(B),rderef(C)).
ar_mf(A, C, Require, After) :-
	Require=(deref(A),uninit_reg(C)),
	After=(number(A),number(C),rderef(A),rderef(C)).

% Always return float for the arguments and the result:
ar_ff(A, B, C, Require, After) :-
	Require=(deref(A),deref(B),uninit_reg(C)),
	After=(float(A),float(B),float(C),rderef(A),rderef(B),rderef(C)).

% Modes for relational predicates:
rel_m(A, B, Require, After) :-
	Require=(deref(A),deref(B)),
	After=(integer(A),integer(B),rderef(A),rderef(B)).

% Modes for relational predicates that have both float and integer use:
% The 'integer' or 'float' types that are true after the predicate exits
% are added in expand(G,NG,VG) which is defined in conditions.pl and called
% in the_call in clause_code.pl.
rel_mf(A, B, Require, After) :-
	Require=(deref(A),deref(B)),
	After=(number(A),number(B),rderef(A),rderef(B)).

% Variables in the list are all dereferenced:
d_m([A], deref(A)).
d_m([A|L], (deref(A),DL)) :- d_m(L, DL).

% Variables in the list are all recursively dereferenced:
rd_m([A], deref(A), rderef(A)).
rd_m([A|L], (deref(A),DL), (rderef(A),RDL)) :- rd_m(L, DL, RDL).

/*
% The same two predicates for a processor that doesn't have
% type-checking built into its arithmetic:
% (But: Must TRAP if not integer...) 
ar_m(A, B, C, Require, After) :-
	Require=(deref(A),deref(B),integer(A),integer(B),uninit_reg(C)),
	After=(integer(C),rderef(C)).
ar_m(A, C, Require, After) :-
	Require=(deref(A),integer(A),uninit_reg(C)),
	After=(integer(C),rderef(C)).

rel_m(A, B, Require, After) :-
	Require=(deref(A),integer(A),deref(B),integer(B)),
	After=true.
*/

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Control flow:

control( (_,_)).
control( (_;_)).
control((_->_)).
control( \+(_)).
control(not(_)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Branch operation utilities:
% Used in peephole optimization by dead code elimination and
% superfluous branch elimination.

% Succeeds for branches:
branch(Branch) :- branch(Branch, _, _).
branch(Branch, Lbls) :- branch(Branch, Lbls, []).

% Give the destinations of any branch:
branch(                    fail) --> [].
branch(                  return) --> [].
branch(               jump(Lbl)) --> [Lbl].
branch(       jump(_,_,_,_,Lbl)) --> [Lbl].
branch(               call(Lbl)) --> [Lbl].
#if !BAM_MODS
branch(         test(_,_,_,Lbl)) --> [Lbl].
#endif
branch(          equal(_,_,Lbl)) --> [Lbl].
branch(      unify(_,_,_,_,Lbl)) --> [Lbl].
branch(   unify_atomic(_,_,Lbl)) --> [Lbl].
branch(         choice(_,_,Lbl)) --> [Lbl].
#if BAM_MODS
branch(              hash(_,HL)) --> hash_switch_labels(HL).
branch(         switch(_,TL,OL)) --> hash_switch_labels(TL), [OL].
#else
branch(            hash(_,_,HL)) --> hash_switch_labels(HL).
branch(    switch(_,_,L1,L2,L3)) --> [L1,L2,L3].
#endif
#if BELLS_AND_WHISTLES
branch(switch(unify,_,_,_,_,L3)) --> [L3].
#endif

hash_switch_labels([]) --> [].
hash_switch_labels([_-L|PLs]) --> [L], hash_switch_labels(PLs).

% For basic block rearrangement in peephole:
% Duplicate a branch instruction with another destination.
% (later do it for switch also)
map_branch(            jump(L1), L1,             jump(L2), L2).
map_branch(    jump(T,X,Y,Z,L1), L1,     jump(T,X,Y,Z,L2), L2).
map_branch(            call(L1), L1,             call(L2), L2).
#if !BAM_MODS
map_branch(      test(A,B,C,L1), L1,       test(A,B,C,L2), L2).
#endif
map_branch(       equal(A,B,L1), L1,        equal(A,B,L2), L2).
map_branch(   unify(A,B,C,D,L1), L1,    unify(A,B,C,D,L2), L2).
map_branch(unify_atomic(A,B,L1), L1, unify_atomic(A,B,L2), L2).
map_branch(      choice(A,B,L1), L1,       choice(A,B,L2), L2).
#if BAM_MODS
map_branch(         hash(A,L1s), L1,          hash(A,L2s), L2) :-
	map_hash_switch_branch(L1s,L1,L2s,L2).
map_branch(     switch(A,L1s,B), L1,      switch(A,L2s,B), L2) :-
	map_hash_switch_branch(L1s,L1,L2s,L2).
map_branch(      switch(A,B,L1), L1,       switch(A,B,L2), L2).
#else
map_branch(       hash(A,B,L1s), L1,        hash(A,B,L2s), L2) :-
	map_hash_switch_branch(L1s,L1,L2s,L2).
map_branch(  switch(A,B,L1,C,D), L1,   switch(A,B,L2,C,D), L2).
map_branch(  switch(A,B,C,L1,D), L1,   switch(A,B,C,L2,D), L2).
map_branch(  switch(A,B,C,D,L1), L1,   switch(A,B,C,D,L2), L2).
#endif

map_hash_switch_branch([], _, [], _).
map_hash_switch_branch([T-L1|TL1s], L1, [T-L2|TL2s], L2) :-
	map_hash_switch_branch(TL1s, L1, TL2s, L2).
map_hash_switch_branch([TL|TL1s], L1, [TL|TL2s], L2) :-
	map_hash_switch_branch(TL1s, L1, TL2s, L2).

map_branches(            jump(L), [L],             jump(R), [R]).
map_branches(    jump(T,X,Y,Z,L), [L],     jump(T,X,Y,Z,R), [R]).
map_branches(            call(L), [L],             call(R), [R]).
#if !BAM_MODS
map_branches(      test(A,B,C,L), [L],       test(A,B,C,R), [R]).
#endif
map_branches(       equal(A,B,L), [L],        equal(A,B,R), [R]).
map_branches(   unify(A,B,C,D,L), [L],    unify(A,B,C,D,R), [R]).
map_branches(unify_atomic(A,B,L), [L], unify_atomic(A,B,R), [R]).
map_branches(      choice(A,B,L), [L],       choice(A,B,R), [R]).
#if BAM_MODS
map_branches(          hash(A,L), Ls,            hash(A,R), Rs) :-
	map_hash_branches(L,Ls,R,Rs).
map_branches(     switch(A,TL,M), Ls,       switch(A,TR,S), Rs) :-
	map_switch_branches(TL,Ls,M,TR,Rs,S).
#else
map_branches(        hash(A,B,L), Ls,          hash(A,B,R), Rs) :-
	map_hash_branches(L,Ls,R,Rs).
map_branches( switch(A,B,L,M,N), [L,M,N], switch(A,B,R,S,T), [R,S,T]).
#endif

map_hash_branches([], [], [], []).
map_hash_branches([V-L|VLs], [L|Ls], [V-R|VRs], [R|Rs]) :-
	map_hash_branches(VLs, Ls, VRs, Rs).

#if BAM_MODS
map_switch_branches([], [M], M, [], [S], S).
map_switch_branches([T-L|TLs], [L|Ls], M, [T-R|TRs], [R|Rs], S) :-
	map_switch_branches(TLs, Ls, M, TRs, Rs, S).
#endif

% Succeeds for pure branches:
% (i.e. simple branches with no call or choice point complexity)
pure_branch(Branch) :- pure_branch(Branch, _, _).
pure_branch(Branch, Lbls) :- pure_branch(Branch, Lbls, []).

pure_branch(               jump(Lbl)) --> [Lbl].
pure_branch(       jump(_,_,_,_,Lbl)) --> [Lbl].
pure_branch(          equal(_,_,Lbl)) --> [Lbl].
pure_branch(      unify(_,_,_,_,Lbl)) --> [Lbl].
#if BAM_MODS
pure_branch(         switch(_,TL,OL)) --> pure_branch_switch(TL), [OL].
#else
pure_branch(         test(_,_,_,Lbl)) --> [Lbl].
pure_branch(    switch(_,_,L1,L2,L3)) --> [L1,L2,L3].
#endif
#if BELLS_AND_WHISTLES
pure_branch(switch(unify,_,_,_,_,L3)) --> [L3].
#endif
pure_branch(   unify_atomic(_,_,Lbl)) --> [Lbl].

#if BAM_MODS
pure_branch_switch([]) --> [].
pure_branch_switch([T-L|TLs]) --> [L], pure_branch_switch(TLs).
#endif

% Branches that don't fall through to the next operation:
% (unless a label happens to be there)
distant_branch(fail).
distant_branch(return).
distant_branch(jump(_)).
#if BAM_MODS
distant_branch(switch(_,_,_)).
#else
distant_branch(switch(_,_,_,_,_)).
#endif

% An instruction that always succeeds and has a purely local effect:
% No choice point creation done.
local_instr(I) :- local_instr(I, _, _).

% Gives source operands (This list is currently NOT USED):
local_instr(    pragma(_)) --> [].
local_instr(     deref(A)) --> [A].
local_instr(   deref(A,_)) --> [A].
local_instr(     trail(A)) --> [A].
local_instr(    move(A,_)) --> [A].
local_instr(  push(A,B,_)) --> [A,B].
local_instr(  adda(A,B,_)) --> [A,B].
local_instr(       pad(_)) --> [r(h)].
local_instr(  allocate(_)) --> [].
local_instr(deallocate(_)) --> [].
local_instr(     f2i(A,_)) --> [A].
local_instr(     i2f(A,_)) --> [A].
local_instr( add(_,A,B,_)) --> [A,B].
local_instr( sub(_,A,B,_)) --> [A,B].
local_instr( mul(_,A,B,_)) --> [A,B].
local_instr( div(_,A,B,_)) --> [A,B].
local_instr( and(_,A,B,_)) --> [A,B].
local_instr(  or(_,A,B,_)) --> [A,B].
local_instr( xor(_,A,B,_)) --> [A,B].
local_instr( sll(_,A,B,_)) --> [A,B].
local_instr( sra(_,A,B,_)) --> [A,B].
local_instr(   not(_,A,_)) --> [A].
% User instructions: (for macro definitions)
local_instr(     ord(A,_)) --> [A].
local_instr(   val(_,A,_)) --> [A].
local_instr( trail_bda(A)) --> [A].
local_instr(queue_sda(A,B)) --> [A,B].
local_instr(          step) --> [].

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Tag database and utilities:

% The tag names and tests for the basic types are given here.
% Program transformation should be able to remove all of the overhead
% of using these predicates instead of using inline constants.

% Correspondence between tags, types, and tests:
% TG: Leave float check on next - we need to make sure this isn't called
% Or if it is, we want it to fail.  Removing it causes the compiler to
% generate testsets for floats.
#if FLOAT
tag_type_test(tflt,       float, X,       float(X)) :-
# if FLOAT_OPTION
	float.
# else
	true.
# endif
#endif
tag_type_test(tint,     integer, X,     integer(X)).
#if SPLIT_INTEGER
tag_type_test(tpos, nonnegative, X, nonnegative(X)).
tag_type_test(tneg,    negative, X,    negative(X)).
#endif
tag_type_test(tatm,        atom, X,        atom(X)).
tag_type_test(tstr,   structure, X,   structure(X)).
tag_type_test(tlst,        cons, X,        cons(X)).
tag_type_test(tvar,         var, X,         var(X)).

% The tag corresponding to a term's type:
#if FLOAT
term_tag(Term, tflt) :- float(Term).
#endif
#if SPLIT_INTEGER
term_tag(Term, tpos) :- nonnegative(Term).
term_tag(Term, tneg) :- negative(Term).
#else
term_tag(Term, tint) :- integer(Term).
#endif
term_tag(Term, tatm) :- atom(Term).
term_tag(Term, tstr) :- structure(Term).
term_tag(Term, tlst) :- cons(Term).

% Tags that are pointers:
pointer_tag(tstr).
pointer_tag(tlst).
pointer_tag(tvar).

% Independent of split_integer or float options.
tag_always(    integer, tint).
tag_always(nonnegative, tpos).
tag_always(   negative, tneg).
tag_always(      float, tflt).
tag_always(    integer(_), tint).
tag_always(nonnegative(_), tpos). % 4.10
tag_always(   negative(_), tneg). % 4.10
tag_always(      float(_), tflt).

% Utilities built with the above tag database:

tag(Tag) --> {tag(Tag)}.

tag(Tag) :- tag_type_test(Tag, _, _, _), !.

tag(Type, Tag) --> {tag_type_test(Tag, Type, _, _)}.
tag(Test, Tag) --> {tag_type_test(Tag, _, _, Test)}.

tag(Type, Tag) :- tag_type_test(Tag, Type, _, _).
tag(Test, Tag) :- tag_type_test(Tag, _, _, Test).

test_tag(Test, Tag) :- tag_type_test(Tag, _, _, Test).

test_tag(Test, X, Tag) :- tag_type_test(Tag, _, X, Test).

term_tag(Term, Tag) --> {term_tag(Term, Tag)}.

atomic_type(Type) :- tag_type_test(Tag, Type, _, _), \+pointer_tag(Tag), !.
atomic_type(number).
atomic_type(atomic).

% This is integer or atom:
denumerable_type(Type) :-
	tag_type_test(Tag, Type, _, _), \+pointer_tag(Tag), Tag\==float, !.

tag_type(Type) :- tag_type_test(_, Type, _, _).

type(Type) :- type_test(Type, _, _).

type_test(Type,        X, Test) :- tag_type_test(_, Type, X, Test), !.
type_test(denumerable, X, denumerable(X)).
type_test(number,      X, number(X)).
type_test(float,       X, float(X)).
type_test(atomic,      X, atomic(X)).
type_test(simple,      X, simple(X)).
type_test(compound,    X, compound(X)).

% Get the type of a term:
term_type(Term, Type) :- term_tag(Term, Tag), tag_type_test(Tag, Type, _, _).

% Get a test (with argument X) that checks for the term's type:
term_test(Term, X, Test) --> {term_test(Term, X, Test)}.
term_test(Term, X, Test) :- term_tag(Term, Tag), tag_type_test(Tag, _, X, Test).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% Arithmetic comparisons:

arith_test(Test) :- arith_test(Test, _).
arith_test(Test, Cond) :- arith_test(Test, _, _, Cond).
arith_test(Test, X, Y) :- arith_test(Test, X, Y, _).

% Signed arithmetic
arith_test(A=:=B, A, B, eq).
arith_test(A=\=B, A, B, ne).
arith_test(A<B,   A, B, lts).
arith_test(A=<B,  A, B, les).
arith_test(A>=B,  A, B, ges).
arith_test(A>B,   A, B, gts).

% To break the symmetry when finding testsets: 
special_cond(eq).
special_cond(lts).
special_cond(gts).

cond(X) :- cond(X, _).

% Conditions and their opposites:
cond( lts,  ges). /* Signed less than */
cond( les,  gts). /* Signed less than or equal */
cond( gts,  les). /* Signed greater than */
cond( ges,  lts). /* Signed greater than or equal */
cond(  eq,   ne). /* Equal */
cond(  ne,   eq). /* Not equal */

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
