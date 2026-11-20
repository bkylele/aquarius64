% Program-mode chain (atom and procedure symbol table) operations.
% Adapted from aquarius-1.0/src/back_end/sources/Prolog/i3_to_i4.cpp:
% symbol_table/4, symbol_table_1/4, symbol_table_2/3, hash_name/4,
% symbol_to_ordinals/5, declare_compiled/3, declare_foreign/4,
% is_initializer/1 and declare_initializer/3, and the procedure/1 and
% simple_procedure/1 clauses of i3_to_i4/3 (first procedure, initializers).
% Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
% The chain is AC+ST+IL exactly as top.cpp reads it: ST keeps its open
% bucket lists and arity trees, so lookups insert missing entries at the
% same positions as the original back end. Hidden DCG accumulators are
% replaced by explicit Chain0/Chain arguments.
:- module(bam_chain, [symbol_table/4, hash_name/4, symbol_ordinals/5,
                      encode_program/4, declare_procedures/4,
                      declare_foreign/4, chain_procedures/2,
                      library_chain/2, write_chain/2]).
:- use_module(config).

symbol_table(Atom, Arity, Entry, ST) :-
    atom_codes(Atom, Chars),
    parameter('AQ_NAME_HASH_TABLE_SIZE', Size), Mask is Size-1,
    hash_name(Chars, Mask, 0, I),
    Hi is (I >> 5)+1,
    Lo is (I /\ 31)+1,
    functor(ST, tree_32, 32),
    arg(Hi, ST, SubTable),
    functor(SubTable, tree_32, 32),
    arg(Lo, SubTable, Bucket),
    symbol_table_1(Bucket, Atom, Arity, Entry).

symbol_table_1([Atom-[Entry|_]|_], Atom, 0, Entry) :- !.
symbol_table_1([Atom-_|_], Atom, 0, _) :- !, fail.
symbol_table_1([Atom-[_|Functors]|_], Atom, Arity, Entry) :- !,
    symbol_table_2(Functors, Arity, Entry).
symbol_table_1([_|Rest], Atom, Arity, Entry) :-
    symbol_table_1(Rest, Atom, Arity, Entry).

symbol_table_2(tree_2(Arity-Entry,_,_), Arity, Entry) :- !.
symbol_table_2(tree_2(Arity-_,_,_), Arity, _) :- !, fail.
symbol_table_2(tree_2(Arity1-_,Left,_), Arity, Entry) :-
    Arity < Arity1, !,
    symbol_table_2(Left, Arity, Entry).
symbol_table_2(tree_2(_,_,Right), Arity, Entry) :-
    symbol_table_2(Right, Arity, Entry).

hash_name([], _, I, I).
hash_name([C|Cs], N, I0, I) :-
    I1 is ((I0 << 3)+I0+C) /\ N,
    hash_name(Cs, N, I1, I).

% symbol_to_ordinals/5: functor symbols share their atom's ordinal; a new
% atom takes the next ordinal AC.
symbol_ordinals(Atom/Arity, AtomOrdinal, Arity, AC0+ST+IL, AC+ST+IL) :- !,
    symbol_table(Atom, Arity, (AtomOrdinal, _), ST),
    ( var(AtomOrdinal) ->
        symbol_table(Atom, 0, (AtomOrdinal, _), ST),
        ( var(AtomOrdinal) -> AtomOrdinal = AC0, AC is AC0+1 ; AC = AC0 )
    ; AC = AC0
    ).
symbol_ordinals(Atom, AtomOrdinal, 0, AC0+ST+IL, AC+ST+IL) :-
    symbol_table(Atom, 0, (AtomOrdinal, _), ST),
    ( var(AtomOrdinal) -> AtomOrdinal = AC0, AC is AC0+1 ; AC = AC0 ).

% Encode every tatm^Symbol operand as the output.cpp/tags.h atom word.
encode_program(Terms, Encoded, Chain0, Chain) :-
    foldl(encode_term, Terms, Encoded, Chain0, Chain).
encode_term(tatm^Symbol, Word, Chain0, Chain) :- !,
    symbol_ordinals(Symbol, Ordinal, Arity, Chain0, Chain),
    parameter('AQ_SYMBOL_ARITY_BITS',A), parameter('AQ_ATOMIC_TAG_BITS',T),
    parameter('AQ_TATM',Tag), Word is (((Ordinal<<A) \/ Arity)<<T) \/ Tag.
encode_term(T, T, Chain, Chain) :- atomic(T), !.
encode_term(T, U, Chain0, Chain) :-
    T =.. [F|Args], foldl(encode_term, Args, Us, Chain0, Chain), U =.. [F|Us].

declare_compiled(Atom/Arity, AC0+ST+IL, AC+ST+IL) :- !,
    symbol_table(Atom, Arity, (AtomOrdinal, compiled), ST),
    ( var(AtomOrdinal) ->
        ( Arity =:= 0 ->
            AtomOrdinal = AC0, AC is AC0+1
        ; symbol_table(Atom, 0, (AtomOrdinal, _), ST),
          ( var(AtomOrdinal) -> AtomOrdinal = AC0, AC is AC0+1 ; AC = AC0 )
        )
    ; AC = AC0
    ).
declare_compiled(_, Chain, Chain).

declare_foreign(Atom/Arity, Routine, AC0+ST+IL, AC+ST+IL) :-
    symbol_table(Atom, Arity, (AtomOrdinal, (foreign, Routine)), ST),
    ( var(AtomOrdinal) ->
        ( Arity =:= 0 ->
            AtomOrdinal = AC0, AC is AC0+1
        ; symbol_table(Atom, 0, (AtomOrdinal, _), ST),
          ( var(AtomOrdinal) -> AtomOrdinal = AC0, AC is AC0+1 ; AC = AC0 )
        )
    ; AC = AC0
    ).

is_initializer(Symbol/_) :-
    atom(Symbol), atom_concat('$ init_', _, Symbol).

% i3_to_i4/3 procedure clauses: remember the first procedure, append
% initializers to the open IL, declare every procedure compiled.
declare_procedures(Terms, First, Chain0, Chain) :-
    foldl(declare_procedure(First), Terms, Chain0, Chain).
declare_procedure(First, Term, Chain0, Chain) :-
    ( (Term = procedure(P) ; Term = simple_procedure(P)) ->
        ( var(First) -> First = P ; true ),
        Chain0 = _+_+IL,
        ( is_initializer(P) -> memberchk(P, IL) ; true ),
        declare_compiled(P, Chain0, Chain)
    ; Chain = Chain0 ).

% Every procedure the chain requires an address for: compiled entries need a
% defined BAM label, foreign entries a native routine.
chain_procedures(_+ST+_, Procedures) :-
    findall(P-Type,
      ( between(1,32,I), arg(I,ST,Row), nonvar(Row),
        between(1,32,J), arg(J,Row,Bucket), nonvar(Bucket),
        bucket_member(Atom-[(_,Type0)|Functors], Bucket),
        ( nonvar(Type0), P = Atom/0, Type = Type0
        ; functor_member(Functors, Arity, Type), P = Atom/Arity ) ),
      Procedures).
bucket_member(X,[Y|_]) :- X = Y.
bucket_member(X,[_|Ys]) :- nonvar(Ys), bucket_member(X,Ys).
functor_member(T,_,_) :- var(T), !, fail.
functor_member(tree_2(A-(_,Ty),L,R), Arity, Type) :-
    ( nonvar(Ty), Arity = A, Type = Ty
    ; functor_member(L, Arity, Type)
    ; functor_member(R, Arity, Type) ).

% Library mode (top.cpp back_end/4 with -library and an empty chain,
% input_chain/1's end_of_file case; i3_to_i4.cpp): start with [] as ordinal
% 0, then process every item in input order. Procedures are declared
% compiled (initializers appended to IL), declare_foreign/2 directives
% declare foreign routines, and every tatm^Symbol operand receives the next
% ordinal when first seen. Intermediate-code sections are included: their
% atoms were numbered by the same pass.
library_chain(Terms, Chain) :-
    functor(ST, tree_32, 32), symbol_table([], 0, (0, _), ST),
    foldl(library_item, Terms, 1+ST+_, Chain).
library_item((:- declare_foreign(P, R)), C0, C) :- !, declare_foreign(P, R, C0, C).
library_item((:- _), C, C) :- !.
library_item(Term, C0, C) :-
    ( (Term = procedure(P) ; Term = simple_procedure(P)) ->
        C0 = _+_+IL,
        ( is_initializer(P) -> memberchk(P, IL) ; true ),
        declare_compiled(P, C0, C)
    ; foldl(atom_operand, [Term], C0, C) ).
atom_operand(tatm^S, C0, C) :- !, symbol_ordinals(S, _, _, C0, C).
atom_operand(T, C, C) :- \+ compound(T), !.
atom_operand(T, C0, C) :- T =.. [_|As], foldl(atom_operand, As, C0, C).

% top.cpp output_chain/1: chain_ac/1, chain_st/3 per bucket, chain_il/1.
write_chain(Path, AC+ST+IL) :-
    setup_call_cleanup(open(Path, write, S), write_chain_(S, AC+ST+IL), close(S)).
write_chain_(S, AC+ST+IL) :-
    format(S, '~q.~n', [chain_ac(AC)]),
    forall(( between(1, 32, I), arg(I, ST, Row), nonvar(Row),
             between(1, 32, J), arg(J, Row, Bucket), nonvar(Bucket) ),
           ( copy_term(Bucket, B), numbervars(B, 0, _),
             write_term(S, chain_st(I, J, B), [quoted(true), numbervars(true), character_escapes(false)]),
             format(S, '.~n', []) )),
    copy_term(IL, L), numbervars(L, 0, _),
    write_term(S, chain_il(L), [quoted(true), numbervars(true), character_escapes(false)]), format(S, '.~n', []).
