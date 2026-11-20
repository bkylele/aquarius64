:- module(bam_ir_assertions,[assert_local_values/1]).
:- set_prolog_flag(double_quotes,string).
:- use_module(library(pcre)).
:- use_module(library(assoc)).

% Independent textual pass: each function may reference only its parameters,
% its own SSA definitions and its own block labels. LLVM then checks types,
% dominance, terminators and musttail legality. This catches accidental SSA
% leakage even if the emitter is later changed to cache register loads.
assert_local_values(Text) :-
    split_string(Text,"\n","",Lines), once(check_functions(Lines,none,[])).
check_functions([],none,[]) :- !.
check_functions([],_,_) :- throw(error(unterminated_llvm_function,_)).
check_functions([Line|Lines],none,[]) :-
    ( sub_string(Line,0,7,_,"define ") ->
        tokens(Line,Params), check_functions(Lines,Params,[])
    ; check_functions(Lines,none,[]) ).
check_functions(["}"|Lines],Params,Body) :- !,
    atomics_to_string(Body,"\n",Text), tokens(Text,Uses),
    re_foldl(definition, '(?m)^\\s*(?<name>%[A-Za-z0-9_.-]+)\\s*=',Text,[],Defs,[]),
    re_foldl(label, '(?m)^(?<name>[A-Za-z0-9_.-]+):',Text,[],Labels,[]),
    append([Params,Defs,Labels],Allowed0), sort(Allowed0,Allowed),
    findall(A-x,member(A,Allowed),Pairs), list_to_assoc(Pairs,AllowedSet),
    forall(member(Use,Uses),
      (get_assoc(Use,AllowedSet,_) -> true ; throw(error(cross_function_value(Use),_)))),
    check_functions(Lines,none,[]).
check_functions([Line|Lines],Params,Body) :-
    Params\==none, check_functions(Lines,Params,[Line|Body]).
tokens(Text,Tokens) :-
    re_foldl(token,'%[A-Za-z0-9_.-]+',Text,[],Tokens,[]).
token(M,In,[Value|In]) :- get_dict(0,M,Value).
definition(M,In,[Value|In]) :- get_dict(name,M,Value).
label(M,In,[Name|In]) :- get_dict(name,M,Value), string_concat("%",Value,Name).
