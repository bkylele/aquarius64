% Stage-1 whole-program linking against the shipped MIPS library BAM.
% Plays the role of apc's back-end steps: library code is mapped once, a
% program is mapped against library.x in program mode (top.cpp back_end/4,
% i3_to_i4.cpp procedure declarations, output.cpp encode_chain/2).
% The library module contains every procedure the chain names: library.b,
% the pure-BAM hand-written files, and runtime/bam replacements for the MIPS
% intermediate-code routines. Nothing is pruned or stubbed.
:- module(bam_link, [library_module/1, library_module/2, program_module/4,
                     program_module/5, read_hand_written/2, build_library/1]).
:- use_module(library).
:- use_module(chain).
:- use_module(tables).
:- use_module(llvm).
:- use_module(control, [entry_symbol/2]).
:- use_module(config).

% A library directory holds library.b (or the shipped compressed
% library.b.Z), its chain file library.x, and the hand-written runtime .b
% files: the shipped MIPS directory, or one made by build_library/1.
shipped('aquarius-1.0/src/library/preliminary/MIPS,ULTRIX').
lib_file(Dir, Name, Path) :- atomic_list_concat([Dir,'/',Name], Path).
library_bam(Dir, Path) :-
    ( lib_file(Dir, 'library.b', Path), exists_file(Path) -> true
    ; lib_file(Dir, 'library.b.Z', Path) ).
read_library_chain(Dir, Chain) :- lib_file(Dir, 'library.x', P), read_chain(P, Chain).

% Pure-BAM hand-written runtime files (decision 3), and the runtime's own.
hand_written(['comparison.b','databases.b','terms.b','repeat.b','control.b']).
% library/sources/misc/Makefile.m4 include_as/1 order (library mode input).
assembly_files(['choice_points.b','comparison.b','control.b','copy.b','databases.b',
                'foreign.b','foreigns.b','garbage_collect.b','input_output.b',
                'repeat.b','terms.b']).
runtime_bam(['runtime/bam/copy.b','runtime/bam/support.b']).

% Keep only :- bam_input. sections; :- intermediate_input. sections are MIPS
% code replaced by runtime/bam and runtime/natives.c. Files without a
% directive are BAM.
read_hand_written(Path, Terms) :-
    read_bam(Path, All), sections(All, bam, Terms).
sections([], _, []).
sections([(:- bam_input)|Ts], _, Out) :- !, sections(Ts, bam, Out).
sections([(:- intermediate_input)|Ts], _, Out) :- !, sections(Ts, mips, Out).
sections([T|Ts], bam, [T|Out]) :- !, sections(Ts, bam, Out).
sections([_|Ts], mips, Out) :- sections(Ts, mips, Out).

library_terms(D, Terms) :-
    library_bam(D, L), read_bam(L, Library),
    hand_written(Hs), findall(T, (member(H,Hs), lib_file(D,H,P),
                                  read_hand_written(P,Ts), member(T,Ts)), Hand),
    runtime_bam(Rs), findall(T, (member(R,Rs), read_hand_written(R,Ts), member(T,Ts)), Runtime),
    append([Library,Hand,Runtime], Terms).

defined_labels(Terms, Labels) :-
    findall(L, (member(T,Terms), bam_control:definition(T,L)), Ls), sort(Ls, Labels).

% Library module: atoms must already be in library.x (the library is mapped
% before any program); every compiled chain entry must be defined here.
% Also writes library.labels next to the module: the defined entry labels,
% so programs link without rereading the library.
library_module(Path) :- shipped(D), library_module(D, Path).
library_module(D, Path) :-
    library_terms(D, Terms), read_library_chain(D, Chain0),
    encode_program(Terms, Encoded, Chain0, Chain),
    Chain0 = AC0+_+_, Chain = AC+_+_,
    ( AC =:= AC0 -> true ; throw(error(library_atoms_outside_chain(AC0,AC),_)) ),
    defined_labels(Terms, Defined),
    chain_procedures(Chain, Procedures),
    findall(P, (member(P-compiled,Procedures), \+ ord_memberchk(P,Defined)), Missing),
    ( Missing == [] -> true ; throw(error(undefined_chain_procedures(Missing),_)) ),
    translate(Encoded, [], Path),
    file_name_extension(Base, _, Path), file_name_extension(Base, labels, LabelsPath),
    setup_call_cleanup(open(LabelsPath, write, S),
        forall(member(L, Defined),
               (write_term(S, L, [quoted(true), character_escapes(false)]), format(S, '.~n', []))),
        close(S)).
library_labels(D, Labels) :-
    lib_file(D, 'library.labels', P),
    ( exists_file(P) -> read_bam(P, Labels0), sort(Labels0, Labels)
    ; library_terms(D, Terms), defined_labels(Terms, Labels) ).

% Library mode for a regenerated library: Dir holds library.b and the
% hand-written .b files; write library.x (top.cpp output_chain/1).
build_library(Dir) :-
    library_bam(Dir, L), read_bam(L, Library),
    assembly_files(Fs),
    findall(T, (member(F,Fs), lib_file(Dir,F,P), read_bam(P,Ts), member(T,Ts)), Hand),
    append(Library, Hand, Terms), library_chain(Terms, Chain),
    lib_file(Dir, 'library.x', X), write_chain(X, Chain).

% Program module: the program's BAM, its initializer and the system tables.
% Calls into the library are external entries, checked against the library.
program_module(Program, CodePath, TablesPath, Info) :-
    shipped(D), program_module(D, Program, CodePath, TablesPath, Info).
program_module(D, Program, CodePath, TablesPath, Info) :-
    library_labels(D, LibraryLabels),
    read_library_chain(D, Chain0),
    declare_procedures(Program, First, Chain0, Chain1),
    ( var(First) -> throw(error(program_without_procedures,_)) ; true ),
    encode_program(Program, Encoded, Chain1, Chain2),
    encode_chain(Chain2, First, Initializer, Tables),
    append(Encoded, Initializer, Code),
    defined_labels(Code, Local),
    findall(L, (member(T,Code), bam_control:direct_reference(T,L), L \== fail,
                \+ ord_memberchk(L,Local)), Refs0),
    sort(Refs0, Externals),
    findall(L, (member(L,Externals), \+ ord_memberchk(L,LibraryLabels)), Unknown),
    ( Unknown == [] -> true ; throw(error(undefined_program_references(Unknown),_)) ),
    chain_procedures(Chain2, Procedures),
    findall(P, (member(P-compiled,Procedures), \+ ord_memberchk(P,Local),
                \+ ord_memberchk(P,LibraryLabels)), Missing),
    ( Missing == [] -> true ; throw(error(undefined_chain_procedures(Missing),_)) ),
    translate(Code, Externals, CodePath),
    setup_call_cleanup(open(TablesPath, write, S),
      ( format(S,'; Aquarius system tables (output.cpp encode_chain)~n',[]),
        emit_tables(Tables, S),
        entry_symbol(initialize, Entry), word_type(W),
        format(S,'declare tailcc void @~w(ptr)~n',[Entry]),
        format(S,'@aq_program_entry = constant ~w ptrtoint (ptr @~w to ~w)~n',[W,Entry,W]) ),
      close(S)),
    Chain2 = AC+_+_, Info = atoms(AC).
