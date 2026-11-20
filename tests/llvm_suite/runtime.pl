:- ensure_loaded(control_stress).
:- use_module('../../runtime/boundary').
:- ensure_loaded(meta_call).

runtime_case(gc_environment,0,-9,
 [procedure(test/0),allocate(1),push(tint^999,r(h),1),
  move(tvar^r(h),p(0)),push(tint^(-9),r(h),1),move(0,r(u0)),
  call('$aq_collect_heap'/0),deref(p(0),r(0)),deallocate(1),return]).
runtime_case(gc_bda_failure,0,7,
 [procedure(test/0),allocate(0),move(tvar^r(h),r(1)),push(tint^7,r(h),1),
  choice(1/2,[1],l(test/0,1)),trail_bda(r(1)),move(tint^99,[r(1)]),
  move(0,r(u0)),call('$aq_collect_heap'/0),fail,
  label(l(test/0,1)),choice(2/2,[1],fail),deref(r(1),r(0)),deallocate(0),return]).
runtime_case(global_failure,1,0,[procedure(test/0),move(tint^0,r(0)),fail]).
runtime_case(service_error,2,0,[procedure(test/0),move(tint^0,r(0)),
    move(999,r(u0)),call('$aq_collect_heap'/0),return]).
runtime_case(overflow_collect,0,10000,
 [procedure(test/0),move(tint^10000,r(0)),label(l(test/0,1)),
  entry(test/0,1),push(tint^(-9),r(h),1),sub(ti,r(0),tint^1,r(0)),
  jump(ti,ne,r(0),tint^0,l(test/0,1)),move(tint^10000,r(0)),return]).
runtime_case(unify_trail,0,7,
 [procedure(test/0),move(tvar^r(h),r(0)),push(tvar^r(h),r(h),1),
  choice(1/2,[0],l(test/0,1)),unify(r(0),tint^99,any,any,fail),fail,
  label(l(test/0,1)),choice(2/2,[0],fail),deref(r(0),r(1)),
  equal(r(0),r(1),fail),unify(r(0),tint^7,any,any,fail),deref(r(0),r(0)),return]).
runtime_case(unify_lists,0,-8,
 [procedure(test/0),move(tvar^r(h),r(0)),push(tvar^r(h),r(h),1),
  move(tlst^r(h),r(1)),push(r(0),r(h),1),push(tint^0,r(h),1),
  move(tlst^r(h),r(2)),push(tint^(-8),r(h),1),push(tint^0,r(h),1),
  unify(r(1),r(2),any,any,fail),deref(r(0),r(0)),return]).
runtime_case(unify_mismatch,1,0,
 [procedure(test/0),move(tint^0,r(0)),unify(tint^1,tint^2,any,any,fail),return]).
runtime_case(overflow_growth,0,10000,
 [procedure(test/0),move(tint^0,r(0)),move(tint^10000,r(1)),label(l(test/0,1)),
  entry(test/0,2),move(tlst^r(h),r(2)),push(r(1),r(h),1),push(r(0),r(h),1),
  move(r(2),r(0)),sub(ti,r(1),tint^1,r(1)),jump(ti,ne,r(1),tint^0,l(test/0,1)),
  label(l(test/0,2)),move([r(0)+1],r(0)),add(ti,r(1),tint^1,r(1)),
  equal(r(0),tint^0,l(test/0,2)),move(r(1),r(0)),return]).

runtime_generate(Dir) :-
    make_directory_path(Dir),
    atomic_list_concat([Dir,'/boundary.ll'],Boundary),write_boundary(Boundary),
    forall(runtime_case(Name,Status,Expected,Program),runtime_file(Dir,Name,Status,Expected,Program)),
    forall(stress(Name,Expected,Program),runtime_file(Dir,Name,0,Expected,Program)),
    meta_call_generate(Dir).
runtime_file(Dir,Name,Status,Expected,Program) :-
    runtime_entries(Externals),
    atomic_list_concat([Dir,'/',Name,'.ll'],Path),translate(Program,Externals,Path),
    atomic_list_concat([Dir,'/',Name,'.expected'],Out),
    setup_call_cleanup(open(Out,write,S),format(S,'~d ~d~n',[Status,Expected]),close(S)).
