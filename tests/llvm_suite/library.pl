% Native shipped-library tests. Entire transitive procedure closures are
% linked, with original library.x ordinals and no unresolved-entry sentinels.
:- use_module('../../translator/library').

library_generate(Dir) :-
    read_bam('aquarius-1.0/src/library/preliminary/MIPS,ULTRIX/library.b.Z',Terms),
    read_chain('aquarius-1.0/src/library/preliminary/MIPS,ULTRIX/library.x',Chain),
    forall(library_case(Name,Predicate,Setup,Expected),
      (library_closure(Terms,[Predicate],Library,Missing),
       (Missing=[] -> true ; throw(error(unresolved_library(Missing),_))),
       append([[procedure(test/0),allocate(0)],Setup,
         [choice(1/2,[],l(test/0,1)),call(Predicate),
          move(r(b),r(1)),move([r(1)+(-2)],r(1)),cut(r(1)),
          move(tint^1,r(0)),deallocate(0),return,
          label(l(test/0,1)),choice(2/2,[],fail),
          move(tint^0,r(0)),deallocate(0),return],Library],Program),
       encode_atoms(Program,Chain,Encoded),
       runtime_file(Dir,Name,0,Expected,Encoded))).

library_case(library_ground_integer,ground/1,[move(tint^(-42),r(0))],1).
library_case(library_ground_atom,ground/1,[move(tatm^true,r(0))],1).
library_case(library_ground_variable,ground/1,
 [move(tvar^r(h),r(0)),push(tvar^r(h),r(h),1)],0).
library_case(library_ground_structure,ground/1,
 [move(tstr^r(h),r(0)),push(tatm^((+)/2),r(h),1),
  push(tint^(-42),r(h),1),push(tatm^true,r(h),1)],1).
library_case(library_ground_nested_variable,ground/1,
 [move(tvar^r(h),r(1)),push(tvar^r(h),r(h),1),
  move(tstr^r(h),r(0)),push(tatm^((+)/2),r(h),1),
  push(tint^(-42),r(h),1),push(r(1),r(h),1)],0).
library_case(library_ground_list,ground/1,
 [move(tlst^r(h),r(0)),push(tint^(-42),r(h),1),push(tatm^[],r(h),1)],1).
library_case(library_is_list_nil,is_list/1,[move(tatm^[],r(0))],1).
% Aquarius is_list accepts open lists; this is not SWI is_list semantics.
library_case(library_is_list_open,is_list/1,
 [move(tvar^r(h),r(1)),push(tvar^r(h),r(h),1),
  move(tlst^r(h),r(0)),push(tint^42,r(h),1),push(r(1),r(h),1)],1).
library_case(library_is_list_improper,is_list/1,
 [move(tlst^r(h),r(0)),push(tint^42,r(h),1),push(tint^42,r(h),1)],0).
library_case(library_ground_gc,ground/1,Setup,1) :- long_list(Setup).
library_case(library_is_list_gc,is_list/1,Setup,1) :- long_list(Setup).
long_list([move(tatm^[],r(0)),move(tint^10000,r(1)),label(l(test/0,10)),
 entry(test/0,2),move(tlst^r(h),r(2)),push(r(1),r(h),1),push(r(0),r(h),1),
 move(r(2),r(0)),sub(ti,r(1),tint^1,r(1)),jump(ti,ne,r(1),tint^0,l(test/0,10))]).
