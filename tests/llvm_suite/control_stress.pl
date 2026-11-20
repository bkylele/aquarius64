:- ensure_loaded(instructions).

% Small reference-equivalent case is checked by instructions.pl. These native
% stress tests use explicit known counts, including a million nested BAM
% call/return pairs (not merely a tail-recursive loop).
stress(recursion,1000000,
 [procedure(test/0),allocate(0),move(tint^1000000,r(0)),call(recurse/0),
  deallocate(0),return,procedure(recurse/0),
  jump(ti,eq,r(0),tint^0,l(recurse/0,1)),allocate(0),
  sub(ti,r(0),tint^1,r(0)),call(recurse/0),deallocate(0),
  add(ti,r(0),tint^1,r(0)),label(l(recurse/0,1)),return]).
stress(indirect,1000000,
 [procedure(test/0),move(tint^1000000,r(0)),move(tint^0,r(2)),
  move(&(worker/0),r(1)),label(l(test/0,1)),simple_call(dispatch/0),
  sub(ti,r(0),tint^1,r(0)),jump(ti,ne,r(0),tint^0,l(test/0,1)),
  move(r(2),r(0)),return,procedure(dispatch/0),jump_ind(r(1)),
  simple_procedure(worker/0),add(ti,r(2),tint^1,r(2)),simple_return]).
stress(choicepoints,1000000,
 [procedure(test/0),move(tint^1000000,r(0)),move(tint^0,r(2)),
  label(l(test/0,1)),choice(1/2,[0],l(test/0,2)),sub(ti,r(0),tint^1,r(0)),
  jump(ti,ne,r(0),tint^0,l(test/0,1)),fail,
  label(l(test/0,2)),choice(2/2,[0],fail),add(ti,r(2),tint^1,r(2)),
  jump(ti,eq,r(2),tint^1000000,l(test/0,3)),fail,
  label(l(test/0,3)),move(r(2),r(0)),return]).
stress(bda,7,
 [procedure(test/0),move(tvar^r(h),r(1)),push(tint^7,r(h),1),
  move(r(tr),r(4)),choice(1/2,[1],l(test/0,1)),trail_bda(r(1)),
  move(tint^99,[r(1)]),fail,label(l(test/0,1)),choice(2/2,[1],fail),
  equal(r(tr),r(4),l(test/0,9)),move([r(1)],r(0)),return,
  label(l(test/0,9)),move(tint^(-1),r(0)),return]).

stress_generate(Dir) :-
    forall(stress(Name,Expected,Program),
      (atomic_list_concat([Dir,'/',Name,'.ll'],Path),translate(Program,Path),
       setup_call_cleanup(open(Path,append,S),with_output_to(S,boundary),close(S)),
       atomic_list_concat([Dir,'/',Name,'.expected'],Out),
       setup_call_cleanup(open(Out,write,E),format(E,'~d~n',[Expected]),close(E)))).
