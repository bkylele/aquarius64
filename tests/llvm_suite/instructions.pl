:- use_module('../../translator/llvm').
:- use_module('../../translator/config').
:- use_module(reference/load).

case(add_negative,[move(-3,r(0)),add(r(0),1,r(0))]).
case(sub_negative,[move(-3,r(0)),sub(r(0),-1,r(0))]).
case(mul_negative,[move(-3,r(0)),mul(r(0),2,r(0))]).
case(and_negative,[move(-3,r(0)),and(r(0),7,r(0))]).
case(or_negative,[move(-8,r(0)),or(r(0),3,r(0))]).
case(xor_negative,[move(-3,r(0)),xor(r(0),7,r(0))]).
case(not_negative,[move(-3,r(0)),not(r(0),r(0))]).
case(heap_deref,[move(tvar^r(h),r(1)),push(42,r(h),1),deref(r(1),r(0))]).
case(heap_store,[move(tvar^r(h),r(1)),push(0,r(h),1),
                 move(-91,[r(1)]),move([r(1)],r(0))]).
case(deref_chain,[move(tvar^r(h),r(1)),push(tvar^(r(h)+1),r(h),1),
                  push(123,r(h),1),deref(r(1),r(0))]).
case(pad_and_adda,[move(tvar^r(h),r(1)),pad(2),push(99,r(h),1),
                   adda(r(1),2,r(1)),move([r(1)],r(0))]).
case(pragmas,[pragma(tag(r(0),tint)),move(-7,r(0)),nop]).

generate(Dir) :-
    make_directory_path(Dir),
    forall(case(Name, Body), generate_case(Dir,Name,Body)).

generate_case(Dir,Name,Body) :-
    append([procedure(test/0)|Body],[return],Program),
    with_output_to(string(_), bam_reference:run(Program, Registers)),
    bam_reference:get(Registers,r(0),Expected),
    maplist(bam10_instruction,Program,NativeProgram),
    atomic_list_concat([Dir,'/',Name,'.ll'],LLVM), translate(NativeProgram,LLVM),
    setup_call_cleanup(open(LLVM,append,S), with_output_to(S,boundary),close(S)),
    atomic_list_concat([Dir,'/',Name,'.expected'],Output),
    setup_call_cleanup(open(Output,write,E),format(E,'~d~n',[Expected]),close(E)).

% Appendix C predates the typed 1.0 dialect. Adapt fixtures, not translator
% input: b_to_i1.cpp dispatches add(Type,A,B,D), and 1.0 uses tint^N for
% tagged immediates whereas untagged N is a machine-word immediate.
bam10_instruction(move(A,D),move(B,D)) :- !, tagged_operand(A,B).
bam10_instruction(push(A,P,N),push(B,P,N)) :- !, tagged_operand(A,B).
bam10_instruction(not(A,D),not(ti,B,D)) :- !, tagged_operand(A,B).
bam10_instruction(I,J) :-
    I=..[Op,A,B,D], memberchk(Op,[add,sub,mul,and,or,xor]), !,
    tagged_operand(A,X), tagged_operand(B,Y), J=..[Op,ti,X,Y,D].
bam10_instruction(I,I).
tagged_operand(N,tint^N) :- integer(N), !.
tagged_operand(X,X).

% C-to-tailcc bridge and sole exit for this isolated test harness. The full
% runtime entry/exit replaces these when the manager port is available.
boundary :-
    word_type(W), word_bytes(A), parameter('AQ_CP',CP),
    parameter('AQ_ATOMIC_TAG_BITS',Bits), Align is 1<<Bits,
    format('define tailcc void @aq_done(ptr %regs) align ~d { ret void }~n',[Align]),
    format('define void @aq_run(ptr %regs) {~n'),
    format('  %cp = getelementptr ~w, ptr %regs, ~w ~d~n',[W,W,CP]),
    format('  %exit = ptrtoint ptr @aq_done to ~w~n',[W]),
    format('  store ~w %exit, ptr %cp, align ~d~n',[W,A]),
    format('  call tailcc void @aq_test(ptr %regs)~n  ret void~n}~n').
