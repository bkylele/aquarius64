% Diagnostic for unresolved source disagreement #2; not a semantic repair.
:- use_module(load).

probe :-
    Program = [move(tvar^r(h),r(0)),push(tvar^r(h),r(h),1),
               choice(1/2,[0],l(main/0,1)),trail(r(0)),
               move(42,[r(0)]),fail,label(l(main/0,1)),
               choice(2/2,[0],fail),return],
    with_output_to(string(_), bam_reference:run(Program, Registers)),
    bam_reference:get(Registers,r(tr),TR),
    format('trail_pointer_after_fail=~d; saved_trail_pointer=0~n',[TR]).
