% Control-flow classification from BAM terms, not native instructions.
% References: Appendix C instr(call), instr(choice); 1.0 procedural.cpp.
:- module(bam_control, [control_plan/2, control_plan/3, node/3, target/3, split/3,
                       function_nodes/3, function_exits/3, entry_symbol/2]).
:- use_module(library(assoc)).
:- use_module(library(error)).

control_plan(Program, Plan) :- control_plan(Program, [], Plan).

% Explicit link interface: unresolved labels remain errors unless the caller
% supplies a separately defined entry. External entries have no local nodes.
control_plan(Program, Externals, plan(Nodes,Definitions,Splits,Owners)) :-
    must_be(ground, Program), must_be(list, Program),
    must_be(list, Externals), must_be(ground, Externals),
    ( Program=[procedure(_)|_] -> true ; throw(error(missing_procedure,_)) ),
    findall(I-Term,nth0(I,Program,Term),Pairs), list_to_assoc(Pairs,Nodes),
    ownership_pairs(Pairs,none,OwnerPairs),list_to_assoc(OwnerPairs,Owners),
    findall(Label-I,(member(I-Term,Pairs),definition(Term,Label)),LocalDefs),
    findall(Label-I,(nth0(N,Externals,Label),I is -2-N),ExternalDefs),
    append(LocalDefs,ExternalDefs,Defs),
    pairs_keys(Defs,Keys), sort(Keys,Unique),
    length(Keys,N), length(Unique,U),
    ( N=:=U -> true ; throw(error(duplicate_bam_label,_)) ),
    list_to_assoc(Defs,Definitions),
    Plan0=plan(Nodes,Definitions,_,Owners),
    findall(I-Symbol,
      ( member(At-Term,Pairs), split_reason(Term,At,Plan0,I,Name),
        entry_symbol(Name,Symbol) ),RawSplits),
    % An entry can be both a label and a call continuation. Use one canonical
    % symbol per instruction; target/3 resolves aliases by instruction index.
    findall(I-S,(member(L-I,ExternalDefs),entry_symbol(L,S)),ExternalSplits),
    append(ExternalSplits,[-1-aq_fail|RawSplits],AllSplits),
    sort(AllSplits,Sorted), canonical_splits(Sorted,Chosen),
    maplist(prefer_definition(Nodes),Chosen,Canonical),
    list_to_assoc(Canonical,Splits),
    forall((member(_-Term,Pairs),direct_reference(Term,Label)),
           resolve(Plan0,Label,_)).

definition(procedure(P),P).
definition(simple_procedure(P),P).
definition(label(L),L).

split_reason(procedure(P),At,_,At,P).
split_reason(simple_procedure(P),At,_,At,P).
split_reason(call(L),_,Plan,I,L) :- resolve(Plan,L,I), I>=0.
split_reason(simple_call(L),_,Plan,I,L) :- resolve(Plan,L,I), I>=0.
split_reason(call(_),At,Plan,Next,continuation(P,Next)) :-
    Next is At+1, require_node(Plan,Next), owner(Plan,At,P).
split_reason(simple_call(_),At,Plan,Next,continuation(P,Next)) :-
    Next is At+1, require_node(Plan,Next), owner(Plan,At,P).
split_reason(choice(_,_,L),_,Plan,I,L) :- L\==fail, resolve(Plan,L,I).
split_reason(Term,_,Plan,I,L) :- sub_term(&(L),Term), resolve(Plan,L,I), I>=0.
split_reason(Term,At,Plan,I,L) :-
    direct_reference(Term,L), resolve(Plan,L,I), I>=0,
    owner(Plan,At,P), owner(Plan,I,Q), P\==Q.

direct_reference(call(P),P).
direct_reference(simple_call(P),P).
direct_reference(jump(L),L).
direct_reference(jump(_,_,_,_,L),L).
direct_reference(equal(_,_,L),L).
direct_reference(test(_,_,_,L),L).
direct_reference(unify(_,_,_,_,L),L).
direct_reference(unify_atomic(_,_,L),L).
direct_reference(hash(_,_,Pairs),L) :- member(_-L,Pairs).
direct_reference(switch(_,_,A,B,C),L) :- member(L,[A,B,C]).
direct_reference(choice(_,_,L),L) :- L\==fail.
direct_reference(Term,L) :- sub_term(&(L),Term).

node(plan(Nodes,_,_,_),I,Term) :- get_assoc(I,Nodes,Term).
require_node(Plan,I) :-
    (node(Plan,I,_) -> true ; throw(error(bam_fallthrough_past_end(I),_))).
resolve(_,fail,-1) :- !.
resolve(plan(_,Defs,_,_),L,I) :-
    (get_assoc(L,Defs,I) -> true ; throw(error(unresolved_bam_label(L),_))).
target(Plan,Label,I) :- resolve(Plan,Label,I).
split(plan(_,_,Splits,_),I,Symbol) :- gen_assoc(I,Splits,Symbol).
owner(_,At,external) :- At < 0, !.
owner(plan(_,_,_,Owners),At,P) :- get_assoc(At,Owners,P).
% The complete library has tens of thousands of nodes. Record lexical
% ownership once, instead of scanning the entire program for every edge.
ownership_pairs([],_,[]).
ownership_pairs([I-T|Ts],Previous,[I-P|Ps]) :-
    (T=procedure(Q) -> P=Q ; T=simple_procedure(Q) -> P=Q ; P=Previous),
    ownership_pairs(Ts,P,Ps).
canonical_splits([],[]).
canonical_splits([I-S|Rest],[I-S|Out]) :-
    drop_same(Rest,I,Tail), canonical_splits(Tail,Out).
drop_same([I-_|Rest],I,Tail) :- !, drop_same(Rest,I,Tail).
drop_same(Rest,_,Rest).
prefer_definition(_,I-S,I-S) :- I < 0, !.
prefer_definition(Nodes,I-S,I-Symbol) :-
    get_assoc(I,Nodes,Term),
    (definition(Term,Label) -> entry_symbol(Label,Symbol) ; Symbol=S).

% A local block can be reached from more than one entry, e.g. a join after
% a conditional call. Clone that block into each function; never promote
% ordinary local jumps into spurious split points or carry SSA across entries.
% Seen is an assoc: functions of large procedures (e.g. a 512-clause fact
% table) have tens of thousands of nodes, so list membership is quadratic.
function_nodes(Plan,Entry,Nodes) :-
    empty_assoc(S0), walk([Entry],Plan,Entry,S0,Seen), assoc_to_keys(Seen,Nodes).
% Emit transfer blocks only for actual outgoing CFG edges. Emitting every
% program entry in every function produces quadratic IR for library-sized
% inputs; it also hides accidentally missing successor classifications.
function_exits(Plan,Nodes,Exits) :-
    findall(I-x,member(I,Nodes),Pairs), list_to_assoc(Pairs,Inside),
    findall(To,(member(I,Nodes),node(Plan,I,T),successors(T,I,Plan,Next),
                member(To,Next),\+get_assoc(To,Inside,_)),Targets),sort(Targets,Exits),
    forall(member(To,Exits),
      (split(Plan,To,_) -> true ; throw(error(unclassified_function_exit(To),_)))).
walk([],_,_,Seen,Seen).
walk([I|Todo],Plan,Entry,Seen,Out) :-
    ( get_assoc(I,Seen,_) -> walk(Todo,Plan,Entry,Seen,Out)
    ; I\=Entry, split(Plan,I,_) -> walk(Todo,Plan,Entry,Seen,Out)
    ; require_node(Plan,I), node(Plan,I,Term), successors(Term,I,Plan,Next),
      append(Next,Todo,Queue), put_assoc(I,Seen,x,Seen1),
      walk(Queue,Plan,Entry,Seen1,Out) ).
successors(return,_,_,[]) :- !.
successors(simple_return,_,_,[]) :- !.
successors(jump_ind(_),_,_,[]) :- !.
successors(call(_),_,_,[]) :- !.
successors(simple_call(_),_,_,[]) :- !.
successors(fail,_,_,[]) :- !.
successors(jump(L),_,Plan,[I]) :- !, resolve(Plan,L,I).
successors(jump(_,_,_,_,L),At,Plan,[I,Next]) :- !,
    resolve(Plan,L,I), Next is At+1.
successors(equal(_,_,L),At,Plan,[I,Next]) :- !,
    resolve(Plan,L,I), Next is At+1.
successors(test(_,_,_,L),At,Plan,[I,Next]) :- !,
    resolve(Plan,L,I), Next is At+1.
successors(unify(_,_,_,_,L),At,Plan,[I,Next]) :- !,
    resolve(Plan,L,I), Next is At+1.
successors(unify_atomic(_,_,L),At,Plan,[I,Next]) :- !,
    resolve(Plan,L,I), Next is At+1.
successors(hash(_,_,Pairs),At,Plan,Targets) :- !,
    findall(I,(member(_-L,Pairs),resolve(Plan,L,I)),Is),Next is At+1,
    append(Is,[Next],Targets).
successors(switch(_,_,A,B,C),_,Plan,Targets) :- !,
    maplist(target(Plan),[A,B,C],Targets).
successors(_,At,_,[Next]) :- Next is At+1.

entry_symbol(Label,Symbol) :-
    term_to_atom(Label,Text), atom_codes(Text,Codes),
    maplist(hex_code,Codes,Hex), atomic_list_concat([aq_|Hex],Symbol).
hex_code(Code,Hex) :- format(atom(Hex),'~16r_',[Code]).
