% Shipped-BAM linking, stage 1 only. Original artifacts are never modified.
% Chain reader adapted from back_end/sources/Prolog/top.cpp input_chain/1,3.
% Keep the original open bucket lists and arity trees: they are not ground.
:- module(bam_library, [read_bam/2, read_chain/2, chain_atom/3,
                        library_closure/4, encode_atoms/3]).
:- use_module(library(process)).
:- use_module(library(assoc)).
:- use_module(library(error)).
:- use_module(control).
:- use_module(config).

read_bam(Path, Terms) :-
    ( sub_atom(Path,_,2,0,'.Z') ->
      setup_call_cleanup(process_create(path(gzip),['-dc',Path],
                         [stdout(pipe(S)),process(P)]),read_terms(S,Terms),close(S)),
      process_wait(P,exit(0))
    ; setup_call_cleanup(open(Path,read,S),read_terms(S,Terms),close(S)) ).
read_terms(S,Terms) :-
    read_term(S,T,[character_escapes(false)]),
    (T==end_of_file -> Terms=[] ; Terms=[T|Ts],read_terms(S,Ts)).

read_chain(Path, AC+ST+IL) :-
    % Quintus wrote operator atoms as bare left operands of '-'. SWI's
    % prefix +, - and backslash otherwise read these as unary expressions.
    % A private reader module avoids changing the compiler's operator table.
    forall(member(Code,[43,45,92]),
      (atom_codes(Op,[Code]),bam_chain_syntax:op(0,fy,Op))),
    setup_call_cleanup(open(Path,read,S),
      (read_term(S,chain_ac(AC),[]),functor(ST,tree_32,32),
       chain_term(S,Line),input_chain(Line,S,ST,IL)),close(S)).
chain_term(S,T) :- read_term(S,T,[character_escapes(false),module(bam_chain_syntax)]).
input_chain(chain_st(I,J,STE),S,ST,IL) :-
    arg(I,ST,STI),functor(STI,tree_32,32),arg(J,STI,STE),
    chain_term(S,Line),input_chain(Line,S,ST,IL).
input_chain(chain_il(IL),_,_,IL).

chain_atom(_+ST+_,Name,Ordinal) :-
    between(1,32,I),arg(I,ST,Row),nonvar(Row),
    between(1,32,J),arg(J,Row,Bucket),nonvar(Bucket),
    bucket_member(Name-[(Ordinal,_)|_],Bucket).
bucket_member(X,[Y|_]) :- X=Y.
bucket_member(X,[_|Ys]) :- nonvar(Ys),bucket_member(X,Ys).

% Whole-procedure closure: retain every branch, including errors. Unknown
% references are returned explicitly, never replaced by success/error stubs.
library_closure(Terms, Roots, Selected, Missing) :-
    must_be(ground,Terms),must_be(ground,Roots),
    procedures(Terms,Pairs),
    findall(L-P,(member(P-Code,Pairs),member(T,Code),bam_control:definition(T,L)),Labels),
    pairs_keys(Labels,Keys),sort(Keys,Unique),length(Keys,N),length(Unique,NU),
    (N=:=NU -> true ; throw(error(duplicate_library_label,_))),
    list_to_assoc(Labels,Index),list_to_assoc(Pairs,CodeIndex),
    closure(Roots,Index,CodeIndex,[],Used,[],Missing0),sort(Missing0,Missing),
    findall(Code,(member(P-Code,Pairs),memberchk(P,Used)),Codes),append(Codes,Selected).
procedures([],[]).
procedures([procedure(P)|Ts],[P-[procedure(P)|Body]|Rest]) :- !,
    body(Ts,Body,Tail),procedures(Tail,Rest).
procedures([simple_procedure(P)|Ts],[P-[simple_procedure(P)|Body]|Rest]) :- !,
    body(Ts,Body,Tail),procedures(Tail,Rest).
procedures([_|Ts],Rest) :- procedures(Ts,Rest).
body([],[],[]).
body([T|Ts],[],[T|Ts]) :- (T=procedure(_);T=simple_procedure(_)),!.
body([T|Ts],[T|Bs],Rest) :- body(Ts,Bs,Rest).
closure([],_,_,Used,Used,Missing,Missing).
closure([L|Ls],Index,Codes,U0,U,M0,M) :-
    ( L==fail -> closure(Ls,Index,Codes,U0,U,M0,M)
    ; get_assoc(L,Index,P) ->
      (memberchk(P,U0) -> closure(Ls,Index,Codes,U0,U,M0,M)
      ; get_assoc(P,Codes,Code),
        findall(R,(member(T,Code),bam_control:direct_reference(T,R)),Refs),
        append(Refs,Ls,Queue),closure(Queue,Index,Codes,[P|U0],U,M0,M))
    ; closure(Ls,Index,Codes,U0,U,[L|M0],M) ).

% Atom ordinals are those in library.x, not a fixture-specific numbering.
% Representation is output.cpp output_atomic/1 and include/tags.h.
encode_atoms(tatm^Atom,Chain,Encoded) :- !,
    (Atom=Name/Arity,integer(Arity) -> true ; Name=Atom,Arity=0),
    (once(chain_atom(Chain,Name,Ordinal)) -> true
    ; throw(error(missing_chain_atom(Name),_))),
    parameter('AQ_SYMBOL_ARITY_BITS',A),parameter('AQ_ATOMIC_TAG_BITS',T),
    parameter('AQ_TATM',Tag),Encoded is (((Ordinal<<A) \/ Arity)<<T) \/ Tag.
encode_atoms(T,_,T) :- atomic(T),!.
encode_atoms(T,Chain,U) :- T=..[F|Args],maplist(encode_arg(Chain),Args,Us),U=..[F|Us].
encode_arg(Chain,T,U) :- encode_atoms(T,Chain,U).
