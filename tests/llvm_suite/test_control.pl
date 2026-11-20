:- use_module('../../translator/control').
:- use_module('../../translator/assertions').
:- use_module('../../translator/llvm', [translate/2]).
:- use_module(library(plunit)).
:- set_prolog_flag(double_quotes,string).
:- begin_tests(control).
:- set_prolog_flag(double_quotes,string).
test(local_label_is_not_split) :-
    control_plan([procedure(p/0),jump(l(p/0,1)),label(l(p/0,1)),return],P),
    findall(I,(split(P,I,_),I>=0),[0]), function_nodes(P,0,[0,1,2,3]).
test(call_continuation) :-
    control_plan([procedure(p/0),call(q/0),return,procedure(q/0),return],P),
    findall(I,(split(P,I,_),I>=0),[0,2,3]), function_nodes(P,0,[0,1]).
test(only_referenced_transfer_blocks) :-
    control_plan([procedure(p/0),test(eq,tvar,r(0),fail),jump(q/0),
                  procedure(q/0),return,procedure(unrelated/0),return],P),
    function_nodes(P,0,Nodes),function_exits(P,Nodes,[-1,3]).
test(call_is_direct_transfer) :-
    control_plan([procedure(p/0),call(q/0),return,procedure(q/0),return],P),
    function_nodes(P,0,Nodes),function_exits(P,Nodes,[]).
test(named_continuation_keeps_exported_symbol) :-
    control_plan([procedure(p/0),call(p/0),procedure(q/0),return],P),
    entry_symbol(q/0,S),split(P,2,S).
test(simple_continuation) :-
    control_plan([procedure(p/0),simple_call(q/0),return,
                  simple_procedure(q/0),simple_return],P),
    findall(I,(split(P,I,_),I>=0),[0,2,3]).
test(indexed_ownership_across_simple_procedure) :-
    control_plan([procedure(p/0),jump(shared),
                  simple_procedure(q/0),jump(local),label(local),nop,
                  label(shared),simple_return],P),
    findall(I,(split(P,I,_),I>=0),[0,2,6]),
    function_nodes(P,2,[2,3,4,5]),function_exits(P,[2,3,4,5],[6]).
test(ownership_is_per_plan) :-
    control_plan([procedure(first/0),call(first/0),return],A),
    control_plan([procedure(second/0),call(second/0),return],B),
    entry_symbol(continuation(first/0,2),SA),split(A,2,SA),
    entry_symbol(continuation(second/0,2),SB),split(B,2,SB).
test(system_register_layout) :-
    % Original include/memory.h offsets 0..19, i3_to_i4.cpp register names.
    Names=[name_hash_table,atom_table,atom_count,system_heap_next,firm_heap_next,
           ref_id_hash_table,integer_key_tree,stream_list,terminal_list,
           current_input_stream,current_output_stream,clock,call_block_free,
           ref_id_hash_block_free,clause_block_free,record_block_free,
           stream_block_free,state_block_free,terminal_block_free,top_level_b],
    forall(nth0(I,Names,Name),bam_llvm:register_index(Name,I)).
test(address_taken_label) :-
    control_plan([procedure(p/0),move(&(l(p/0,1)),r(0)),
                  jump_ind(r(0)),label(l(p/0,1)),return],P),
    findall(I,(split(P,I,_),I>=0),[0,3]).
test(retry_label) :-
    control_plan([procedure(p/0),choice(1/2,[],l(p/0,1)),
                  return,label(l(p/0,1)),return],P),
    findall(I,(split(P,I,_),I>=0),[0,3]).
test(shared_local_join) :-
    control_plan([procedure(p/0),jump(ti,eq,r(0),tint^0,l(p/0,1)),
                  call(q/0),nop,label(l(p/0,1)),return,procedure(q/0),return],P),
    function_nodes(P,0,[0,1,2,4,5]), function_nodes(P,3,[3,4,5]).
test(missing_label,[throws(error(unresolved_bam_label(l(p/0,9)),_))]) :-
    control_plan([procedure(p/0),jump(l(p/0,9))],_).
test(duplicate_label,[throws(error(duplicate_bam_label,_))]) :-
    control_plan([procedure(p/0),return,procedure(p/0),return],_).
test(cross_function_ssa,[throws(error(cross_function_value("%v1"),_))]) :-
    assert_local_values("define void @a(ptr %regs) {\n  %v1 = add i64 0, 1\n  ret void\n}\ndefine void @b(ptr %regs) {\n  store i64 %v1, ptr %regs\n  ret void\n}\n").
test(local_ssa) :-
    assert_local_values("define void @a(ptr %regs) {\nentry:\n  %v1 = add i64 0, 1\n  store i64 %v1, ptr %regs\n  ret void\n}\n").
test(unreachable_unsupported_instruction,[throws(error(unsupported_bam(mystery),_))]) :-
    translate([procedure(p/0),return,mystery],'/unused-invalid-program.ll').
:- end_tests(control).

:- begin_tests(externals).
test(explicit_external) :-
    control_plan([procedure(p/0),call(q/0),return],[q/0],P),
    target(P,q/0,-2),split(P,-2,_),function_nodes(P,0,[0,1]).
test(external_duplicate,[throws(error(duplicate_bam_label,_))]) :-
    control_plan([procedure(p/0),return],[p/0],_).
test(failure_stays_builtin) :-
    control_plan([procedure(p/0),equal(r(0),tint^0,fail),return],[q/0],P),
    split(P,-1,aq_fail).
test(call_to_local_label) :-
    control_plan([procedure(p/0),call(l(p/0,1)),return,label(l(p/0,1)),return],P),
    split(P,3,_),function_nodes(P,0,[0,1]).
:- end_tests(externals).
