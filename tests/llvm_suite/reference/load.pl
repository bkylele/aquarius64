:- module(bam_reference, [step/3, run/2]).
:- set_prolog_flag(character_escapes, false).
:- style_check(-singleton).
:- style_check(-discontiguous).
:- redefine_system_predicate(ground(_)).
:- dynamic pred_info/3, acc_info/5, acc_info/7, pass_info/1, pass_info/2.
:- include('../../../aquarius-1.0/src/preprocessor/sources/Prolog/accumulator.pl').
:- include('semantics.pl').

% Explicit state interface for differential instruction tests.
step(Instruction, state(R,H,T,C,L), state(NR,NH,NT,NC,NL)) :-
    instr(Instruction,R,NR,H,NH,T,NT,C,NC,L,NL).

run(Instructions, Registers) :-
    code_terms(Instructions, 0, Code, Labels),
    execute(leaf, Registers, leaf, _, leaf, _, Code, _, Labels, _, 0, _),
    get(Registers, r(pc), Exit),
    ( Exit == global_success/0 -> true
    ; throw(error(bam_reference_failed(Exit), _)) ).

code_terms([], _, Code, Labels) :- seal(Code), seal(Labels).
code_terms([I|Is], PC, Code, Labels) :-
    ins(Code, PC, I), insert_lblmap(I, Labels, PC),
    Next is PC+1, code_terms(Is, Next, Code, Labels).
