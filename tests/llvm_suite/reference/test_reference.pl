:- use_module(load).
:- use_module(library(plunit)).

:- begin_tests(bam_reference).

evaluate(Instructions, Register, Value) :-
    append(Instructions, [return], Program),
    with_output_to(string(_), bam_reference:run(Program, Registers)),
    bam_reference:get(Registers, Register, Value).

test(add_negative) :- evaluate([add(-3,1,r(0))], r(0), -2).
test(sub_negative) :- evaluate([sub(-3,-1,r(0))], r(0), -2).
test(mul_negative) :- evaluate([mul(-3,2,r(0))], r(0), -6).
test(div_negative) :- evaluate([div(-7,2,r(0))], r(0), -3).
test(arithmetic_shift) :- evaluate([sra(-8,1,r(0))], r(0), -4).
test(signed_comparison) :-
    evaluate([jump(lts,-3,1,l(main/0,1)),move(0,r(0)),
              jump(l(main/0,2)),label(l(main/0,1)),move(1,r(0)),
              label(l(main/0,2))], r(0), 1).
test(original_tag_decomposition_preserved) :-
    bam_reference:extract_tag_value(-3,tneg,3).
test(heap_deref) :-
    evaluate([move(tvar^r(h),r(0)),push(42,r(h),1),
              deref(r(0),r(1))], r(1), 42).
test(simple_call) :-
    evaluate([simple_call(helper/0),jump(l(main/0,1)),
              procedure(helper/0),move(42,r(0)),simple_return,
              label(l(main/0,1))], r(0), 42).
test(call_environment) :-
    evaluate([allocate(1),call(helper/0),deallocate(1),
              jump(l(main/0,1)),procedure(helper/0),move(42,r(0)),
              return,label(l(main/0,1))], r(0), 42).
test(backtracking_restores_argument) :-
    evaluate([move(7,r(0)),choice(1/2,[0],l(main/0,1)),
              move(9,r(0)),fail,label(l(main/0,1)),
              choice(2/2,[0],fail)], r(0), 7).

:- end_tests(bam_reference).
