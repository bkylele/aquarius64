:- mode('# make_arg_hash_bucket_block'(A,B,C),(deref(A),deref(B),
	uninit_reg(C)),true,(ground(C),rderef(C)),y).
:- macro(('# make_arg_hash_bucket_block'(A,B,C) :-
	move(r(system_heap_next),R0),
	adda(R0,2,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	move(R0,C))).
:- mode('# make_arg_hash_table_block'(A),uninit_reg(A),true,(ground(A),
	rderef(A)),y).
:- macro(('# make_arg_hash_table_block'(A) :-
	move(r(system_heap_next),R0),
	adda(R0,64,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(tint^0,[R0+0]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+1]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+2]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+3]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+4]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+5]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+6]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+7]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+8]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+9]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+10]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+11]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+12]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+13]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+14]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+15]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+16]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+17]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+18]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+19]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+20]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+21]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+22]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+23]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+24]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+25]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+26]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+27]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+28]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+29]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+30]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+31]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+32]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+33]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+34]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+35]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+36]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+37]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+38]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+39]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+40]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+41]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+42]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+43]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+44]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+45]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+46]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+47]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+48]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+49]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+50]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+51]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+52]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+53]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+54]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+55]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+56]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+57]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+58]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+59]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+60]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+61]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+62]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+63]),
	move(R0,A))).
:- mode('# make_call_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# make_call_block'(A,B) :-
	move(r(call_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,7,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(call_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+1]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+2]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+3]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+4]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+5]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+6]),
	move(R0,B))).
:- mode('# make_clause_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_clause_block'(A,B,C,D) :-
	move(r(clause_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,13,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(clause_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(tint^0,[R0+0]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+1]),
	pragma(tag(R0,0)),
	move(A,[R0+2]),
	pragma(tag(R0,0)),
	move(B,[R0+3]),
	pragma(tag(R0,0)),
	move(C,[R0+4]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+5]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+6]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+7]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+8]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+9]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+10]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+11]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+12]),
	move(R0,D))).
:- mode('# make_clauses_block'(A,B,C,D,E),(deref(A),deref(B),deref(C),deref(D),
	uninit_reg(E)),true,(ground(E),rderef(E)),y).
:- macro(('# make_clauses_block'(A,B,C,D,E) :-
	move(r(system_heap_next),R0),
	adda(R0,7,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(C,[R0+2]),
	pragma(tag(R0,0)),
	move(D,[R0+3]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+4]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+5]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+6]),
	move(R0,E))).
:- mode('# make_databases_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_databases_block'(A,B,C,D) :-
	move(r(system_heap_next),R0),
	adda(R0,3,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(C,[R0+2]),
	move(R0,D))).
:- mode('# make_integer_key_block'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# make_integer_key_block'(A,B,C) :-
	move(r(system_heap_next),R0),
	adda(R0,4,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+2]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+3]),
	move(R0,C))).
:- mode('# make_record_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_record_block'(A,B,C,D) :-
	move(r(record_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,9,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(record_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(tint^0,[R0+0]),
	pragma(tag(R0,0)),
	move(A,[R0+1]),
	pragma(tag(R0,0)),
	move(B,[R0+2]),
	pragma(tag(R0,0)),
	move(C,[R0+3]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+4]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+5]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+6]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+7]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+8]),
	move(R0,D))).
:- mode('# make_records_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_records_block'(A,B,C,D) :-
	move(r(system_heap_next),R0),
	adda(R0,6,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(C,[R0+2]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+3]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+4]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+5]),
	move(R0,D))).
:- mode('# make_ref_id_hash_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_ref_id_hash_block'(A,B,C,D) :-
	move(r(ref_id_hash_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,5,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(ref_id_hash_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(C,[R0+2]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+3]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+4]),
	move(R0,D))).
:- mode('# get_arg_hash_bucket_block_arg'(A,B,C),(deref(A),deref(B),
	uninit_reg(C)),true,(ground(C),rderef(C)),y).
:- macro(('# get_arg_hash_bucket_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_arg_hash_table_block_arg'(A,B,C),(deref(A),deref(B),
	uninit_reg(C)),true,(ground(C),rderef(C)),y).
:- macro(('# get_arg_hash_table_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_call_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_call_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_clause_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_clause_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_clauses_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_clauses_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_databases_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_databases_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_integer_key_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_integer_key_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_record_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_record_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_records_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_records_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_ref_id_hash_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_ref_id_hash_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# set_arg_hash_bucket_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),
	true,true,y).
:- macro(('# set_arg_hash_bucket_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_arg_hash_table_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),
	true,true,y).
:- macro(('# set_arg_hash_table_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_call_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_call_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_clause_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_clause_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_clauses_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_clauses_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_databases_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_databases_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_integer_key_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_integer_key_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_record_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_record_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_records_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_records_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_ref_id_hash_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_ref_id_hash_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# free_call_block'(A),deref(A),true,true,y).
:- macro(('# free_call_block'(A) :-
	pragma(tag(A,0)),
	move(r(call_block_free),[A]),
	move(A,r(call_block_free)))).
:- mode('# free_clause_block'(A),deref(A),true,true,y).
:- macro(('# free_clause_block'(A) :-
	pragma(tag(A,0)),
	move(r(clause_block_free),[A]),
	move(A,r(clause_block_free)))).
:- mode('# free_record_block'(A),deref(A),true,true,y).
:- macro(('# free_record_block'(A) :-
	pragma(tag(A,0)),
	move(r(record_block_free),[A]),
	move(A,r(record_block_free)))).
:- mode('# free_ref_id_hash_block'(A),deref(A),true,true,y).
:- macro(('# free_ref_id_hash_block'(A) :-
	pragma(tag(A,0)),
	move(r(ref_id_hash_block_free),[A]),
	move(A,r(ref_id_hash_block_free)))).
:- mode('# get_integer_key_tree'(A),uninit_reg(A),true,(ground(A),rderef(A)),
	y).
:- macro(('# get_integer_key_tree'(A) :-
	move(r(integer_key_tree),A))).
:- mode('# set_integer_key_tree'(A),deref(A),true,true,y).
:- macro(('# set_integer_key_tree'(A) :-
	move(A,r(integer_key_tree)))).
:- mode('# get_ref_id_hash_bucket'(A,B),(deref(A),uninit_reg(B)),true,
	(ground(B),rderef(B)),y).
:- macro(('# get_ref_id_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(ref_id_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],B))).
:- mode('# set_ref_id_hash_bucket'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# set_ref_id_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(ref_id_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move(B,[R0]))).
:- mode('# get_clock'(A),uninit_reg(A),true,(nonnegative(A),deref(A)),y).
:- macro(('# get_clock'(A) :-
	move(r(clock),A))).
:- mode('# get_clock, increment_clock'(A),uninit_reg(A),true,(nonnegative(A),
	deref(A)),y).
:- macro(('# get_clock, increment_clock'(A) :-
	move(r(clock),A),
	add(ti,A,tint^1,r(clock)))).
:- mode('# get_maximum_clock'(A),uninit_reg(A),true,(nonnegative(A),deref(A)),
	y).
:- macro(('# get_maximum_clock'(A) :-
	move(tint^16'3ffffff,A))).
