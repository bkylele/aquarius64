% Checkpoint-B call/1 control test, not a linked complete library. Read the
% entire two shipped procedures, without editing/pruning their BAM. All other
% library entries are explicit fail-closed link sentinels: reaching one fails
% the test. Only call(true)'s path is asserted; indirect transfer is tested
% separately. Numeric atom encoding below is a test fixture, not chain tables.
:- use_module(library(process)).

meta_call_generate(Dir) :-
    setup_call_cleanup(
      process_create(path(gzip),['-dc','aquarius-1.0/src/library/preliminary/MIPS,ULTRIX/library.b.Z'],
                     [stdout(pipe(S)),process(P)]),
      read_library(S,Terms),close(S)),process_wait(P,exit(0)),
    shipped_procedure(Terms,call/1,Call),shipped_procedure(Terms,'$ call'/2,Dispatch),
    append(Call,Dispatch,Library),
    findall(Name,(sub_term(tatm^Atom,Library),fixture_atom(Atom,Name,_)),Names0),
    sort(Names0,Names),delete(Names,[],NonNil),Atoms=[[]|NonNil],
    fixture_encode(tatm^true,Atoms,True),
    Test=[procedure(test/0),allocate(1),move(tint^1000000,p(0)),
          label(l(test/0,1)),move(True,r(0)),call(call/1),
          sub(ti,p(0),tint^1,p(0)),jump(ti,ne,p(0),tint^0,l(test/0,1)),
          move(tint^1000000,r(0)),deallocate(1),return],
    fixture_encode(Library,Atoms,Encoded),append(Test,Encoded,Program),
    findall(L,(member(T,Program),bam_control:definition(T,L)),Defined),
    findall(L,(member(T,Program),bam_control:direct_reference(T,L),
               L\==fail,\+memberchk(L,Defined)),References),sort(References,Externals),
    atomic_list_concat([Dir,'/meta_call.ll'],Path),translate(Program,Externals,Path),
    atomic_list_concat([Dir,'/meta_call.stubs.ll'],Stubs),
    setup_call_cleanup(open(Stubs,write,Out),with_output_to(Out,link_sentinels(Externals)),close(Out)),
    atomic_list_concat([Dir,'/meta_call.expected'],Expected),
    setup_call_cleanup(open(Expected,write,E),format(E,'0 1000000~n',[]),close(E)).
read_library(S,Ts) :-
    read_term(S,T,[character_escapes(false)]),
    (T==end_of_file -> Ts=[] ; Ts=[T|Rest],read_library(S,Rest)).
shipped_procedure(Terms,Name,[procedure(Name)|Body]) :-
    append(_,[procedure(Name)|Tail],Terms),!,procedure_body(Tail,Body).
procedure_body([],[]).
procedure_body([procedure(_)|_],[]) :- !.
procedure_body([T|Ts],[T|Rest]) :- procedure_body(Ts,Rest).
fixture_atom(Name/Arity,Name,Arity) :- integer(Arity),!.
fixture_atom(Name,Name,0).
fixture_encode(tatm^Atom,Atoms,Encoded) :- !,
    fixture_atom(Atom,Name,Arity),nth0(Ordinal,Atoms,Name),
    parameter('AQ_SYMBOL_ARITY_BITS',A),parameter('AQ_ATOMIC_TAG_BITS',T),parameter('AQ_TATM',Tag),
    Encoded is (((Ordinal<<A) \/ Arity)<<T) \/ Tag.
fixture_encode(T,_,T) :- atomic(T),!.
fixture_encode(T,Atoms,U) :- T=..[F|Args],maplist(fixture_encode_arg(Atoms),Args,Us),U=..[F|Us].
fixture_encode_arg(Atoms,T,U) :- fixture_encode(T,Atoms,U).
link_sentinels(Entries) :-
    parameter('AQ_ATOMIC_TAG_BITS',B),Align is 1<<B,
    word_type(W),format('declare i32 @aq_runtime_service(ptr, ~w, i32)~n',[W]),
    forall(member(E,Entries),(entry_symbol(E,S),
      format('define tailcc void @~w(ptr %regs) align ~d {~n  %rc = call i32 @aq_runtime_service(ptr %regs, ~w 2, i32 5)~n  ret void~n}~n',[S,Align,W]))).
