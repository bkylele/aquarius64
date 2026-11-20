% Program-mode system tables and initializer, emitted as LLVM IR globals.
% Adapted from aquarius-1.0/src/back_end/sources/Prolog/output.cpp:
% encode_chain/2, output_initialize/2 and output_initializer_calls/1 (MIPS),
% encode_name_hash_table/2, encode_bucket/3 and /4, encode_initial_atom_table/1,
% encode_initial_system_heap/2, encode_functors/4, encode_atom/5,
% encode_functor/5, encode_initial_firm_heap/1 (the !C_STRINGS word form)
% and encode_offboard_registers/0.
% Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
% The original printed assembler directives as a side effect while building
% the Names list. Here the same traversal records each word in order, and
% words become LLVM constants instead of MIPS .word directives: integers and
% atoms use the representation parameters, labels become addresses within
% the table images, procedures become entry-function addresses.
:- module(bam_tables, [encode_chain/4, emit_tables/2]).
:- use_module(config).
:- use_module(control, [entry_symbol/2]).
:- use_module(library(assoc)).
:- dynamic table_word/2, current_table/1.

% Initializer is the BAM of the MIPS output_initialize/2: allocate(0), call
% each initializer, deallocate(0), jump to the program's first procedure.
encode_chain(AC+ST+IL, FirstProcedure, Initializer, Tables) :-
    retractall(table_word(_,_)), retractall(current_table(_)),
    initializers(IL, Procedures),
    findall(call(P), member(P, Procedures), Calls),
    append([[procedure(initialize), allocate(0)], Calls,
            [deallocate(0), jump(FirstProcedure)]], Initializer),
    encode_name_hash_table(ST, Buckets),
    encode_initial_atom_table(AC),
    encode_initial_system_heap(Buckets, Names),
    encode_initial_firm_heap(Names),
    encode_offboard_registers,
    findall(T-Ws, (member(T,[name_hash_table,initial_atom_table,
                             initial_system_heap,initial_firm_heap,
                             offboard_registers]),
                   findall(W, table_word(T,W), Ws)), Tables).
initializers(IL, []) :- var(IL), !.
initializers([], []).
initializers([P|IL], [P|Ps]) :- initializers(IL, Ps).

table(T) :- retractall(current_table(_)), assertz(current_table(T)).
word(W) :- current_table(T), assertz(table_word(T,W)).
output_word_integer(N) :- word(int(N)).
output_word_atom(Ordinal) :- word(atom(Ordinal)).
output_global_label(L) :- word(def(L)).

encode_name_hash_table(ST, Buckets) :-
    table(name_hash_table),
    functor(ST, tree_32, 32),
    encode_name_hash_table(0, ST, Buckets, []).
encode_name_hash_table(32, _) --> !.
encode_name_hash_table(I0, ST) -->
    { I is I0+1, arg(I, ST, SubTable), functor(SubTable, tree_32, 32) },
    encode_name_hash_table_1(0, SubTable),
    encode_name_hash_table(I, ST).
encode_name_hash_table_1(32, _) --> !.
encode_name_hash_table_1(I0, SubTable) -->
    { I is I0+1, arg(I, SubTable, Bucket) },
    encode_bucket(Bucket),
    encode_name_hash_table_1(I, SubTable).
encode_bucket(Bucket) -->
    { var(Bucket), !, output_word_integer(0) },
    [0].
encode_bucket(Bucket) -->
    { Bucket = [_-[(AtomOrdinal,_)|_]|_], word(ref(atom_block(AtomOrdinal))) },
    [Bucket].

encode_initial_atom_table(AC) :-
    table(initial_atom_table),
    forall(between(1, AC, I), (O is I-1, word(ref(atom_block(O))))).

encode_initial_system_heap(Buckets, Names) :-
    table(initial_system_heap),
    encode_initial_system_heap(Buckets, Names, []).
encode_initial_system_heap([]) --> { true }.
encode_initial_system_heap([0|Buckets]) --> !,
    encode_initial_system_heap(Buckets).
encode_initial_system_heap([Bucket|Buckets]) -->
    encode_bucket(Bucket, _),
    encode_initial_system_heap(Buckets).

encode_bucket([Atom-[(AtomOrdinal,ProcedureType)]], AtomOrdinal) --> !,
    [AtomOrdinal-Atom],
    { encode_atom(AtomOrdinal, Atom, ProcedureType, _, _) }.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)|Functors]], AtomOrdinal) --> !,
    [AtomOrdinal-Atom],
    { encode_functors(Functors, Atom, _, FirstFunctorArity),
      encode_atom(AtomOrdinal, Atom, ProcedureType, _, FirstFunctorArity) }.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)]|Bucket], AtomOrdinal) --> !,
    [AtomOrdinal-Atom],
    encode_bucket(Bucket, NextAtomOrdinal),
    { encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal, _) }.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)|Functors]|Bucket], AtomOrdinal) -->
    [AtomOrdinal-Atom],
    encode_bucket(Bucket, NextAtomOrdinal),
    { encode_functors(Functors, Atom, _, FirstFunctorArity),
      encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal,
                  FirstFunctorArity) }.

encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),0,0), Atom,
                NextFunctorArity, Arity) :- !,
    encode_functor(AtomOrdinal, Arity, ProcedureType, Atom, NextFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),0,Right), Atom,
                NextFunctorArity, Arity) :- !,
    encode_functors(Right, Atom, NextFunctorArity, RightFirstFunctorArity),
    encode_functor(AtomOrdinal, Arity, ProcedureType, Atom, RightFirstFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),Left,0), Atom,
                NextFunctorArity, LeftFirstFunctorArity) :- !,
    encode_functor(AtomOrdinal, Arity, ProcedureType, Atom, NextFunctorArity),
    encode_functors(Left, Atom, Arity, LeftFirstFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),Left,Right), Atom,
                NextFunctorArity, LeftFirstFunctorArity) :-
    encode_functors(Right, Atom, NextFunctorArity, RightFirstFunctorArity),
    encode_functor(AtomOrdinal, Arity, ProcedureType, Atom, RightFirstFunctorArity),
    encode_functors(Left, Atom, Arity, LeftFirstFunctorArity).

encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal, FirstFunctorArity) :-
    output_global_label(atom_block(AtomOrdinal)),
    output_word_atom(AtomOrdinal),
    ( Atom \== '' ->
        parameter('AQ_TLST', TLST), word(ref(name(AtomOrdinal), TLST))
    ; output_word_atom(0)
    ),
    ( nonvar(ProcedureType) -> word(ref(databases_block(AtomOrdinal, 0)))
    ; output_word_integer(0)
    ),
    output_word_integer(0),
    ( nonvar(NextAtomOrdinal) -> word(ref(atom_block(NextAtomOrdinal)))
    ; output_word_integer(0)
    ),
    ( nonvar(FirstFunctorArity) ->
        word(ref(functor_block(AtomOrdinal, FirstFunctorArity)))
    ; output_word_integer(0)
    ),
    ( nonvar(ProcedureType) ->
        output_global_label(databases_block(AtomOrdinal, 0)),
        databases_block(ProcedureType, Atom/0)
    ; true
    ).

encode_functor(AtomOrdinal, Arity, ProcedureType, Atom, NextFunctorArity) :-
    output_global_label(functor_block(AtomOrdinal, Arity)),
    output_word_integer(Arity),
    ( nonvar(ProcedureType) -> word(ref(databases_block(AtomOrdinal, Arity)))
    ; output_word_integer(0)
    ),
    ( nonvar(NextFunctorArity) ->
        word(ref(functor_block(AtomOrdinal, NextFunctorArity)))
    ; output_word_integer(0)
    ),
    ( nonvar(ProcedureType) ->
        output_global_label(databases_block(AtomOrdinal, Arity)),
        databases_block(ProcedureType, Atom/Arity)
    ; true
    ).

databases_block(compiled, Procedure) :- !,
    parameter('AQ_CODE_STATUS_COMPILED', Status),
    output_word_integer(Status), word(procedure(Procedure)), output_word_integer(0).
databases_block((foreign, Routine), _) :-
    parameter('AQ_CODE_STATUS_FOREIGN', Status),
    output_word_integer(Status), word(foreign(Routine)), output_word_integer(0).

% !C_STRINGS (SUNOS | MIPS) form: each name is a list of character codes.
encode_initial_firm_heap(Names) :-
    table(initial_firm_heap),
    encode_initial_firm_heap_1(Names).
encode_initial_firm_heap_1([]).
encode_initial_firm_heap_1([_-''|Names]) :- !,
    encode_initial_firm_heap_1(Names).
encode_initial_firm_heap_1([AtomOrdinal-Atom|Names]) :-
    atom_codes(Atom, Name),
    output_global_label(name(AtomOrdinal)),
    encode_name(Name, AtomOrdinal, 1),
    encode_initial_firm_heap_1(Names).
encode_name([C], _, _) :- !,
    output_word_integer(C),
    output_word_atom(0).
encode_name([C|Cs], AtomOrdinal, I) :-
    output_word_integer(C),
    parameter('AQ_TLST', TLST), word(ref(tail(AtomOrdinal, I), TLST)),
    output_global_label(tail(AtomOrdinal, I)),
    I1 is I+1,
    encode_name(Cs, AtomOrdinal, I1).

% Twenty system registers hold integer zero; the rest of the area is zeroed.
encode_offboard_registers :-
    table(offboard_registers),
    forall(between(1, 20, _), output_word_integer(0)),
    parameter('AQ_OFFBOARD_SIZE', Size), Skip is Size-20,
    forall(between(1, Skip, _), word(raw(0))).

% LLVM output. Images are word arrays; labels resolve to byte offsets within
% their image. Name hash and offboard registers are mutable in place (the
% manager uses them directly); initial images are copied by aq_manager_start.
emit_tables(Tables, Stream) :-
    findall(L-(T:Offset), (member(T-Ws,Tables), label_offsets(Ws,0,T,L,Offset)), Ls),
    list_to_assoc(Ls, Labels),
    word_type(W), word_bytes(Bytes),
    findall(S, (member(_-Ws,Tables), member(procedure(P),Ws), entry_symbol(P,S)), Ss0),
    sort(Ss0, Ss),
    forall(member(S,Ss), format(Stream,'declare tailcc void @~w(ptr)~n',[S])),
    findall(R, (member(_-Ws,Tables), member(foreign(R),Ws)), Rs0), sort(Rs0, Rs),
    forall(member(R,Rs), format(Stream,'declare void @aq_foreign_~w()~n',[R])),
    forall(member(T-Ws,Tables),
      ( exclude(is_def,Ws,Words), length(Words,N),
        ( memberchk(T,[name_hash_table,offboard_registers]) -> Kind=global ; Kind=constant ),
        format(Stream,'@aq_~w = ~w [~d x ~w] [',[T,Kind,N,W]),
        emit_words(Words, Labels, Stream, W, Bytes),
        format(Stream,'], align ~d~n',[Bytes]),
        format(Stream,'@aq_~w_count = constant ~w ~d~n',[T,W,N]) )).
is_def(def(_)).
label_offsets([def(L)|_], I, _, L, I).
label_offsets([def(_)|Ws], I, T, L, O) :- !, label_offsets(Ws, I, T, L, O).
label_offsets([_|Ws], I0, T, L, O) :- I is I0+1, label_offsets(Ws, I, T, L, O).
emit_words([], _, _, _, _).
emit_words([X|Xs], Labels, S, W, Bytes) :-
    constant(X, Labels, W, Bytes, C), format(S,'~w ~w',[W,C]),
    ( Xs == [] -> true ; format(S,', ',[]) ),
    emit_words(Xs, Labels, S, W, Bytes).
constant(int(N), _, _, _, V) :-
    parameter('AQ_ATOMIC_TAG_BITS',Bits), parameter('AQ_TINT',Tag),
    parameter('AQ_WORD_BITS',Width), V is ((N<<Bits) \/ Tag) /\ ((1<<Width)-1).
constant(atom(O), _, _, _, V) :-
    parameter('AQ_SYMBOL_ARITY_BITS',A), parameter('AQ_ATOMIC_TAG_BITS',T),
    parameter('AQ_TATM',Tag), V is ((O<<A)<<T) \/ Tag.
constant(raw(N), _, _, _, N).
constant(ref(L), Labels, W, Bytes, C) :- constant(ref(L,0), Labels, W, Bytes, C).
constant(ref(L,Tag), Labels, W, Bytes, C) :-
    ( get_assoc(L, Labels, T:Index) -> true ; throw(error(undefined_table_label(L),_)) ),
    Offset is Index*Bytes+Tag,
    format(atom(C),'ptrtoint (ptr getelementptr (i8, ptr @aq_~w, ~w ~d) to ~w)',
           [T,W,Offset,W]).
constant(procedure(P), _, W, _, C) :-
    entry_symbol(P,S), format(atom(C),'ptrtoint (ptr @~w to ~w)',[S,W]).
constant(foreign(R), _, W, _, C) :-
    format(atom(C),'ptrtoint (ptr @aq_foreign_~w to ~w)',[R,W]).
