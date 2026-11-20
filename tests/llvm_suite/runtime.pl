:- ensure_loaded(control_stress).
:- use_module('../../runtime/boundary').
:- ensure_loaded(meta_call).
:- ensure_loaded(library).

runtime_case(native_subtract,0,-5,
 [procedure(test/0),move(7,r(1)),sub(nt,r(1),12,r(1)),val(tint,r(1),r(0)),return]).
runtime_case(native_subtract_alias_rhs,0,-5,
 [procedure(test/0),move(12,r(1)),sub(nt,7,r(1),r(1)),val(tint,r(1),r(0)),return]).
runtime_case(native_subtract_wrap,0,1,
 [procedure(test/0),sub(nt,Min,1,r(1)),equal(r(1),Max,fail),move(tint^1,r(0)),return]) :-
    parameter('AQ_WORD_BITS',W),Min is -(1<<(W-1)),Max is (1<<(W-1))-1.
runtime_case(Name,0,Expected,Program) :-
    division_case(Case,Op,X,Y,Expected),
    member(Form,[literal,value_alias,count_alias]),
    atomic_list_concat([integer,Case,Form],'_',Name),
    numeric_program(Form,Op,X,Y,Program).
runtime_case(Name,2,0,[procedure(test/0),move(tint^0,r(0)),I,return]) :-
    member(Op,[div,mod]),atomic_list_concat([integer,Op,tagged_zero],'_',Name),
    I=..[Op,ti,tint^12,tint^0,r(1)].
runtime_case(Name,2,0,[procedure(test/0),move(tint^0,r(0)),I,return]) :-
    member(Op,[div,mod]),member(Problem,[zero,overflow]),
    atomic_list_concat([integer,Op,Problem],'_',Name),
    ( Problem=zero -> X=12,Y=0
    ; parameter('AQ_WORD_BITS',W),X is -(1<<(W-1)),Y= -1 ),
    I=..[Op,nt,X,Y,r(1)].
runtime_case(integer_div_constant_numerator,0,4,
 [procedure(test/0),move(tint^3,r(1)),div(ti,tint^12,r(1),r(0)),return]).
runtime_case(integer_div_constant_denominator,0,4,
 [procedure(test/0),move(tint^12,r(1)),div(ti,r(1),tint^3,r(0)),return]).
runtime_case(integer_div_native,0,-4,
 [procedure(test/0),div(nt,12,-3,r(1)),val(tint,r(1),r(0)),return]).
runtime_case(integer_mod_native,0,-2,
 [procedure(test/0),mod(nt,-14,3,r(1)),val(tint,r(1),r(0)),return]).
runtime_case(integer_div_raw_tagged_operand,0,0,
 [procedure(test/0),div(ti,7,tint^3,r(0)),return]).
runtime_case(Name,0,Expected,Program) :-
    shift_case(Case,Op,Input,Count,Expected),
    member(Form,[literal,value_alias,count_alias]),
    atomic_list_concat([shift,Case,Form],'_',Name),
    numeric_program(Form,Op,Input,Count,Program).
runtime_case(shift_raw_tagged_operand,0,0,
 [procedure(test/0),sll(ti,7,tint^3,r(0)),return]).
runtime_case(shift_raw_native_word,0,1,
 [procedure(test/0),sll(nt,-1,-5,r(1)),
  equal(r(1),Expected,fail),move(tint^1,r(0)),return]) :-
    parameter('AQ_WORD_BITS',W),Expected is (1<<(W-5))-1.
runtime_case(shift_native_minimum_count,0,-7,
 [procedure(test/0),sra(nt,-7,Count,r(1)),val(tint,r(1),r(0)),return]) :-
    parameter('AQ_WORD_BITS',W),Count is -(1<<(W-1)).
runtime_case(ord_signed,0,-42,
 [procedure(test/0),ord(integer,tint^(-42),r(1)),val(tint,r(1),r(0)),return]).
runtime_case(ord_raw_literal,0,0,
 [procedure(test/0),ord(integer,7,r(1)),val(tint,r(1),r(0)),return]).
runtime_case(ord_atom,0,234,
 [procedure(test/0),val(tatm,234,255,r(1)),ord(atom,r(1),r(2)),
  val(tint,r(2),r(0)),return]).
runtime_case(ord_arity,0,255,
 [procedure(test/0),val(tatm,234,255,r(1)),ord(arity,r(1),r(2)),
  val(tint,r(2),r(0)),return]).
runtime_case(val_atom_adds,0,235,
 [procedure(test/0),val(tatm,234,256,r(1)),ord(atom,r(1),r(2)),
  val(tint,r(2),r(0)),return]).
runtime_case(float_signed_conversion,0,-42,
 [procedure(test/0),i2f(tint^(-42),r(1)),f2i(r(1),r(0)),return]).
runtime_case(float_raw_integer_conversion,0,0,
 [procedure(test/0),i2f(7,r(1)),f2i(r(1),r(0)),return]).
runtime_case(float_division_truncates,0,-4,
 [procedure(test/0),div(tf,tflt^(-9.0),tflt^2.0,r(1)),f2i(r(1),r(0)),return]).
runtime_case(float_arithmetic,0,-12,
 [procedure(test/0),add(tf,tflt^(-1.5),tflt^2.25,r(1)),
  sub(tf,r(1),tflt^4.0,r(1)),mul(tf,r(1),tflt^4.0,r(1)),
  add(tf,r(1),tflt^1.0,r(1)),f2i(r(1),r(0)),return]).
runtime_case(float_comparison,0,42,
 [procedure(test/0),move(tint^0,r(0)),jump(tf,ges,tflt^(-2.0),tflt^1.0,fail),
  jump(tf,ne,tflt^2.0,tflt^2.0,fail),move(tint^42,r(0)),return]).
runtime_case(float_bad_conversion,2,0,
 [procedure(test/0),move(tint^0,r(0)),f2i(tflt^1.0e30,r(1)),return]).
runtime_case(float_nan_conversion,2,0,
 [procedure(test/0),move(tint^0,r(0)),f2i(NaN,r(1)),return]) :-
    float_special_word(1,NaN).
runtime_case(float_inf_conversion,2,0,
 [procedure(test/0),move(tint^0,r(0)),f2i(Inf,r(1)),return]) :-
    float_special_word(0,Inf).
runtime_case(float_round_even,0,1,Program) :- float_round_program(4,0,1,Program).
runtime_case(float_round_odd,0,1,Program) :- float_round_program(12,16,1,Program).
runtime_case(float_round_negative,0,1,Program) :- float_round_program(12,16,-1,Program).
runtime_case(float_round_above,0,1,Program) :- float_round_program(5,8,1,Program).
runtime_case(unify_updates_register,0,42,
 [procedure(test/0),move(tvar^r(h),r(0)),push(tvar^r(h),r(h),1),
  move(tint^42,r(1)),unify(r(0),r(1),any,nonvar,fail),test(ne,tint,r(0),fail),return]).
runtime_case(unify_atomic_uninitialized,0,-42,
 [procedure(test/0),move(tvar^r(h),r(1)),push(0,r(h),1),
  unify_atomic(r(1),tint^(-42),fail),move([r(1)],r(0)),return]).
runtime_case(unify_atomic_equal,0,42,
 [procedure(test/0),move(tint^42,r(0)),unify_atomic(r(0),tint^42,fail),return]).
runtime_case(unify_atomic_mismatch,1,0,
 [procedure(test/0),move(tint^0,r(0)),unify_atomic(r(0),tint^42,fail),return]).
runtime_case(unify_atomic_does_not_trail,0,42,
 [procedure(test/0),move(tvar^r(h),r(1)),push(tint^7,r(h),1),
  choice(1/2,[1],l(test/0,1)),unify_atomic(r(1),tint^42,fail),fail,
  label(l(test/0,1)),choice(2/2,[1],fail),move([r(1)],r(0)),return]).
runtime_case(sda_empty,0,42,[procedure(test/0),step,move(tint^42,r(0)),return]).
runtime_case(sda_order,0,99,
 [procedure(test/0),move(tvar^r(h),r(1)),push(tint^7,r(h),1),
  queue_sda(r(1),tint^42),queue_sda(r(1),tint^99),equal([r(1)],tint^7,fail),
  step,equal(r(sda_queue),r(sda_queue_next),fail),move([r(1)],r(0)),return]).
runtime_case(sda_backtrack,0,7,
 [procedure(test/0),move(tvar^r(h),r(1)),push(tint^7,r(h),1),
  choice(1/2,[1],l(test/0,1)),queue_sda(r(1),tint^42),queue_sda(r(1),tint^99),
  step,equal([r(1)],tint^99,fail),fail,label(l(test/0,1)),choice(2/2,[1],fail),
  move([r(1)],r(0)),return]).
runtime_case(sda_discard,0,7,
 [procedure(test/0),move(tvar^r(h),r(1)),push(tint^7,r(h),1),
  choice(1/2,[1],l(test/0,1)),queue_sda(r(1),tint^42),fail,
  label(l(test/0,1)),choice(2/2,[1],fail),step,move([r(1)],r(0)),return]).
runtime_case(sda_gc,0,-42,
 [procedure(test/0),allocate(1),push(tint^999,r(h),1),
  move(tvar^r(h),p(0)),push(tint^7,r(h),1),
  move(tlst^r(h),r(1)),push(tint^(-42),r(h),1),push(tint^0,r(h),1),
  queue_sda(p(0),r(1)),move(0,r(u0)),call('$aq_collect_heap'/0),
  step,move([p(0)],r(1)),move([r(1)],r(0)),deallocate(1),return]).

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

% 1.0 numeric expectations plus the approved constant-numerator correction.
division_case(div_positive,div,14,3,4).
division_case(div_negative_numerator,div,-14,3,-4).
division_case(div_negative_denominator,div,14,-3,-4).
division_case(div_negative_both,div,-14,-3,4).
division_case(mod_positive,mod,14,3,2).
division_case(mod_negative_numerator,mod,-14,3,-2).
division_case(mod_negative_denominator,mod,14,-3,2).
division_case(mod_negative_both,mod,-14,-3,-2).
division_case(div_wrap,div,Min,-1,Min) :-
    parameter('AQ_WORD_BITS',W),parameter('AQ_ATOMIC_TAG_BITS',T),Min is -(1<<(W-T-1)).
division_case(mod_minimum,mod,Min,-1,0) :-
    parameter('AQ_WORD_BITS',W),parameter('AQ_ATOMIC_TAG_BITS',T),Min is -(1<<(W-T-1)).
shift_case(reverse_logical,sll,-1,-5,E) :-
    parameter('AQ_WORD_BITS',W),E is (1<<(W-5))-1.
shift_case(right_signed,sra,-33,5,-2).
shift_case(left_signed,sll,-3,2,-12).
shift_case(reverse_left,sra,-3,-2,-12).
shift_case(reverse_positive,sll,96,-5,3).
shift_case(zero,sll,-33,0,-33).
shift_case(wrap_left,sll,X,1,0) :-
    parameter('AQ_WORD_BITS',W),parameter('AQ_ATOMIC_TAG_BITS',T),X is -(1<<(W-T-1)).
shift_case(full_width,sll,-7,W,-7) :- parameter('AQ_WORD_BITS',W).
shift_case(reverse_full_width,sll,-7,N,-7) :- parameter('AQ_WORD_BITS',W),N is -W.
shift_case(masked_reverse,sll,-1,N,E) :-
    parameter('AQ_WORD_BITS',W),N is -(W+5),E is (1<<(W-5))-1.
shift_case(right_maximum,sra,-7,N,-1) :- parameter('AQ_WORD_BITS',W),N is W-1.
shift_case(minimum_count,sll,-7,N,-7) :-
    parameter('AQ_WORD_BITS',W),parameter('AQ_ATOMIC_TAG_BITS',T),N is -(1<<(W-T-1)).
numeric_program(literal,Op,X,N,[procedure(test/0),I,return]) :-
    I=..[Op,ti,tint^X,tint^N,r(0)].
numeric_program(value_alias,Op,X,N,
 [procedure(test/0),move(tint^X,r(0)),move(tint^N,r(1)),I,return]) :-
    I=..[Op,ti,r(0),r(1),r(0)].
numeric_program(count_alias,Op,X,N,
 [procedure(test/0),move(tint^X,r(1)),move(tint^N,r(0)),I,return]) :-
    I=..[Op,ti,r(1),r(0),r(0)].

float_round_program(Offset,Rounded,Sign,
 [procedure(test/0),move(tflt^Input,r(1)),equal(r(1),tflt^Expected,fail),
  move(tint^1,r(0)),return]) :-
    parameter('AQ_FLOAT_FRACTION_BITS',F),ULP is 2.0**(-F),
    Input is Sign*(1.0+Offset*ULP),Expected is Sign*(1.0+Rounded*ULP).
float_special_word(Mantissa,Word) :-
    parameter('AQ_FLOAT_EXPONENT_BITS',E),parameter('AQ_FLOAT_FRACTION_BITS',F),
    parameter('AQ_FLOAT_TAG_BITS',B),parameter('AQ_TFLT',Tag),
    Word is (((1<<E)-1)<<F) \/ (Mantissa<<B) \/ Tag.

runtime_generate(Dir) :-
    make_directory_path(Dir),
    atomic_list_concat([Dir,'/boundary.ll'],Boundary),write_boundary(Boundary),
    forall(runtime_case(Name,Status,Expected,Program),runtime_file(Dir,Name,Status,Expected,Program)),
    forall(stress(Name,Expected,Program),runtime_file(Dir,Name,0,Expected,Program)),
    meta_call_generate(Dir),library_generate(Dir).
runtime_file(Dir,Name,Status,Expected,Program) :-
    runtime_entries(Externals),
    atomic_list_concat([Dir,'/',Name,'.ll'],Path),translate(Program,Externals,Path),
    atomic_list_concat([Dir,'/',Name,'.expected'],Out),
    setup_call_cleanup(open(Out,write,S),format(S,'~d ~d~n',[Status,Expected]),close(S)).
