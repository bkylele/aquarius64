:- mode('# make_structure'(A,B),(deref(A),uninit_reg(B)),true,(structure(B),
	rderef(B)),y).
:- macro(('# make_structure'(A,B) :-
	move(tstr^r(h),B),
	push(A,r(h),1),
	ord(arity,A,R0),
label(L),
	push(tvar^r(h),r(h),1),
	sub(nt,R0,1,R0),
	jump(nt,ne,R0,0,L)
	)).
:- mode('# make_firm_structure'(A,B),(deref(A),uninit_reg(B)),true,
	(structure(B),rderef(B)),y).
:- macro(('# make_firm_structure'(A,B) :-
	move(r(firm_heap_next),R0),
	move(tstr^R0,B),
	pragma(tag(R0,0)),
	push(A,R0,1),
	ord(arity,A,R1),
label(L),
	push(tvar^R0,R0,1),
	sub(nt,R1,1,R1),
	jump(nt,ne,R1,0,L),
	move(R0,r(firm_heap_next)))).
:- mode('# get_structure_functor'(A,B),(deref(A),uninit_reg(B)),true,
	(atom(B),deref(B)),y).
:- macro(('# get_structure_functor'(A,B) :-
	pragma(tag(A,tstr)),
	move([A],B))).
:- mode('# get_structure_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	deref(C),y).
:- macro(('# get_structure_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,tstr)),
	deref([R0],C))).
:- mode('# get_cons_car'(A,B),(deref(A),uninit_reg(B)),true,deref(B),y).
:- macro(('# get_cons_car'(A,B) :-
	pragma(tag(A,tlst)),
	deref([A],B))).
:- mode('# get_cons_cdr'(A,B),(deref(A),uninit_reg(B)),true,deref(B),y).
:- macro(('# get_cons_cdr'(A,B) :-
	pragma(tag(A,tlst)),
	deref([A+1],B))).
:- mode('# make_atom'(A),uninit_reg(A),true,atom(A),y).
:- macro(('# make_atom'(A) :-
	move(r(atom_count),R0),
	val(tatm,R0,0,A),
	add(nt,R0,1,r(atom_count)))).
:- mode('# make_functor'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(atom(C),deref(C)),y).
:- macro(('# make_functor'(A,B,C) :-
	ord(atom,A,R0),
	ord(integer,B,R1),
	val(tatm,R0,R1,C))).
:- mode('# get_functor_atom'(A,B),(deref(A),uninit_reg(B)),true,(atom(B),
	deref(B)),y).
:- macro(('# get_functor_atom'(A,B) :-
	ord(atom,A,R0),
	val(tatm,R0,0,B))).
:- mode('# get_functor_arity'(A,B),(deref(A),uninit_reg(B)),true,
	(nonnegative(B),deref(B)),y).
:- macro(('# get_functor_arity'(A,B) :-
	ord(arity,A,R0),
	val(tint,R0,B))).
:- mode('# make_atom_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# make_atom_block'(A,B) :-
	move(r(system_heap_next),R0),
	adda(R0,6,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(0,[R0+1]),
	pragma(tag(R0,0)),
	move(0,[R0+2]),
	pragma(tag(R0,0)),
	move(0,[R0+3]),
	pragma(tag(R0,0)),
	move(0,[R0+4]),
	pragma(tag(R0,0)),
	move(0,[R0+5]),
	ord(atom,A,R1),
	adda(r(atom_table),R1,R1),
	pragma(tag(R1,0)),
	move(R0,[R1]),
	move(R0,B))).
:- mode('# make_functor_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# make_functor_block'(A,B) :-
	move(r(system_heap_next),R0),
	adda(R0,3,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(0,[R0+1]),
	pragma(tag(R0,0)),
	move(0,[R0+2]),
	move(R0,B))).
:- mode('# get_atom_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# get_atom_block'(A,B) :-
	ord(atom,A,R0),
	adda(r(atom_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],B))).
:- mode('# get_functor_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# get_functor_block'(A,B) :-
	ord(atom,A,R0),
	adda(r(atom_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],R0),
	pragma(tag(R0,0)),
	move([R0+5],R1),
	ord(arity,A,R0),
	val(tint,R0,R0),
label(L1),
	pragma(tag(R1,0)),
	move([R1+0],R2),
	jump(ti,eq,R0,R2,L2),
	pragma(tag(R1,0)),
	move([R1+2],R1),
	jump(L1),
label(L2),
	move(R1,B))).
:- mode('# get_atom_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_atom_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_functor_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_functor_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# set_atom_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_atom_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_functor_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_functor_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# get_name_hash_bucket'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# get_name_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(name_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],B))).
:- mode('# set_name_hash_bucket'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# set_name_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(name_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move(B,[R0]))).
