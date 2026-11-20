:- module(bam_ir_assertions,[assert_local_values/1, assert_local_values_file/1]).
:- set_prolog_flag(double_quotes,string).
:- use_module(library(pcre)).
:- use_module(library(assoc)).

% Independent textual pass: each function may reference only its parameters,
% its own SSA definitions and its own block labels. LLVM then checks types,
% dominance, terminators and musttail legality. This catches accidental SSA
% leakage even if the emitter is later changed to cache register loads.
% Lines are scanned one at a time with an assoc of allowed names: functions
% of hundreds of thousands of lines (a 512-clause fact table compiled without
% analysis) need constant stack and linear time.
assert_local_values(Text) :-
    split_string(Text,"\n","",Lines), foldl(check_line,Lines,none,End),
    ( End == none -> true ; throw(error(unterminated_llvm_function,_)) ).

assert_local_values_file(Path) :-
    setup_call_cleanup(open(Path, read, S), check_stream(S, none), close(S)).
check_stream(S, State) :-
    read_line_to_string(S, Line),
    ( Line == end_of_file ->
        ( State == none -> true ; throw(error(unterminated_llvm_function,_)) )
    ; check_line(Line, State, State1), check_stream(S, State1) ).

check_line(Line, none, State) :- !,
    ( sub_string(Line,0,7,_,"define ") ->
        tokens(Line,Params), names_assoc(Params,Allowed), State = fn(Allowed,[])
    ; State = none ).
check_line("}", fn(Allowed,Uses), none) :- !,
    forall(member(Use,Uses),
      (get_assoc(Use,Allowed,_) -> true ; throw(error(cross_function_value(Use),_)))).
check_line(Line, fn(Allowed0,Uses0), fn(Allowed,Uses)) :-
    tokens(Line,Ts), append(Ts,Uses0,Uses),
    ( re_matchsub('^\\s*(?<name>%[A-Za-z0-9_.-]+)\\s*=',Line,D,[]) ->
        get_dict(name,D,Def), put_assoc(Def,Allowed0,x,Allowed1)
    ; Allowed1 = Allowed0 ),
    ( re_matchsub('^(?<name>[A-Za-z0-9_.-]+):',Line,L,[]) ->
        get_dict(name,L,Label), string_concat("%",Label,Name),
        put_assoc(Name,Allowed1,x,Allowed)
    ; Allowed = Allowed1 ).

names_assoc(Names,Assoc) :-
    findall(N-x,member(N,Names),Pairs0), sort(Pairs0,Pairs), list_to_assoc(Pairs,Assoc).
tokens(Text,Tokens) :-
    re_foldl(token,'%[A-Za-z0-9_.-]+',Text,[],Tokens,[]).
token(M,In,[Value|In]) :- get_dict(0,M,Value).
