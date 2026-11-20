:- option(analyze).
:- option(float).
:- notoption(comment).
:- notoption(protect_builtins).
/*
 * library/sources/Prolog/choice_points_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('@ get_choice_point'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- mode('@ get_retry_address'(A,B),uninit_reg(B),(ground(A),rderef(A)),
	(ground(B),rderef(B)),y).
/*
 * library/sources/Prolog/comparison_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# type_number'(A,B),(deref(A),uninit_reg(B)),true,
	(deref(A),nonnegative(B),deref(B)),y).
:- mode('# compare'(A,B,C,D),(deref(A),uninit(B),deref(C),deref(D)),
	nonnegative(A),((B== >;B== <;B== =),deref(B),deref(C),deref(D)),n).
:- mode('# compare_names'(A,B,C),uninit(A),(list(B),ground(B),rderef(B),
	list(C),ground(C),rderef(C)),((A == >;A == <;A == =),deref(A)),n).
:- mode('# compare_args'(A,B,C,D,E),(deref(A),deref(B),uninit(C),deref(D),
	deref(E)),(nonnegative(A),nonnegative(B),compound(D),compound(E)),
	((C == >;C == <;C == =),deref(C)),n).
:- mode('# merge'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(nonnegative(A),atom(B),ground(C),ground(D)),true,n).
/*
 * library/sources/Prolog/control_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# call_compiled'(A,B),deref(B),(ground(A),rderef(A),compound(B)),true,
	n).

:- mode('@ abort',true,true,true,n).
:- mode('@ halt',true,true,true,n).
/*
 * library/sources/Prolog/copy_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('@ make_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ continue_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ make_name_copy'(A,B),uninit_reg(B),(list(A),ground(A),rderef(A)),
	(list(B),ground(B),rderef(B)),y).
:- mode('@ make_firm_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ continue_firm_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
:- mode('@ make_name_firm_copy'(A,B),uninit_reg(B),
	(list(A),ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
/*
 * library/sources/Prolog/databases_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# erase_item'(A,B,C,D,E,F),(deref(B),deref(C),deref(D)),
	(ground(A),rderef(A),integer(B),nonnegative(C),
	(D==record;D==clause),ground(E),rderef(E)),true,n).
:- mode('# clause 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),
	(atom(A);structure(A)),(rderef(B),nonnegative(C),deref(C)),n).
:- mode('# nonindexed_clause'(A,B,C,D),(deref(A),uninit(B),uninit(C)),
	((atom(A);structure(A)),ground(D),rderef(D)),
	(rderef(B),nonnegative(C),deref(C)),n).
:- mode('# nonindexed_clause'(A,B,C,D,E,F,G),(deref(B),deref(E),uninit(F),
	uninit(G)),(ground(A),rderef(A),nonnegative(B),ground(C),rderef(C),
	ground(D),rderef(D),(atom(E);structure(E))),true,n).
:- mode('# indexed_clause'(A,B,C,D,E),(deref(A),uninit(B),uninit(C),
	deref(E)),((atom(A);structure(A)),ground(D),rderef(D),
	nonnegative(E)),true,n).
:- mode('# indexed_clause'(A,B,C,D,E,F,G,H),(deref(B),deref(C),deref(F),
	uninit(G),uninit(H)),(ground(A),rderef(A),integer(B),nonnegative(C),
	ground(D),rderef(D),ground(E),rderef(E),(atom(F);structure(F))),true,
	n).
:- mode('# indexed_clause'(A,B,C,D,E,F,G,H,I,J),(deref(B),deref(D),deref(E),
	deref(H),uninit(I),uninit(J)),(ground(A),rderef(A),integer(B),
	ground(C),rderef(C),integer(D),nonnegative(E),ground(F),rderef(F),
	ground(G),rderef(G),(atom(H);structure(H))),true,n).
:- mode('# hash_arg'(A,B),(deref(A),uninit(B)),nonvar(A),
	(nonnegative(B),deref(B)),n).
:- mode('# recorded 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),
	 (integer(A);atom(A);compound(A)),(nonnegative(C),deref(C)),n).
:- mode('# recorded'(A,B,C),(uninit(A),uninit(B)),(ground(C),rderef(C)),true,
	n).
:- mode('# recorded'(A,B,C,D,E,F),(deref(B),uninit(E),uninit(F)),(ground(A),
	rderef(A),nonnegative(B),ground(C),rderef(C),ground(D),rderef(D)),
	true,n).
:- mode('# sweep_call_stack'(A,B,C),deref(B),(ground(A),rderef(A),
	(B==record;B==clause),ground(C),rderef(C)),true,n).
/*
 * library/sources/Prolog/foreign_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

:- mode('@ prolog_address_to_c_address'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ prolog_integer_to_c_integer'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ prolog_name_to_c_string'(A,B),uninit_reg(B),
	(list(A),ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ prolog_term_to_c_word'(A,B),(deref(A),uninit_reg(B)),true,
	(ground(B),rderef(B)),y).
:- mode('@ reserve_c_integer'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- mode('@ call_c'(A,B,C,D),(deref(C),uninit_reg(D)),(ground(A),rderef(A),
	list(B),ground(B),rderef(B),nonnegative(C)),(ground(D),rderef(D)),n).
:- mode('@ c_address_to_prolog_address'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(ground(B),rderef(B)),y).
:- mode('@ c_integer_to_prolog_integer'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(integer(B),deref(B)),y).
:- mode('@ c_integer_output_to_prolog_integer'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(integer(B),deref(B)),y).
:- mode('@ c_vector_descriptor_address_to_prolog_list'(A,B),uninit_reg(B),
	(ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
:- mode('@ c_string_to_prolog_name'(A,B),uninit_reg(B),(ground(A),rderef(A)),
	(list(B),ground(B),rderef(B)),y).
/*
 * library/sources/Prolog/garbage_collect_mode.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('@ garbage_collect',true,true,true,y).
/*
 * library/sources/Prolog/input_output_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('@ get0'(A),uninit_reg(A),true,(integer(A),deref(A)),y).
:- mode('@ unget'(A),deref(A),integer(A),true,y).
:- mode('@ put'(A),deref(A),nonnegative(A),true,y).
/*
 * library/sources/Prolog/repeat_mode.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# repeat',true,true,true,n).
/*
 * library/sources/Prolog/terms_modes.pl is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

:- mode('# ensure_functor_block'(A,B,C,D),deref(D),(ground(A),rderef(A),
	ground(B),rderef(B),ground(C),rderef(C),integer(D),D>0),true,n).
:- mode('# get_atom'(A,B),(deref(A),uninit(B)),(list(A),ground(A)),
	(atom(B),deref(B)),n).
:- mode('# get_atom'(A,B,C,D,E),uninit(E),(ground(A),rderef(A),
	ground(C),rderef(C),list(D),ground(D),rderef(D)),true,n).
:- mode('# hash_name'(A,B,C,D),(deref(B),deref(C),uninit_reg(D)),
	(list(A),ground(A),rderef(A),nonnegative(B),nonnegative(C)),
	(nonnegative(D),deref(D)),y).
/*
 * y, the simple_call protocol flag, is a fib: C is not preserved.  This does
 * no harm ordinarily, but beware of cases like the following:
 *
 * foo(Name, HashTableSizeMinus1, Output) :-
 *	'# hash_name'(Name, HashTableSizeMinus1, 0, I),
 *	bar(Name, I, 0, Output).
 *
 * The third argument to bar/4 will not be set to 0 as it should be, because
 * the compiler believes r(2) remains 0 after the call to '# hash_name'/4.
 */
:- mode('# compare_addresses'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(atom(C),deref(C)),y).
:- macro(('# compare_addresses'(A,B,C) :-
	jump(nt,leu,A,B,L1),
	move(tatm^(>),C),
	jump(L3),
label(L1),
	jump(nt,eq,A,B,L2),
	move(tatm^(<),C),
	jump(L3),
label(L2),
	move(tatm^(=),C),
label(L3))).
:- mode('# compare_vars'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(atom(C),deref(C)),y).
:- macro(('# compare_vars'(A,B,C) :-
	jump(nt,leu,A,B,L1),
	move(tatm^(>),C),
	jump(L3),
label(L1),
	jump(nt,eq,A,B,L2),
	move(tatm^(<),C),
	jump(L3),
label(L2),
	move(tatm^(=),C),
label(L3))).
:- mode('# call_compiled'(A),deref(A),true,true,n).
:- macro(('# call_compiled'(A) :-
	jump_ind(A))).
:- mode('# get_top_level_choice_point'(A),uninit_reg(A),true,
	(ground(A),rderef(A)),y).
:- macro(('# get_top_level_choice_point'(A) :-
	move(r(top_level_b),A))).
:- mode('# set_top_level_choice_point'(A),deref(A),true,true,y).
:- macro(('# set_top_level_choice_point'(A) :-
	move(A,r(top_level_b)))).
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
:- mode('# bda_structure_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,y).
:- macro(('# bda_structure_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,tstr)),
	trail_bda(R0),
	pragma(tag(R0,tstr)),
	move(C,[R0]))).
:- mode('# bda_cons_car'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# bda_cons_car'(A,B) :-
	pragma(tag(A,tlst)),
	trail_bda(A),
	pragma(tag(A,tlst)),
	move(B,[A]))).
:- mode('# bda_cons_cdr'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# bda_cons_cdr'(A,B) :-
	adda(A,1,R0),
	pragma(tag(R0,tlst)),
	trail_bda(R0),
	pragma(tag(R0,tlst)),
	move(B,[R0]))).
:- mode('# sda_structure_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,y).
:- macro(('# sda_structure_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,tstr)),
	queue_sda(R0,C))).
:- mode('# sda_cons_car'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# sda_cons_car'(A,B) :-
	pragma(tag(A,tstr)),
	queue_sda(A,B))).
:- mode('# sda_cons_cdr'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# sda_cons_cdr'(A,B) :-
	adda(A,1,R0),
	pragma(tag(R0,tstr)),
	queue_sda(R0,B))).
:- mode('# step',true,true,true,y).
:- macro(('# step' :-
	step)).
:- mode('# make_ops_block'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- macro(('# make_ops_block'(A) :-
	move(r(system_heap_next),R0),
	adda(R0,6,r(system_heap_next)),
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
	move(R0,A))).
:- mode('# get_ops_block_args'(A,B,C,D),(deref(A),deref(B),uninit_reg(C),
	uninit_reg(D)),true,(atomic(C),deref(C),nonnegative(D),deref(D)),y).
:- macro(('# get_ops_block_args'(A,B,C,D) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0+0],C),
	pragma(tag(R0,0)),
	move([R0+1],D))).
:- mode('# set_ops_block_args'(A,B,C,D),(deref(A),deref(B),deref(C),deref(D)),
	true,true,y).
:- macro(('# set_ops_block_args'(A,B,C,D) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0+0]),
	pragma(tag(R0,0)),
	move(D,[R0+1]))).
:- mode('# make_state_block'(A,B,C,D,E,F),(deref(A),deref(B),deref(C),
	deref(D),deref(E),uninit_reg(F)),true,(ground(F),rderef(F)),y).
:- macro(('# make_state_block'(A,B,C,D,E,F) :-
	move(r(state_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,5,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(state_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(C,[R0+2]),
	pragma(tag(R0,0)),
	move(D,[R0+3]),
	pragma(tag(R0,0)),
	move(E,[R0+4]),
	move(R0,F))).
:- mode('# make_stream_block'(A,B,C,D,E,F,G,H),(deref(A),deref(B),deref(C),
	deref(D),deref(E),deref(F),deref(G),uninit_reg(H)),true,(ground(H),
	rderef(H)),y).
:- macro(('# make_stream_block'(A,B,C,D,E,F,G,H) :-
	move(r(stream_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,7,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(stream_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(C,[R0+2]),
	pragma(tag(R0,0)),
	move(D,[R0+3]),
	pragma(tag(R0,0)),
	move(E,[R0+4]),
	pragma(tag(R0,0)),
	move(F,[R0+5]),
	pragma(tag(R0,0)),
	move(G,[R0+6]),
	move(R0,H))).
:- mode('# make_terminal_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_terminal_block'(A,B,C,D) :-
	move(r(terminal_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,4,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(terminal_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+0]),
	pragma(tag(R0,0)),
	move(B,[R0+1]),
	pragma(tag(R0,0)),
	move(C,[R0+2]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+3]),
	move(R0,D))).
:- mode('# get_state_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_state_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_stream_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_stream_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# get_terminal_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_terminal_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).
:- mode('# set_state_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_state_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_stream_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_stream_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# set_terminal_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_terminal_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).
:- mode('# free_state_block'(A),deref(A),true,true,y).
:- macro(('# free_state_block'(A) :-
	pragma(tag(A,0)),
	move(r(state_block_free),[A]),
	move(A,r(state_block_free)))).
:- mode('# free_stream_block'(A),deref(A),true,true,y).
:- macro(('# free_stream_block'(A) :-
	pragma(tag(A,0)),
	move(r(stream_block_free),[A]),
	move(A,r(stream_block_free)))).
:- mode('# free_terminal_block'(A),deref(A),true,true,y).
:- macro(('# free_terminal_block'(A) :-
	pragma(tag(A,0)),
	move(r(terminal_block_free),[A]),
	move(A,r(terminal_block_free)))).
:- mode('# get_stream_list'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- macro(('# get_stream_list'(A) :-
	move(r(stream_list),A))).
:- mode('# set_stream_list'(A),deref(A),true,true,y).
:- macro(('# set_stream_list'(A) :-
	move(A,r(stream_list)))).
:- mode('# get_terminal_list'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- macro(('# get_terminal_list'(A) :-
	move(r(terminal_list),A))).
:- mode('# set_terminal_list'(A),deref(A),true,true,y).
:- macro(('# set_terminal_list'(A) :-
	move(A,r(terminal_list)))).
:- mode('# get_current_input_stream'(A),uninit_reg(A),true,(ground(A),
	rderef(A)),y).
:- macro(('# get_current_input_stream'(A) :-
	move(r(current_input_stream),A))).
:- mode('# set_current_input_stream'(A),deref(A),true,true,y).
:- macro(('# set_current_input_stream'(A) :-
	move(A,r(current_input_stream)))).
:- mode('# get_current_output_stream'(A),uninit_reg(A),true,(ground(A),
	rderef(A)),y).
:- macro(('# get_current_output_stream'(A) :-
	move(r(current_output_stream),A))).
:- mode('# set_current_output_stream'(A),deref(A),true,true,y).
:- macro(('# set_current_output_stream'(A) :-
	move(A,r(current_output_stream)))).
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
:- mode('$ expand_arithmetic'(A,B),uninit(B),true,true,n).
'$ expand_arithmetic'(Term, Term) :-
	var(Term), !.
'$ expand_arithmetic'((Head :- Body), (Head :- Body1)) :- !,
	'$ expand_arithmetic_1'(Body, Body1).
'$ expand_arithmetic'(Term, Term).
:- mode('$ expand_arithmetic_1'(A,B),uninit(B),true,true,n).
'$ expand_arithmetic_1'(Goal, Goal) :-
	var(Goal), !.
'$ expand_arithmetic_1'((A, B), (A1, B1)) :- !,
	'$ expand_arithmetic_1'(A, A1),
	'$ expand_arithmetic_1'(B, B1).
'$ expand_arithmetic_1'((A ; B), (A1 ; B1)) :- !,
	'$ expand_arithmetic_1'(A, A1),
	'$ expand_arithmetic_1'(B, B1).
'$ expand_arithmetic_1'((A -> B), (A1 -> B1)) :- !,
	'$ expand_arithmetic_1'(A, A1),
	'$ expand_arithmetic_1'(B, B1).
'$ expand_arithmetic_1'(\+ A, \+ A1) :- !,
	'$ expand_arithmetic_1'(A, A1).
'$ expand_arithmetic_1'(Goal, Goals) :-
	'$ expand_goal'(Goal, Goals).
:- mode('$ expand_goal'(A,B),(deref(A),uninit(B)),nonvar(A),true,n).
'$ expand_goal'(X is Expression, Goals) :- !,
	'$ expand_expression'(Expression, Goals, Expression1, Last),
	Last = '$ is'(X, Expression1).
'$ expand_goal'(X =:= Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ eq'(X1, Y1).
'$ expand_goal'(X =\= Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ ne'(X1, Y1).
'$ expand_goal'(X < Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ lt'(X1, Y1).
'$ expand_goal'(X >= Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ ge'(X1, Y1).
'$ expand_goal'(X > Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ gt'(X1, Y1).
'$ expand_goal'(X =< Y, Goals) :- !,
	'$ expand_expression'(X, Goals, X1, XLast),
	'$ expand_expression'(Y, XLast, Y1, YLast),
	YLast = '$ le'(X1, Y1).
'$ expand_goal'(Goal, Goal).
:- mode('$ expand_expression'(A,B,C,D),(deref(B),uninit(C),uninit(D)),var(B),
	(deref(C),var(D),deref(D)),n).
'$ expand_expression'(X, Last, X, Last) :-
	var(X), !.
'$ expand_expression'(-Y, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ neg'(Y1, X), Last).
'$ expand_expression'(Y+Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ add'(Y1, Z1, X), Last).
'$ expand_expression'(Y-Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ sub'(Y1, Z1, X), Last).
'$ expand_expression'(Y*Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ mul'(Y1, Z1, X), Last).
'$ expand_expression'(Y/Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ div'(Y1, Z1, X), Last).
'$ expand_expression'(Y//Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ quo'(Y1, Z1, X), Last).
'$ expand_expression'(Y mod Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ rem'(Y1, Z1, X), Last).
'$ expand_expression'(integer(Y), Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ int'(Y1, X), Last).
'$ expand_expression'(float(Y), Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ flt'(Y1, X), Last).
'$ expand_expression'(\(Y), Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	YLast = ('$ not'(Y1, X), Last).
'$ expand_expression'(Y /\ Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ and'(Y1, Z1, X), Last).
'$ expand_expression'(Y \/ Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ or'(Y1, Z1, X), Last).
'$ expand_expression'(Y << Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ sll'(Y1, Z1, X), Last).
'$ expand_expression'(Y >> Z, Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, Y1, YLast),
	'$ expand_expression'(Z, YLast, Z1, ZLast),
	ZLast = ('$ sra'(Y1, Z1, X), Last).
'$ expand_expression'([Y], Goals, X, Last) :- !,
	'$ expand_expression'(Y, Goals, X, Last).
'$ expand_expression'(X, Last, X, Last).
:- mode('$ is'(A,B),(deref(A),deref(B)),true,true,n).
'$ is'(X, Y) :-
	( nonvar(Y) ->
	    ( number(Y) ->
		X is Y
	    ; '$ handle_error'(150, [Y], '$ is'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ is'(X, Y))
	).
:- mode('$ eq'(A,B),(deref(A),deref(B)),true,true,n).
'$ eq'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X =:= Y
	    ; '$ handle_error'(150, [Y], '$ eq'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ eq'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ eq'(X, Y))
	).
:- mode('$ ne'(A,B),(deref(A),deref(B)),true,true,n).
'$ ne'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X =\= Y
	    ; '$ handle_error'(150, [Y], '$ ne'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ne'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ne'(X, Y))
	).
:- mode('$ lt'(A,B),(deref(A),deref(B)),true,true,n).
'$ lt'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X < Y
	    ; '$ handle_error'(150, [Y], '$ lt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ lt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ lt'(X, Y))
	).
:- mode('$ ge'(A,B),(deref(A),deref(B)),true,true,n).
'$ ge'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X >= Y
	    ; '$ handle_error'(150, [Y], '$ ge'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ge'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ge'(X, Y))
	).
:- mode('$ gt'(A,B),(deref(A),deref(B)),true,true,n).
'$ gt'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X > Y
	    ; '$ handle_error'(150, [Y], '$ gt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ gt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ gt'(X, Y))
	).
:- mode('$ le'(A,B),(deref(A),deref(B)),true,true,n).
'$ le'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( number(X) ->
	    ( number(Y) ->
		X =< Y
	    ; '$ handle_error'(150, [Y], '$ le'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ le'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ le'(X, Y))
	).
:- mode('$ neg'(A,B),(deref(A),deref(B)),true,true,n).
'$ neg'(Y, X) :-
	( nonvar(Y) ->
	    ( number(Y) ->
		X is -Y
	    ; '$ handle_error'(150, [Y], '$ neg'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ neg'(Y, X))
	).
:- mode('$ add'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ add'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
		X is Y+Z
	    ; '$ handle_error'(150, [Z], '$ add'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ add'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ add'(Y, Z, X))
	).
:- mode('$ sub'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ sub'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
		X is Y-Z
	    ; '$ handle_error'(150, [Z], '$ sub'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ sub'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ sub'(Y, Z, X))
	).
:- mode('$ mul'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ mul'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
		X is Y*Z
	    ; '$ handle_error'(150, [Z], '$ mul'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ mul'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ mul'(Y, Z, X))
	).
:- mode('$ div'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ div'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( number(Y) ->
	    ( number(Z) ->
	    ( Z =\= 0 ->
		X is Y/Z
	    ; '$ handle_error'(155, [Y/Z], '$ div'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Z], '$ div'(Y, Z, X))
	    )
	    ; '$ handle_error'(150, [Y], '$ div'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ div'(Y, Z, X))
	).
:- mode('$ quo'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ quo'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		X is Y//Z
	    ; '$ handle_error'(105, [Y//Z], '$ quo'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Z], '$ quo'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ quo'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ quo'(Y, Z, X))
	).
:- mode('$ rem'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ rem'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		X is Y mod Z
	    ; '$ handle_error'(105, [Y mod Z], '$ rem'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Z], '$ rem'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ rem'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ rem'(Y, Z, X))
	).
:- mode('$ int'(A,B),(deref(A),deref(B)),true,true,n).
'$ int'(Y, X) :-
	( nonvar(Y) ->
	    ( number(Y) ->
		X is integer(Y)
	    ; '$ handle_error'(150, [Y], '$ int'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ int'(Y, X))
	).
:- mode('$ flt'(A,B),(deref(A),deref(B)),true,true,n).
'$ flt'(Y, X) :-
	( nonvar(Y) ->
	    ( number(Y) ->
		X is float(Y)
	    ; '$ handle_error'(150, [Y], '$ flt'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ flt'(Y, X))
	).
:- mode('$ not'(A,B),(deref(A),deref(B)),true,true,n).
'$ not'(Y, X) :-
	( nonvar(Y) ->
	    ( integer(Y) ->
		X is \(Y)
	    ; '$ handle_error'(100, [Y], '$ not'(Y, X))
	    )
	; '$ handle_error'(500, [], '$ not'(Y, X))
	).
:- mode('$ and'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ and'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y /\ Z
	    ; '$ handle_error'(100, [Z], '$ and'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ and'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ and'(Y, Z, X))
	).
:- mode('$ or'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ or'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y \/ Z
	    ; '$ handle_error'(100, [Z], '$ or'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ or'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ or'(Y, Z, X))
	).
:- mode('$ sll'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ sll'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y << Z
	    ; '$ handle_error'(100, [Z], '$ sll'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ sll'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ sll'(Y, Z, X))
	).
:- mode('$ sra'(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
'$ sra'(Y, Z, X) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		X is Y >> Z
	    ; '$ handle_error'(100, [Z], '$ sra'(Y, Z, X))
	    )
	    ; '$ handle_error'(100, [Y], '$ sra'(Y, Z, X))
	    )
	; '$ handle_error'(500, [], '$ sra'(Y, Z, X))
	).
:- mode('$ integer_is'(A,B),uninit(A),ground(B),integer(A),n).
'$ integer_is'(X, X) :-
	integer(X).
'$ integer_is'(X, -Y) :-
	'$ integer_is'(Y1, Y),
	X is -Y1.
'$ integer_is'(X, Y+Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1+Z1.
'$ integer_is'(X, Y-Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1-Z1.
'$ integer_is'(X, Y*Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1*Z1.
'$ integer_is'(X, Y//Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	Z1 =\= 0,
	X is Y1//Z1.
'$ integer_is'(X, Y mod Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	Z1 =\= 0,
	X is Y1 mod Z1.
'$ integer_is'(X, integer(Y)) :-
	'$ integer_is'(X, Y).
'$ integer_is'(X, \(Y)) :-
	'$ integer_is'(Y1, Y),
	X is \(Y1).
'$ integer_is'(X, Y /\ Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 /\ Z1.
'$ integer_is'(X, Y \/ Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 \/ Z1.
'$ integer_is'(X, Y << Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 << Z1.
'$ integer_is'(X, Y >> Z) :-
	'$ integer_is'(Y1, Y),
	'$ integer_is'(Z1, Z),
	X is Y1 >> Z1.
'$ integer_is'(X, [Y]) :-
	'$ integer_is'(X, Y).
:- entry(A is B,(deref(A),deref(B)),true,true,n).
X is Expression :-
	var(X),
	'$ is *1'(X1, Expression), X = X1.
X is Expression :-
	number(X),
	'$ is *1'(X1, Expression), X =:= X1.
:- mode('$ is *1'(A,B),(uninit(A),deref(B)),true,true,n).
'$ is *1'(X, Expression) :-
	( ground(Expression) ->
	    ( '$ is_1'(X, Expression) ->
		true
	    ; '$ handle_error'(155, [Expression], _ is Expression)
	    )
	; '$ handle_error'(500, [], _ is Expression)
	).
:- entry(A=:=B,(deref(A),deref(B)),true,true,n).
X =:= Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 =:= Y1
	    ; '$ handle_error'(155, [Y], X =:= Y)
	    )
	    ; '$ handle_error'(155, [X], X =:= Y)
	    )
	; '$ handle_error'(500, [], X =:= Y)
	).
:- entry(A=\=B,(deref(A),deref(B)),true,true,n).
X =\= Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 =\= Y1
	    ; '$ handle_error'(155, [Y], X =\= Y)
	    )
	    ; '$ handle_error'(155, [X], X =\= Y)
	    )
	; '$ handle_error'(500, [], X =\= Y)
	).
:- entry(A<B,(deref(A),deref(B)),true,true,n).
X < Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 < Y1
	    ; '$ handle_error'(155, [Y], X < Y)
	    )
	    ; '$ handle_error'(155, [X], X < Y)
	    )
	; '$ handle_error'(500, [], X < Y)
	).
:- entry(A>=B,(deref(A),deref(B)),true,true,n).
X >= Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 >= Y1
	    ; '$ handle_error'(155, [Y], X >= Y)
	    )
	    ; '$ handle_error'(155, [X], X >= Y)
	    )
	; '$ handle_error'(500, [], X >= Y)
	).
:- entry(A>B,(deref(A),deref(B)),true,true,n).
X > Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 > Y1
	    ; '$ handle_error'(155, [Y], X > Y)
	    )
	    ; '$ handle_error'(155, [X], X > Y)
	    )
	; '$ handle_error'(500, [], X > Y)
	).
:- entry(A=<B,(deref(A),deref(B)),true,true,n).
X =< Y :-
	( ground(X),
	  ground(Y) ->
	    ( '$ is_1'(X1, X) ->
	    ( '$ is_1'(Y1, Y) ->
		X1 =< Y1
	    ; '$ handle_error'(155, [Y], X =< Y)
	    )
	    ; '$ handle_error'(155, [X], X =< Y)
	    )
	; '$ handle_error'(500, [], X =< Y)
	).
:- mode('$ is_1'(A,B),uninit(A),ground(B),number(A),n).
'$ is_1'(X, X) :-
	number(X).
'$ is_1'(X, -Y) :-
	'$ is_1'(Y1, Y),
	X is -Y1.
'$ is_1'(X, Y+Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	X is Y1+Z1.
'$ is_1'(X, Y-Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	X is Y1-Z1.
'$ is_1'(X, Y*Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	X is Y1*Z1.
'$ is_1'(X, Y/Z) :-
	'$ is_1'(Y1, Y),
	'$ is_1'(Z1, Z),
	Z1 =\= 0,
	X is Y1/Z1.
'$ is_1'(X, Y//Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	Z1 =\= 0,
	X is Y1//Z1.
'$ is_1'(X, Y mod Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	Z1 =\= 0,
	X is Y1 mod Z1.
'$ is_1'(X, integer(Y)) :-
	'$ is_1'(Y1, Y),
	X is integer(Y1).
'$ is_1'(X, float(Y)) :-
	'$ is_1'(Y1, Y),
	X is float(Y1).
'$ is_1'(X, \(Y)) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	X is \(Y1).
'$ is_1'(X, Y /\ Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 /\ Z1.
'$ is_1'(X, Y \/ Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 \/ Z1.
'$ is_1'(X, Y << Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 << Z1.
'$ is_1'(X, Y >> Z) :-
	'$ is_1'(Y1, Y),
	integer(Y1),
	'$ is_1'(Z1, Z),
	integer(Z1),
	X is Y1 >> Z1.
'$ is_1'(X, [Y]) :-
	'$ is_1'(X, Y).
:- entry(A==B,(deref(A),deref(B)),true,(A==B,deref(A),deref(B)),n).
Term1 == Term2 :- '$ compare 1'(=, Term1, Term2).
:- entry(A\==B,(deref(A),deref(B)),true,(A\==B,deref(A),deref(B)),n).
Term1 \== Term2 :- \+ '$ compare 1'(=, Term1, Term2).
:- entry(A@<B,(deref(A),deref(B)),true,(A@<B,deref(A),deref(B)),n).
Term1 @< Term2 :- '$ compare 1'(<, Term1, Term2).
:- entry(A@>=B,(deref(A),deref(B)),true,(A@>=B,deref(A),deref(B)),n).
Term1 @>= Term2 :- \+ '$ compare 1'(<, Term1, Term2).
:- entry(A@>B,(deref(A),deref(B)),true,(A@>B,deref(A),deref(B)),n).
Term1 @> Term2 :- '$ compare 1'(>, Term1, Term2).
:- entry(A@=<B,(deref(A),deref(B)),true,(A@=<B,deref(A),deref(B)),n).
Term1 @=< Term2 :- \+ '$ compare 1'(>, Term1, Term2).
:- entry(compare(A,B,C),(deref(A),deref(B),deref(C)),true,((A== >;A== <;A== =),
	 deref(B),deref(C)),n).
compare(Relation, Term1, Term2) :-
	var(Relation), !,
	'$ compare *1'(X, Term1, Term2), Relation = X.
compare(>, Term1, Term2) :- !,
	'$ compare 1'(>, Term1, Term2).
compare(<, Term1, Term2) :- !,
	'$ compare 1'(<, Term1, Term2).
compare(=, Term1, Term2) :- !,
	'$ compare 1'(=, Term1, Term2).
compare(Relation, Term1, Term2) :-
	'$ handle_error'(210, [Relation], compare(Relation, Term1, Term2)).
:- entry('$ compare *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	 ((A== >;A== <;A== =),deref(A),deref(B),deref(C)),n).
'$ compare *1'(Relation, Term1, Term2) :-
	'# type_number'(Term1, TypeNumber1),
	'# type_number'(Term2, TypeNumber2),
	( TypeNumber1 > TypeNumber2 ->
	    Relation = >
	; TypeNumber1 < TypeNumber2 ->
	    Relation = <
	; '# compare'(TypeNumber1, Relation, Term1, Term2)
	).
:- entry('$ compare 1'(A,B,C),(deref(A),deref(B),deref(C)),(A== >;A== <;A== =),
	 (deref(B),deref(C)),n).
'$ compare 1'(Relation, Term1, Term2) :-
	'# type_number'(Term1, TypeNumber1),
	'# type_number'(Term2, TypeNumber2),
	( TypeNumber1 > TypeNumber2 ->
	    Relation == >
	; TypeNumber1 < TypeNumber2 ->
	    Relation == <
	; '# compare'(TypeNumber1, X, Term1, Term2), Relation = X
	).
:- entry(sort(A,B),(deref(A),deref(B)),true,list(B),n).
sort(List, Sorted) :-
	is_proper_list(List), !,
	'$ sort 1'(List, Sorted).
sort(List, Sorted) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], sort(List, Sorted)).
sort(List, Sorted) :-
	'$ handle_error'(185, [List], sort(List, Sorted)).
:- mode('$ sort 1'(A,B),(deref(A),deref(B)),list(A),list(B),n).
'$ sort 1'(List, Sorted) :-
	is_list(Sorted), !,
	'$ sort 1 *2'(List, X), Sorted = X.
'$ sort 1'(List, Sorted) :-
	'$ handle_error'(175, [Sorted], sort(List, Sorted)).
:- entry('$ sort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).
'$ sort *2'(List, Sorted) :-
	is_proper_list(List), !,
	'$ sort 1 *2'(List, Sorted).
'$ sort *2'(List, _) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], sort(List, _)).
'$ sort *2'(List, _) :-
	'$ handle_error'(185, [List], sort(List, _)).
:- mode('$ sort 1 *2'(A,B),(deref(A),uninit(B)),list(A),list(B),n).
'$ sort 1 *2'(List, Sorted) :-
	'$ sort'(0, <, List, Sorted).
:- entry(msort(A,B),(deref(A),deref(B)),true,list(B),n).
msort(List, Sorted) :-
	is_proper_list(List), !,
	'$ msort 1'(List, Sorted).
msort(List, Sorted) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], msort(List, Sorted)).
msort(List, Sorted) :-
	'$ handle_error'(185, [List], msort(List, Sorted)).
:- mode('$ msort 1'(A,B),(deref(A),deref(B)),list(A),list(B),n).
'$ msort 1'(List, Sorted) :-
	is_list(Sorted), !,
	'$ msort 1 *2'(List, X), Sorted = X.
'$ msort 1'(List, Sorted) :-
	'$ handle_error'(175, [Sorted], msort(List, Sorted)).
:- entry('$ msort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).
'$ msort *2'(List, Sorted) :-
	is_proper_list(List), !,
	'$ msort 1 *2'(List, Sorted).
'$ msort *2'(List, _) :-
	is_partial_list(List), !,
	'$ handle_error'(500, [], msort(List, _)).
'$ msort *2'(List, _) :-
	'$ handle_error'(185, [List], msort(List, _)).
:- mode('$ msort 1 *2'(A,B),(deref(A),uninit(B)),list(A),list(B),n).
'$ msort 1 *2'(List, Sorted) :-
	'$ sort'(0, =<, List, Sorted).
:- entry(keysort(A,B),(deref(A),deref(B)),true,list(B),n).
keysort(List, Sorted) :-
	'$ is_proper_key-value_list'(List), !,
	'$ keysort 1'(List, Sorted).
keysort(List, Sorted) :-
	'$ is_partial_key-value_list'(List), !,
	'$ handle_error'(500, [], keysort(List, Sorted)).
keysort(List, Sorted) :-
	'$ handle_error'(220, [List], keysort(List, Sorted)).
:- mode('$ keysort 1'(A,B),(deref(A),deref(B)),list(A),list(B),n).
'$ keysort 1'(List, Sorted) :-
	is_list(Sorted), !,
	'$ keysort 1 *2'(List, X), Sorted = X.
'$ keysort 1'(List, Sorted) :-
	'$ handle_error'(175, [Sorted], keysort(List, Sorted)).
:- entry('$ keysort *2'(A,B),(deref(A),uninit(B)),true,list(B),n).
'$ keysort *2'(List, Sorted) :-
	'$ is_proper_key-value_list'(List), !,
	'$ keysort 1 *2'(List, Sorted).
'$ keysort *2'(List, _) :-
	'$ is_partial_key-value_list'(List), !,
	'$ handle_error'(500, [], keysort(List, _)).
'$ keysort *2'(List, _) :-
	'$ handle_error'(220, [List], keysort(List, _)).
:- mode('$ keysort 1 *2'(A,B),(deref(A),uninit(B)),list(A),list(B),n).
'$ keysort 1 *2'(List, Sorted) :-
	'$ sort'(1, =<, List, Sorted).
:- mode('$ is_key-value_list'(A),deref(A),true,((list(A);var(A)),deref(A)),n).
'$ is_key-value_list'(X) :-
        var(X), !.
'$ is_key-value_list'([]).
'$ is_key-value_list'([X|Xs]) :-
	var(X), !,
	'$ is_key-value_list'(Xs).
'$ is_key-value_list'([_-_|Xs]) :-
	'$ is_key-value_list'(Xs).
:- mode('$ is_partial_key-value_list'(A),deref(A),true,
	((cons(A);var(A)),deref(A)),n).
'$ is_partial_key-value_list'(X) :-
        var(X), !.
'$ is_partial_key-value_list'([X|Xs]) :-
	var(X), !,
	'$ is_key-value_list'(Xs).
'$ is_partial_key-value_list'([_-_|Xs]) :-
	'$ is_partial_key-value_list'(Xs).
:- mode('$ is_proper_key-value_list'(A),deref(A),true,(list(A),deref(A)),n).
'$ is_proper_key-value_list'(X) :-
	var(X), !,
	fail.
'$ is_proper_key-value_list'([]).
'$ is_proper_key-value_list'([X|_]) :-
	var(X), !,
	fail.
'$ is_proper_key-value_list'([_-_|Xs]) :-
        '$ is_proper_key-value_list'(Xs).
:- mode('$ sort'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(nonnegative(A),atom(B),list(C),ground(C)),list(D),n).
'$ sort'(_, _, [], []).
'$ sort'(_, _, [X], [X]).
'$ sort'(KeyPosition, Order, [X1,X2|L], S) :-
	'$ halve'(L, [X2|L], F0, B0),
	'$ sort'(KeyPosition, Order, [X1|F0], F),
	'$ sort'(KeyPosition, Order, B0, B),
	'# merge'(KeyPosition, Order, F, B, S).
:- mode('$ halve'(A,B,C,D),(uninit(C),uninit(D)),(list(A),ground(A),
	list(B),ground(B)),(list(C),deref(C),list(D)),n).
'$ halve'([], B, [], B).
'$ halve'([_], B, [], B).
'$ halve'([_,_|L], [X|T], [X|F], B) :-
	'$ halve'(L, T, F, B).
:- entry('$ sense'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	 ((A== >;A== <;A== >=;A== =<),(B== >;B== <;B== =)),
	 ((C=:=0;C=:=1;C=:=2),deref(C)),n).
'$ sense'(>,  >, 1).
'$ sense'(>,  <, 2).
'$ sense'(>,  =, 0).
'$ sense'(<,  >, 2).
'$ sense'(<,  <, 1).
'$ sense'(<,  =, 0).
'$ sense'(>=, >, 1).
'$ sense'(>=, <, 2).
'$ sense'(>=, =, 1).
'$ sense'(=<, >, 2).
'$ sense'(=<, <, 1).
'$ sense'(=<, =, 1).
:- entry(call(A),deref(A),true,deref(A),n).
call(Goal) :-
	'$ call'(Goal, Rest),
	( nonvar(Rest), !,
	  call(Rest)
	; true
	).
:- mode('$ call'(A,B),(deref(A),uninit(B)),true,(deref(A),deref(B)),n).
'$ call'(Goal, _) :-
	var(Goal), !,
	'$ handle_error'(500, [], call(Goal)).
'$ call'(Goal, _) :-
	number(Goal), !,
	'$ handle_error'(230, [Goal], call(Goal)).
'$ call'((A, B), Rest) :- !,
	'$ call'(A, Rest0),
	( nonvar(Rest0) ->
	    Rest = (Rest0, B)
	; '$ call'(B, Rest)
	).
'$ call'((A ; B), Rest) :- !,
	'$ call_disjunction'(A, B, Rest).
'$ call'((A -> B), Rest) :- !,
	'$ call_disjunction'((A -> B), fail, Rest).
'$ call'(\+ A, Rest) :- !,
	'$ call_disjunction'((A -> fail), true, Rest).
'$ call'(!, true) :- !.
'$ call'(op(Precedence, Type, Ops), _) :- !,
	op(Precedence, Type, Ops).
'$ call'(current_op(Precedence, Type, Op), _) :- !,
	current_op(Precedence, Type, Op).
'$ call'(error_data(ErrorNumber, ErrorPhrase, DetailTemplate, Action), _) :- !,
	error_data(ErrorNumber, ErrorPhrase, DetailTemplate, Action).
'$ call'(unknown_predicate_condition(ErrorNumber), _) :- !,
	unknown_predicate_condition(ErrorNumber).
'$ call'(type_failure_condition(ErrorNumber), _) :- !,
	type_failure_condition(ErrorNumber).
'$ call'(file_error_condition(ErrorNumber), _) :- !,
	file_error_condition(ErrorNumber).
'$ call'(consult(Files), _) :- !,
	consult(Files).
'$ call'(reconsult(Files), _) :- !,
	reconsult(Files).
'$ call'([File|Files], _) :- !,
	[File|Files].
'$ call'(ensure_loaded(Files), _) :- !,
	ensure_loaded(Files).
'$ call'(source_file(AbsoluteFile), _) :- !,
	source_file(AbsoluteFile).
'$ call'(source_file(Head, AbsoluteFile), _) :- !,
	source_file(Head, AbsoluteFile).
'$ call'(call(Goal), _) :- !,
	call(Goal).
'$ call'(true, _) :- !,
	true.
'$ call'(otherwise, _) :- !,
	otherwise.
'$ call'(fail, _) :- !,
	fail.
'$ call'(false, _) :- !,
	false.
'$ call'(repeat, _) :- !,
	repeat.
'$ call'(break, _) :- !,
	break.
'$ call'(abort, _) :- !,
	abort.
'$ call'(halt, _) :- !,
	halt.
'$ call'(read(Term), _) :- !,
	read(Term).
'$ call'(read(Stream, Term), _) :- !,
	read(Stream, Term).
'$ call'(write(Term), _) :- !,
	write(Term).
'$ call'(write(Stream, Term), _) :- !,
	write(Stream, Term).
'$ call'(writeq(Term), _) :- !,
	writeq(Term).
'$ call'(writeq(Stream, Term), _) :- !,
	writeq(Stream, Term).
'$ call'(write_canonical(Term), _) :- !,
	write_canonical(Term).
'$ call'(write_canonical(Stream, Term), _) :- !,
	write_canonical(Stream, Term).
'$ call'(print(Term), _) :- !,
	print(Term).
'$ call'(print(Stream, Term), _) :- !,
	print(Stream, Term).
'$ call'(display(Term), _) :- !,
	display(Term).
'$ call'(portray_clause(Clause), _) :- !,
	portray_clause(Clause).
'$ call'(format(Control, Args), _) :- !,
	format(Control, Args).
'$ call'(format(Stream, Control, Args), _) :- !,
	format(Stream, Control, Args).
'$ call'(get0(Char), _) :- !,
	get0(Char).
'$ call'(get0(Stream, Char), _) :- !,
	get0(Stream, Char).
'$ call'(get(Char), _) :- !,
	get(Char).
'$ call'(get(Stream, Char), _) :- !,
	get(Stream, Char).
'$ call'(skip(Number), _) :- !,
	skip(Number).
'$ call'(skip(Stream, Number), _) :- !,
	skip(Stream, Number).
'$ call'(put(Number), _) :- !,
	put(Number).
'$ call'(put(Stream, Number), _) :- !,
	put(Stream, Number).
'$ call'(nl, _) :- !,
	nl.
'$ call'(nl(Stream), _) :- !,
	nl(Stream).
'$ call'(tab(Number), _) :- !,
	tab(Number).
'$ call'(tab(Stream, Number), _) :- !,
	tab(Stream, Number).
'$ call'(prompt(Old, New), _) :- !,
	prompt(Old, New).
'$ call'(open(FileName, Mode, Stream), _) :- !,
	open(FileName, Mode, Stream).
'$ call'(open_null_stream(Stream), _) :- !,
	open_null_stream(Stream).
'$ call'(set_input(Stream), _) :- !,
	set_input(Stream).
'$ call'(set_output(Stream), _) :- !,
	set_output(Stream).
'$ call'(current_input(Stream), _) :- !,
	current_input(Stream).
'$ call'(current_output(Stream), _) :- !,
	current_output(Stream).
'$ call'(flush_output(Stream), _) :- !,
	flush_output(Stream).
'$ call'(close(FileNameOrStream), _) :- !,
	close(FileNameOrStream).
'$ call'(current_stream(AbsoluteFileName, Mode, Stream), _) :- !,
	current_stream(AbsoluteFileName, Mode, Stream).
'$ call'(character_count(Stream, CharacterCount), _) :- !,
	character_count(Stream, CharacterCount).
'$ call'(line_count(Stream, LineCount), _) :- !,
	line_count(Stream, LineCount).
'$ call'(line_position(Stream, LinePosition), _) :- !,
	line_position(Stream, LinePosition).
'$ call'(absolute_file_name(FileName, AbsoluteFileName), _) :- !,
	absolute_file_name(FileName, AbsoluteFileName).
'$ call'(see(FileNameOrStream), _) :- !,
	see(FileNameOrStream).
'$ call'(tell(FileNameOrStream), _) :- !,
	tell(FileNameOrStream).
'$ call'(seeing(FileNameOrStream), _) :- !,
	seeing(FileNameOrStream).
'$ call'(telling(FileNameOrStream), _) :- !,
	telling(FileNameOrStream).
'$ call'(seen, _) :- !,
	seen.
'$ call'(told, _) :- !,
	told.
'$ call'(ttyget0(Char), _) :- !,
	ttyget0(Char).
'$ call'(ttyget(Char), _) :- !,
	ttyget(Char).
'$ call'(ttyskip(Number), _) :- !,
	ttyskip(Number).
'$ call'(ttyput(Number), _) :- !,
	ttyput(Number).
'$ call'(ttynl, _) :- !,
	ttynl.
'$ call'(ttytab(Number), _) :- !,
	ttytab(Number).
'$ call'(ttyflush, _) :- !,
	ttyflush.
'$ call'('$ is'(X, Y), _) :- !,
	'$ is'(X, Y).
'$ call'('$ eq'(X, Y), _) :- !,
	'$ eq'(X, Y).
'$ call'('$ ne'(X, Y), _) :- !,
	'$ ne'(X, Y).
'$ call'('$ lt'(X, Y), _) :- !,
	'$ lt'(X, Y).
'$ call'('$ ge'(X, Y), _) :- !,
	'$ ge'(X, Y).
'$ call'('$ gt'(X, Y), _) :- !,
	'$ gt'(X, Y).
'$ call'('$ le'(X, Y), _) :- !,
	'$ le'(X, Y).
'$ call'('$ neg'(Y, X), _) :- !,
	'$ neg'(Y, X).
'$ call'('$ add'(Y, Z, X), _) :- !,
	'$ add'(Y, Z, X).
'$ call'('$ sub'(Y, Z, X), _) :- !,
	'$ sub'(Y, Z, X).
'$ call'('$ mul'(Y, Z, X), _) :- !,
	'$ mul'(Y, Z, X).
'$ call'('$ div'(Y, Z, X), _) :- !,
	'$ div'(Y, Z, X).
'$ call'('$ quo'(Y, Z, X), _) :- !,
	'$ quo'(Y, Z, X).
'$ call'('$ rem'(Y, Z, X), _) :- !,
	'$ rem'(Y, Z, X).
'$ call'('$ int'(Y, X), _) :- !,
	'$ int'(Y, X).
'$ call'('$ flt'(Y, X), _) :- !,
	'$ flt'(Y, X).
'$ call'('$ not'(Y, X), _) :- !,
	'$ not'(Y, X).
'$ call'('$ and'(Y, Z, X), _) :- !,
	'$ and'(Y, Z, X).
'$ call'('$ or'(Y, Z, X), _) :- !,
	'$ or'(Y, Z, X).
'$ call'('$ sll'(Y, Z, X), _) :- !,
	'$ sll'(Y, Z, X).
'$ call'('$ sra'(Y, Z, X), _) :- !,
	'$ sra'(Y, Z, X).
'$ call'(var(Term), _) :- !,
	var(Term).
'$ call'(nonvar(Term), _) :- !,
	nonvar(Term).
'$ call'(atom(Term), _) :- !,
	atom(Term).
'$ call'(atomic(Term), _) :- !,
	atomic(Term).
'$ call'(compound(Term), _) :- !,
	compound(Term).
'$ call'(cons(Term), _) :- !,
	cons(Term).
'$ call'(denumerable(Term), _) :- !,
	denumerable(Term).
'$ call'(float(Term), _) :- !,
	float(Term).
'$ call'(ground(Term), _) :- !,
	ground(Term).
'$ call'(integer(Term), _) :- !,
	integer(Term).
'$ call'(list(Term), _) :- !,
	list(Term).
'$ call'(negative(Term), _) :- !,
	negative(Term).
'$ call'(nil(Term), _) :- !,
	nil(Term).
'$ call'(nonnegative(Term), _) :- !,
	nonnegative(Term).
'$ call'(number(Term), _) :- !,
	number(Term).
'$ call'(simple(Term), _) :- !,
	simple(Term).
'$ call'(structure(Term), _) :- !,
	structure(Term).
'$ call'(is_list(Term), _) :- !,
	is_list(Term).
'$ call'(is_partial_list(Term), _) :- !,
	is_partial_list(Term).
'$ call'(is_proper_list(Term), _) :- !,
	is_proper_list(Term).
'$ call'(Term1 = Term2, _) :- !,
	Term1 = Term2.
'$ call'(functor(Term, Symbol, Arity), _) :- !,
	functor(Term, Symbol, Arity).
'$ call'(arg(Number, Term, Arg), _) :- !,
	arg(Number, Term, Arg).
'$ call'(setarg(Number, Term, Arg), _) :- !,
	setarg(Number, Term, Arg).
'$ call'(steparg(Number, Term, Arg), _) :- !,
	steparg(Number, Term, Arg).
'$ call'(step, _) :- !,
	step.
'$ call'(Term =.. List, _) :- !,
	Term =.. List.
'$ call'(length(List, Length), _) :- !,
	length(List, Length).
'$ call'(atom_chars(Atom, Chars), _) :- !,
	atom_chars(Atom, Chars).
'$ call'(number_chars(Number, Chars), _) :- !,
	number_chars(Number, Chars).
'$ call'(name(Constant, Chars), _) :- !,
	name(Constant, Chars).
'$ call'(numbervars(Term, FirstVar, LastVar), _) :- !,
	numbervars(Term, FirstVar, LastVar).
'$ call'(copy_term(Term, Copy), _) :- !,
	copy_term(Term, Copy).
'$ call'(Term1 == Term2, _) :- !,
	Term1 == Term2.
'$ call'(Term1 \== Term2, _) :- !,
	Term1 \== Term2.
'$ call'(Term1 @< Term2, _) :- !,
	Term1 @< Term2.
'$ call'(Term1 @>= Term2, _) :- !,
	Term1 @>= Term2.
'$ call'(Term1 @> Term2, _) :- !,
	Term1 @> Term2.
'$ call'(Term1 @=< Term2, _) :- !,
	Term1 @=< Term2.
'$ call'(compare(Relation, Term1, Term2), _) :- !,
	compare(Relation, Term1, Term2).
'$ call'(sort(List, Sorted), _) :- !,
	sort(List, Sorted).
'$ call'(msort(List, Sorted), _) :- !,
	msort(List, Sorted).
'$ call'(keysort(List, Sorted), _) :- !,
	keysort(List, Sorted).
'$ call'(current_atom(Atom), _) :- !,
	current_atom(Atom).
'$ call'(current_predicate(Symbol, Head), _) :- !,
	current_predicate(Symbol, Head).
'$ call'(predicate_property(Head, Property), _) :- !,
	predicate_property(Head, Property).
'$ call'(listing, _) :- !,
	listing.
'$ call'(listing(Predicates), _) :- !,
	listing(Predicates).
'$ call'(prolog_flag(Flag, Old, New), _) :- !,
	prolog_flag(Flag, Old, New).
'$ call'(prolog_flag(Flag, Value), _) :- !,
	prolog_flag(Flag, Value).
'$ call'(unknown(Old, New), _) :- !,
	unknown(Old, New).
'$ call'(fileerrors, _) :- !,
	fileerrors.
'$ call'(nofileerrors, _) :- !,
	nofileerrors.
'$ call'(erase(Ref), _) :- !,
	erase(Ref).
'$ call'(instance(Ref, Instance), _) :- !,
	instance(Ref, Instance).
'$ call'(assert(Clause), _) :- !,
	assert(Clause).
'$ call'(assert(Clause, Ref), _) :- !,
	assert(Clause, Ref).
'$ call'(asserta(Clause), _) :- !,
	asserta(Clause).
'$ call'(asserta(Clause, Ref), _) :- !,
	asserta(Clause, Ref).
'$ call'(assertz(Clause), _) :- !,
	assertz(Clause).
'$ call'(assertz(Clause, Ref), _) :- !,
	assertz(Clause, Ref).
'$ call'(clause(Head, Body), _) :- !,
	clause(Head, Body).
'$ call'(clause(Head, Body, Ref), _) :- !,
	clause(Head, Body, Ref).
'$ call'(retract(Clause), _) :- !,
	retract(Clause).
'$ call'(retractall(Head), _) :- !,
	retractall(Head).
'$ call'(abolish(Predicates), _) :- !,
	abolish(Predicates).
'$ call'(abolish(Symbol, Arity), _) :- !,
	abolish(Symbol, Arity).
'$ call'(recorda(Key, Term, Ref), _) :- !,
	recorda(Key, Term, Ref).
'$ call'(recordz(Key, Term, Ref), _) :- !,
	recordz(Key, Term, Ref).
'$ call'(recorded(Key, Term, Ref), _) :- !,
	recorded(Key, Term, Ref).
'$ call'(current_key(KeyName, KeyTerm), _) :- !,
	current_key(KeyName, KeyTerm).
'$ call'(setof(Template, Generator, Set), _) :- !,
	setof(Template, Generator, Set).
'$ call'(bagof(Template, Generator, Set), _) :- !,
	bagof(Template, Generator, Set).
'$ call'(findall(Template, Generator, List), _) :- !,
	findall(Template, Generator, List).
'$ call'(_^Goal, _) :- !,
	call(Goal).
'$ call'(expand_term(Term, Term1), _) :- !,
	expand_term(Term, Term1).
'$ call'(phrase(Form, List), _) :- !,
	phrase(Form, List).
'$ call'(phrase(Form, List, Rest), _) :- !,
	phrase(Form, List, Rest).
'$ call'('C'(S0, X, S1), _) :- !,
	S0 = [X|S1].
'$ call'(unix(Specifier), _) :- !,
	unix(Specifier).
'$ call'(garbage_collect, _) :- !,
	garbage_collect.
'$ call'(Goal, _) :-
	'$ predicate_property 1 *2'(Goal, Property),
	( Property == (dynamic), !,
	  '$ call_dynamic'(Goal)
	; Property == compiled, !,
	  '$ call_compiled'(Goal)
	; Property == foreign, !,
	  '$ call_foreign'(Goal)
	).
'$ call'(Goal, _) :-
	'$ functor 1 *2 *3'(Goal, Symbol, Arity),
	'$ handle_error'(0, Symbol/Arity, call(Goal)).
:- mode('$ call_disjunction'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(deref(A),deref(B),deref(C)),n).
'$ call_disjunction'((A -> B), _, Rest) :-
	'$ call'(A, Rest0), !,
	( nonvar(Rest0) ->
	    Rest = (Rest0 -> B)
	; '$ call'(B, Rest)
	).
'$ call_disjunction'((_ -> _), C, Rest) :- !,
	'$ call'(C, Rest).
'$ call_disjunction'(A, _, Rest) :-
	'$ call'(A, Rest).
'$ call_disjunction'(_, B, Rest) :-
	'$ call'(B, Rest).
:- mode('$ call_dynamic'(A),deref(A),(atom(A);structure(A)),true,n).
'$ call_dynamic'(Goal) :-
	'# clause 1 *2 *3'(Goal, Body, _),
	'$ call'(Body, Rest),
	( nonvar(Rest), !,
	  call(Rest)
	; true
	).
:- mode('$ call_compiled'(A),deref(A),(atom(A);compound(A)),true,n).
'$ call_compiled'(Goal) :-
	atom(Goal),
	'# get_atom_block'(Goal, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       Databases),
	'# get_databases_block_arg'(1,
				    Databases,
				    Code),
	'# call_compiled'(Code).
'$ call_compiled'(Goal) :-
	structure(Goal),
	'# get_structure_functor'(Goal, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	'# get_databases_block_arg'(1,
				    Databases,
				    Code),
	'# call_compiled'(Code, Goal).
'$ call_compiled'(Goal) :-
	cons(Goal),
	'# make_functor'(., 2, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	'# get_databases_block_arg'(1,
				    Databases,
				    Code),
	'# call_compiled'(Code, Goal).
repeat :-
    '# repeat'.
break :-
	( '# recorded 1 *2 *3'('$ break_level', I0, _) -> true ; I0 = 0 ),
	I is I0+1,
	'$ record 1 *3'(a, '$ break_level', I, RefId),
	'$ break'(I),
	'$ erase 1'(RefId).
:- mode('$ break'(A),deref(A),nonnegative(A),true,n).
'$ break'(Level) :-
	'# repeat',
	    ( '$ at_end_of_file'(user_input) ->
		'$ handle_error'(685, [], break)
	    ; '$ current_input *1'(Input),
	      '$ set_input 1'(user_input),
	      '$ display_break_prompt'(Level),
	      '$ read'('| ?- ', '     ', Raw, Vars),
	      '$ set_input 1'(Input)
	    ),
	    ( '$ prolog_flag 1'(arithmetic_expansion, on) ->
		'$ expand_arithmetic_1'(Raw, Term)
	    ; Term = Raw
	    ),
	    '$ break'(Term, Vars),
	    Term == end_of_file,
	!,
	ttynl.
:- mode('$ display_break_prompt'(A),deref(A),nonnegative(A),true,n).
'$ display_break_prompt'(Level) :-
	Level =:= 0,
	display('| ?- ').
'$ display_break_prompt'(Level) :-
	Level =\= 0,
	format(user_output, '[~d]~n~a', [Level, '| ?- ']).
:- mode('$ break'(A,B),true,list(B),true,n).
'$ break'(Term, _) :-
	var(Term), !,
	'$ handle_error'(500, [], break).
'$ break'((:- Command), _) :- !,
	( call(Command) -> true
	; '$ handle_error'(400, [(:- Command)], break)
	).
'$ break'((?- Query), []) :- !,
	(  call(Query),
	   format(user_output, '~nyes', [])
	;  format(user_output, '~nno~n', [])
	), !.
'$ break'((?- Query), Vars) :- !,
	(  call(Query),
	   '$ display_solution'(Vars, Vars)
	;  format(user_output, '~nno~n', [])
	), !.
'$ break'(end_of_file, _) :- !.
'$ break'(Query, []) :- !,
	(  call(Query),
	   format(user_output, '~nyes~n', [])
	;  format(user_output, '~nno~n', [])
	), !.
'$ break'(Query, Vars) :-
	(  call(Query),
	   '$ display_solution'(Vars, Vars)
	;  format(user_output, '~nno~n', [])
	), !.
:- mode('$ display_solution'(A),true,list(A),true,n).
'$ display_solution'([Atom=Var], QueryVars) :- !,
	format(user_output, '~n~a = ~q ', [Atom, Var]),
	( '$ at_end_of_file'(user_input) ->
	    '$ handle_error'(685, [], break)
	; '$ current_input *1'(Input),
	  '$ set_input 1'(user_input),
	  '# repeat',
	      '@ get0'(Char),
	      ( Char =:= 10
	      ; Char >= 0'!,
	        Char =< 0'~,
		( '# repeat',
		      '@ get0'(X),
		      ( X =:= 10
		      ; X =:= -1,
			'$ at_end_of_file'(user_input),
			'$ handle_error'(685, [], break)
		      )
		  -> true
		),
		( Char =:= 0';
		; display('action (; for more choices, otherwise <return>): '),
		  fail
		)
	      ; Char =:= -1,
		'$ at_end_of_file'(user_input),
		'$ handle_error'(685, [], break)
	      ),
	  !,
	  '$ set_input 1'(Input)
	),
	Char =:= 10,
	ttynl.
'$ display_solution'([Atom=Var|Vars], QueryVars) :-
	format(user_output, '~n~a = ~q,', [Atom, Var]),
	'$ display_solution'(Vars, QueryVars).
'$ top_level' :-
	'# repeat',
	    '@ get_choice_point'(TopLevelChoicePoint),
	    '# set_top_level_choice_point'(TopLevelChoicePoint),
	    '$ set_input 1'(user_input),
	    '$ set_output 1'(user_output),
	    '$ break'(0),
	!.
abort :-
	'@ abort'.
'$ reset' :-
	( '# recorded 1 *2 *3'('$ break_level', _, RefId),
	  '$ erase 1'(RefId),
	  fail
	; '# recorded 1 *2 *3'('$ reconsult_level', _, RefId),
	  '$ erase 1'(RefId),
	  fail
	; '# recorded 1 *2 *3'('$ reconsult_open', _, RefId),
	  '$ erase 1'(RefId),
	  fail
	; true
	).
halt :-
	'@ halt'.
:- entry(erase(A),deref(A),true,true,n).
erase(Ref) :-
	( nonvar(Ref) ->
	    ( Ref = '$ ref'(RefId) ->
		( nonvar(RefId) ->
		    ( nonnegative(RefId) ->
			'$ erase 1'(RefId)
		    ; '$ handle_error'(270, [Ref], erase(Ref))
		    )
		; '$ handle_error'(500, [], erase(Ref))
		)
	    ; '$ handle_error'(270, [Ref], erase(Ref))
	    )
	; '$ handle_error'(500, [], erase(Ref))
	).
:- entry('$ erase 1'(A),deref(A),nonnegative(A),true,n).
'$ erase 1'(RefId) :-
	Parity is RefId /\ 1,
	'$ find_in_ref_id_hash_table'(RefId, Item),
	'$ erase'(Parity, Item).
:- mode('$ erase'(A,B),deref(A),((A=:=0;A=:=1),ground(B),rderef(B)),true,n).
'$ erase'(0, Record) :-
	'# get_record_block_arg'(2,
				 Record,
				 BirthTime),
	'# get_record_block_arg'(5,
				 Record,
				 RecordNumber),
	'# get_record_block_arg'(6,
				 Record,
				 Records),
	'# get_records_block_arg'(5,
				  Records,
				  FirstCall),
	'# erase_item'(FirstCall, RecordNumber, BirthTime, record, Record,
		       Records).
'$ erase'(1, Clause) :-
	'# get_clause_block_arg'(3,
				 Clause,
				 BirthTime),
	'# get_clause_block_arg'(6,
				 Clause,
				 ClauseNumber),
	'# get_clause_block_arg'(7,
				 Clause,
				 Clauses),
	'# get_clauses_block_arg'(6,
				  Clauses,
				  FirstCall),
	'# erase_item'(FirstCall, ClauseNumber, BirthTime, clause, Clause,
		       Clauses).
:- entry('$ delete_item'(A,B,C),deref(A),((A==record;A==clause),
	 ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ delete_item'(record, Record, Records) :-
	'# get_record_block_arg'(4,
				 Record,
				 RefIdHashBlock),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock),
	'# get_record_block_arg'(7,
				 Record,
				 PrecedingRecord),
	'# get_record_block_arg'(8,
				 Record,
				 NextRecord),
	( PrecedingRecord \== 0 ->
	    '# set_record_block_arg'(8,
				     PrecedingRecord,
				     NextRecord)
	; '# set_records_block_arg'(1,
				    Records,
				    NextRecord)
	),
	( NextRecord \== 0 ->
	    '# set_record_block_arg'(7,
				     NextRecord,
				     PrecedingRecord)
	; '# set_records_block_arg'(2,
				    Records,
				    PrecedingRecord)
	),
	'# free_record_block'(Record).
'$ delete_item'(clause, Clause, Clauses) :-
	'# get_clause_block_arg'(5,
				 Clause,
				 RefIdHashBlock),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock),
	'# get_clause_block_arg'(8,
				 Clause,
				 PrecedingClause),
	'# get_clause_block_arg'(9,
				 Clause,
				 NextClause),
	( PrecedingClause \== 0 ->
	    '# set_clause_block_arg'(9,
				     PrecedingClause,
				     NextClause)
	; '# set_clauses_block_arg'(0,
				    Clauses,
				    NextClause)
	),
	( NextClause \== 0 ->
	    '# set_clause_block_arg'(8,
				     NextClause,
				     PrecedingClause)
	; '# set_clauses_block_arg'(1,
				    Clauses,
				    PrecedingClause)
	),
	'# get_clause_block_arg'(10,
				 Clause,
				 Bucket),
	( Bucket \== 0 ->
	    '# get_clause_block_arg'(11,
				     Clause,
				     PrecedingInBucket),
	    '# get_clause_block_arg'(12,
				     Clause,
				     NextInBucket),
	    ( PrecedingInBucket \== 0 ->
		'# set_clause_block_arg'(12,
					 PrecedingInBucket,
					 NextInBucket)
	    ; '# set_arg_hash_bucket_block_arg'(
		0,
		Bucket,
		NextInBucket)
	    ),
	    ( NextInBucket \== 0 ->
		'# set_clause_block_arg'(
		  11,
		  NextInBucket,
		  PrecedingInBucket)
	    ; '# set_arg_hash_bucket_block_arg'(
		1,
		Bucket,
		PrecedingInBucket)
	    )
	; true
	),
	'# free_clause_block'(Clause).
:- entry('$ erase_item'(A,B),deref(A),((A==record;A==clause),
	 ground(B),rderef(B)),true,n).
'$ erase_item'(record, Record) :-
	'# get_clock, increment_clock'(DeathTime),
	'# set_record_block_arg'(3,
				 Record,
				 DeathTime),
	'# get_record_block_arg'(4,
				 Record,
				 RefIdHashBlock),
	'# set_record_block_arg'(4,
				 Record,
				 0),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock).
'$ erase_item'(clause, Clause) :-
	'# get_clock, increment_clock'(DeathTime),
	'# set_clause_block_arg'(4,
				 Clause,
				 DeathTime),
	'# get_clause_block_arg'(5,
				 Clause,
				 RefIdHashBlock),
	'# set_clause_block_arg'(5,
				 Clause,
				 0),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock).
:- entry(instance(A,B),(deref(A),deref(B)),true,true,n).
instance(Ref, Instance) :-
	( nonvar(Ref) ->
	    ( Ref = '$ ref'(RefId) ->
		( nonvar(RefId) ->
		    ( nonnegative(RefId) ->
			'$ instance 1'(RefId, Instance)
		    ; '$ handle_error'(270, [Ref], instance(Ref, Instance))
		    )
		; '$ handle_error'(500, [], instance(Ref, Instance))
		)
	    ; '$ handle_error'(270, [Ref], instance(Ref, Instance))
	    )
	; '$ handle_error'(500, [], instance(Ref, Instance))
	).
:- entry('$ instance 1'(A,B),(deref(A),deref(B)),nonnegative(A),true,n).
'$ instance 1'(RefId, Instance) :-
	Parity is RefId /\ 1,
	'$ find_in_ref_id_hash_table'(RefId, Item),
	'$ instance'(Parity, Item, Instance).
:- mode('$ instance'(A,B,C),(deref(A),deref(C)),
	((A=:=0;A=:=1),ground(B),rderef(B)),true,n).
'$ instance'(0, Record, Instance) :-
	'# get_record_block_arg'(0, Record, X),
	'@ make_copy'(X, Term),
	Instance = Term.
'$ instance'(1, Clause, Instance) :-
	'# get_clause_block_arg'(0, Clause, X),
	'@ make_copy'(X, Head),
	'# get_clause_block_arg'(1, Clause, Y),
	'@ continue_copy'(Y, Body),
	Instance = (Head :- Body).
:- entry(assert(A),deref(A),true,true,n).
assert(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, assert(Clause)),
	'$ assert 1 *2'(z, Head, Body, _).
:- entry(asserta(A),deref(A),true,true,n).
asserta(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, asserta(Clause)),
	'$ assert 1 *2'(a, Head, Body, _).
:- entry(assertz(A),deref(A),true,true,n).
assertz(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, assertz(Clause)),
	'$ assert 1 *2'(z, Head, Body, _).
:- entry(assert(A,B),(deref(A),deref(B)),true,(B='$ ref'(B1),nonnegative(B1)),
	 n).
assert(Clause, Ref) :-
	Goal = assert(Clause, Ref),
	'$ is_legal_dynamic_clause'(Clause, Head, Body, Goal),
	'$ assert 1'(z, Head, Body, Ref, Goal).
:- entry(asserta(A,B),(deref(A),deref(B)),true,(B='$ ref'(B1),nonnegative(B1)),
	 n).
asserta(Clause, Ref) :-
	Goal = asserta(Clause, Ref),
	'$ is_legal_dynamic_clause'(Clause, Head, Body, Goal),
	'$ assert 1'(a, Head, Body, Ref, Goal).
:- entry(assertz(A,B),(deref(A),deref(B)),true,(B='$ ref'(B1),nonnegative(B1)),
	 n).
assertz(Clause, Ref) :-
	Goal = assertz(Clause, Ref),
	'$ is_legal_dynamic_clause'(Clause, Head, Body, Goal),
	'$ assert 1'(z, Head, Body, Ref, Goal).
:- mode('$ assert 1'(A,B,C,D,E),(deref(A),deref(D)),((A==a;A==z),
	(atom(B);structure(B))),(D='$ ref'(D1),nonnegative(D1)),n).
'$ assert 1'(Position, Head, Body, Ref, Goal) :-
	( Ref = '$ ref'(RefId) ->
	    ( var(RefId) ->
		'$ assert 1 *2'(Position, Head, Body, X), RefId = X
	    ; nonnegative(RefId) ->
		'$ assert 1 *2'(Position, Head, Body, X),
		( RefId =:= X -> true
		; '$ erase 1'(X)
		)
	    ; '$ handle_error'(270, [Ref], Goal)
	    )
	; '$ handle_error'(270, [Ref], Goal)
	).
:- entry('$ assert *2'(A,B,C,D),(deref(A),deref(B),uninit(C)),(A==a;A==z),
	 (C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
'$ assert *2'(Position, Clause, '$ ref'(RefId), Goal) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, Goal),
	'$ assert 1 *2'(Position, Head, Body, RefId).
:- mode('$ assert 1 *2'(A,B,C,D),(deref(A),uninit(D)),((A==a;A==z),
	(atom(B);structure(B))),(nonnegative(D),deref(D)),n).
'$ assert 1 *2'(Position, Head, Body, RefId) :-
	'# get_clock, increment_clock'(BirthTime),
	'# get_maximum_clock'(DeathTime),
	RefId is (BirthTime << 1)+1,
	'# make_clause_block'(RefId, BirthTime, DeathTime, Clause),
	'$ add_to_ref_id_hash_table'(RefId, Clause, RefIdHashBlock),
	'# set_clause_block_arg'(5,
				 Clause,
				 RefIdHashBlock),
	( atom(Head) ->
	    '# get_atom_block'(Head, AtomBlock),
	    '# get_atom_block_arg'(2,
				   AtomBlock,
				   X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(1,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ assert'(Position, Clause, Y),
		    '# set_databases_block_arg'(
		      0,
		      X,
		      1)
		; '# make_clauses_block'(Clause, Clause, 0, 0, Clauses),
		  '# set_clause_block_arg'(7,
					   Clause,
					   Clauses),
		  '# set_databases_block_arg'(1,
					      X,
					      Clauses),
		  '# set_databases_block_arg'(
		    0,
		    X,
		    1)
		)
	    ; '# make_clauses_block'(Clause, Clause, 0, 0, Clauses),
	      '# set_clause_block_arg'(7,
				       Clause,
				       Clauses),
	      '# make_databases_block'(1, Clauses, 0,
				       Databases),
	      '# set_atom_block_arg'(2,
				     AtomBlock,
				     Databases)
	    )
	; structure(Head) ->
	    '# get_structure_arg'(1, Head, Arg),
	    ( nonvar(Arg) ->
		'# hash_arg'(Arg, I)
	    ; true
	    ),
	    '# get_structure_functor'(Head, Functor),
	    '# get_functor_block'(Functor, FunctorBlock),
	    '# get_functor_block_arg'(1,
				      FunctorBlock,
				      X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(1,
					    X,
					    Y),
		( Y \== 0 ->
		    ( nonvar(I) ->
			'# get_clauses_block_arg'(
			  2,
			  Y,
			  Table),
			'# get_arg_hash_table_block_arg'(I,
							 Table,
							 Z)
		    ; '# get_clauses_block_arg'(
			3,
			Y,
			Z),
		      Table=0 % 10.11.92 TG Analyzer bug work-around
		    ),
		    ( Z \== 0 ->
			'$ assert_1'(Position, Clause, Z)
		    ; '# make_arg_hash_bucket_block'(Clause, Clause, Bucket),
		      '# set_clause_block_arg'(10,
					       Clause,
					       Bucket),
		      ( nonvar(I) ->
			  '# set_arg_hash_table_block_arg'(I,
							   Table,
							   Bucket)
		      ; '# set_clauses_block_arg'(
			  3,
			  Y,
			  Bucket)
		      )
		    ),
		    '$ assert'(Position, Clause, Y),
		    '# set_databases_block_arg'(
		      0,
		      X,
		      1)
		; '# make_arg_hash_bucket_block'(Clause, Clause, Bucket),
		  '# set_clause_block_arg'(10,
					   Clause,
					   Bucket),
		  '# make_arg_hash_table_block'(Table),
		  ( nonvar(I) ->
		      '# set_arg_hash_table_block_arg'(I,
						       Table,
						       Bucket),
		      VarArgBucket = 0
		  ; VarArgBucket = Bucket
		  ),
		  '# make_clauses_block'(Clause, Clause, Table, VarArgBucket,
					 Clauses),
		  '# set_clause_block_arg'(7,
					   Clause,
					   Clauses),
		  '# set_databases_block_arg'(1,
					      X,
					      Clauses),
		  '# set_databases_block_arg'(
		    0,
		    X,
		    1)
		)
	    ; '# make_arg_hash_bucket_block'(Clause, Clause, Bucket),
	      '# set_clause_block_arg'(10,
				       Clause,
				       Bucket),
	      '# make_arg_hash_table_block'(Table),
	      ( nonvar(I) ->
		  '# set_arg_hash_table_block_arg'(I,
						   Table,
						   Bucket),
		  VarArgBucket = 0
	      ; VarArgBucket = Bucket
	      ),
	      '# make_clauses_block'(Clause, Clause, Table, VarArgBucket,
				     Clauses),
	      '# set_clause_block_arg'(7,
				       Clause,
				       Clauses),
	      '# make_databases_block'(1, Clauses, 0,
				       Databases),
	      '# set_functor_block_arg'(1,
					FunctorBlock,
					Databases)
	    )
	),
	'@ make_firm_copy'(Head, FirmHead),
	'# set_clause_block_arg'(0,
				 Clause,
				 FirmHead),
	'@ continue_firm_copy'(Body, FirmBody),
	'# set_clause_block_arg'(1,
				 Clause,
				 FirmBody).
:- mode('$ assert'(A,B,C),deref(A),
	((A==a;A==z),ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ assert'(a, Clause, Clauses) :-
	'# get_clauses_block_arg'(4,
				  Clauses,
				  FirstClauseNumber),
	ClauseNumber is FirstClauseNumber-1,
	'# set_clause_block_arg'(6,
				 Clause,
				 ClauseNumber),
	'# set_clauses_block_arg'(4,
				  Clauses,
				  ClauseNumber),
	'# get_clauses_block_arg'(0,
				  Clauses,
				  FirstClause),
	( FirstClause \== 0 ->
	    '# set_clause_block_arg'(9,
				     Clause,
				     FirstClause),
	    '# set_clause_block_arg'(8,
				     FirstClause,
				     Clause)
	; '# set_clauses_block_arg'(1,
				    Clauses,
				    Clause)
	),
	'# set_clauses_block_arg'(0,
				  Clauses,
				  Clause),
	'# set_clause_block_arg'(7,
				 Clause,
				 Clauses).
'$ assert'(z, Clause, Clauses) :-
	'# get_clauses_block_arg'(5,
				  Clauses,
				  LastClauseNumber),
	ClauseNumber is LastClauseNumber+1,
	'# set_clause_block_arg'(6,
				 Clause,
				 ClauseNumber),
	'# set_clauses_block_arg'(5,
				  Clauses,
				  ClauseNumber),
	'# get_clauses_block_arg'(1,
				  Clauses,
				  LastClause),
	( LastClause \== 0 ->
	    '# set_clause_block_arg'(8,
				     Clause,
				     LastClause),
	    '# set_clause_block_arg'(9,
				     LastClause,
				     Clause)
	; '# set_clauses_block_arg'(0,
				    Clauses,
				    Clause)
	),
	'# set_clauses_block_arg'(1,
				  Clauses,
				  Clause),
	'# set_clause_block_arg'(7,
				 Clause,
				 Clauses).
:- mode('$ assert_1'(A,B,C),deref(A),
	((A==a;A==z),ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ assert_1'(a, Clause, Bucket) :-
	'# get_arg_hash_bucket_block_arg'(
	  0,
	  Bucket,
	  FirstInBucket),
	( FirstInBucket \== 0 ->
	    '# set_clause_block_arg'(12,
				     Clause,
				     FirstInBucket),
	    '# set_clause_block_arg'(11,
				     FirstInBucket,
				     Clause)
	; '# set_arg_hash_bucket_block_arg'(
	    1,
	    Bucket,
	    Clause)
	),
	'# set_arg_hash_bucket_block_arg'(
	  0,
	  Bucket,
	  Clause),
	'# set_clause_block_arg'(10,
				 Clause,
				 Bucket).
'$ assert_1'(z, Clause, Bucket) :-
	'# get_arg_hash_bucket_block_arg'(
	  1,
	  Bucket,
	  LastInBucket),
	( LastInBucket \== 0 ->
	    '# set_clause_block_arg'(11,
				     Clause,
				     LastInBucket),
	    '# set_clause_block_arg'(12,
				     LastInBucket,
				     Clause)
	; '# set_arg_hash_bucket_block_arg'(
	    0,
	    Bucket,
	    Clause)
	),
	'# set_arg_hash_bucket_block_arg'(
	  1,
	  Bucket,
	  Clause),
	'# set_clause_block_arg'(10,
				 Clause,
				 Bucket).
:- entry(clause(A,B),(deref(A),deref(B)),true,(atom(A);structure(A)),n).
clause(Head, Body) :-
	'$ is_legal_dynamic_head'(Head, clause(Head, Body)),
	'# clause 1 *2 *3'(Head, X, _), Body = X.
:- entry(clause(A,B,C),(deref(A),deref(B),deref(C)),true,
	 ((atom(A);structure(A)),C='$ ref'(C1),nonnegative(C1)),n).
clause(Head, Body, Ref) :-
	var(Head), !,
	'$ clause *1'(X, Body, Ref), Head = X.
clause(Head, Body, Ref) :-
	'$ is_legal_dynamic_head'(Head, clause(Head, Body, Ref)),
	'$ clause 1'(Head, Body, Ref).
:- entry('$ clause *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	 ((atom(A);structure(A)),rderef(A),C='$ ref'(C1),nonnegative(C1)),n).
'$ clause *1'(Head, Body, Ref) :-
	( nonvar(Ref) ->
	    ( Ref = '$ ref'(RefId) ->
		( nonvar(RefId) ->
		    ( nonnegative(RefId) ->
			'$ clause *1 *2 3'(Head, X, RefId), Body = X
		    ; '$ handle_error'(270, [Ref], clause(_, Body, Ref))
		    )
		; '$ handle_error'(500, [], clause(_, Body, Ref))
		)
	    ; '$ handle_error'(270, [Ref], clause(_, Body, Ref))
	    )
	; '$ handle_error'(500, [], clause(_, Body, Ref))
	).
:- mode('$ clause 1'(A,B,C),(deref(A),deref(B),deref(C)),
	(atom(A);structure(A)),(C='$ ref'(C1),nonnegative(C1)),n).
'$ clause 1'(Head, Body, Ref) :-
	( Ref = '$ ref'(RefId) ->
	    ( var(RefId) ->
		'# clause 1 *2 *3'(Head, X, Y), Body = X, RefId = Y
	    ; nonnegative(RefId) ->
		'$ clause *1 *2 3'(X, Y, RefId), Head = X, Body = Y
	    ; '$ handle_error'(270, [Ref], clause(Head, Body, Ref))
	    )
	; '$ handle_error'(270, [Ref], clause(Head, Body, Ref))
	).
:- entry('$ clause *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 ((atom(A);structure(A)),C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
'$ clause *3'(Head, Body, '$ ref'(RefId)) :-
	'$ is_legal_dynamic_head'(Head, clause(Head, Body, _)),
	'# clause 1 *2 *3'(Head, X, RefId), Body = X.
:- entry('$ clause 3'(A,B,C),(deref(A),deref(B),deref(C)),nonnegative(C),
	 (atom(A);structure(A)),n).
'$ clause 3'(Head, Body, RefId) :-
	var(Head), !,
	'$ clause *1 *2 3'(X, Y, RefId), Head = X, Body = Y.
'$ clause 3'(Head, Body, RefId) :-
	'$ is_legal_dynamic_head'(Head, clause(Head, Body, '$ ref'(RefId))),
	'$ clause *1 *2 3'(X, Y, RefId), Head = X, Body = Y.
:- entry('$ clause *1 *2 3'(A,B,C),(uninit(A),uninit(B),deref(C)),
	 nonnegative(C),((atom(A);structure(A)),rderef(A),rderef(B)),n).
'$ clause *1 *2 3'(Head, Body, RefId) :-
	RefId /\ 1 =:= 1, % clause ref id
	'$ find_in_ref_id_hash_table'(RefId, Clause),
	'# get_clock'(CallTime),
	'# get_clause_block_arg'(3,
				 Clause,
				 BirthTime),
	BirthTime < CallTime,
	'# get_clause_block_arg'(4,
				 Clause,
				 DeathTime),
	CallTime =< DeathTime,
	'# get_clause_block_arg'(0,
				 Clause,
				 FirmHead),
	'@ make_copy'(FirmHead, X), Head = X,
	'# get_clause_block_arg'(1,
				 Clause,
				 FirmBody),
	'@ continue_copy'(FirmBody, Y), Body = Y.
:- entry(retract(A),deref(A),true,(atom(A);structure(A)),n).
retract(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, retract(Clause)),
	'# clause 1 *2 *3'(Head, X, RefId), Body = X,
	'$ erase 1'(RefId).
:- entry(retractall(A),deref(A),true,true,n).
retractall(Head) :-
	'$ is_legal_dynamic_head'(Head, retractall(Head)),
	'$ retractall 1'(Head).
:- mode('$ retractall 1'(A),deref(A),(atom(A);structure(A)),true,n).
'$ retractall 1'(Head) :-
	'# clause 1 *2 *3'(Head, _, RefId),
	'$ erase 1'(RefId),
	fail.
'$ retractall 1'(_).
:- entry(abolish(A),deref(A),true,true,n).
abolish(Predicates) :-
	'$ abolish'(Predicates, abolish(Predicates)).
:- mode('$ abolish'(A,B),deref(A),true,true,n).
'$ abolish'(Predicate, Goal) :-
	var(Predicate), !,
	'$ handle_error'(500, [], Goal).
'$ abolish'([Predicate], Goal) :- !,
	'$ abolish_1'(Predicate, Goal).
'$ abolish'([Predicate|Predicates], Goal) :- !,
	'$ abolish_1'(Predicate, Goal),
	'$ abolish'(Predicates, Goal).
'$ abolish'(Predicate, Goal) :-
	'$ abolish_1'(Predicate, Goal).
:- mode('$ abolish_1'(A,B),deref(A),true,true,n).
'$ abolish_1'(Predicate, Goal) :-
	var(Predicate), !,
	'$ handle_error'(500, [], Goal).
'$ abolish_1'(Symbol/_, Goal) :-
	var(Symbol), !,
	'$ handle_error'(500, [], Goal).
'$ abolish_1'(_/Arity, Goal) :-
	var(Arity), !,
	'$ handle_error'(500, [], Goal).
'$ abolish_1'(Symbol/Arity, Goal) :-
	atom(Symbol),
	nonnegative(Arity), Arity =< 255, !,
	'$ abolish'(Symbol, Arity, Goal).
'$ abolish_1'(Symbol/Arity, Goal) :-
	atom(Symbol),
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], Goal).
'$ abolish_1'(Predicate, Goal) :-
	'$ handle_error'(250, [Predicate], Goal).
:- entry(abolish(A,B),(deref(A),deref(B)),true,true,n).
abolish(Symbol, Arity) :-
	var(Symbol), !,
	'$ handle_error'(500, [], abolish(Symbol, Arity)).
abolish(Symbol, Arity) :-
	atom(Symbol), !,
	'$ abolish 1'(Symbol, Arity).
abolish(Symbol, Arity) :-
	'$ handle_error'(160, [Symbol], abolish(Symbol, Arity)).
:- mode('$ abolish 1'(A,B),(deref(A),deref(B)),atom(A),true,n).
'$ abolish 1'(Symbol, Arity) :-
	var(Arity), !,
	'$ handle_error'(500, [], abolish(Symbol, Arity)).
'$ abolish 1'(Symbol, Arity) :-
	nonnegative(Arity), Arity =< 255, !,
	'$ abolish'(Symbol, Arity, abolish(Symbol, Arity)).
'$ abolish 1'(Symbol, Arity) :-
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], abolish(Symbol, Arity)).
'$ abolish 1'(Symbol, Arity) :-
	'$ handle_error'(110, [Arity], abolish(Symbol, Arity)).
:- mode('$ abolish'(A,B,C),(deref(A),deref(B)),(atom(A),nonnegative(B)),true,
	n).
'$ abolish'(Symbol, Arity, Goal) :-
	'$ functor *1 2 3'(Head, Symbol, Arity),
	'$ abolish'(Head, Symbol, Arity, Goal).
:- mode('$ abolish'(A,B,C,D),(deref(B),deref(C)),
	(functor(A,B,C),rderef(A),atom(B),nonnegative(C)),true,n).
'$ abolish'(Head, Symbol, Arity, Goal) :-
	'$ predicate_property 1 *2'(Head, Property),
	(  Property == built_in, ForErrorMessage = 'built-in'
	;  Property == compiled, ForErrorMessage = compiled
	), !,
	'$ handle_error'(700, [Symbol/Arity, ForErrorMessage], Goal).
'$ abolish'(Head, _, _, _) :-
	'$ retractall 1'('$ source_file'(Head, _)),
	'$ abolish'(Head).
:- mode('$ abolish'(A),true,((atom(A);structure(A)),rderef(A)),true,n).
'$ abolish'(Head) :-
	atom(Head),
	'# get_atom_block'(Head, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(1,
				    Databases,
				    Clauses),
	Clauses \== 0, !,
	( '# nonindexed_clause'(Head, _, RefId, Clauses),
	  '$ erase 1'(RefId),
	  fail
	; '# set_databases_block_arg'(0,
				      Databases,
				      0)
	).
'$ abolish'(Head) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(1,
				    Databases,
				    Clauses),
	Clauses \== 0, !,
	( '# nonindexed_clause'(Head, _, RefId, Clauses),
	  '$ erase 1'(RefId),
	  fail
	; '# set_databases_block_arg'(0,
				      Databases,
				      0)
	).
'$ abolish'(_).
:- mode('$ is_legal_dynamic_clause'(A,B,C,D),(deref(A),uninit(B),uninit(C)),
	true,(atom(B);structure(B)),n).
'$ is_legal_dynamic_clause'(Clause, _, _, Goal) :-
	var(Clause), !,
	'$ handle_error'(500, [], Goal).
'$ is_legal_dynamic_clause'(Clause, Head, Body, Goal) :-
	'$ prolog_clause'(Clause, Head, Body),
	'$ is_legal_dynamic_head'(Head, Goal).
:- mode('$ prolog_clause'(A,B,C),(deref(A),uninit_reg(B),uninit_reg(C)),
	nonvar(A),true,n).
'$ prolog_clause'((Head :- Body), Head, Body) :- !.
'$ prolog_clause'(Head, Head, true).
:- mode('$ is_legal_dynamic_head'(A,B),deref(A),true,
	((atom(A);structure(A)),deref(A)),n).
'$ is_legal_dynamic_head'(Head, Goal) :-
	var(Head), !,
	'$ handle_error'(500, [], Goal).
'$ is_legal_dynamic_head'(Head, Goal) :-
	number(Head), !,
	'$ handle_error'(240, [Head], Goal).
'$ is_legal_dynamic_head'(Head, Goal) :-
	'$ predicate_property 1 *2'(Head, Property),
	(  Property == built_in, ForErrorMessage = 'built-in'
	;  Property == compiled, ForErrorMessage = compiled
	), !,
	'$ functor 1 *2 *3'(Head, Symbol, Arity),
	'$ handle_error'(700, [Symbol/Arity, ForErrorMessage], Goal).
'$ is_legal_dynamic_head'(_, _).
:- entry(recorda(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (C='$ ref'(C1),nonnegative(C1)),n).
recorda(Key, Term, Ref) :-
	var(Key), !,
	'$ handle_error'(500, [], recorda(Key, Term, Ref)).
recorda(Key, Term, Ref) :-
	'$ is_legal_key'(Key), !,
	'$ recorda 1'(Key, Term, Ref).
recorda(Key, Term, Ref) :-
	'$ handle_error'(260, [Key], recorda(Key, Term, Ref)).
:- entry(recordz(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (C='$ ref'(C1),nonnegative(C1)),n).
recordz(Key, Term, Ref) :-
	var(Key), !,
	'$ handle_error'(500, [], recordz(Key, Term, Ref)).
recordz(Key, Term, Ref) :-
	'$ is_legal_key'(Key), !,
	'$ recordz 1'(Key, Term, Ref).
recordz(Key, Term, Ref) :-
	'$ handle_error'(260, [Key], recordz(Key, Term, Ref)).
:- entry('$ recorda 1'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A);atom(A);compound(A)),(C='$ ref'(C1),nonnegative(C1)),n).
'$ recorda 1'(Key, Term, Ref) :-
	( Ref = '$ ref'(RefId) ->
	    ( var(RefId) ->
		'$ record 1 *3'(a, Key, Term, X), RefId = X
	    ; nonnegative(RefId) ->
		'$ record 1 *3'(a, Key, Term, X),
		( RefId =:= X -> true
		; '$ erase 1'(X)
		)
	    ;'$ handle_error'(270, [Ref], recorda(Key, Term, Ref))
	    )
	; '$ handle_error'(270, [Ref], recorda(Key, Term, Ref))
	).
:- entry('$ recordz 1'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A);atom(A);compound(A)),(C='$ ref'(C1),nonnegative(C1)),n).
'$ recordz 1'(Key, Term, Ref) :-
	( Ref = '$ ref'(RefId) ->
	    ( var(RefId) ->
		'$ record 1 *3'(z, Key, Term, X), RefId = X
	    ; nonnegative(RefId) ->
		'$ record 1 *3'(z, Key, Term, X),
		( RefId =:= X -> true
		; '$ erase 1'(X)
		)
	    ;'$ handle_error'(270, [Ref], recordz(Key, Term, Ref))
	    )
	; '$ handle_error'(270, [Ref], recordz(Key, Term, Ref))
	).
:- entry('$ recorda *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
'$ recorda *3'(Key, Term, _) :-
	var(Key), !,
	'$ handle_error'(500, [], recorda(Key, Term, _)).
'$ recorda *3'(Key, Term, '$ ref'(RefId)) :-
	'$ is_legal_key'(Key), !,
	'$ record 1 *3'(a, Key, Term, RefId).
'$ recorda *3'(Key, Term, _) :-
	'$ handle_error'(260, [Key], recorda(Key, Term, _)).
:- entry('$ recordz *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
'$ recordz *3'(Key, Term, _) :-
	var(Key), !,
	'$ handle_error'(500, [], recordz(Key, Term, _)).
'$ recordz *3'(Key, Term, '$ ref'(RefId)) :-
	'$ is_legal_key'(Key), !,
	'$ record 1 *3'(z, Key, Term, RefId).
'$ recordz *3'(Key, Term, _) :-
	'$ handle_error'(260, [Key], recordz(Key, Term, _)).
:- entry('$ record 1 *3'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	 ((A==a;A==z),(integer(B);atom(B);compound(B))),
	 (nonnegative(D),deref(D)),n).
'$ record 1 *3'(Position, Key, Term, RefId) :-
	'# get_clock, increment_clock'(BirthTime),
	'# get_maximum_clock'(DeathTime),
	RefId is BirthTime << 1,
	'# make_record_block'(RefId, BirthTime, DeathTime, Record),
	'$ add_to_ref_id_hash_table'(RefId, Record, RefIdHashBlock),
	'# set_record_block_arg'(4,
				 Record,
				 RefIdHashBlock),
	( integer(Key) ->
	    '# get_integer_key_tree'(Tree),
	    '$ integer_key_record'(Tree, _, 0, Key, Record, Position)
	; atom(Key) ->
	    '# get_atom_block'(Key, AtomBlock),
	    '# get_atom_block_arg'(2,
				   AtomBlock,
				   X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(2,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ record'(Position, Record, Y)
		; '# make_records_block'(Key, Record, Record, Records),
		  '# set_record_block_arg'(6,
					   Record,
					   Records),
		  '# set_databases_block_arg'(2,
					      X,
					      Records)
		)
	    ; '# make_records_block'(Key, Record, Record, Records),
	      '# set_record_block_arg'(6,
				       Record,
				       Records),
	      '# make_databases_block'(0, 0, Records,
				       Databases),
	      '# set_atom_block_arg'(2,
				     AtomBlock,
				     Databases)
	    )
	; structure(Key) ->
	    '# get_structure_functor'(Key, Functor),
	    '# get_functor_block'(Functor, FunctorBlock),
	    '# get_functor_block_arg'(1,
				      FunctorBlock,
				      X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(2,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ record'(Position, Record, Y)
		; '# make_firm_structure'(Functor, SignificantKey),
	  	  '# make_records_block'(SignificantKey, Record, Record,
					 Records),
		  '# set_record_block_arg'(6,
					   Record,
					   Records),
		  '# set_databases_block_arg'(2,
					      X,
					      Records)
		)
	    ; '# make_firm_structure'(Functor, SignificantKey),
	      '# make_records_block'(SignificantKey, Record, Record, Records),
	      '# set_record_block_arg'(6,
				       Record,
				       Records),
	      '# make_databases_block'(0, 0, Records,
				       Databases),
	      '# set_functor_block_arg'(1,
					FunctorBlock,
					Databases)
	    )
	; cons(Key) ->
	    '# make_functor'(., 2, Functor),
	    '# get_functor_block'(Functor, FunctorBlock),
	    '# get_functor_block_arg'(1,
				      FunctorBlock,
				      X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(2,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ record'(Position, Record, Y)
		; '@ make_firm_copy'([_|_], SignificantKey),
		  '# make_records_block'(SignificantKey, Record, Record,
					 Records),
		  '# set_record_block_arg'(6,
					   Record,
					   Records),
		  '# set_databases_block_arg'(2,
					      X,
					      Records)
		)
	    ; '@ make_firm_copy'([_|_], SignificantKey),
	      '# make_records_block'(SignificantKey, Record, Record, Records),
	      '# set_record_block_arg'(6,
				       Record,
				       Records),
	      '# make_databases_block'(0, 0, Records,
				       Databases),
	      '# set_functor_block_arg'(1,
					FunctorBlock,
					Databases)
	    )
	),
	'@ make_firm_copy'(Term, FirmTerm),
	'# set_record_block_arg'(0,
				 Record,
				 FirmTerm).
:- mode('$ integer_key_record'(A,B,C,D,E,F),(deref(D),deref(F)),
	(ground(A),rderef(A),ground(C),rderef(C),integer(D),
	ground(E),rderef(E),(F==a;F==z)),true,n).
'$ integer_key_record'(IntegerKey, Branch, PrecedingIntegerKey, Integer,
		       Record, _) :-
	IntegerKey == 0, !,
	'# make_records_block'(Integer, Record, Record, Records),
	'# set_record_block_arg'(6,
				 Record,
				 Records),
	'# make_integer_key_block'(Integer, Records, NewIntegerKey),
	( PrecedingIntegerKey \== 0 ->
	  '# set_integer_key_block_arg'(Branch,
					PrecedingIntegerKey,
					NewIntegerKey)
	; '# set_integer_key_tree'(NewIntegerKey)
	).
'$ integer_key_record'(IntegerKey, _, _, Integer, Record, Position) :-
	'# get_integer_key_block_arg'(0,
				      IntegerKey,
				      Integer1), 
	( Integer =:= Integer1 ->
	  '# get_integer_key_block_arg'(1,
					IntegerKey,
					Records),
	  '$ record'(Position, Record, Records)
	; Integer < Integer1 ->
	  '# get_integer_key_block_arg'(
	    2,
	    IntegerKey,
	    LeftIntegerKey),
	  '$ integer_key_record'(LeftIntegerKey,
				 2,
				 IntegerKey, Integer, Record, Position)
	; % Integer > Integer1 ->
	  '# get_integer_key_block_arg'(
	    3,
	    IntegerKey,
	    RightIntegerKey),
	  '$ integer_key_record'(RightIntegerKey,
				 3,
				 IntegerKey, Integer, Record, Position)
	).
:- mode('$ record'(A,B,C),deref(A),
	((A==a;A==z),ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ record'(a, Record, Records) :-
	'# get_records_block_arg'(3,
				  Records,
				  FirstRecordNumber),
	RecordNumber is FirstRecordNumber-1,
	'# set_record_block_arg'(5,
				 Record,
				 RecordNumber),
	'# set_records_block_arg'(3,
				  Records,
				  RecordNumber),
	'# get_records_block_arg'(1,
				  Records,
				  FirstRecord),
	( FirstRecord \== 0 ->
	    '# set_record_block_arg'(8,
				     Record,
				     FirstRecord),
	    '# set_record_block_arg'(7,
				     FirstRecord,
				     Record)
	; '# set_records_block_arg'(2,
				    Records,
				    Record)
	),
	'# set_records_block_arg'(1,
				  Records,
				  Record),
	'# set_record_block_arg'(6,
				 Record,
				 Records).
'$ record'(z, Record, Records) :-
	'# get_records_block_arg'(4,
				  Records,
				  LastRecordNumber),
	RecordNumber is LastRecordNumber+1,
	'# set_record_block_arg'(5,
				 Record,
				 RecordNumber),
	'# set_records_block_arg'(4,
				  Records,
				  RecordNumber),
	'# get_records_block_arg'(2,
				  Records,
				  LastRecord),
	( LastRecord \== 0 ->
	    '# set_record_block_arg'(7,
				     Record,
				     LastRecord),
	    '# set_record_block_arg'(8,
				     LastRecord,
				     Record)
	; '# set_records_block_arg'(1,
				    Records,
				    Record)
	),
	'# set_records_block_arg'(2,
				  Records,
				  Record),
	'# set_record_block_arg'(6,
				 Record,
				 Records).
:- entry(recorded(A,B,C),(deref(A),deref(B),deref(C)),true,
	 ((integer(A);atom(A);compound(A)),C='$ ref'(C1),nonnegative(C1)),n).
recorded(Key, Term, Ref) :-
	var(Key), !,
	'$ recorded *1'(X, Term, Ref), Key = X.
recorded(Key, Term, Ref) :-
	'$ is_legal_key'(Key), !,
	'$ recorded 1'(Key, Term, Ref).
recorded(Key, Term, Ref) :-
	'$ handle_error'(260, [Key], recorded(Key, Term, Ref)).
:- entry('$ recorded *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	 ((integer(A);atom(A);compound(A)),rderef(A),
	 C='$ ref'(C1),nonnegative(C1)),n).
'$ recorded *1'(Key, Term, Ref) :-
	( nonvar(Ref) ->
	    ( Ref = '$ ref'(RefId) ->
		( nonvar(RefId) ->
		    ( nonnegative(RefId) ->
			'$ recorded *1 *2 3'(Key, X, RefId), Term = X
		    ; '$ handle_error'(270, [Ref], recorded(_, Term, Ref))
		    )
		; '$ handle_error'(500, [], recorded(_, Term, Ref))
		)
	    ; '$ handle_error'(270, [Ref], recorded(_, Term, Ref))
	    )
	; '$ handle_error'(500, [], recorded(_, Term, Ref))
	).
:- entry('$ recorded 1'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A);atom(A);compound(A)),(C='$ ref'(C1),nonnegative(C1)),n).
'$ recorded 1'(Key, Term, Ref) :-
	( Ref = '$ ref'(RefId) ->
	    ( var(RefId) ->
		'# recorded 1 *2 *3'(Key, X, Y), Term = X, RefId = Y
	    ; nonnegative(RefId) ->
		'$ recorded *1 *2 3'(X, Y, RefId), Key = X, Term = Y
	    ; '$ handle_error'(270, [Ref], recorded(Key, Term, Ref))
	    )
	; '$ handle_error'(270, [Ref], recorded(Key, Term, Ref))
	).
:- entry('$ recorded *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 ((integer(A);atom(A);compound(A)),
	 C='$ ref'(C1),nonnegative(C1),rderef(C)),n).
'$ recorded *3'(Key, Term, _) :-
	var(Key), !,
	'$ handle_error'(500, [], recorded(Key, Term, _)).
'$ recorded *3'(Key, Term, '$ ref'(RefId)) :-
	'$ is_legal_key'(Key), !,
	'# recorded 1 *2 *3'(Key, X, RefId), Term = X.
'$ recorded *3'(Key, Term, _) :-
	'$ handle_error'(260, [Key], recorded(Key, Term, _)).
:- entry('$ recorded 3'(A,B,C),(deref(A),deref(B),deref(C)),nonnegative(C),
	 (integer(A);atom(A);compound(A)),n).
'$ recorded 3'(Key, Term, RefId) :-
	var(Key), !,
	'$ recorded *1 *2 3'(X, Y, RefId), Key = X, Term = Y.
'$ recorded 3'(Key, Term, RefId) :-
	'$ is_legal_key'(Key), !,
	'$ recorded *1 *2 3'(X, Y, RefId), Key = X, Term = Y.
'$ recorded 3'(Key, Term, RefId) :-
	'$ handle_error'(260, [Key], recorded(Key, Term, '$ ref'(RefId))).
:- entry('$ recorded *1 *2 3'(A,B,C),(uninit(A),uninit(B),deref(C)),
	 nonnegative(C),((integer(A);atom(A);compound(A)),rderef(A)),n).
'$ recorded *1 *2 3'(Key, Term, RefId) :-
	RefId /\ 1 =:= 0, % record ref id
	'$ find_in_ref_id_hash_table'(RefId, Record),
	'# get_clock'(CallTime),
	'# get_record_block_arg'(2,
				 Record,
				 BirthTime),
	BirthTime < CallTime,
	'# get_record_block_arg'(3,
				 Record,
				 DeathTime),
	CallTime =< DeathTime,
	'# get_record_block_arg'(6,
				 Record,
				 Records),
	'# get_records_block_arg'(0,
				  Records,
				  FirmKey),
	'@ make_copy'(FirmKey, X), Key = X,
	'# get_record_block_arg'(0,
				 Record,
				 FirmTerm),
	'@ make_copy'(FirmTerm, Y), Term = Y.
:- entry('$ integer_key_recorded'(A,B,C,D),(deref(B),uninit(C),uninit(D)),
	 (ground(A),rderef(A),integer(B)),true,n).
'$ integer_key_recorded'(IntegerKey, Integer, Term, RefId) :-
	'# get_integer_key_block_arg'(0,
				      IntegerKey,
				      Integer1),
	( Integer =:= Integer1 ->
	    '# get_integer_key_block_arg'(1,
					  IntegerKey,
					  Records),
	    Records \== 0,
	    '# recorded'(Term, RefId, Records)
	; Integer < Integer1 ->
	    '# get_integer_key_block_arg'(
	      2,
	      IntegerKey,
	      LeftIntegerKey),
	    LeftIntegerKey \== 0,
	    '$ integer_key_recorded'(LeftIntegerKey, Integer, Term, RefId)
	; % Integer > Integer1 ->
	    '# get_integer_key_block_arg'(
	      3,
	      IntegerKey,
	      RightIntegerKey),
	    RightIntegerKey \== 0,
	    '$ integer_key_recorded'(RightIntegerKey, Integer, Term, RefId)
	).
:- entry(current_key(A,B),(deref(A),deref(B)),true,
	 (atomic(A),(integer(B);atom(B);compound(B))),n).
current_key(KeyName, KeyTerm) :-
	var(KeyName), !,
	'$ current_key *1'(X, KeyTerm), KeyName = X.
current_key(KeyName, KeyTerm) :-
	atomic(KeyName), !,
	'$ current_key 1'(KeyName, KeyTerm).
current_key(KeyName, KeyTerm) :-
	'$ handle_error'(165, [KeyName], current_key(KeyName, KeyTerm)).
:- mode('$ current_key *1'(A,B),(uninit(A),deref(B)),true,
	(atomic(A),deref(A),(integer(B);atom(B);compound(B))),n).
'$ current_key *1'(KeyName, KeyTerm) :-
	var(KeyTerm), !,
	'$ current_key *1 *2'(KeyName, X), KeyTerm = X.
'$ current_key *1'(KeyName, KeyTerm) :-
	'$ is_legal_key'(KeyTerm), !,
	'$ current_key *1 2'(KeyName, KeyTerm).
'$ current_key *1'(_, KeyTerm) :-
	'$ handle_error'(260, [KeyTerm], current_key(_, KeyTerm)).
:- mode('$ current_key 1'(A,B),(deref(A),deref(B)),atomic(A),
	(integer(B);atom(B);compound(B)),n).
'$ current_key 1'(KeyName, KeyTerm) :-
	var(KeyTerm), !,
	'$ current_key 1 *2'(KeyName, X), KeyTerm = X.
'$ current_key 1'(KeyName, KeyTerm) :-
	'$ is_legal_key'(KeyTerm), !,
	'$ current_key *1 2'(X, KeyTerm), KeyName = X.
'$ current_key 1'(KeyName, KeyTerm) :-
	'$ handle_error'(260, [KeyTerm], current_key(KeyName, KeyTerm)).
:- mode('$ current_key *1 *2'(A,B),(uninit(A),uninit(B)),true,
	(atomic(A),deref(A),(integer(B);atom(B);compound(B)),rderef(B)),n).
'$ current_key *1 *2'(KeyName, KeyTerm) :-
	'# get_integer_key_tree'(Tree),
	Tree \== 0,
	'$ integer_key_tree_traverse'(Tree, KeyName),
	KeyTerm = KeyName.
'$ current_key *1 *2'(KeyName, KeyTerm) :-
	'$ current_atom *1'(KeyName),
	'# get_atom_block'(KeyName, AtomBlock),
	( '# get_atom_block_arg'(2,
				 AtomBlock,
				 Databases),
	  Databases \== 0,
	  '# get_databases_block_arg'(2,
				      Databases,
				      Records),
	  Records \== 0,
	  '# get_records_block_arg'(1,
				    Records,
				    FirstRecord),
	  FirstRecord \== 0,
	  KeyTerm = KeyName
	; '# get_atom_block_arg'(5,
				 AtomBlock,
				 FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ current_key 1 *2'(FirstFunctorBlock, KeyName, KeyTerm)
	).
:- mode('$ integer_key_tree_traverse'(A,B),uninit(B),(ground(A),rderef(A)),
	(integer(B),deref(B)),n).
'$ integer_key_tree_traverse'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(1,
				      IntegerKey,
				      Records),
	Records \== 0,
	'# get_records_block_arg'(1,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	'# get_integer_key_block_arg'(0,
				      IntegerKey,
				      X), Integer = X.
'$ integer_key_tree_traverse'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(
	  2,
	  IntegerKey,
	  LeftIntegerKey),
	LeftIntegerKey \== 0,
	'$ integer_key_tree_traverse'(LeftIntegerKey, Integer).
'$ integer_key_tree_traverse'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(
	  3,
	  IntegerKey,
	  RightIntegerKey),
	RightIntegerKey \== 0,
	'$ integer_key_tree_traverse'(RightIntegerKey, Integer).
:- mode('$ current_key *1 2'(A,B),(uninit(A),deref(B)),
	(integer(B);atom(B);compound(B)),(atomic(A),deref(A)),n).
'$ current_key *1 2'(KeyName, KeyTerm) :-
	integer(KeyTerm),
	'# get_integer_key_tree'(Tree),
	Tree \== 0,
	'$ current_integer_key'(Tree, KeyTerm),
	KeyName = KeyTerm.
'$ current_key *1 2'(KeyName, KeyTerm) :-
	atom(KeyTerm),
	'# get_atom_block'(KeyTerm, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(2,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(1,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	KeyName = KeyTerm.
'$ current_key *1 2'(KeyName, KeyTerm) :-
	structure(KeyTerm),
	'# get_structure_functor'(KeyTerm, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(2,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(1,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	'# get_functor_atom'(Functor, X), KeyName = X.
'$ current_key *1 2'(KeyName, KeyTerm) :-
	cons(KeyTerm),
	'# make_functor'(., 2, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(2,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(1,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	KeyName = '.'.
:- mode('$ current_key 1 *2'(A,B),(deref(A),uninit(B)),atomic(A),
	((integer(B);atom(B);compound(B)),rderef(B)),n).
'$ current_key 1 *2'(KeyName, KeyTerm) :-
	integer(KeyName),
	'# get_integer_key_tree'(Tree),
	Tree \== 0,
	'$ current_integer_key'(Tree, KeyName),
	KeyTerm = KeyName.
'$ current_key 1 *2'(KeyName, KeyTerm) :-
	atom(KeyName), 
	'# get_atom_block'(KeyName, AtomBlock),
	( '# get_atom_block_arg'(2,
				 AtomBlock,
				 Databases),
	  Databases \== 0,
	  '# get_databases_block_arg'(2,
				      Databases,
				      Records),
	  Records \== 0,
	  '# get_records_block_arg'(1,
				    Records,
				    FirstRecord),
	  FirstRecord \== 0,
	  KeyTerm = KeyName
	; '# get_atom_block_arg'(5,
				 AtomBlock,
				 FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ current_key 1 *2'(FirstFunctorBlock, KeyName, KeyTerm)
	).
:- mode('$ current_key 1 *2'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),atom(B)),(compound(C),rderef(C)),n).
'$ current_key 1 *2'(FunctorBlock, KeyName, KeyTerm) :-
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(2,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(1,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	'# get_functor_block_arg'(0,
				  FunctorBlock,
				  Arity),
	( KeyName == '.', Arity =:= 2 ->
	    KeyTerm = [_|_]
	; '# make_functor'(KeyName, Arity, Functor),
	  '# make_structure'(Functor, X), KeyTerm = X
	).
'$ current_key 1 *2'(FunctorBlock, KeyName, KeyTerm) :-
	'# get_functor_block_arg'(2,
				  FunctorBlock,
				  NextFunctorBlock),
	NextFunctorBlock \== 0,
	'$ current_key 1 *2'(NextFunctorBlock, KeyName, KeyTerm).
:- mode('$ current_integer_key'(A,B),deref(B),(ground(A),rderef(A),integer(B)),
	true,n).
'$ current_integer_key'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(0,
				      IntegerKey,
				      Integer1),
	( Integer =:= Integer1 ->
	    '# get_integer_key_block_arg'(1,
					  IntegerKey,
					  Records),
	    Records \== 0,
	    '# get_records_block_arg'(1,
				      Records,
				      FirstRecord),
	    FirstRecord \== 0
	; Integer < Integer1 ->
	    '# get_integer_key_block_arg'(
	      2,
	      IntegerKey,
	      LeftIntegerKey),
	    LeftIntegerKey \== 0,
	    '$ current_integer_key'(LeftIntegerKey, Integer)
	; % Integer > Integer1 ->
	    '# get_integer_key_block_arg'(
	      3,
	      IntegerKey,
	      RightIntegerKey),
	    RightIntegerKey \== 0,
	    '$ current_integer_key'(RightIntegerKey, Integer)
	).
:- mode('$ is_legal_key'(A),deref(A),nonvar(A),
	((integer(A);atom(A);compound(A)),deref(A)),n).
'$ is_legal_key'(Key) :- integer(Key).
'$ is_legal_key'(Key) :- atom(Key).
'$ is_legal_key'(Key) :- compound(Key).
:- mode('$ add_to_ref_id_hash_table'(A,B,C),(deref(A),uninit(C)),
	(nonnegative(A),ground(B),rderef(B)),(ground(C),rderef(C)),n).
'$ add_to_ref_id_hash_table'(RefId, Item, RefIdHashBlock) :-
	I is RefId /\ 255,
	'# get_ref_id_hash_bucket'(I, Bucket),
	'# make_ref_id_hash_block'(RefId, Item, I, X),
	RefIdHashBlock = X,
	( Bucket \== 0 ->
	    '# set_ref_id_hash_block_arg'(
	      4,
	      RefIdHashBlock,
	      Bucket),
	    '# set_ref_id_hash_block_arg'(
	      3,
	      Bucket,
	      RefIdHashBlock)
	; true
	),
	'# set_ref_id_hash_bucket'(I, RefIdHashBlock).
:- mode('$ find_in_ref_id_hash_table'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(ground(B),rderef(B)),n).
'$ find_in_ref_id_hash_table'(RefId, Item) :-
	I is RefId /\ 255,
	'# get_ref_id_hash_bucket'(I, Bucket),
	( Bucket \== 0 ->
	    '$ find_in_ref_id_hash_table'(Bucket, RefId, Item)
	).
:- mode('$ find_in_ref_id_hash_table'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),nonnegative(B)),(ground(C),rderef(C)),n).
'$ find_in_ref_id_hash_table'(RefIdHashBlock, RefId, Item) :-
	'# get_ref_id_hash_block_arg'(0,
				      RefIdHashBlock,
				      X), RefId =:= X, !,
	'# get_ref_id_hash_block_arg'(1,
				      RefIdHashBlock,
				      Y), Item = Y.
'$ find_in_ref_id_hash_table'(RefIdHashBlock, RefId, Item) :-
	'# get_ref_id_hash_block_arg'(4,
				      RefIdHashBlock,
				      NextRefIdHashBlock),
	( NextRefIdHashBlock \== 0 ->
	    '$ find_in_ref_id_hash_table'(NextRefIdHashBlock, RefId, Item)
	).
:- mode('$ delete_from_ref_id_hash_table'(A),true,(ground(A),rderef(A)),true,
	n).
'$ delete_from_ref_id_hash_table'(RefIdHashBlock) :-
	'# get_ref_id_hash_block_arg'(
	  4,
	  RefIdHashBlock,
	  NextRefIdHashBlock),
	'# get_ref_id_hash_block_arg'(
	  3,
	  RefIdHashBlock,
	  PrecedingRefIdHashBlock),
	( PrecedingRefIdHashBlock \== 0 ->
	    '# set_ref_id_hash_block_arg'(
	      4,
	      PrecedingRefIdHashBlock,
	      NextRefIdHashBlock)
	; '# get_ref_id_hash_block_arg'(2,
					RefIdHashBlock,
					I),
	  '# set_ref_id_hash_bucket'(I, NextRefIdHashBlock)
	),
	( NextRefIdHashBlock \== 0 ->
	    '# set_ref_id_hash_block_arg'(
	      3,
	      NextRefIdHashBlock,
	      PrecedingRefIdHashBlock)
	; true
	),
	'# free_ref_id_hash_block'(RefIdHashBlock).
:- entry('$ delete_call'(A,B,C,D),deref(A),((A==record;A==clause),
	 ground(B),rderef(B),ground(C),rderef(C),ground(D),rderef(D)),true,n).
'$ delete_call'(record, Call, NextCall, Records) :-
	'# get_call_block_arg'(5,
			       Call,
			       PrecedingCall),
	( PrecedingCall \== 0 ->
	    '# set_call_block_arg'(6,
				   PrecedingCall,
				   NextCall)
	; '# set_records_block_arg'(5,
				    Records,
				    NextCall)
	),
	( NextCall \== 0 ->
	    '# set_call_block_arg'(5,
				   NextCall,
				   PrecedingCall)	
	; true
	),
	'# free_call_block'(Call).
'$ delete_call'(clause, Call, NextCall, Clauses) :-
	'# get_call_block_arg'(5,
			       Call,
			       PrecedingCall),
	( PrecedingCall \== 0 ->
	    '# set_call_block_arg'(6,
				   PrecedingCall,
				   NextCall)
	; '# set_clauses_block_arg'(6,
				    Clauses,
				    NextCall)
	),
	( NextCall \== 0 ->
	    '# set_call_block_arg'(5,
				   NextCall,
				   PrecedingCall)	
	; true
	),
	'# free_call_block'(Call).
:- entry(setarg(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (integer(A),A>0,compound(B)),n).
setarg(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], setarg(Number, Term, Arg)).
setarg(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ setarg 1'(Number, Term, Arg).
setarg(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], setarg(Number, Term, Arg)).
:- entry('$ setarg 1'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),A>0),
	 compound(B),n).
'$ setarg 1'(Number, Term, Arg) :-
	var(Term),
	'$ handle_error'(500, [], setarg(Number, Term, Arg)).
'$ setarg 1'(Number, Term, Arg) :-
	compound(Term),
	'$ setarg 1 2'(Number, Term, Arg).
'$ setarg 1'(Number, Term, Arg) :-
	number(Term),
	'$ handle_error'(200, [Term], setarg(Number, Term, Arg)).
:- entry('$ setarg 2'(A,B,C),(deref(A),deref(B),deref(C)),compound(B),
	 (integer(A),A>0),n).
'$ setarg 2'(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], setarg(Number, Term, Arg)).
'$ setarg 2'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ setarg 1 2'(Number, Term, Arg).
'$ setarg 2'(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], setarg(Number, Term, Arg)).
:- entry('$ setarg 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A),A>0,compound(B)),true,n).
'$ setarg 1 2'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# bda_cons_car'(Term, Arg)
	; Number =:= 2 ->
	    '# bda_cons_cdr'(Term, Arg)
	).
'$ setarg 1 2'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# bda_structure_arg'(Number, Term, Arg).
:- entry(steparg(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (integer(A),A>0,compound(B)),n).
steparg(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], steparg(Number, Term, Arg)).
steparg(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ steparg 1'(Number, Term, Arg).
steparg(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], steparg(Number, Term, Arg)).
:- entry('$ steparg 1'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),A>0),
	 compound(B),n).
'$ steparg 1'(Number, Term, Arg) :-
	var(Term),
	'$ handle_error'(500, [], steparg(Number, Term, Arg)).
'$ steparg 1'(Number, Term, Arg) :-
	compound(Term),
	'$ steparg 1 2'(Number, Term, Arg).
'$ steparg 1'(Number, Term, Arg) :-
	number(Term),
	'$ handle_error'(200, [Term], steparg(Number, Term, Arg)).
:- entry('$ steparg 2'(A,B,C),(deref(A),deref(B),deref(C)),compound(B),
	 (integer(A),A>0),n).
'$ steparg 2'(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], steparg(Number, Term, Arg)).
'$ steparg 2'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ steparg 1 2'(Number, Term, Arg).
'$ steparg 2'(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], steparg(Number, Term, Arg)).
:- entry('$ steparg 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A),A>0,compound(B)),true,n).
'$ steparg 1 2'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# sda_cons_car'(Term, Arg)
	; Number =:= 2 ->
	    '# sda_cons_cdr'(Term, Arg)
	).
'$ steparg 1 2'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# sda_structure_arg'(Number, Term, Arg).
step :-
	'# step'.
:- mode('$ handle_error'(A,B,C),(deref(A),deref(B)),(nonnegative(A),nonvar(B)),
	true,n).
'$ handle_error'(ErrorNumber, Blanks, Goal) :-
	'$ current_predicate *1 2'(_, handle_error(_, _, _)), !,
	call(handle_error(ErrorNumber, Blanks, Goal)).
'$ handle_error'(ErrorNumber, _, _) :-
	unknown_predicate_condition(ErrorNumber),
	'$ prolog_flag 1'(unknown_predicate, fail), !,
	fail.
'$ handle_error'(ErrorNumber, _, _) :-
	type_failure_condition(ErrorNumber),
	'$ prolog_flag 1'(type_failure, fail), !,
	fail.
'$ handle_error'(ErrorNumber, _, _) :-
	file_error_condition(ErrorNumber),
	'$ prolog_flag 1'(file_error, fail), !,
	fail.
'$ handle_error'(ErrorNumber, Blanks, Goal) :-
	'$ error_data'(ErrorNumber, ErrorPhrase, DetailTemplate, Action),
	'$ current_output *1'(Output),
	'$ set_output 1'(user_error),
	'$ format'("~N[~a: ", [ErrorPhrase], _),
	'$ format 1'(DetailTemplate, Blanks, _),
	'$ format'(":~n ~q]~n", [Goal], _),
	'$ set_output 1'(Output),
	call(Action).
:- entry(error_data(A,B,C,D),(deref(A),deref(B),deref(C),deref(D)),true,
	 (nonnegative(A),atom(B),cons(C),ground(C),atom(D)),n).
error_data(ErrorNumber, ErrorPhrase, DetailTemplate, Action) :-
	'$ error_data'(ErrorNumber, X, Y, Z),
	ErrorPhrase = X,
	DetailTemplate = Y,
	Action = Z.
:- mode('$ error_data'(A,B,C,D),(deref(A),uninit(B),uninit(C),uninit(D)),true,
	(nonnegative(A),atom(B),deref(B),cons(C),ground(C),rderef(C),atom(D),
	deref(D)),n).
'$ error_data'(0, 'WARNING', "~q is unknown", fail).
'$ error_data'(100, 'WARNING', "~q is not an integer", fail).
'$ error_data'(105, 'WARNING', "~q does not evaluate to an integer", fail).
'$ error_data'(110, 'WARNING', "~q is not a nonnegative integer", fail).
'$ error_data'(120, 'WARNING', "~q is not a positive integer", fail).
'$ error_data'(130, 'WARNING', "~q is not an ASCII character code", fail).
'$ error_data'(135, 'WARNING', 
	       "~q does not evaluate to an ASCII character code", fail).
'$ error_data'(140, 'WARNING', "~q is not a float", fail).
'$ error_data'(150, 'WARNING', "~q is not a number", fail).
'$ error_data'(155, 'WARNING', "~q does not evaluate to a number", fail).
'$ error_data'(160, 'WARNING', "~q is not an atom", fail).
'$ error_data'(165, 'WARNING', "~q is not an atomic term", fail).
'$ error_data'(175, 'WARNING', "~q is not a list", fail).
'$ error_data'(180, 'WARNING', "~q is not a nonempty list", fail).
'$ error_data'(185, 'WARNING', "~q is not a proper list", fail).
'$ error_data'(190, 'WARNING', "~q is not a list of ASCII character codes",
	       fail).
'$ error_data'(195, 'WARNING',
	       "~q is not a proper list of ASCII character codes", fail).
'$ error_data'(200, 'WARNING', "~q is a number", fail).
'$ error_data'(210, 'WARNING', "~q is not <, > or =", fail).
'$ error_data'(220, 'WARNING', "~q is not a proper list of Key-Value elements",
	       fail).
'$ error_data'(230, 'WARNING', "~q is not a legal goal", fail).
'$ error_data'(240, 'WARNING', "~q is not a legal clause head", fail).
'$ error_data'(250, 'WARNING', "~q is not a legal predicate specifier", fail).
'$ error_data'(260, 'WARNING', "~q is not an integer, atom or compound term",
	       fail).
'$ error_data'(270, 'WARNING', "~q is not a legal database reference", fail).
'$ error_data'(280, 'WARNING',
	       "~q is not built_in, dynamic, interpreted or compiled", fail).
'$ error_data'(290, 'WARNING', "~q is not an integer between 0 and 1200",
	       fail).
'$ error_data'(295, 'WARNING', "~q is not an integer between 1 and 1200",
	       fail).
'$ error_data'(300, 'WARNING', "~q is not fx, fy, xfx, xfy, yfx, xf or yf",
	       fail).
'$ error_data'(310, 'WARNING', "~s~*c is not a legal control option", fail).
'$ error_data'(315, 'WARNING', "~d is not between 2 and 36", fail).
'$ error_data'(320, 'WARNING', "too few arguments for control", fail).
'$ error_data'(325, 'WARNING', "too many arguments for control", fail).
'$ error_data'(330, 'WARNING', "~q is not a legal flag", fail).
'$ error_data'(335, 'WARNING', "~q is not a legal value for the ~a flag",
	       fail).
'$ error_data'(340, 'WARNING', "~q is not a legal file name", fail).
'$ error_data'(345, 'WARNING', "~q is not a legal absolute file name", fail).
'$ error_data'(350, 'WARNING', "~q is not a known library", fail).
'$ error_data'(360, 'WARNING', "~q is not a legal stream object", fail).
'$ error_data'(370, 'WARNING', "~q is not a legal file name or stream object",
	       fail).
'$ error_data'(380, 'WARNING', "~q is not read, write or append", fail).
'$ error_data'(390, 'WARNING', 
	       "~q is not the name of a file opened by see/1 or tell/1", true).
'$ error_data'(400, 'WARNING', "~q fails", fail).
'$ error_data'(410, 'WARNING', "~q is not a legal specifier", fail).
'$ error_data'(500, 'FAULT', "insufficient instantiation", abort).
'$ error_data'(510, 'FAULT', "arity ~d exceeds 255", abort).
'$ error_data'(600, 'ERROR', "cannot open ~a", abort).
'$ error_data'(610, 'ERROR', "cannot find ~a", abort).
'$ error_data'(620, 'ERROR', "cannot read ~a", abort).
'$ error_data'(630, 'ERROR', "cannot write ~a", abort).
'$ error_data'(650, 'ERROR', "~q is not a current stream", abort).
'$ error_data'(660, 'ERROR', "~q is not a current input stream", abort).
'$ error_data'(670, 'ERROR', "~q is not a current output stream", abort).
'$ error_data'(680, 'ERROR', "cannot read past end of file", abort).
'$ error_data'(685, 'ERROR', "cannot read past end of file", halt).
'$ error_data'(690, 'ERROR', "cannot change directory to ~a", abort).
'$ error_data'(695, 'ERROR', "cannot expand ~a", abort).
'$ error_data'(700, 'ERROR', "~q is ~a", abort).
:- entry(unknown_predicate_condition(A),deref(A),true,nonnegative(A),n).
unknown_predicate_condition(0).
:- entry(type_failure_condition(A),deref(A),true,nonnegative(A),n).
type_failure_condition(100).
type_failure_condition(105).
type_failure_condition(110).
type_failure_condition(120).
type_failure_condition(130).
type_failure_condition(135).
type_failure_condition(140).
type_failure_condition(150).
type_failure_condition(155).
type_failure_condition(160).
type_failure_condition(165).
type_failure_condition(175).
type_failure_condition(180).
type_failure_condition(185).
type_failure_condition(190).
type_failure_condition(195).
type_failure_condition(200).
type_failure_condition(210).
type_failure_condition(220).
type_failure_condition(230).
type_failure_condition(240).
type_failure_condition(250).
type_failure_condition(260).
type_failure_condition(270).
type_failure_condition(280).
type_failure_condition(290).
type_failure_condition(295).
type_failure_condition(300).
type_failure_condition(310).
type_failure_condition(315).
type_failure_condition(320).
type_failure_condition(330).
type_failure_condition(335).
type_failure_condition(340).
type_failure_condition(345).
type_failure_condition(350).
type_failure_condition(360).
type_failure_condition(370).
type_failure_condition(380).
type_failure_condition(390).
type_failure_condition(400).
type_failure_condition(410).
:- entry(file_error_condition(A),deref(A),true,nonnegative(A),n).
file_error_condition(600).
file_error_condition(610).
file_error_condition(620).
file_error_condition(630).
:- entry('$ eq_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ eq_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ eq_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ eq'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ eq'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ eq'(X, Y))
	).
:- entry('$ feq_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ feq_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ feq_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ eq'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ eq'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ eq'(X, Y))
	).
:- entry('$ ne_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ ne_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ ne_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ne'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ne'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ne'(X, Y))
	).
:- entry('$ fne_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fne_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fne_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ne'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ne'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ne'(X, Y))
	).
:- entry('$ lt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ lt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ lt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ lt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ lt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ lt'(X, Y))
	).
:- entry('$ flt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ flt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ flt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ lt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ lt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ lt'(X, Y))
	).
:- entry('$ ge_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ ge_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ ge_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ge'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ge'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ge'(X, Y))
	).
:- entry('$ fge_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fge_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fge_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ ge'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ ge'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ ge'(X, Y))
	).
:- entry('$ gt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ gt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ gt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ gt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ gt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ gt'(X, Y))
	).
:- entry('$ fgt_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fgt_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fgt_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ gt'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ gt'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ gt'(X, Y))
	).
:- entry('$ le_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ le_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( integer(X) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ le_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ le'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ le'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ le'(X, Y))
	).
:- entry('$ fle_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fle_error'(X, Y) :-
	( nonvar(X),
	  nonvar(Y) ->
	    ( float(X) ->
	    ( float(Y) ->
		write('*** erroneous ''$ fle_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ le'(X, Y))
	    )
	    ; '$ handle_error'(150, [X], '$ le'(X, Y))
	    )
	; '$ handle_error'(500, [], '$ le'(X, Y))
	).
:- entry('$ add_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ add_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ add_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ add'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ add'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ add'(Y, Z, _))
	).
:- entry('$ fadd_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fadd_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
		write('*** erroneous ''$ fadd_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ add'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ add'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ add'(Y, Z, _))
	).
:- entry('$ sub_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ sub_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ sub_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ sub'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ sub'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sub'(Y, Z, _))
	).
:- entry('$ fsub_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fsub_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
		write('*** erroneous ''$ fsub_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ sub'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ sub'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sub'(Y, Z, _))
	).
:- entry('$ mul_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ mul_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ mul_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ mul'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ mul'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ mul'(Y, Z, _))
	).
:- entry('$ fmul_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fmul_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
		write('*** erroneous ''$ fmul_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Z], '$ mul'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ mul'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ mul'(Y, Z, _))
	).
:- entry('$ fdiv_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ fdiv_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( float(Y) ->
	    ( float(Z) ->
	    ( Z =\= 0.0 ->
		write('*** erroneous ''$ fdiv_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(155, [Y/Z], '$ div'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Z], '$ div'(Y, Z, _))
	    )
	    ; '$ handle_error'(150, [Y], '$ div'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ div'(Y, Z, _))
	).
:- entry('$ div_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ div_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		write('*** erroneous ''$ div_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(105, [Y//Z], '$ quo'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Z], '$ quo'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ quo'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ quo'(Y, Z, _))
	).
:- entry('$ mod_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ mod_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
	    ( Z =\= 0 ->
		write('*** erroneous ''$ mod_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(105, [Y mod Z], '$ rem'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Z], '$ rem'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ rem'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ rem'(Y, Z, _))
	).
:- entry('$ int_error'(A),deref(A),true,true,n).
'$ int_error'(Y) :-
	( nonvar(Y) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ int_error''/1 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ int'(Y, _))
	    )
	; '$ handle_error'(500, [], '$ int'(Y, _))
	).
:- entry('$ flt_error'(A),deref(A),true,true,n).
'$ flt_error'(Y) :-
	( nonvar(Y) ->
	    ( float(Y) ->
		write('*** erroneous ''$ flt_error''/1 call ***'), nl,
		abort
	    ; '$ handle_error'(150, [Y], '$ flt'(Y, _))
	    )
	; '$ handle_error'(500, [], '$ flt'(Y, _))
	).
:- entry('$ not_error'(A),deref(A),true,true,n).
'$ not_error'(Y) :-
	( nonvar(Y) ->
	    ( integer(Y) ->
		write('*** erroneous ''$ not_error''/1 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Y], '$ not'(Y, _))
	    )
	; '$ handle_error'(500, [], '$ not'(Y, _))
	).
:- entry('$ and_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ and_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ and_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ and'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ and'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ and'(Y, Z, _))
	).
:- entry('$ or_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ or_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ or_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ or'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ or'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ or'(Y, Z, _))
	).
:- entry('$ sll_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ sll_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ sll_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ sll'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ sll'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sll'(Y, Z, _))
	).
:- entry('$ sra_error'(A,B),(deref(A),deref(B)),true,true,n).
'$ sra_error'(Z, Y) :-
	( nonvar(Y),
	  nonvar(Z) ->
	    ( integer(Y) ->
	    ( integer(Z) ->
		write('*** erroneous ''$ sra_error''/2 call ***'), nl,
		abort
	    ; '$ handle_error'(100, [Z], '$ sra'(Y, Z, _))
	    )
	    ; '$ handle_error'(100, [Y], '$ sra'(Y, Z, _))
	    )
	; '$ handle_error'(500, [], '$ sra'(Y, Z, _))
	).
:- entry('$ declare_dynamic'(A),true,true,true,n).
'$ declare_dynamic'(Predicate) :-
	( Predicate = Symbol/Arity,
	  atom(Symbol),
	  nonnegative(Arity), Arity =< 255 ->
	    '$ functor *1 2 3'(Head, Symbol, Arity),
	    ( '$ predicate_property 1 *2'(Head, Property),
	      ( Property == built_in, ForErrorMessage = 'built-in'
	      ; Property == compiled, ForErrorMessage = compiled
	      ) ->
		'$ handle_error'(700, [Predicate, ForErrorMessage],
				 '$ declare_dynamic'(Predicate))
	    ; atom(Head) ->
		'# get_atom_block'(Head, AtomBlock),
		'# get_atom_block_arg'(2,
				       AtomBlock,
				       X),
		( X \== 0 ->
		    '# set_databases_block_arg'(
		      0,
		      X,
		      1)
		; '# make_databases_block'(1, 0, 0,
					   Databases),
		  '# set_atom_block_arg'(2,
					 AtomBlock,
					 Databases)
		)
	    ; structure(Head) ->
		'# get_structure_functor'(Head, Functor),
		'# get_functor_block'(Functor, FunctorBlock),
		'# get_functor_block_arg'(1,
					  FunctorBlock,
					  X),
		( X \== 0 ->
		    '# set_databases_block_arg'(
		      0,
		      X,
		      1)
		; '# make_databases_block'(1, 0, 0,
					   Databases),
		  '# set_functor_block_arg'(1,
					    FunctorBlock,
					    Databases)
		)
	    )
	; Predicate = Symbol/Arity,
	  atom(Symbol),
	  nonnegative(Arity) ->
	    '$ handle_error'(510, [Arity], '$ declare_dynamic'(Predicate))
	; '$ handle_error'(250, [Predicate], '$ declare_dynamic'(Predicate))
	).
:- entry('$ asserta'(A),true,true,true,n).
'$ asserta'(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, '$ asserta'(Clause)),
	'$ assert 1 *2'(a, Head, Body, _).
:- entry('$ assertz'(A),true,true,true,n).
'$ assertz'(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, '$ assertz'(Clause)),
	'$ assert 1 *2'(z, Head, Body, _).
:- mode('$ call_foreign'(A),deref(A),(atom(A);structure(A)),true,n).
 '$ call_foreign'(Goal) :-
	'$ functor 1 *2 *3'(Goal, Symbol, Arity),
	'$ functor *1 2 3'(Specification, Symbol, Arity),
	foreign(_, _, Specification),
	'$ prolog_to_foreign'(Arity, Specification, Goal, [], Args, 0,
			      ArgCount),
	'$ call_foreign'(Goal, Args, ArgCount, ReturnValue),
	'$ foreign_to_prolog'(1, Arity, Specification, Args, ReturnValue,
			      Goal).
:- mode('$ prolog_to_foreign'(A,B,C,D,E,F,G),
	(deref(A),deref(B),deref(C),uninit(E),deref(F),uninit(G)),
	(nonnegative(A),(atom(B);(structure(B),ground(B))),
	(atom(C);structure(C)),list(D),ground(D),rderef(D),nonnegative(F)),
	(list(E),ground(E),rderef(E),nonnegative(G),deref(G)),n).
'$ prolog_to_foreign'(I, _, _, Args, Args, ArgCount, ArgCount) :-
	I =:= 0.
'$ prolog_to_foreign'(I, Specification, Goal, Args0, Args, ArgCount0,
		      ArgCount) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Specification, ArgSpecification),
	'$ arg 1 2 *3'(I, Goal, Arg),
	'$ prolog_to_foreign'(ArgSpecification, Arg, Args0, Args1, ArgCount0,
			      ArgCount1),
	I1 is I-1,
	'$ prolog_to_foreign'(I1, Specification, Goal, Args1, Args, ArgCount1,
			      ArgCount).
:- mode('$ prolog_to_foreign'(A,B,C,D,E,F),
	(deref(B),uninit(D),deref(E),uninit(F)),
	(compound(A),ground(A),rderef(A),list(C),ground(C),rderef(C),
	nonnegative(E)),
	(list(D),ground(D),rderef(D),nonnegative(F),deref(F)),n).
'$ prolog_to_foreign'(+address(_), Address, Args, [Arg|Args], ArgCount0,
		      ArgCount) :- !,
	'@ prolog_address_to_c_address'(Address, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(+integer, Integer, Args, [Arg|Args], ArgCount0,
		      ArgCount) :- !,
	'@ prolog_integer_to_c_integer'(Integer, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(+string, Atom, Args, [Arg|Args], ArgCount0, ArgCount) :-
!,	'$ atom_chars 1 *2'(Atom, Name),
	'@ prolog_name_to_c_string'(Name, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(+word, Term, Args, [Arg|Args], ArgCount0, ArgCount) :- !,
	'@ prolog_term_to_c_word'(Term, X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(-integer, _Integer, Args, [Arg|Args], ArgCount0,
		      ArgCount) :- !,
	'@ reserve_c_integer'(X), Arg = X,
	ArgCount is ArgCount0+1.
'$ prolog_to_foreign'(_, _, Args, Args, ArgCount, ArgCount).
:- mode('$ call_foreign'(A,B,C,D),(deref(A),deref(C),uninit(D)),
	((atom(A);structure(A)),list(B),ground(B),rderef(B),nonnegative(C)),
	(ground(D),rderef(D)),n).
'$ call_foreign'(Goal, Args, ArgCount, ReturnValue) :-
	atom(Goal),
	'# get_atom_block'(Goal, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       Databases),
	'# get_databases_block_arg'(1,
				    Databases,
				    Code),
	'@ call_c'(Code, Args, ArgCount, X), ReturnValue = X.
'$ call_foreign'(Goal, Args, ArgCount, ReturnValue) :-
	structure(Goal),
	'# get_structure_functor'(Goal, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	'# get_databases_block_arg'(1,
				    Databases,
				    Code),
	'@ call_c'(Code, Args, ArgCount, X), ReturnValue = X.
:- mode('$ foreign_to_prolog'(I,A,B,C,D,E),
	(deref(I),deref(A),deref(B),deref(E)),
	(nonnegative(I),nonnegative(A),(atom(B);(structure(B),ground(B))),
	list(C),ground(C),rderef(C),ground(D),rderef(D),
	(atom(E);structure(E))),true,n).
'$ foreign_to_prolog'(I, A, _, _, _, _) :-
	I > A.
'$ foreign_to_prolog'(I, A, Specification, Args, ReturnValue, Goal) :-
	I =< A,
	'$ arg 1 2 *3'(I, Specification, ArgSpecification),
	'$ arg 1 2 *3'(I, Goal, Arg),
	'$ foreign_to_prolog_1'(ArgSpecification, Args, Args1, ReturnValue,
				Arg),
	I1 is I+1,
	'$ foreign_to_prolog'(I1, A, Specification, Args1, ReturnValue, Goal).
:- mode('$ foreign_to_prolog_1'(A,B,C,D,E),(uninit(C),deref(E)),
	(compound(A),ground(A),rderef(A),list(B),ground(B),rderef(B),
	ground(D),rderef(D)),
	(list(C),ground(C),rderef(C)),n).
'$ foreign_to_prolog_1'(+address(_), [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(+integer, [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(+string, [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(+word, [_|Args], Args, _, _) :- !.
'$ foreign_to_prolog_1'(-integer, [Arg|Args], Args, _, Integer) :- !,
	'@ c_integer_output_to_prolog_integer'(Arg, X), Integer = X.
'$ foreign_to_prolog_1'([-address(_)], Args, Args, ReturnValue, Address) :- !,
	'@ c_address_to_prolog_address'(ReturnValue, X), Address = X.
'$ foreign_to_prolog_1'([-integer], Args, Args, ReturnValue, Integer) :- !,
	'@ c_integer_to_prolog_integer'(ReturnValue, X), Integer = X.
'$ foreign_to_prolog_1'([-strings_descriptor_address], Args, Args, ReturnValue,
			Names) :- !,
	'@ c_vector_descriptor_address_to_prolog_list'(ReturnValue, Strings),
	'$ c_strings_to_prolog_names'(Strings, Names).
'$ foreign_to_prolog_1'([-string], Args, Args, ReturnValue, Atom) :- !,
	'@ c_string_to_prolog_name'(ReturnValue, Name),
	'$ atom_chars *1 2'(X, Name), Atom = X.
'$ foreign_to_prolog_1'(_, Args, Args, _, _).
:- mode('$ c_strings_to_prolog_names'(A,B),deref(B),
	(list(A),ground(A),rderef(A)),true,n).
'$ c_strings_to_prolog_names'([], []).
'$ c_strings_to_prolog_names'([String|Strings], [Name|Names]) :-
	'@ c_string_to_prolog_name'(String, X), Name = X,
	'$ c_strings_to_prolog_names'(Strings, Names).
foreign(absoluteFileName,
	c,
	'! absolute_file_name'(+string, [-string])).
foreign(atEndOfFile,
	c,
	'! at_end_of_file'(+address('FILE'), [-string])).
foreign(changeDirectory,
	c,
	'! change_directory'(+string, [-string])).
foreign(clearEndOfFile,
	c,
	'! clear_end_of_file'(+address('FILE'))).
foreign(closeStream,
	c,
	'! close_stream'(+address('FILE'))).
foreign(errorStream,
	c,
	'! error_stream'([-address('FILE')])).
foreign(executeShCommand,
	c,
	'! execute_sh_command'(+string, [-string])).
foreign(executeShellCommand,
	c,
	'! execute_shell_command'(+string, [-string])).
foreign(fileName,
	c,
	'! file_name'(+string, +string, [-string])).
foreign(flushStream,
	c,
	'! flush_stream'(+address('FILE'))).
foreign(inputStream,
	c,
	'! input_stream'([-address('FILE')])).
foreign(isPresent,
	c,
	'! is_present'(+string, [-string])).
foreign(isReadable,
	c,
	'! is_readable'(+string, [-string])).
foreign(isWritable,
	c,
	'! is_writable'(+string, [-string])).
foreign(nullDeviceName,
	c,
	'! null_device_name'([-string])).
foreign(openStream,
	c,
	'! open_stream'(+string, +string, [-address('FILE')])).
foreign(outputStream,
	c,
	'! output_stream'([-address('FILE')])).
foreign(prologArgNames,
	c,
	'! prolog_arg_names'([-strings_descriptor_address])).
foreign(statistics,
	c,
	'! statistics'(+integer, +integer, -integer, -integer, -integer)).
foreign(terminal,
	c,
	'! terminal'(+address('FILE'), [-integer])).
foreign(varNumber,
	c,
	'! var_number'(+word, [-integer])).
garbage_collect :-
	'@ garbage_collect'.
:- entry(statistics(A,B),deref(A),true,
	 (ground(A),(atom(A);structure(A)),list(B)),n).
statistics( runtime, [Total,Increment] ) :-
        '$ call_foreign'( '! statistics'( 0, 0,
		Total, Increment, _ ) ).
statistics( memory, [Size,0] ) :-
        '$ call_foreign'( '! statistics'( 1, 0,
		Size, _, _ ) ).
statistics( core, [Size,0] ) :-
        '$ call_foreign'( '! statistics'( 1, 0,
		Size, _, _ ) ).
statistics( overflows, [Time] ) :-
	'$ call_foreign'( '! statistics'( 4, 0,
		Time, _, _ ) ).
statistics( memory(Section), [Active,Free] ) :-
	'$ section_number'( Section, Number ),
        '$ call_foreign'( '! statistics'( 2, Number,
		Active, Free, _ ) ).
statistics( garbage_collections(Section), [Count,Freed,Time] ) :-
	'$ section_number'( Section, Number ),
        '$ call_foreign'( '! statistics'( 3, Number,
		Count, Freed, Time ) ).
statistics( shifts(Section), [Count,Time] ) :-
	'$ section_number'( Section, Number ),
        '$ call_foreign'( '! statistics'( 5, Number,
		Count, Time, _ ) ).
statistics( Specifier, Statistics ) :-
	\+ '$ is_legal_statistics_specifier'(Specifier), !,
	'$ handle_error'(410, [Specifier], statistics(Specifier, Statistics)).
statistics( Specifier, Statistics ) :-
	\+ is_list(Statistics),
	'$ handle_error'(175, [Statistics], statistics(Specifier, Statistics)).
'$ is_legal_statistics_specifier'( runtime ).
'$ is_legal_statistics_specifier'( memory ).
'$ is_legal_statistics_specifier'( core ).
'$ is_legal_statistics_specifier'( overflows ).
'$ is_legal_statistics_specifier'( memory(Section) ) :-
	'$ section_number'( Section, _ ).
'$ is_legal_statistics_specifier'( garbage_collections(Section) ) :-
	'$ section_number'( Section, _ ).
'$ is_legal_statistics_specifier'( shifts(Section) ) :-
	'$ section_number'( Section, _ ).
'$ section_number'( firm_heap,   0   ).
'$ section_number'( system_heap, 1 ).
'$ section_number'( atom_table,  2  ).
'$ section_number'( heap,        3        ).
'$ section_number'( trail,       4       ).
'$ section_number'( stack,       5       ).
'$ section_number'( sda_queue,   6   ).
:- entry(statistics,true,true,true,n).
statistics :-
	statistics(              runtime,             [Rtime|_]  ),
	statistics(              memory,              [Mtotal|_] ),
	statistics(              overflows,           [Otime|_]  ),
	statistics(              memory(firm_heap),   FHmem      ),
	statistics( garbage_collections(firm_heap),   FHgc       ),
	statistics(              shifts(firm_heap),   FHov       ),
	statistics(              memory(system_heap), SHmem      ),
	statistics(              shifts(system_heap), SHov       ),
	statistics(              memory(atom_table),  ATmem      ),
	statistics(              shifts(atom_table),  ATov       ),
	statistics(              memory(heap),        Hmem       ),
	statistics( garbage_collections(heap),        Hgc        ),
	statistics(              shifts(heap),        Hov        ),
	statistics(              memory(trail),       Tmem       ),
	statistics( garbage_collections(trail),       Tgc        ),
	statistics(              shifts(trail),       Tov        ),
	statistics(              memory(stack),       Smem       ),
	statistics(              shifts(stack),       Sov        ),
	statistics(              memory(sda_queue),   SQmem      ),
	statistics(              shifts(sda_queue),   SQov       ),
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	nl,
	write( 'memory section     total bytes    active      free   shifts   time spent' ), nl,
	write( '-----------------  ----------- --------- ---------   ------   ----------' ), nl,
	write( '   system space' ), nl,
	'$ statistics_memory'( 'firm heap  ', FHmem, FHov ),
	'$ statistics_memory'( 'system heap', SHmem, SHov ),
	'$ statistics_memory'( 'atom table ', ATmem, ATov ),
	write( '   global space' ), nl,
	'$ statistics_memory'( 'heap       ',  Hmem,  Hov ),
	'$ statistics_memory'( 'trail      ',  Tmem,  Tov ),
	'$ statistics_memory'( 'SDA queue  ', SQmem, SQov ),
	write( '   local space' ), nl,
	'$ statistics_memory'( 'stack      ',  Smem,  Sov ),
	write( 'memory (total)       ' ),
	'$ statistics_integer'( Mtotal ), nl,
	nl,
	write( 'memory section   garbage collections   bytes freed   time spent' ), nl,
	write( '--------------   -------------------   -----------   ----------' ), nl,
	'$ statistics_gc'( 'firm heap', FHgc ),
	'$ statistics_gc'( 'heap     ',  Hgc ),
	'$ statistics_gc'( 'trail    ',  Tgc ),
	format( '~n~3d seconds runtime, ~3d seconds handling overflows~n',
	        [Rtime,Otime] ),
	'$ set_output 1'(Output),
	fail.
statistics.
'$ statistics_memory'( Section, [Active,Free], [Count,Time] ) :-
	Size is Active + Free,
	format( '      ~a    ', Section ),
	'$ statistics_integer'( Size   ), write( ' ' ),
	'$ statistics_integer'( Active ), write( ' ' ),
	'$ statistics_integer'( Free   ), write( '' ),
	'$ statistics_integer'( Count  ), write( '   ' ),
	'$ statistics_time'( Time ), nl.
'$ statistics_gc'( Section, [Count,Bytes,Time] ) :-
	format( '   ~a               ', Section ),
	'$ statistics_integer'( Count ), write( '     ' ),
	'$ statistics_integer'( Bytes ), write( '   ' ),
	'$ statistics_time'( Time ), nl.
'$ statistics_integer'( Int ) :- Int < 10, !, format( '        ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 100, !, format( '       ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 1000, !, format( '      ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 10000, !, format( '     ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 100000, !, format( '    ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 1000000, !, format( '   ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 10000000, !, format( '  ~d', Int ).
'$ statistics_integer'( Int ) :- Int < 100000000, !, format( ' ~d', Int ).
'$ statistics_integer'( Int ) :-                      format( '~d', Int ).
'$ statistics_time'( Time ) :-  Time < 10000, !, format( '     ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 100000, !, format( '    ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 1000000, !, format( '   ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 10000000, !, format( '  ~3d', Time ).
'$ statistics_time'( Time ) :-  Time < 100000000, !, format( ' ~3d', Time ).
'$ statistics_time'( Time ) :-                        format( '~3d', Time ).
:- entry(expand_term(A,B),(deref(A),deref(B)),true,true,n).
expand_term(Term, Term1) :-
	'$ current_predicate *1 2'(_, term_expansion(_, _)),
	call(term_expansion(Term, Term1)), !.
expand_term(Term, Term) :-
	var(Term), !.
expand_term((Head --> Body), Term1) :-
	G = expand_term((Head --> Body), Term1),
	'$ expand_head'(Head, S0, S1, Head1, A, G), !,
	'$ expand_body'(Body, S0, S1, B, F, G),
	( F = false ->
	    ( B = true ->
		B1 = (S1 = S0)
	    ; B1 = (B, S1 = S0)
	    )
	; B1 = B
	),
	( A = true ->
	    Body1 = B1
	; Body1 = (B1, A)
	),
	Term1 = (Head1 :- Body1).
expand_term(Term, Term).
:- mode('$ expand_head'(A,B,C,D,E,F),(deref(A),uninit(B),uninit(C),uninit(E)),
	true,true,n).
'$ expand_head'(Head, _, _, _, _, _) :-
	var(Head), !,
	fail.
'$ expand_head'((Head, Xs), S0, S1, Head1, A, G) :-
	is_proper_list(Xs), !,
	'$ expand_terminals'(Xs, S, S1, A, _),
	'$ expand_head'(Head, S0, S, Head1, G).
'$ expand_head'(Head, S0, S, Head1, true, G) :-
	'$ expand_head'(Head, S0, S, Head1, G).
:- mode('$ expand_head'(A,B,C,D,E),(deref(A),uninit(B)),true,true,n).
'$ expand_head'(Head, _, _, _, _) :-
	var(Head), !,
	fail.
'$ expand_head'(Head, _, _, Head, _) :-
	number(Head), !.
'$ expand_head'(Head, S0, S, Head1, _) :-
	'$ functor 1 *2 *3'(Head, Symbol, Arity),
	I1 is Arity+1,
	I2 is Arity+2,
	I2 =< 255, !,
	'$ functor *1 2 3'(X, Symbol, I2), Head1 = X,
	'$ unify_args'(Arity, Head, X),
	'$ arg 1 2'(I1, Head1, S0),
	'$ arg 1 2'(I2, Head1, S).
'$ expand_head'(Head, _, _, _, G) :-
	'$ functor 1 *2 *3'(Head, _, Arity),
	I2 is Arity+2,
	'$ handle_error'(510, [I2], G).
:- mode('$ expand_body'(A,B,C,D,E,F),(deref(A),uninit(D)),true,true,n).
'$ expand_body'(Goal, S0, S, phrase(Goal, S0, S), true, _) :-
	var(Goal), !.
'$ expand_body'((A, B), S0, S, Goals, F, G) :- !,
	'$ expand_body'(A, S0, S1, A1, FA, G),
	'$ expand_body'(B, S1, S,  B1, FB, G),
	( FA = false, FB = false ->
	    ( A1 = true, B1 = true ->
		Goals = true
	    ; A1 = true ->
		Goals = B1
	    ; B1 = true ->
		Goals = A1
	    ; Goals = (A1, B1)
	    )
	; FA = false ->
	    F = true,
	    S0 = S1,
	    ( A1 = true ->
		Goals = B1
	    ; Goals = (A1, B1)
	    )
	; FB = false ->
	    F = true,
	    S1 = S,
	    ( B1 = true ->
		Goals = A1
	    ; Goals = (A1, B1)
	    )
	; F = true,
	  Goals = (A1, B1)
	).
'$ expand_body'((A ; B), S0, S, Goals, true, G) :- !,
	'$ expand_body'(A, S0, SA, A1, FA, G),
	'$ expand_body'(B, S0, SB, B1, FB, G),
	( FA = false, FB = false ->
	    ( A1 = true ->
		A2 = (S = S0)
	    ; A2 = (A1, S = S0)
	    ),
	    ( B1 = true ->
		B2 = (S = S0)
	    ; B2 = (B1, S = S0)
	    ),
	    Goals = (A2 ; B2)
	; FA = false ->
	    SB = S,
	    ( A1 = true ->
		Goals = ((S = S0) ; B1)
	    ; Goals = ((A1, S = S0) ; B1)
	    )
	; FB = false ->
	    SA = S,
	    ( B1 = true ->
		Goals = (A1 ; (S = S0))
	    ; Goals = (A1 ; (B1, S = S0))
	    )
	; SA = S,
	  SB = S,
	  Goals = (A1 ; B1)
	).
'$ expand_body'((A -> B), S0, S, Goals, true, G) :- !,
	'$ expand_body'(A, S0, S1, A1, FA, G),
	'$ expand_body'(B, S1, S,  B1, FB, G),
	( FA = false, FB = false ->
	    ( B1 = true ->
		Goals = (A1 -> (S = S0))
	    ; Goals = (A1 -> (B1, S = S0))
	    )
	; FA = false ->
	    S0 = S1,
	    Goals = (A1 -> B1)
	; FB = false ->
	    S1 = S,
	    ( B1 = true ->
		Goals = (A1 -> (S = S0))
	    ; Goals = (A1 -> (B1, S = S0))
	    )
	; Goals = (A1 -> B1)
	).
'$ expand_body'(\+ A, S0, S, Goals, true, G) :- !,
	'$ expand_body'(A, S0, _, A1, _, G),
	Goals = (A1 -> fail ; (S = S0)).
'$ expand_body'(Goal, S0, S, Goals, F, G) :-
	'$ expand_goal'(Goal, S0, S, Goals, F, G).
:- mode('$ expand_goal'(A,B,C,D,E,F),(deref(A),uninit(D)),nonvar(A),true,n).
'$ expand_goal'(Goal, _, _, Goal, _, _) :-
        number(Goal), !.
'$ expand_goal'(!, _, _, !, _, _) :- !.
'$ expand_goal'({Goals}, _, _, Goals, _, _) :- !.
'$ expand_goal'(Xs, S0, S, Goals, F, _) :-
	is_proper_list(Xs), !,
	'$ expand_terminals'(Xs, S0, S, Goals, F).
'$ expand_goal'(Goal, S0, S, Goal1, true, _) :-
	'$ functor 1 *2 *3'(Goal, Symbol, Arity),
	I1 is Arity+1,
	I2 is Arity+2,
	I2 =< 255, !,
	'$ functor *1 2 3'(Goal1, Symbol, I2),
	'$ unify_args'(Arity, Goal, Goal1),
	'$ arg 1 2'(I1, Goal1, S0),
	'$ arg 1 2'(I2, Goal1, S).
'$ expand_goal'(Goal, _, _, _, _, G) :-
	'$ functor 1 *2 *3'(Goal, _, Arity),
	I2 is Arity+2,
	'$ handle_error'(510, [I2], G).
:- mode('$ expand_terminals'(A,B,C,D,E),deref(A),list(A),true,n).
'$ expand_terminals'([], _, _, true, _).
'$ expand_terminals'([X], S0, S, 'C'(S0, X, S), true) :- !.
'$ expand_terminals'([X|Xs], S0, S, ('C'(S0, X, S1), Goals), true) :-
	'$ expand_terminals'(Xs, S1, S, Goals, _).
:- entry(phrase(A,B),(deref(A),deref(B)),true,true,n).
phrase(Form, List) :-
	var(Form), !,
	'$ handle_error'(500, [], phrase(Form, List)).
phrase(Form, List) :-
	'$ phrase'(Form, List, [], phrase(Form, List)).
:- entry(phrase(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
phrase(Form, List, Rest) :-
	var(Form), !,
	'$ handle_error'(500, [], phrase(Form, List, Rest)).
phrase(Form, List, Rest) :-
	'$ phrase'(Form, List, Rest, phrase(Form, List, Rest)).
:- mode('$ phrase'(A,B,C,D),(deref(A),deref(B),deref(C)),nonvar(A),true,n).
'$ phrase'([X], List, [X|List], _) :- !.
'$ phrase'(Form, List, Rest, _) :-
	'$ functor 1 *2 *3'(Form, Symbol, Arity),
	I1 is Arity+1,
	I2 is Arity+2,
	I2 =< 255, !,
	'$ functor *1 2 3'(Form1, Symbol, I2),
	'$ unify_args'(Arity, Form, Form1),
	'$ arg 1 2'(I1, Form1, List),
	'$ arg 1 2'(I2, Form1, Rest),
	'$ current_predicate *1 2'(_, Form1),
	call(Form1).
'$ phrase'(Form, _, _, G) :-
	'$ functor 1 *2 *3'(Form, Symbol, Arity),
	I2 is Arity+2,
	'$ handle_error'(510, [I2], G).
:- mode('$ unify_args'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonnegative(A),nonvar(B),nonvar(C)),_,n).
'$ unify_args'(I, _, _) :-
	I =:= 0.
'$ unify_args'(I, Goal, Goal1) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Goal, Arg),
	'$ arg 1 2'(I, Goal1, Arg),
	I1 is I-1,
	'$ unify_args'(I1, Goal, Goal1).
:- init_directive('$ see_user'/0).
:- init_directive('$ tell_user'/0).
:- init_directive('$ open_standard_stream'/1).
:- '$ see_user',
   '$ tell_user',
   '$ open_standard_stream'(user_error).
:- init_directive(op/3).
:- op(1200, xfx, [(:-),-->]),
   op(1200, fx, [(:-),(?-)]),
   op(1150, fx, [(dynamic),(meta_predicate),(mode),(multifile),(public)]),
   op(1100, xfy, ;),
   op(1050, xfy, ->),
   op(1000, xfy, ','),
   op(900, fy, [\+,nospy,spy]),
   op(700, xfx, [=,is,=..,==,\==,@<,@>,@=<,@>=,=:=,=\=,<,>,=<,>=]),
   op(600, xfy, :),
   op(500, yfx, [+,-,\/,/\]),
   op(500, fx, [+,-]),
   op(400, yfx, [*,/,//,<<,>>]),
   op(300, xfx, mod),
   op(200, xfy, ^).
:- init_directive('$ declare_dynamic_1'/1).
:- '$ declare_dynamic_1'('$ source_file'(_)),
   '$ declare_dynamic_1'('$ source_file'(_,_)).
:- entry(read(A),deref(A),true,true,n).
read(Term) :-
	'$ current_input *1'(Stream),
	'$ read_1'(Stream, Term, read(Term)).
:- entry(read(A,B),(deref(A),deref(B)),true,true,n).
read(Stream, Term) :-
	'$ current_input *1'(Input),
	Goal = read(Stream, Term),
	'$ set_input'(Stream, Goal),
	'$ read_1'(Stream, Term, Goal),
	'$ set_input 1'(Input).
:- mode('$ read_1'(A,B,C),deref(A),ground(A),true,n).
'$ read_1'(Stream, Term, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    '$ prompt'(Prompt),
	    ( LinePosition =:= 0 ->
		display(Prompt)
	    ; true
	    ),
	    '$ read'(Prompt, Prompt, X, _), Term = X
	; '$ read'(_, _, X, _), Term = X
	).
:- mode('$ read'(A,B,C,D),uninit(C),true,(rderef(C),list(D)),n).
'$ read'(PromptA, PromptB, Term, Vars) :-
	'# repeat',
	    '$ read_tokens'(PromptA, PromptB, Tokens, Vars),
	    ( '$ parse_expression'(Tokens, 1200, Term, LeftOver),
	      '$ check_expression'(LeftOver)
	    ; '$ handle_syntax_error'(Tokens)
	    ),
	!.
:- mode('$ parse_expression'(A,B,C,D),(deref(B),uninit(C),uninit(D)),
	(list(A),rderef(A),nonnegative(B)),(rderef(C),list(D),rderef(D)),n).
'$ parse_expression'([Token|Tokens], MaxPrec, Term, LeftOver) :-
	'$ parse_expression'(Token, Tokens, MaxPrec, Term, LeftOver).
'$ parse_expression'([], _, _, _) :-
	'$ handle_syntax_error'(200, [], []).
:- mode('$ parse_expression'(A,B,C,D,E),(deref(C),uninit(D),uninit(E)),
	((atom(A);structure(A)),rderef(A),list(B),rderef(B),nonnegative(C)),
	true,n).
'$ parse_expression'(var(Var,_), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Var, 0, Term, LeftOver).
'$ parse_expression'(number(Number), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Number, 0, Term, LeftOver).
'$ parse_expression'(atom(-), [number(Number)|Tokens1], MaxPrec, Term,
		     LeftOver) :- !,
	Negative is -Number,
	'$ complete_expression'(Tokens1, MaxPrec, Negative, 0, Term, LeftOver).
'$ parse_expression'(atom(Symbol), ['('|Tokens1], MaxPrec, Term, LeftOver) :-
!,	'$ parse_expression'(Tokens1, 999, Arg, Tokens2),
	'$ parse_args'(Tokens2, Args, Tokens3), !,
	'$ length 1 *2'(Args, 1, Arity),
	( Arity > 255 ->
	    '$ handle_syntax_error'(280, Arity, [atom(Symbol), '('|Tokens1])
	; '$ =.. *1 2'(Term0, Symbol, [Arg|Args], Arity)
	),
	'$ complete_expression'(Tokens3, MaxPrec, Term0, 0, Term, LeftOver).
'$ parse_expression'(atom(Atom), Tokens, MaxPrec, Term, LeftOver) :-
	'$ prefix_op'(Atom, OpPrec, MaxRightPrec), !,
	'$ parse_prefix_op_expression'(Atom, OpPrec, MaxRightPrec, Tokens,
				       MaxPrec, Term, LeftOver).
'$ parse_expression'(atom(Atom), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Atom, 0, Term, LeftOver).
'$ parse_expression'(string(Name), Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens, MaxPrec, Name, 0, Term, LeftOver).
'$ parse_expression'('[', [']'|Tokens1], MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens1, MaxPrec, [], 0, Term, LeftOver).
'$ parse_expression'('[', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 999, Head, Tokens1),
	'$ parse_tail'(Tokens1, Tail, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, [Head|Tail], 0, Term,
				LeftOver).
'$ parse_expression'('{', ['}'|Tokens1], MaxPrec, Term, LeftOver) :- !,
	'$ complete_expression'(Tokens1, MaxPrec, {}, 0, Term, LeftOver).
'$ parse_expression'('{', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 1200, Term0, Tokens1),
	'$ expect_token'('}', Tokens1, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, {}(Term0), 0, Term,
				LeftOver).
'$ parse_expression'(' (', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 1200, Term0, Tokens1),
	'$ expect_token'(')', Tokens1, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, Term0, 0, Term, LeftOver).
'$ parse_expression'('(', Tokens, MaxPrec, Term, LeftOver) :- !,
	'$ parse_expression'(Tokens, 1200, Term0, Tokens1),
	'$ expect_token'(')', Tokens1, Tokens2), !,
	'$ complete_expression'(Tokens2, MaxPrec, Term0, 0, Term, LeftOver).
'$ parse_expression'(Token, Tokens, _, _, _) :-
	'$ handle_syntax_error'(210, Token, [Token|Tokens]).
:- mode('$ complete_expression'(A,B,C,D,E,F),(deref(B),deref(D),uninit(E),
	uninit(F)),(list(A),rderef(A),nonnegative(B),rderef(C),nonnegative(D)),
	true,n).
'$ complete_expression'([Token|Tokens], MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ complete_expression'(Token, Tokens, MaxPrec, Term0, Term0Prec, Term,
				LeftOver).
'$ complete_expression'([], _, Term, _, Term, []).
:- mode('$ complete_expression'(A,B,C,D,E,F,G),(deref(C),deref(E),uninit(F),
	uninit(G)),((atom(A);structure(A)),rderef(A),list(B),rderef(B),
	nonnegative(C),rderef(D),nonnegative(E)),true,n).
'$ complete_expression'(atom(Atom), Tokens, MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ infix_op'(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec),
	'$ postfix_op'(Atom, MaxPostLeftPrec, PostOpPrec), !,
	( Token1 = infix_op(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec),
	  '$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				    Term, LeftOver)
	; Token1 = postfix_op(Atom, MaxPostLeftPrec, PostOpPrec),
	  '$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				    Term, LeftOver)
	).
'$ complete_expression'(atom(Atom), Tokens, MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec), !,
	Token1 = infix_op(Atom, MaxLeftPrec, OpPrec, MaxRightPrec),
	'$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				  Term, LeftOver).
'$ complete_expression'(atom(Atom), Tokens, MaxPrec, Term0, Term0Prec, Term,
			LeftOver) :-
	'$ postfix_op'(Atom, MaxLeftPrec, OpPrec), !,
	Token1 = postfix_op(Atom, MaxLeftPrec, OpPrec),
	'$ complete_expression_1'([Token1|Tokens], MaxPrec, Term0, Term0Prec,
				  Term, LeftOver).
'$ complete_expression'(',', Tokens, MaxPrec, Term0, Term0Prec, Term, LeftOver)
:-	'$ infix_op'(',', MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens, MaxRightPrec, Term1, Tokens1),
	'$ complete_expression_1'(Tokens1, MaxPrec, (Term0,Term1), OpPrec,
				  Term, LeftOver).
'$ complete_expression'(',', Tokens, _, Term, _, Term, [','|Tokens]) :- !.
'$ complete_expression'('|', Tokens, MaxPrec, Term0, Term0Prec, Term, LeftOver)
:-	'$ infix_op'(;, MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens, MaxRightPrec, Term1, Tokens1),
	'$ complete_expression_1'(Tokens1, MaxPrec, (Term0;Term1), OpPrec,
				  Term, LeftOver).
'$ complete_expression'('|', Tokens, _, Term, _, Term, ['|'|Tokens]) :- !.
'$ complete_expression'(']', Tokens, _, Term, _, Term, [']'|Tokens]) :- !.
'$ complete_expression'('}', Tokens, _, Term, _, Term, ['}'|Tokens]) :- !.
'$ complete_expression'(')', Tokens, _, Term, _, Term, [')'|Tokens]) :- !.
'$ complete_expression'(Token, Tokens, _, _, _, _, _) :-
	'$ handle_syntax_error'(220, Token, [Token|Tokens]).
:- mode('$ complete_expression_1'(A,B,C,D,E,F),(deref(B),deref(D),uninit(E),
	uninit(F)),(list(A),rderef(A),nonnegative(B),rderef(C),nonnegative(D)),
	true,n).
'$ complete_expression_1'([Token|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	Token = infix_op(Atom, MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens1, MaxRightPrec, Term1, Tokens2),
	'$ =.. *1 2'(Term2, Atom, [Term0,Term1], 2),
	'$ complete_expression_1'(Tokens2, MaxPrec, Term2, OpPrec, Term,
				  LeftOver).
'$ complete_expression_1'([Token|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	Token = postfix_op(Atom, MaxLeftPrec, OpPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ =.. *1 2'(Term1, Atom, [Term0], 1),
	'$ complete_expression'(Tokens1, MaxPrec, Term1, OpPrec, Term,
				LeftOver).
'$ complete_expression_1'([','|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	'$ infix_op'(',', MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens1, MaxRightPrec, Term1, Tokens2),
	'$ complete_expression_1'(Tokens2, MaxPrec, (Term0,Term1), OpPrec,
				  Term, LeftOver).
'$ complete_expression_1'(['|'|Tokens1], MaxPrec, Term0, Term0Prec, Term,
			  LeftOver) :-
	'$ infix_op'(;, MaxLeftPrec, OpPrec, MaxRightPrec),
	OpPrec =< MaxPrec,
	Term0Prec =< MaxLeftPrec, !,
	'$ parse_expression'(Tokens1, MaxRightPrec, Term1, Tokens2),
	'$ complete_expression_1'(Tokens2, MaxPrec, (Term0;Term1), OpPrec,
				  Term, LeftOver).
'$ complete_expression_1'(LeftOver, _, Term, _, Term, LeftOver).
:- mode('$ parse_prefix_op_expression'(A,B,C,D,E,F,G),
	(deref(A),deref(B),deref(C),deref(E),uninit(F),uninit(G)),
	(atom(A),nonnegative(B),integer(C),list(D),rderef(D),nonnegative(E)),
	true,n).
'$ parse_prefix_op_expression'(Atom, OpPrec, _, Tokens, MaxPrec, _, _) :-
	OpPrec > MaxPrec, !,
	'$ handle_syntax_error'(230, Atom, Tokens).
'$ parse_prefix_op_expression'(Atom, OpPrec, _, Tokens, MaxPrec, Term,
			       LeftOver) :-
	'$ prefix_op_may_parse_as_atom'(Tokens, OpPrec, Tokens1),
	'$ complete_expression_1'(Tokens1, MaxPrec, Atom, OpPrec, Term,
				  LeftOver).
'$ parse_prefix_op_expression'(Atom, OpPrec, MaxRightPrec, Tokens, MaxPrec,
			       Term, LeftOver) :-
	'$ parse_expression'(Tokens, MaxRightPrec, Term0, Tokens1),
	'$ =.. *1 2'(Term1, Atom, [Term0], 1),
	'$ complete_expression_1'(Tokens1, MaxPrec, Term1, OpPrec, Term,
				  LeftOver).
:- mode('$ prefix_op_may_parse_as_atom'(A,B,C),(deref(B),uninit(C)),
	(list(A),rderef(A),nonnegative(B)),(list(C),rderef(C)),n).
'$ prefix_op_may_parse_as_atom'([Token|Tokens], OpPrec, Tokens1) :-
	'$ prefix_op_may_parse_as_atom'(Token, Tokens, OpPrec, Tokens1).
'$ prefix_op_may_parse_as_atom'([], _, []).
:- mode('$ prefix_op_may_parse_as_atom'(A,B,C,D),(deref(C),uninit(D)),
	((atom(A);structure(A)),rderef(A),list(B),rderef(B),nonnegative(C)),
	true,n).
'$ prefix_op_may_parse_as_atom'(atom(_), ['('|_], _, _) :- !,
	fail.
'$ prefix_op_may_parse_as_atom'(atom(Atom), Tokens, OpPrec, [Token1|Tokens]) :-
	'$ infix_op'(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec),
	OpPrec =< MaxInLeftPrec,
	Token1 = infix_op(Atom, MaxInLeftPrec, InOpPrec, MaxInRightPrec).
'$ prefix_op_may_parse_as_atom'(atom(Atom), Tokens, OpPrec, [Token1|Tokens]) :-
	'$ postfix_op'(Atom, MaxPostLeftPrec, PostOpPrec),
	OpPrec =< MaxPostLeftPrec,
	Token1 = postfix_op(Atom, MaxPostLeftPrec, PostOpPrec).
'$ prefix_op_may_parse_as_atom'(',', Tokens, OpPrec, [','|Tokens]) :-
	'$ infix_op'(',', MaxLeftPrec, _, _),
	OpPrec =< MaxLeftPrec.
'$ prefix_op_may_parse_as_atom'('|', Tokens, OpPrec, ['|'|Tokens]) :-
	'$ infix_op'(;, MaxLeftPrec, _, _),
	OpPrec =< MaxLeftPrec.
'$ prefix_op_may_parse_as_atom'(']', Tokens, _, [']'|Tokens]).
'$ prefix_op_may_parse_as_atom'('}', Tokens, _, ['}'|Tokens]).
'$ prefix_op_may_parse_as_atom'(')', Tokens, _, [')'|Tokens]).
:- mode('$ parse_args'(A,B,C),(uninit(B),uninit(C)),(list(A),rderef(A)),
	(list(B),rderef(B),list(C),rderef(C)),n).
'$ parse_args'([','|Tokens1], [Arg|Args], LeftOver) :- !,
	'$ parse_expression'(Tokens1, 999, Arg, Tokens2),
	'$ parse_args'(Tokens2, Args, LeftOver).
'$ parse_args'([')'|LeftOver], [], LeftOver) :- !.
'$ parse_args'(Tokens, _, _) :-
	'$ handle_syntax_error'(240, [], Tokens).
:- mode('$ parse_tail'(A,B,C),(uninit(B),uninit(C)),(list(A),rderef(A)),
	(list(B),rderef(B),list(C),rderef(C)),n).
'$ parse_tail'([','|Tokens1], [Arg|Args], LeftOver) :- !,
	'$ parse_expression'(Tokens1, 999, Arg, Tokens2),
	'$ parse_tail'(Tokens2, Args, LeftOver).
'$ parse_tail'(['|'|Tokens1], Args, LeftOver) :- !,
	'$ parse_expression'(Tokens1, 999, Args, Tokens2),
	'$ expect_token'(']', Tokens2, LeftOver).
'$ parse_tail'([']'|LeftOver], [], LeftOver) :- !.
'$ parse_tail'(Tokens, _, _) :-
	'$ handle_syntax_error'(250, [], Tokens).
:- mode('$ expect_token'(A,B,C),(deref(A),uninit(C)),
	(atom(A),list(B),rderef(B)),(list(C),rderef(C)),n).
'$ expect_token'(Token, [Token|LeftOver], LeftOver) :- !.
'$ expect_token'(Token, Tokens, _) :-
	'$ handle_syntax_error'(260, Token, Tokens).
:- mode('$ check_expression'(A),true,(list(A),rderef(A)),true,n).
'$ check_expression'([]) :- !.
'$ check_expression'(LeftOver) :-
	'$ handle_syntax_error'(270, [], LeftOver).
:- mode('$ prefix_op'(A,B,C),(deref(A),uninit(B),uninit(C)),atom(A),
	(nonnegative(B),deref(B),integer(C),deref(C)),n).
'$ prefix_op'(Atom, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, fx, Atom), !, OpPrec = X,
	MaxRightPrec is OpPrec-1.
'$ prefix_op'(Atom, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, fy, Atom), OpPrec = X,
	MaxRightPrec = OpPrec.
:- mode('$ infix_op'(A,B,C,D),(deref(A),uninit(B),uninit(C),uninit(D)),atom(A),
	(integer(B),deref(B),nonnegative(C),deref(C),integer(D),deref(D)),n).
'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, xfx, Atom), !, OpPrec = X,
	MaxLeftPrec is OpPrec-1,
	MaxRightPrec = MaxLeftPrec.
'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, xfy, Atom), !, OpPrec = X,
	MaxLeftPrec is OpPrec-1,
	MaxRightPrec = OpPrec.
'$ infix_op'(Atom, MaxLeftPrec, OpPrec, MaxRightPrec) :-
	'$ current_op *1 2 3'(X, yfx, Atom), OpPrec = X,
	MaxLeftPrec = OpPrec,
	MaxRightPrec is OpPrec-1.
:- mode('$ postfix_op'(A,B,C),(deref(A),uninit(B),uninit(C)),atom(A),
	(integer(B),deref(B),nonnegative(C),deref(C)),n).
'$ postfix_op'(Atom, MaxLeftPrec, OpPrec) :-
	'$ current_op *1 2 3'(X, xf, Atom), !, OpPrec = X,
	MaxLeftPrec is OpPrec-1.
'$ postfix_op'(Atom, MaxLeftPrec, OpPrec) :-
	'$ current_op *1 2 3'(X, yf, Atom), OpPrec = X,
	MaxLeftPrec = OpPrec.
:- mode('$ handle_syntax_error'(A,B,C),deref(A),
	(nonnegative(A),rderef(B),list(C),rderef(C)),true,n).
'$ handle_syntax_error'(ErrorNumber, Blank, LeftOver) :-
	'$ length 1 *2'(LeftOver, 0, AfterError),
	'$ record 1 *3'(a, '$ syntax_error', (ErrorNumber, Blank, AfterError),
			_),
	fail.
:- mode('$ handle_syntax_error'(A),true,(list(A),rderef(A)),true,n).
'$ handle_syntax_error'(Tokens) :-
	'# recorded 1 *2 *3'('$ syntax_error', ErrorSpecification, RefId),
	ErrorSpecification = (ErrorNumber, Blank, AfterError),
	'$ erase 1'(RefId),
	'$ syntax_error_data'(ErrorNumber, DetailTemplate),
	'$ detokenise'(Blank, Blank1),
	'$ length 1 *2'(Tokens, 0, Total),
	BeforeError is Total-AfterError,
	'$ current_output *1'(Output),
	'$ set_output 1'(user_error),
	'$ format'("~N[SYNTAX ERROR: ", [], _),
	'$ format 1'(DetailTemplate, Blank1, _),
	'$ format'("...~n", [], _),
	'$ write_token_sequence'(Tokens, BeforeError, layout),
	'$ set_output 1'(Output),
	fail.
:- mode('$ detokenise'(A,B),uninit(B),((atom(A);structure(A)),rderef(A)),
	(atom(B),deref(B)),n).
'$ detokenise'(var(_,_),  variable) :- !.
'$ detokenise'(number(_), number  ) :- !.
'$ detokenise'(atom(_),	  atom    ) :- !.
'$ detokenise'(string(_), string  ) :- !.
'$ detokenise'(' (',	  '('     ) :- !.
'$ detokenise'(Blank1,	  Blank1  ).
:- mode('$ write_token_sequence'(A,B,C),deref(B),
	(list(A),rderef(A),nonnegative(B),ground(C),rderef(C)),true,n).
'$ write_token_sequence'(Tokens, BeforeError, _) :-
	BeforeError =:= 0,
	'$ format'("~N ...HERE:~n", [], _),
	'$ write_token_sequence'(Tokens, layout).
'$ write_token_sequence'([Token|Tokens1], BeforeError, Class) :-
	BeforeError =\= 0,
	'$ write_token'(Token, Class, Class1),
	BeforeError1 is BeforeError-1,
	'$ write_token_sequence'(Tokens1, BeforeError1, Class1).
:- mode('$ write_token_sequence'(A,B),true,
	(list(A),rderef(A),ground(B),rderef(B)),true,n).
'$ write_token_sequence'([Token|Tokens1], Class) :-
	'$ write_token'(Token, Class, Class1),
	'$ write_token_sequence'(Tokens1, Class1).
'$ write_token_sequence'([], _) :-
	'$ format'("]~n", [], _).
:- mode('$ write_token'(A,B,C),uninit(C),
	((atom(A);structure(A)),rderef(A),ground(B),rderef(B)),
	(ground(C),rderef(C)),n).
'$ write_token'(' (', Class0, punctuation) :- !,
	(  Class0 = _/prefix_op,
	   '@ put'(0' ),
	   '@ put'(0'()
	;  '@ put'(0'()
	), !.
'$ write_token'(string(Name), Class0, quote) :- !,
	'$ maybe_space'(Class0, quote),
	'@ put'(0'"),
	'$ write_name'(Name, _),
	'@ put'(0'").
'$ write_token'(atom(Atom), Class0, Class) :- !,
	'$ write_atom'(Atom, writeq, _, Class0, Class1),
	(  ( '$ current_op *1 2 3'(_, fx, Atom)
	   ; '$ current_op *1 2 3'(_, fy, Atom)
	   ),
	   Class = Class1/prefix_op
	;  Class = Class1
	), !.
'$ write_token'(number(Number), Class0, alpha) :-
	Number < 0, !,
	'$ maybe_space'(Class0, symbol),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write_token'(number(Number), Class0, alpha) :- !,
	'$ maybe_space'(Class0, alpha),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write_token'(var(_,Name), Class0, alpha) :- !,
	'$ maybe_space'(Class0, alpha),
	'$ write_name'(Name).
'$ write_token'(Token, Class0, Class) :-
	'$ write_atom'(Token, write,  _, Class0, Class).
:- mode('$ read_tokens'(A,B,C,D),uninit(C),true,(list(C),rderef(C),list(D)),n).
'$ read_tokens'(PromptA, PromptB, Tokens, Vars) :-
	'$ read_tokens'(0' , _, PromptA, PromptB, Tokens, VarTable), !,
	'$ table_to_list'(VarTable, Vars).
'$ read_tokens'(_, _, [atom(end_of_file)], []).
:- mode('$ read_tokens'(A,B,C,D,E,F),(deref(A),uninit(E)),integer(A),true,n).
'$ read_tokens'(-1, _, _, _, _, _) :- !,			% EOF
	fail.
'$ read_tokens'(10, Escapes, PromptA, PromptB, Tokens, VarTable) :- !,
	'$ maybe_prompt'(PromptA, PromptB),			% newline
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, PromptA, PromptB, Tokens, VarTable).
'$ read_tokens'(Char, Escapes, PromptA, PromptB, Tokens, VarTable) :-
	Char < 0'!, !,						% layout char
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, PromptA, PromptB, Tokens, VarTable).
'$ read_tokens'(Char, Escapes, PromptA, PromptB, Tokens, VarTable) :-
	Char > 0'~, !,						% layout char
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, PromptA, PromptB, Tokens, VarTable).
'$ read_tokens'(0'%, Escapes, _, PromptB, Tokens, VarTable) :- !, % % comment
	'# repeat',
	    '@ get0'(Char1),
	    ( Char1 =:= -1, !, fail
	    ; Char1 =:= 10
	    ),
	!,
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens, VarTable).
'$ read_tokens'(0'/, Escapes, _, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),					% / * comment ?
	'$ read_after_/'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'., Escapes, _, PromptB, Tokens, VarTable) :- !, % full stop ?
	'@ get0'(Char1),
	'$ read_after_.'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'[, Escapes, _, PromptB, Tokens, VarTable) :- !, % [] ?
	'@ get0'(Char1),
	'$ read_after_['(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'|, Escapes, _, PromptB, ['|'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'], Escapes, _, PromptB, [']'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'{, Escapes, _, PromptB, Tokens, VarTable) :- !, % {} ?
	'@ get0'(Char1),
	'$ read_after_{'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_tokens'(0'}, Escapes, _, PromptB, ['}'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'(, Escapes, _, PromptB, [' ('|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'), Escapes, _, PromptB, [')'|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0',, Escapes, _, PromptB, [','|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'_, Escapes, _, PromptB, [var(Var,Name)|Tokens1], VarTable) :-
!,	'$ read_alphanumeric'(0'_, Name, Char1),		% var
	( '# compare_names'(X, Name, "_"), X == = ->
	    true
	; '$ atom_chars *1 2'(Atom, Name),
	  '$ var_table'(Name, Atom, Var, VarTable)
	),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [var(Var,Name)|Tokens1], VarTable)
:-	Char >= 0'A, Char =< 0'Z, !,				% var
	'$ read_alphanumeric'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, Name),
	'$ var_table'(Name, Atom, Var, VarTable),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [number(Number)|Tokens1], VarTable)
:-	Char >= 0'0, Char =< 0'9, !,				% number
	'$ read_number'(Char, Escapes, 0, 0.0, Number, Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'", Escapes, _, PromptB, [string(Name)|Tokens1], VarTable) :-
!,	'@ get0'(Char1),					% "string"
	'$ read_quoted'(Char1, 0'", Escapes, Name, Char2),
	'$ read_tokens'(Char2, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'', Escapes, _, PromptB, [atom(Atom)|Tokens1], VarTable) :- !,
	'@ get0'(Char1),					% 'atom'
	'$ read_quoted'(Char1, 0'', Escapes, Name, Char2),
	'$ atom_chars *1 2'(Atom, Name),
	'$ read_after_atom'(Char2, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	Char >= 0'a, Char =< 0'z, !,				% atom
	'$ read_alphanumeric'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, Name),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(0'!, Escapes, _, PromptB, [atom(!)|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(0';, Escapes, _, PromptB, [atom(;)|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_tokens'(Char, Escapes, _, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	'@ get0'(Char1),					% symbol atom
	'$ read_symbol'(Char1, Name, Char2),
	'$ atom_chars *1 2'(Atom, [Char|Name]),
	'$ read_after_atom'(Char2, Escapes, PromptB, Tokens1, VarTable).
:- mode('$ read_after_atom'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_atom'(0'(, Escapes, PromptB, ['('|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens1, VarTable).
'$ read_after_atom'(Char, Escapes, PromptB, Tokens, VarTable) :-
	'$ read_tokens'(Char, Escapes, _, PromptB, Tokens, VarTable).
:- mode('$ read_after_/'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_/'(0'*, Escapes, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),
	'$ skip_comment'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ read_after_/'(Char, Escapes, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	'$ read_symbol'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, [0'/|Name]),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
:- mode('$ skip_comment'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ skip_comment'(-1, _, _, _, _) :- !,
	'$ handle_syntax_error'(100, []).
'$ skip_comment'(0'*, Escapes, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),
	'$ skip_comment_1'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ skip_comment'(10, Escapes, PromptB, Tokens, VarTable) :- !,
	'$ maybe_prompt'(_, PromptB),
	'@ get0'(Char1),
	'$ skip_comment'(Char1, Escapes, PromptB, Tokens, VarTable).
'$ skip_comment'(_, Escapes, PromptB, Tokens, VarTable) :-
	'@ get0'(Char1),
	'$ skip_comment'(Char1, Escapes, PromptB, Tokens, VarTable).
:- mode('$ skip_comment_1'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ skip_comment_1'(0'/, Escapes, PromptB, Tokens, VarTable) :- !,
	'@ get0'(Char1),
	'$ read_tokens'(Char1, Escapes, _, PromptB, Tokens, VarTable).
'$ skip_comment_1'(Char, Escapes, PromptB, Tokens, VarTable) :-
	'$ skip_comment'(Char, Escapes, PromptB, Tokens, VarTable).
:- mode('$ read_after_.'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_.'(-1, _, _, [], _) :- !,
	'@ unget'(-1).
'$ read_after_.'(Char, _, _, [], _) :-
	( Char < 0'! ; Char > 0'~ ), !.
'$ read_after_.'(Char, Escapes, PromptB, [atom(Atom)|Tokens1], VarTable) :-
	'$ read_symbol'(Char, Name, Char1),
	'$ atom_chars *1 2'(Atom, [0'.|Name]),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
:- mode('$ read_after_['(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_['(0'], Escapes, PromptB, [atom([])|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_after_['(Char, Escapes, PromptB, ['['|Tokens1], VarTable) :-
	'$ read_tokens'(Char, Escapes, _, PromptB, Tokens1, VarTable).
:- mode('$ read_after_{'(A,B,C,D,E),(deref(A),uninit(D)),integer(A),true,n).
'$ read_after_{'(0'}, Escapes, PromptB, [atom({})|Tokens1], VarTable) :- !,
	'@ get0'(Char1),
	'$ read_after_atom'(Char1, Escapes, PromptB, Tokens1, VarTable).
'$ read_after_{'(Char, Escapes, PromptB, ['{'|Tokens1], VarTable) :-
	'$ read_tokens'(Char, Escapes, _, PromptB, Tokens1, VarTable).
:- mode('$ read_alphanumeric'(A,B,C),(deref(A),uninit(B),uninit(C)),integer(A),
	(cons(B),ground(B),rderef(B),integer(C),deref(C)),n).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 =:= 0'_, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 >= 0'A, Char0 =< 0'Z, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char0, Name, Char) :-
	Char0 >= 0'a, Char0 =< 0'z, !,
	Name = [Char0|Name1],
	'@ get0'(Char1),
	'$ read_alphanumeric'(Char1, Name1, Char).
'$ read_alphanumeric'(Char, [], Char).
:- mode('$ read_number'(A,B,C,
	D,
	E,F),(deref(A),deref(C),
	deref(D),
	uninit(E),uninit(F)),(integer(A),
	float(D),
	nonnegative(C)),
	(number(E),deref(E),integer(F),deref(F)),n).
'$ read_number'(0'', Escapes, Integer0, 
		_,
		Integer, Char) :- !,
	( Integer0 =:= 0 ->
	    '@ get0'(Char1),
	    ( Char1 =\= -1 ->
		( Char1 =\= 0'\ ->
		    Integer = Char1,
		    '@ get0'(Char)
		; '@ get0'(Char2),
		  '$ read_integer'(Char2, Escapes, Integer, Char)
		)
	    ; '$ handle_syntax_error'(110, [])
	    )
	; Integer0 >= 2, Integer0 =< 10 ->
	    '@ get0'(Char1),
	    ( Char1 =\= -1 ->
		MaxDigit is 0'0+(Integer0-1),
		( Char1 >= 0'0, Char1 =< MaxDigit ->
		    '$ read_integer'(Char1, MaxDigit, Integer0, 0, Integer,
				     Char)
		; Integer = 0,
		  Char = Char1
		)
	    ; '$ handle_syntax_error'(110, [])
	    )
	; Integer0 >= 11, Integer0 =< 36 ->
	    '@ get0'(Char1),
	    ( Char1 =\= -1 ->
		MaxLowerCaseDigit is 0'a+(Integer0-11),
		MaxUpperCaseDigit is 0'A+(Integer0-11),
		( ( Char1 >= 0'0, Char1 =< 0'9
		  ; Char1 >= 0'a, Char1 =< MaxLowerCaseDigit
		  ; Char1 >= 0'A, Char1 =< MaxUpperCaseDigit ) ->
		    '$ read_integer'(Char1, MaxLowerCaseDigit,
				     MaxUpperCaseDigit, Integer0, 0, Integer,
				     Char)
		; Integer = 0,
		  Char = Char1
		)
	    ; '$ handle_syntax_error'(110, [])
	    )
	; Integer = Integer0,
	  Char = 0''
	).
'$ read_number'(0'., _, Integer0,
		Float0,
		Number, Char) :- !,
	'@ get0'(Char1),
	( Char1 >= 0'0, Char1 =< 0'9 ->
	    '$ read_fraction'(Char1, -1, 0.0, Fraction, Char2),
	    ( ( Char2 =:= 0'e
	      ; Char2 =:= 0'E ) ->
		'@ get0'(Char3),
		( Char3 =\= -1 ->
		    ( Char3 =:= 0'- ->
			'@ get0'(Char4),
			( Char4 =\= -1 ->
			    ( Char4 >= 0'0, Char4 =< 0'9 ->
				'$ read_integer'(Char4, 0'9, 10, 0, Exponent,
						 Char),
				Float1 is Float0+Fraction,
				Exponent1 is -Exponent,
				'$ scale_float'(Float1, Exponent1, Number)
			    ; '@ unget'(Char4),
			      '@ unget'(Char3),
			      Number is Float0+Fraction,
			      Char = Char2
			    )
			; '$ handle_syntax_error'(115, [])
			)
		    ; Char3 =:= 0'+ ->
			'@ get0'(Char4),
			( Char4 =\= -1 ->
			    ( Char4 >= 0'0, Char4 =< 0'9 ->
				'$ read_integer'(Char4, 0'9, 10, 0, Exponent,
						 Char),
				Float1 is Float0+Fraction,
				'$ scale_float'(Float1, Exponent, Number)
			    ; '@ unget'(Char4),
			      '@ unget'(Char3),
			      Number is Float0+Fraction,
			      Char = Char2
			    )
			; '$ handle_syntax_error'(115, [])
			)
		    ; Char3 >= 0'0, Char3 =< 0'9 ->
			'$ read_integer'(Char3, 0'9, 10, 0, Exponent, Char),
			Float1 is Float0+Fraction,
			'$ scale_float'(Float1, Exponent, Number)
		    ; '@ unget'(Char3),
		      Number is Float0+Fraction,
		      Char = Char2
		    )
		; '$ handle_syntax_error'(115, [])
		)
	    ; Number is Float0+Fraction,
	      Char = Char2
	    )
	; '@ unget'(Char1),
	  Number = Integer0,
	  Char = 0'.
	).
'$ read_number'(Char0, Escapes, Integer0,
		Float0,
		Number, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	I is Char0-0'0,
	Integer1 is (Integer0*10)+I,
	Float1 is (Float0*10.0)+I,
	'@ get0'(Char1),
	'$ read_number'(Char1, Escapes, Integer1,
		Float1,
		Number, Char).
'$ read_number'(Char, _, Integer,
		_,
		Integer, Char).
:- mode('$ read_integer'(A,B,C,D),(deref(A),uninit(C),uninit(D)),integer(A),
	true,n).
'$ read_integer'(Char0, Escapes, Integer, Char) :-
	'$ read_escaped'(Char0, Escapes, X, Char1),
	( nonvar(X) ->
	    Integer = X,
	    Char = Char1
	; Char1 =:= -1 ->
	    '$ handle_syntax_error'(110, [])
	; Char1 =:= 0'\ ->
	    '@ get0'(Char2),
	    '$ read_integer'(Char2, Escapes, Integer, Char)
	; Integer = Char1,
	  '@ get0'(Char)
	).
:- mode('$ read_integer'(A,B,C,D,E,F),(deref(A),deref(B),deref(C),
	deref(D),uninit(E),uninit(F)),(integer(A),nonnegative(B),
	nonnegative(C),nonnegative(D)),(nonnegative(E),deref(E),
	integer(F),deref(F)),n).
'$ read_integer'(Char0, MaxDigit, Base, Integer0, Integer, Char) :-
	Char0 >= 0'0, Char0 =< MaxDigit, !,
	Integer1 is (Integer0*Base)+(Char0-0'0),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxDigit, Base, Integer1, Integer, Char).
'$ read_integer'(Char, _, _, Integer, Integer, Char).
:- mode('$ read_integer'(A,B,C,D,E,F,G),(deref(A),deref(B),deref(C),
	deref(D),deref(E),uninit(F),uninit(G)),(integer(A),nonnegative(B),
	nonnegative(C),nonnegative(D),nonnegative(E)),true,n).
'$ read_integer'(Char0, MaxLowerCaseDigit, MaxUpperCaseDigit, Base, Integer0,
		 Integer, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	Integer1 is (Integer0*Base)+(Char0-0'0),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxLowerCaseDigit, MaxUpperCaseDigit, Base,
			 Integer1, Integer, Char).
'$ read_integer'(Char0, MaxLowerCaseDigit, MaxUpperCaseDigit, Base, Integer0,
		 Integer, Char) :-
	Char0 >= 0'a, Char0 =< MaxLowerCaseDigit, !,
	Integer1 is (Integer0*Base)+(Char0-0'a+10),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxLowerCaseDigit, MaxUpperCaseDigit, Base,
			 Integer1, Integer, Char).
'$ read_integer'(Char0, MaxLowerCaseDigit, MaxUpperCaseDigit, Base, Integer0,
		 Integer, Char) :-
	Char0 >= 0'A, Char0 =< MaxUpperCaseDigit, !,
	Integer1 is (Integer0*Base)+(Char0-0'A+10),
	'@ get0'(Char1),
	'$ read_integer'(Char1, MaxLowerCaseDigit, MaxUpperCaseDigit, Base,
			 Integer1, Integer, Char).
'$ read_integer'(Char, _, _, _, Integer, Integer, Char).
:- mode('$ read_fraction'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(D),uninit(E)),(integer(A),integer(B),float(C)),
	(float(D),deref(D),integer(E),deref(E)),n).
'$ read_fraction'(Char0, Exponent, Fraction0, Fraction, Char) :-
	Char0 >= 0'0, Char0 =< 0'9, !,
	Float0 is float(Char0-0'0),
	'$ scale_float'(Float0, Exponent, Float),
	Exponent1 is Exponent-1,
	Fraction1 is Fraction0+Float,
	'@ get0'(Char1),
	'$ read_fraction'(Char1, Exponent1, Fraction1, Fraction, Char).
'$ read_fraction'(Char, _, Fraction, Fraction, Char).
:- mode('$ read_quoted'(A,B,C,D,E),(deref(A),deref(B),uninit(D),uninit(E)),
	(integer(A),nonnegative(B)),(list(D),ground(D),rderef(D),integer(E),
	deref(E)),n).
'$ read_quoted'(-1, _, _, _, _) :- !,
	'$ handle_syntax_error'(120, []).
'$ read_quoted'(Quote, Quote, Escapes, Name, Char) :- !,
	'@ get0'(Char1),
	'$ read_quoted_1'(Char1, Quote, Escapes, Name, Char).
'$ read_quoted'(0'\, Quote, Escapes, Name, Char) :- !,
	'@ get0'(Char1),
	'$ read_escaped'(Char1, Escapes, X, Char2),
	( nonvar(X) ->
	    Name = [X|Name1],
	    '$ read_quoted'(Char2, Quote, Escapes, Name1, Char)
	; '$ read_quoted'(Char2, Quote, Escapes, Name, Char)
	).
'$ read_quoted'(Char0, Quote, Escapes, [Char0|Name1], Char) :-
	'@ get0'(Char1),
	'$ read_quoted'(Char1, Quote, Escapes, Name1, Char).
:- mode('$ read_quoted_1'(A,B,C,D,E),(deref(A),deref(B),uninit(D),uninit(E)),
	(integer(A),nonnegative(B)),(list(D),ground(D),rderef(D),integer(E),
	deref(E)),n).
'$ read_quoted_1'(Quote, Quote, Escapes, [Quote|Name1], Char) :- !,
	'@ get0'(Char1),
	'$ read_quoted'(Char1, Quote, Escapes, Name1, Char).
'$ read_quoted_1'(Char, _, _, [], Char).
:- mode('$ read_escaped'(A,B,C,D),(deref(A),uninit(C),uninit(D)),integer(A),
	((var(C);nonnegative(C)),deref(C),integer(D),deref(D)),n).
'$ read_escaped'(Char0, Escapes, X, Char) :-
	( nonvar(Escapes) -> true
	; '$ prolog_flag 1'(character_escapes, Escapes)
	),
	( Escapes == on ->
	    '$ read_escaped'(Char0, X, Char)
	; % Escapes == off ->
	    X = 0'\,
	    Char = Char0
	).
:- mode('$ read_escaped'(A,B,C),(deref(A),uninit(B),uninit(C)),integer(A),true,
	n).
'$ read_escaped'(-1, _, _) :- !,
	'$ handle_syntax_error'(130, []).
'$ read_escaped'(0'c, _, Char) :- !,
	'# repeat',
	    '@ get0'(Char),
	    ( Char =:= -1, !, '$ handle_syntax_error'(130, [])
	    ; Char >= 0'!,
	      Char =< 0'~
	    ),
	!.
'$ read_escaped'(Char0, _, Char) :-
	( Char0 < 0'! ; Char0 > 0'~ ), !,
	'@ get0'(Char).
'$ read_escaped'(Char0, X, Char) :-
	'$ escape_substitution'(Char0, X), !,
	'@ get0'(Char).
'$ read_escaped'(0'^, X, Char) :- !,
	'@ get0'(Char1),
	( Char1 =\= -1 ->
	    X is Char1 mod 32,
	    '@ get0'(Char)
	; '$ handle_syntax_error'(130, [])
	).
'$ read_escaped'(Char0, X, Char) :-
	Char0 >= 0'0, Char0 =< 0'7, !,
	X0 is Char0-0'0,
	'@ get0'(Char1),
	'$ read_octal_2'(Char1, X0, X, Char).
'$ read_escaped'(X, X, Char) :-
	'@ get0'(Char).
:- mode('$ escape_substitution'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(deref(A),nonnegative(B),deref(B)),n).
'$ escape_substitution'(0'b,   8).
'$ escape_substitution'(0't,   9).
'$ escape_substitution'(0'n,  10).
'$ escape_substitution'(0'v,  11).
'$ escape_substitution'(0'f,  12).
'$ escape_substitution'(0'r,  13).
'$ escape_substitution'(0'e,  27).
'$ escape_substitution'(0'd, 127).
:- mode('$ read_octal_2'(A,B,C,D),(deref(A),deref(B),uninit(C),uninit(D)),
	(integer(A),nonnegative(B)),true,n).
'$ read_octal_2'(Char0, X0, X, Char) :-
	Char0 >= 0'0, Char0 =< 0'7, !,
	X1 is (X0*8)+(Char0-0'0),
	'@ get0'(Char1),
	'$ read_octal_3'(Char1, X1, X, Char).
'$ read_octal_2'(Char, X, X, Char).
:- mode('$ read_octal_3'(A,B,C,D),(deref(A),deref(B),uninit(C),uninit(D)),
	(integer(A),nonnegative(B)),true,n).
'$ read_octal_3'(Char0, X0, X, Char) :-
	Char0 >= 0'0, Char0 =< 0'7, !,
	X is ((X0*8)+(Char0-0'0)) /\ 127,
	'@ get0'(Char).
'$ read_octal_3'(Char, X, X, Char).
:- mode('$ read_symbol'(A,B,C),(deref(A),uninit(B),uninit(C)),integer(A),
	(list(B),ground(B),rderef(B),integer(C),deref(C)),n).
'$ read_symbol'(Char0, [Char0|Name1], Char) :-
	'$ symbol_char'(Char0), !,
	'@ get0'(Char1),
	'$ read_symbol'(Char1, Name1, Char).
'$ read_symbol'(Char, [], Char).
:- mode('$ maybe_prompt'(A,B),true,true,true,n).
'$ maybe_prompt'(PromptA, _) :-
	nonvar(PromptA), !,
	display(PromptA).
'$ maybe_prompt'(_, PromptB) :-
	nonvar(PromptB), !,
	display(PromptB).
'$ maybe_prompt'(_, _).
:- mode('$ var_table'(A,B,C,D),(deref(B),uninit(C)),
	(list(A),ground(A),rderef(A),atom(B)),(var(C),structure(D)),n).
'$ var_table'(Name, Atom, Var, VarTable) :-
	'$ hash_name'(Name, 1023, 0, I),
	Hi is (I >> 5)+1,
	Lo is (I /\ 31)+1,
	'$ functor 2 3'(VarTable, tree_32, 32),
	'$ arg 1 2 *3'(Hi, VarTable, SubTable),
	'$ functor 2 3'(SubTable, tree_32, 32),
	'$ arg 1 2 *3'(Lo, SubTable, Bucket),
	'$ var_table'(Bucket, Atom, Var).
:- mode('$ var_table'(A,B,C),(deref(B),uninit(C)),atom(B),(cons(A),var(C)),n).
'$ var_table'([Atom=Var|_], Atom, Var) :- !.
'$ var_table'([_|Rest], Atom, Var) :-
	'$ var_table'(Rest, Atom, Var).
:- mode('$ hash_name'(A,B,C,D),(deref(B),deref(C),uninit(D)),
	(list(A),ground(A),rderef(A),nonnegative(B),nonnegative(C)),
	(nonnegative(D),deref(D)),n).
'$ hash_name'([], _, I, I).
'$ hash_name'([C|Cs], Mask, I0, I) :-
	I1 is ((I0 << 3)+I0+C) /\ Mask,
	'$ hash_name'(Cs, Mask, I1, I).
:- mode('$ table_to_list'(A,B),true,true,list(B),n).
'$ table_to_list'(Table, []) :-
	var(Table), !.
'$ table_to_list'(Table, List) :-
	'$ table_to_list'(0, Table, List).
:- mode('$ table_to_list'(A,B,C),(deref(A),deref(B)),
	(nonnegative(A),nonvar(B)),list(C),n).
'$ table_to_list'(Done, _, []) :-
	Done =:= 32.
'$ table_to_list'(Done, Table, List) :-
	Done =\= 32,
	Next is Done+1,
	'$ arg 1 2 *3'(Next, Table, SubTable),
	'$ table_to_list_1'(SubTable, List, List1),
	'$ table_to_list'(Next, Table, List1).
	
:- mode('$ table_to_list_1'(A,B,C),true,true,true,n).
'$ table_to_list_1'(SubTable, List, List) :-
	var(SubTable), !.
'$ table_to_list_1'(SubTable, List, List1) :-
	'$ table_to_list_1'(0, SubTable, List, List1).
:- mode('$ table_to_list_1'(A,B,C,D),(deref(A),deref(B)),
	(nonnegative(A),nonvar(B)),true,n).
'$ table_to_list_1'(Done, _, List, List) :-
	Done =:= 32.
'$ table_to_list_1'(Done, SubTable, List, List2) :-
	Done =\= 32,
	Next is Done+1,
	'$ arg 1 2 *3'(Next, SubTable, Bucket),
	'$ table_to_list_2'(Bucket, List, List1),
	'$ table_to_list_1'(Next, SubTable, List1, List2).
:- mode('$ table_to_list_2'(A,B,C),true,true,true,n).
'$ table_to_list_2'(Bucket, List, List) :-
	var(Bucket), !.
'$ table_to_list_2'([Entry|Rest], [Entry|List1], List2) :-
	'$ table_to_list_2'(Rest, List1, List2).
:- mode('$ handle_syntax_error'(A,B),deref(A),(nonnegative(A),rderef(B)),true,
	n).
'$ handle_syntax_error'(ErrorNumber, Blanks) :-
	'$ syntax_error_data'(ErrorNumber, DetailTemplate),
	'$ current_output *1'(Output),
	'$ set_output 1'(user_error),
	'$ format'("~N[SYNTAX ERROR: ", [], _),
	'$ format 1'(DetailTemplate, Blanks, _),
	'$ format'("]~n", [], _),
	'$ set_output 1'(Output),
	fail.
:- mode('$ syntax_error_data'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(cons(B),ground(B),rderef(B)),n).
'$ syntax_error_data'(100, "end of file in comment").
'$ syntax_error_data'(110, "end of file in integer").
'$ syntax_error_data'(115, "end of file in float").
'$ syntax_error_data'(120, "end of file in quoted sequence").
'$ syntax_error_data'(130, "end of file in escape sequence").
'$ syntax_error_data'(200, "expression should follow").
'$ syntax_error_data'(210, "~a cannot begin expression").
'$ syntax_error_data'(220, "~a cannot follow expression").
'$ syntax_error_data'(230, "prefix operator ~a used improperly").
'$ syntax_error_data'(240, ", or ) should follow").
'$ syntax_error_data'(250, ", | or ] should follow").
'$ syntax_error_data'(260, "~a should follow").
'$ syntax_error_data'(270, "operator should follow").
'$ syntax_error_data'(280, "arity ~d exceeds 255").
:- entry(write(A),deref(A),true,true,n).
write(Term) :-
	'$ write'(Term, write, _, 1200, unknown, _).
:- entry(write(A,B),(deref(A),deref(B)),true,true,n).
write(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, write(Stream, Term)),
	'$ write'(Term, write, _, 1200, unknown, _),
	'$ set_output 1'(Output).
:- entry(writeq(A),deref(A),true,true,n).
writeq(Term) :-
	'$ write'(Term, writeq, _, 1200, unknown, _).
:- entry(writeq(A,B),(deref(A),deref(B)),true,true,n).
writeq(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, writeq(Stream, Term)),
	'$ write'(Term, writeq, _, 1200, unknown, _),
	'$ set_output 1'(Output).
:- entry(write_canonical(A),deref(A),true,true,n).
write_canonical(Term) :-
	'$ write'(Term, write_canonical, _, 1200, unknown, _).
:- entry(write_canonical(A,B),(deref(A),deref(B)),true,true,n).
write_canonical(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, write_canonical(Stream, Term)),
	'$ write'(Term, write_canonical, _, 1200, unknown, _),
	'$ set_output 1'(Output).
:- entry(print(A),deref(A),true,true,n).
print(Term) :-
	'$ write'(Term, print, _, 1200, unknown, _).
:- entry(print(A,B),(deref(A),deref(B)),true,true,n).
print(Stream, Term) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, print(Stream, Term)),
	'$ write'(Term, print, _, 1200, unknown, _),
	'$ set_output 1'(Output).
:- entry(display(A),deref(A),true,true,n).
display(Term) :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	'$ write'(Term, display, _, 1200, unknown, _),
	'$ set_output 1'(Output).
:- mode('$ write'(A,B,C,D,E,F),(deref(A),deref(B),deref(D),uninit(F)),
	(atom(B),nonnegative(D),ground(E),rderef(E)),(ground(F),rderef(F)),n).
'$ write'(Var, _, _, _, Class0, alpha) :-
	var(Var), !,
	'$ maybe_space'(Class0, alpha),
	'$ write_var'(Var).
'$ write'(Term, print, _, _, _, unknown) :-
	( '$ current_predicate *1 2'(_, print_hook(_)) ->
	    call(print_hook(Term)), !
	; '$ current_predicate *1 2'(_, portray(_)) ->
	    call(portray(Term)), !
	).
'$ write'(Number, _, _, _, Class0, alpha) :-
	number(Number), Number < 0, !,
	'$ maybe_space'(Class0, symbol),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write'(Number, _, _, _, Class0, alpha) :-
	number(Number), !,
	'$ maybe_space'(Class0, alpha),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
'$ write'(Atom, Style, Escapes, MaxPrec, Class0, Class) :-
	atom(Atom),
	(  '$ current_op *1 2 3'(OpPrec, fx, Atom)
	;  '$ current_op *1 2 3'(OpPrec, fy, Atom)
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ write_atom'(Atom, Style, Escapes, Class1, Class2),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class2, Class).
'$ write'(Atom, Style, Escapes, _, Class0, Class) :-
	atom(Atom), !,
	'$ write_atom'(Atom, Style, Escapes, Class0, Class).
'$ write'(Term, write_canonical, Escapes, _, Class0, punctuation) :- !,
	'$ functor 1 *2 *3'(Term, Atom, Arity),
	'$ write_atom'(Atom, write_canonical, Escapes, Class0, _),
	'$ write_args'(0, Arity, Term, 0'(, write_canonical, Escapes).
'$ write'(Term, display, _, _, Class0, punctuation) :- !,
	'$ functor 1 *2 *3'(Term, Atom, Arity),
	'$ write_atom'(Atom, display, _, Class0, _),
	'$ write_args'(0, Arity, Term, 0'(, display, _).
'$ write'('$VAR'(N), _, _, _, Class0, alpha) :-
	nonnegative(N), !,
	'$ maybe_space'(Class0, alpha),
	Letter is (N mod 26)+0'A,
	'@ put'(Letter),
	( N < 26 -> true
	; Rest is N//26,
	  '$ number_chars 1 *2'(Rest, Name),
	  '$ write_name'(Name)
	).
'$ write'([Head|Tail], Style, Escapes, _, _, punctuation) :- !,
	'@ put'(0'[),
	'$ write'(Head, Style, Escapes, 999, punctuation, _),
	'$ write_tail'(Tail, Style, Escapes).
'$ write'({Term}, Style, Escapes, _, _, punctuation) :- !,
	'@ put'(0'{),
	'$ write'(Term, Style, Escapes, 1200, punctuation, _),
	'@ put'(0'}).
'$ write'(Term, Style, Escapes, MaxPrec, Class0, Class) :-
	'$ functor 1 *2 *3'(Term, Atomic, Arity),
	'$ write'(Arity, Atomic, Term, Style, Escapes, MaxPrec, Class0, Class).
:- mode('$ write_var'(A),deref(A),var(A),true,n).
'$ write_var'(Var) :-
	'@ put'(0'_),
	'$ call_foreign'('! var_number'(Var, Number)),
	'$ number_chars 1 *2'(Number, Name),
	'$ write_name'(Name).
:- mode('$ write_atom'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_atom'([], _, _, _, punctuation) :- !,
	'@ put'(0'[), '@ put'(0']).
'$ write_atom'({}, _, _, _, punctuation) :- !,
	'@ put'(0'{), '@ put'(0'}).
'$ write_atom'(Atom, Style, Escapes, Class0, Class) :-
	'$ write'(Atom, Style, Escapes, Class0, Class).
:- mode('$ write_prefix_op'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_prefix_op'([], _, _, _, punctuation) :- !,
	'@ put'(0'[), '@ put'(0']).
'$ write_prefix_op'({}, _, _, _, punctuation) :- !,
	'@ put'(0'{), '@ put'(0'}).
'$ write_prefix_op'(Op, Style, Escapes, Class0, Class) :-
	'$ write'(Op, Style, Escapes, Class0, Class).
:- mode('$ write_postfix_op'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_postfix_op'(Op, Style, Escapes, Class0, Class) :-
	'$ write'(Op, Style, Escapes, Class0, Class).
:- mode('$ write_infix_op'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),(ground(E),rderef(E)),n).
'$ write_infix_op'(',', _, _, _, punctuation) :- !,
	'@ put'(0',).
'$ write_infix_op'(Op, Style, Escapes, Class0, Class) :-
	'$ write'(Op, Style, Escapes, Class0, Class).
:- mode('$ write'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
	(atom(A),atom(B),ground(D),rderef(D)),true,n).
'$ write'(;, _, _, _, solo) :- !,
	'@ put'(0';).
'$ write'(!, _, _, _, solo) :- !,
	'@ put'(0'!).
'$ write'(., Style, _, Class0, Class) :- !,
	(  ( Style == writeq ; Style == write_canonical ),
	   Class = quote,
	   '$ maybe_space'(Class0, quote),
	   '@ put'(0''),
	   '@ put'(0'.),
	   '@ put'(0'')
	;  Class = symbol,
	   '$ maybe_space'(Class0, symbol),
	   '@ put'(0'.)
	), !.
'$ write'(Atom, Style, Escapes, Class0, Class) :-
	'$ atom_chars 1 *2'(Atom, Name),
	(  '$ classify_name'(Name, Class),
	   '$ maybe_space'(Class0, Class),
	   '$ write_name'(Name)
	;  ( Style == writeq ; Style == write_canonical ),
	   Class = quote,
	   '$ maybe_space'(Class0, Class),
	   '@ put'(0''),
	   '$ write_name'(Name, Escapes),
	   '@ put'(0'')
	;  '$ classify_first_and_last'(Name, Class1, Class),
	   '$ maybe_space'(Class0, Class1),
	   '$ write_name'(Name)
	;  Class = Class0
	), !.
:- mode('$ classify_name'(A,B),uninit(B),(list(A),ground(A),rderef(A)),
	(atom(B),deref(B)),n).
'$ classify_name'([Char|Name], alpha) :-
	Char >= 0'a, Char =< 0'z, !,
	'$ classify_alpha_tail'(Name).
'$ classify_name'([0'/, 0'*|_], _) :- !,
	fail.
'$ classify_name'([Char|Name], symbol) :-
	'$ symbol_char'(Char),
	'$ classify_symbol_tail'(Name).
:- mode('$ classify_alpha_tail'(A),true,(list(A),ground(A),rderef(A)),true,n).
'$ classify_alpha_tail'([]).
'$ classify_alpha_tail'([Char|Name]) :-
	(  Char >= 0'a, Char =< 0'z
	;  Char >= 0'A, Char =< 0'Z
	;  Char >= 0'0, Char =< 0'9
	;  Char =:= 0'_
	), !,
	'$ classify_alpha_tail'(Name).
:- mode('$ classify_symbol_tail'(A),true,(list(A),ground(A),rderef(A)),true,n).
'$ classify_symbol_tail'([]).
'$ classify_symbol_tail'([Char|Name]) :-
	'$ symbol_char'(Char),
	'$ classify_symbol_tail'(Name).
:- mode('$ classify_first_and_last'(A,B,C),(uninit(B),uninit(C)),
	(list(A),ground(A),rderef(A)),(atom(B),deref(B),atom(C),deref(C)),n).
'$ classify_first_and_last'([Char1|Name], Class1, Class) :-
	( '$ symbol_char'(Char1) ->
	    Class1 = symbol
	; ( Char1 =:= 0'; ; Char1 =:= 0'! ) ->
	    Class1 = solo
	; ( Char1 =:= 0'" ; Char1 =:= 0'' ) ->
	    Class1 = quote
	; '$ punctuation_char'(Char1) ->
	    Class1 = punctuation
	; ( Char1 < 0'! ; Char1 > 0'~ ) ->
	    Class1 = layout
	; Class1 = alpha
	),
	(  '$ classify_last'(Name, Class)
	;  Class = Class1
	), !.
:- mode('$ classify_last'(A,B),uninit(B),(list(A),ground(A),rderef(A)),
	(atom(B),deref(B)),n).
'$ classify_last'([Char], Class) :- !,
	( '$ symbol_char'(Char) ->
	    Class = symbol
	; ( Char =:= 0'; ; Char =:= 0'! ) ->
	    Class = solo
	; ( Char =:= 0'" ; Char =:= 0'' ) ->
	    Class = quote
	; '$ punctuation_char'(Char) ->
	    Class = punctuation
	; ( Char < 0'! ; Char > 0'~ ) ->
	    Class = layout
	; Class = alpha
	).
'$ classify_last'([_|Name], Class) :-
	'$ classify_last'(Name, Class).
:- mode('$ write_name'(A),true,(list(A),ground(A)),true,n).
'$ write_name'([]).
'$ write_name'([Char|Name]) :-
	'@ put'(Char),
	'$ write_name'(Name).
:- mode('$ write_name'(A,B),true,(list(A),ground(A)),true,n).
'$ write_name'([], _).
'$ write_name'([0|_], _) :- !.
'$ write_name'([0''|Name], Escapes) :- !,
	'@ put'(0''), '@ put'(0''),
	'$ write_name'(Name, Escapes).
'$ write_name'([Char|Name], Escapes) :-
	'$ is_escape_candidate'(Char, Escape), !,
	( nonvar(Escapes) -> true
	; '$ prolog_flag 1'(character_escapes, Escapes)
	),
	( Escapes == on ->
	    '$ write_name'(Escape)
	; % Escapes == off ->
	    '@ put'(Char)
	),
	'$ write_name'(Name, Escapes).
'$ write_name'([Char|Name], Escapes) :-
	'@ put'(Char),
	'$ write_name'(Name, Escapes).
:- mode('$ is_escape_candidate'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(deref(A),list(B),ground(B),rderef(B)),n).
'$ is_escape_candidate'(1,  "\^A").
'$ is_escape_candidate'(2,  "\^B").
'$ is_escape_candidate'(3,  "\^C").
'$ is_escape_candidate'(4,  "\^D").
'$ is_escape_candidate'(5,  "\^E").
'$ is_escape_candidate'(6,  "\^F").
'$ is_escape_candidate'(7,  "\^G").
'$ is_escape_candidate'(8,  "\b" ).
'$ is_escape_candidate'(10, "\n" ).
'$ is_escape_candidate'(11, "\v" ).
'$ is_escape_candidate'(12, "\f" ).
'$ is_escape_candidate'(13, "\r" ).
'$ is_escape_candidate'(14, "\^N").
'$ is_escape_candidate'(15, "\^O").
'$ is_escape_candidate'(16, "\^P").
'$ is_escape_candidate'(17, "\^Q").
'$ is_escape_candidate'(18, "\^R").
'$ is_escape_candidate'(19, "\^S").
'$ is_escape_candidate'(20, "\^T").
'$ is_escape_candidate'(21, "\^U").
'$ is_escape_candidate'(22, "\^V").
'$ is_escape_candidate'(23, "\^W").
'$ is_escape_candidate'(24, "\^X").
'$ is_escape_candidate'(25, "\^Y").
'$ is_escape_candidate'(26, "\^Z").
'$ is_escape_candidate'(27, "\e" ).
'$ is_escape_candidate'(28, "\^\").
'$ is_escape_candidate'(29, "\^]").
'$ is_escape_candidate'(30, "\^^").
'$ is_escape_candidate'(31, "\^_").
'$ is_escape_candidate'(127, "\d").
'$ is_escape_candidate'(0'\, "\\").
:- mode('$ write_tail'(A,B,C),(deref(A),deref(B)),atom(B),true,n).
'$ write_tail'(Var, _, _) :-
	var(Var), !,					% |Var]
	'@ put'(0'|),
	'$ write_var'(Var),
	'@ put'(0']).
'$ write_tail'([], _, _) :- !,				% ]
	'@ put'(0']).
'$ write_tail'([Head|Tail], Style, Escapes) :- !,	% ,Head
	'@ put'(0',),
	'$ write'(Head, Style, Escapes, 999, punctuation, _),
	'$ write_tail'(Tail, Style, Escapes).
'$ write_tail'(Term, Style, Escapes) :-			% |Term]
	'@ put'(0'|),
	'$ write'(Term, Style, Escapes, 999, punctuation, _),
	'@ put'(0']).
:- mode('$ write_args'(A,B,C,D,E,F),(deref(A),deref(B),deref(C),deref(D),
	deref(E)),(nonnegative(A),nonnegative(B),compound(C),nonnegative(D),
	atom(E)),true,n).
'$ write_args'(Done, Arity, _, _, _, _) :-
	Done =:= Arity,
	'@ put'(0')).
'$ write_args'(Done, Arity, Term, Separator, Style, Escapes) :-
	Done =\= Arity,
	'@ put'(Separator),
	Next is Done+1,
	'$ arg 1 2 *3'(Next, Term, Arg),
	'$ write'(Arg, Style, Escapes, 999, punctuation, _),
	'$ write_args'(Next, Arity, Term, 0',, Style, Escapes).
:- mode('$ write'(A,B,C,D,E,F,G,H),(deref(A),deref(B),deref(C),deref(D),
	deref(F),uninit(H)),(nonnegative(A),atom(B),structure(C),atom(D),
	nonnegative(F),ground(G),rderef(G)),true,n).
'$ write'(1, Atom, Term, Style, Escapes, MaxPrec, Class0, Class) :-
	(  '$ current_op *1 2 3'(OpPrec, fx, Atom),
	   MaxRightPrec is OpPrec-1
	;  '$ current_op *1 2 3'(OpPrec, fy, Atom),
	   MaxRightPrec = OpPrec
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ write_prefix_op'(Atom, Style, Escapes, Class1, Class2),
	'$ arg 1 2 *3'(1, Term, Arg),
	'$ write'(Arg, Style, Escapes, MaxRightPrec, Class2/prefix_op, Class3),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class3, Class).
'$ write'(2, Atom, Term, Style, Escapes, MaxPrec, Class0, Class) :-
	(  '$ current_op *1 2 3'(OpPrec, xfx, Atom),
	   MaxLeftPrec is OpPrec-1,
	   MaxRightPrec = MaxLeftPrec
	;  '$ current_op *1 2 3'(OpPrec, xfy, Atom),
	   MaxLeftPrec is OpPrec-1,
	   MaxRightPrec = OpPrec
	;  '$ current_op *1 2 3'(OpPrec, yfx, Atom),
	   MaxLeftPrec = OpPrec,
	   MaxRightPrec is OpPrec-1
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ arg 1 2 *3'(1, Term, Arg1),
	'$ write'(Arg1, Style, Escapes, MaxLeftPrec, Class1, Class2),
	'$ write_infix_op'(Atom, Style, Escapes, Class2, Class3),
	'$ arg 1 2 *3'(2, Term, Arg2),
	'$ write'(Arg2, Style, Escapes, MaxRightPrec, Class3, Class4),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class4, Class).
'$ write'(1, Atom, Term, Style, Escapes, MaxPrec, Class0, Class) :-
	(  '$ current_op *1 2 3'(OpPrec, xf, Atom),
	   MaxLeftPrec is OpPrec-1
	;  '$ current_op *1 2 3'(OpPrec, yf, Atom),
	   MaxLeftPrec = OpPrec
	), !,
	'$ maybe_open_parenthesis'(OpPrec, MaxPrec, Class0, Class1),
	'$ arg 1 2 *3'(1, Term, Arg),
	'$ write'(Arg, Style, Escapes, MaxLeftPrec, Class1, Class2),
	'$ write_postfix_op'(Atom, Style, Escapes, Class2, Class3),
	'$ maybe_close_parenthesis'(OpPrec, MaxPrec, Class3, Class).
'$ write'(Arity, Atom, Term, Style, Escapes, _, Class0, punctuation) :-
	'$ write_atom'(Atom, Style, Escapes, Class0, _),
	'$ write_args'(0, Arity, Term, 0'(, Style, Escapes).
:- mode('$ maybe_space'(A,B),deref(B),(ground(A),rderef(A),atom(B)),true,n).
'$ maybe_space'(alpha/_, _) :- !, % RCH 3/23/93
	'@ put'(0' ).
'$ maybe_space'(Class/_, Class) :- !,
	'@ put'(0' ).
'$ maybe_space'(punctuation, _) :- !.
'$ maybe_space'(Class, Class) :- !,
	'@ put'(0' ).
'$ maybe_space'(_, _).
:- mode('$ maybe_open_parenthesis'(A,B,C,D),(deref(A),deref(B),uninit(D)),
        (nonnegative(A),nonnegative(B),ground(C),rderef(C)),
        (ground(D),rderef(D)),n).
'$ maybe_open_parenthesis'(OpPrec, MaxPrec, _/prefix_op, punctuation) :-
        OpPrec > MaxPrec, !,
        '@ put'(0' ),
        '@ put'(0'().
'$ maybe_open_parenthesis'(_, _, Class/prefix_op, Class/prefix_op) :- !.
'$ maybe_open_parenthesis'(OpPrec, MaxPrec, _, punctuation) :-
        OpPrec > MaxPrec, !,
        '@ put'(0'().
'$ maybe_open_parenthesis'(_, _, Class, Class).
:- mode('$ maybe_close_parenthesis'(A,B,C,D),(deref(A),deref(B),uninit(D)),
	(nonnegative(A),nonnegative(B),ground(C),rderef(C)),true,n).
:- mode('$ maybe_close_parenthesis'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit(D)),(A>0,nonnegative(B),atom(C)),(atom(D),deref(D)),n).
'$ maybe_close_parenthesis'(OpPrec, MaxPrec, _, punctuation) :-
	OpPrec > MaxPrec, !,
	'@ put'(0')).
'$ maybe_close_parenthesis'(_, _, Class, Class).
:- mode('$ symbol_char'(A),deref(A),nonnegative(A),true,n).
'$ symbol_char'(0'#).
'$ symbol_char'(0'$).
'$ symbol_char'(0'&).
'$ symbol_char'(0'*).
'$ symbol_char'(0'+).
'$ symbol_char'(0'-).
'$ symbol_char'(0'.).
'$ symbol_char'(0'/).
'$ symbol_char'(0':).
'$ symbol_char'(0'<).
'$ symbol_char'(0'=).
'$ symbol_char'(0'>).
'$ symbol_char'(0'?).
'$ symbol_char'(0'@).
'$ symbol_char'(0'\).
'$ symbol_char'(0'^).
'$ symbol_char'(0'`).
'$ symbol_char'(0'~).
:- mode('$ punctuation_char'(A),deref(A),nonnegative(A),true,n).
'$ punctuation_char'(0'().
'$ punctuation_char'(0')).
'$ punctuation_char'(0',).
'$ punctuation_char'(0'[).
'$ punctuation_char'(0']).
'$ punctuation_char'(0'{).
'$ punctuation_char'(0'|).
'$ punctuation_char'(0'}).
:- entry(portray_clause(A),deref(A),true,true,n).
portray_clause(Clause) :-
	'@ make_copy'(Clause, Copy),
	'$ numbervars 2 *3'(Copy, 0, _),
	'$ prolog_clause'(Copy, Head, Body),
	'$ portray_clause'(Head, Body).
:- mode('$ portray_clause'(A,B),true,(ground(A),ground(B)),true,n).
'$ portray_clause'(Head, true) :- !,
	'$ write'(Head, writeq, _, 1200, unknown, Class),
	'$ maybe_space'(Class, symbol),
	'@ put'(0'.),
	nl.
'$ portray_clause'(Head, !) :- !,
	'$ write'(Head, writeq, _, 1200, unknown, _),
	'$ write_name'(" :- !."),
	nl.
'$ portray_clause'(Head, (!, Body1)) :- !,
	'$ write'(Head, writeq, _, 1200, unknown, _),
	'$ write_name'(" :- !,"),
	nl,
	'$ tab'(8),
	'$ portray_body'(Body1, 1000, 8, Class),
	'$ maybe_space'(Class, symbol),
	'@ put'(0'.),
	nl.
'$ portray_clause'(Head, Body) :-
	'$ write'(Head, writeq, _, 1200, unknown, _),
	'$ write_name'(" :-"),
	nl,
	'$ tab'(8),
	'$ portray_body'(Body, 1000, 8, Class),
	'$ maybe_space'(Class, symbol),
	'@ put'(0'.),
	nl.
:- mode('$ portray_body'(A,B,C,D),(deref(B),deref(C),uninit(D)),
	(ground(A),nonnegative(B),nonnegative(C)),(ground(D),rderef(D)),n).
'$ portray_body'((A, B), MaxPrec, Indent, Class) :- !,
	( 1000 > MaxPrec ->
	    Indent1 is Indent+2,
	    '$ write_name'("( "),
	    '$ portray_body'(A, 999, Indent1, _),
	    '@ put'(0',),
	    nl,
	    '$ tab'(Indent1),
	    '$ portray_body'(B, 1000, Indent1, _),
	    nl,
	    '$ tab'(Indent),
	    '@ put'(0')),
	    Class = punctuation
	; '$ portray_body'(A, 999, Indent, _),
	  '@ put'(0',),
	  nl,
	  '$ tab'(Indent),
	  '$ portray_body'(B, 1000, Indent, Class)
	).
'$ portray_body'((A ; B), MaxPrec, Indent, Class) :- !,
	( 1100 > MaxPrec ->
	    Indent1 is Indent+2,
	    '$ write_name'("( "),
	    '$ portray_body'(A, 1099, Indent1, _),
	    nl,
	    '$ tab'(Indent),
	    '$ write_name'("; "),
	    '$ portray_body'(B, 1100, Indent1, _),
	    nl,
	    '$ tab'(Indent),
	    '@ put'(0')),
	    Class = punctuation
	; Indent1 is Indent-2,
	  '$ portray_body'(A, 1099, Indent, _),
	  nl,
	  '$ tab'(Indent1),
	  '$ write_name'("; "),
	  '$ portray_body'(B, 1100, Indent, Class)
	).
'$ portray_body'((A -> B), MaxPrec, Indent, Class) :- !,
	( 1050 > MaxPrec ->
	    Indent1 is Indent+2,
	    Indent2 is Indent+4,
	    '$ write_name'("( "),
	    '$ portray_body'(A, 1049, Indent1, _),
	    '$ write_name'(" ->"),
	    nl,
	    '$ tab'(Indent2),
	    '$ portray_body'(B, 1050, Indent2, _),
	    nl,
	    '$ tab'(Indent),
	    '@ put'(0')),
	    Class = punctuation
	; Indent1 is Indent+2,
	  '$ portray_body'(A, 1049, Indent, _),
	  '$ write_name'(" ->"),
	  nl,
	  '$ tab'(Indent1),
	  '$ portray_body'(B, 1050, Indent1, Class)
	).
'$ portray_body'(A, MaxPrec, _, Class) :-
	'$ write'(A, writeq, _, MaxPrec, layout, Class).
:- entry(format(A,B),(deref(A),deref(B)),true,true,n).
format(Control, Args) :-
	'$ format_1'(Control, Args, format(Control, Args)).
:- entry(format(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
format(Stream, Control, Args) :-
	'$ current_output *1'(Output),
	Goal = format(Stream, Control, Args),
	'$ set_output'(Stream, Goal),
	( '$ format_1'(Control, Args, Goal) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).
:- mode('$ format_1'(A,B,C),(deref(A),deref(B)),true,true,n).
'$ format_1'(Control, Args, Goal) :-
	atom(Control), !,
	'$ atom_chars 1 *2'(Control, ControlString),
	'$ format 1'(ControlString, Args, Goal).
'$ format_1'(Control, Args, Goal) :-
	'$ is_proper_chars'(Control), !,
	'$ format 1'(Control, Args, Goal).
'$ format_1'(Control, _, Goal) :-
	'$ is_partial_chars'(Control), !,
	'$ handle_error'(500, [], Goal).
'$ format_1'(Control, _, Goal) :-
	'$ handle_error'(190, [Control], Goal).
:- mode('$ format 1'(A,B,C),(deref(A),deref(B)),(list(A),ground(A)),true,n).
'$ format 1'(ControlString, Args, Goal) :-
	list(Args), !,
	'$ format'(ControlString, Args, Goal).
'$ format 1'(ControlString, Args, Goal) :-
	'$ format'(ControlString, [Args], Goal).
:- mode('$ format'(A,B,C),(deref(A),deref(B)),(list(A),ground(A),list(B)),true,
	n).
'$ format'([], [], _) :- !.
'$ format'([], _, Goal) :- !,
	'$ handle_error'(325, [], Goal).
'$ format'([0'~|Cs], Args, Goal) :- !,
	'$ control_option'(Cs, Args, Goal).
'$ format'([C|Cs], Args, Goal) :-
	'@ put'(C),
	'$ format'(Cs, Args, Goal).
:- mode('$ control_option'(A,B,C),(deref(A),deref(B)),
	(list(A),ground(A),list(B)),true,n).
'$ control_option'([0'~|Cs], Args, Goal) :- !,
	'@ put'(0'~),
	'$ format'(Cs, Args, Goal).
'$ control_option'([0'N|Cs], Args, Goal) :- !,
	'$ current_output *1'(Output),
	'$ stream_property 1 *2'(Output, line_position, LinePosition),
	( LinePosition =\= 0 ->
	    nl
	; true
	),
	'$ format'(Cs, Args, Goal).
'$ control_option'([0'a|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    ( atom(A) ->
		write(A),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(160, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'i|Cs], Args, Goal) :- !,
	( Args = [_|As] ->
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'k|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    write_canonical(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'p|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    print(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'q|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    writeq(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'w|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    write(A),
	    '$ format'(Cs, As, Goal)
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'([0'*|Cs], Args, Goal) :- !,
	( Args = [A|As] ->
	    ( nonnegative(A) ->
		'$ control_option_with_arg_?'(A, Cs, As, Goal, [0'~, 0'*])
	    ; '$ handle_error'(110, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option'(ControlString, Args, Goal) :-
	'$ control_option'(_, ControlString, Args, Goal, Rest, [0'~|Rest]).
:- mode('$ control_option'(A,B,C,D,E,F),(deref(A),deref(B),deref(C)),
	(list(B),ground(B),list(C)),true,n).
'$ control_option'(I, [C|Cs], Args, Goal, [C|Rest], Prefix) :-
	C >= 0'0, C =< 0'9, !,
	( nonnegative(I) ->
	    J is (I*10)+(C-0'0)
	; J is C-0'0
	),
	'$ control_option'(J, Cs, Args, Goal, Rest, Prefix).
'$ control_option'(I, ControlString, Args, Goal, [], Prefix) :-
	'$ control_option_with_arg_?'(I, ControlString, Args, Goal, Prefix).
:- mode('$ control_option_with_arg_?'(A,B,C,D,E),(deref(A),deref(B),deref(C)),
	(list(B),ground(B),list(C)),true,n).
'$ control_option_with_arg_?'(I, [0'n|Cs], Args, Goal, _) :- !,
	( nonnegative(I) ->
	    ( I =\= 0,
	      '$ between'(1, I, _),
	      nl,
	      fail
	    ; true
	    )
	; % default I is 1
	  nl
	),
	'$ format'(Cs, Args, Goal).
'$ control_option_with_arg_?'(I, [0'c|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( nonnegative(A), A =< 127 ->
		( nonnegative(I) ->
		    ( I =\= 0,
		      '$ between'(1, I, _),
		      '@ put'(A),
		      fail
		    ; true
		    )
		; % default I is 1
		  '@ put'(A)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(130, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'd|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    '$ integer_to_chars'(A, d(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 0
		  '$ integer_to_chars'(A, d(0), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'D|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    '$ integer_to_chars'(A, 'D'(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 0
		  '$ integer_to_chars'(A, 'D'(0), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'e|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( float(A) ->
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A, e(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A, e(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A, e(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; integer(A) ->
		A1 is float(A),
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A1, e(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A1, e(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A1, e(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(150, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'E|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( float(A) ->
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A, 'E'(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A, 'E'(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A, 'E'(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; integer(A) ->
		A1 is float(A),
		( nonnegative(I) ->
		    ( I =\= 0 ->
			'$ float_to_chars'(A1, 'E'(I), [], Name)
		    ; % maximum precision is 1
			'$ float_to_chars'(A1, 'E'(1), [], Name)
		    ),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A1, 'E'(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(150, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'f|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( float(A) ->
		( nonnegative(I) ->
		    '$ float_to_chars'(A, f(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A, f(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; integer(A) ->
		A1 is float(A),
		( nonnegative(I) ->
		    '$ float_to_chars'(A1, f(I), [], Name),
		    '$ write_name'(Name)
		; % default I is 6
		    '$ float_to_chars'(A1, f(6), [], Name),
		    '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(150, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'r|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    ( I >= 2, I =< 36 ->
			'$ integer_to_chars'(A, r(I), [], Name),
			'$ write_name'(Name)
		    ; '$ handle_error'(315, I, Goal)
		    )
		; % default I is 8
		  '$ integer_to_chars'(A, r(8), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0'R|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( integer(A) ->
		( nonnegative(I) ->
		    ( I >= 2, I =< 36 ->
			'$ integer_to_chars'(A, 'R'(I), [], Name),
			'$ write_name'(Name)
		    ; '$ handle_error'(315, I, Goal)
		    )
		; % default I is 8
		  '$ integer_to_chars'(A, 'R'(8), [], Name),
		  '$ write_name'(Name)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(100, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(I, [0's|Cs], Args, Goal, _) :- !,
	( Args = [A|As] ->
	    ( '$ is_proper_chars'(A) ->
		( nonnegative(I) ->
		    '$ write_prefix'(I, A)
		; % default I is length of string
		  '$ write_name'(A)
		),
		'$ format'(Cs, As, Goal)
	    ; '$ handle_error'(195, [A], Goal)
	    )
	; '$ handle_error'(320, [], Goal)
	).
'$ control_option_with_arg_?'(_, [C|_], _, Goal, Prefix) :- !,
	'$ handle_error'(310, [Prefix, 1, C], Goal).
'$ control_option_with_arg_?'(_, _, _, Goal, Prefix) :-
	'$ handle_error'(310, [Prefix, 0, 0], Goal).
:- mode('$ write_prefix'(A,B),(deref(A),deref(B)),
	(nonnegative(A),list(B),ground(B)),true,n).
'$ write_prefix'(0, _) :- !.
'$ write_prefix'(_, []).
'$ write_prefix'(I, [C|Cs]) :-
	I1 is I-1,
	'@ put'(C),
	'$ write_prefix'(I1, Cs).
:- entry(get0(A),deref(A),true,integer(A),n).
get0(Char) :-
	'$ current_input *1'(Stream),
	'$ get0'(Stream, Char, get0(Char)).
:- entry(get0(A,B),(deref(A),deref(B)),true,integer(B),n).
get0(Stream, Char) :-
	'$ current_input *1'(Input),
	Goal = get0(Stream, Char),
	'$ set_input'(Stream, Goal),
	( '$ get0'(Stream, Char, Goal) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).
:- entry(ttyget0(A),deref(A),true,integer(A),n).
ttyget0(Char) :-
	'$ current_input *1'(Input),
	'$ set_input 1'(user_input),
	( '$ get0'(Stream, Char, ttyget0(Char)) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).
:- mode('$ get0'(A,B,C),deref(A),ground(A),integer(B),n).
'$ get0'(Stream, Char, Goal) :-
	var(Char), !,
	'$ get0 *1'(Stream, X, Goal), Char = X.
'$ get0'(Stream, Char, Goal) :-
	integer(Char), Char >= -1, Char =< 127, !,
	'$ get0 *1'(Stream, X, Goal), Char =:= X.
'$ get0'(_, Char, Goal) :-
	'$ handle_error'(130, [Char], Goal).
:- mode('$ get0 *1'(A,B,C),(deref(A),uninit(B)),ground(A),
	(integer(B),deref(B)),n).
'$ get0 *1'(Stream, Char, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    ( LinePosition =:= 0 ->
		'$ prompt'(Prompt),
		display(Prompt)
	    ; true
	    ),
	    '@ get0'(Char)
	; '@ get0'(Char)
	).
	
:- entry(get(A),deref(A),true,integer(A),n).
get(Char) :-
	'$ current_input *1'(Stream),
	'$ get'(Stream, Char, get(Char)).
:- entry(get(A,B),(deref(A),deref(B)),true,integer(B),n).
get(Stream, Char) :-
	'$ current_input *1'(Input),
	Goal = get(Stream, Char),
	'$ set_input'(Stream, Goal),
	( '$ get'(Stream, Char, Goal) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).
:- entry(ttyget(A),deref(A),true,integer(A),n).
ttyget(Char) :-
	'$ current_input *1'(Input),
	'$ set_input 1'(user_input),
	( '$ get'(Stream, Char, ttyget(Char)) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).
:- mode('$ get'(A,B,C),deref(A),ground(A),integer(B),n).
'$ get'(Stream, Char, Goal) :-
	var(Char), !,
	'$ get *1'(Stream, X, Goal), Char = X.
'$ get'(Stream, Char, Goal) :-
	integer(Char), Char >= -1, Char =< 127, !,
	'$ get *1'(Stream, X, Goal), Char =:= X.
'$ get'(_, Char, Goal) :-
	'$ handle_error'(130, [Char], Goal).
:- mode('$ get *1'(A,B,C),(deref(A),uninit(B)),ground(A),(integer(B),deref(B)),
	n).
'$ get *1'(Stream, Char, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    '$ prompt'(Prompt),
	    ( LinePosition =:= 0 ->
		display(Prompt)
	    ; true
	    ),
	    '$ get'(Prompt, Char)
	; '$ get'(_, Char)
	).
:- mode('$ get'(A,B),uninit(B),true,(integer(B),deref(B)),n).
'$ get'(Prompt, Char) :-
	'# repeat',
	    '@ get0'(Char),
	    ( Char >= 0'!, Char =< 0'~
	    ; Char =:= -1
	    ; Char =:= 10,
	      nonvar(Prompt),
	      display(Prompt),
	      fail
	    ),
	!.
:- entry(skip(A),deref(A),true,true,n).
skip(Number) :-
	'$ current_input *1'(Stream),
	'$ skip'(Stream, Number, skip(Number)).
:- entry(skip(A,B),(deref(A),deref(B)),true,true,n).
skip(Stream, Number) :-
	'$ current_input *1'(Input),
	Goal = skip(Stream, Number),
	'$ set_input'(Stream, Goal),
	( '$ skip'(Stream, Number, Goal) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).
:- entry(ttyskip(A),deref(A),true,true,n).
ttyskip(Number) :-
	'$ current_input *1'(Input),
	'$ set_input 1'(user_input),
	( '$ skip'(Stream, Number, ttyskip(Number)) ->
	    '$ set_input 1'(Input)
	; % type failure ->
	    '$ set_input 1'(Input),
	    fail
	).
:- mode('$ skip'(A,B,C),deref(A),ground(A),integer(B),n).
'$ skip'(Stream, Number, Goal) :-
	ground(Number), !,
	'$ skip_1'(Stream, Number, Goal).
'$ skip'(_, _, Goal) :-
	'$ handle_error'(500, [], Goal).
:- mode('$ skip_1'(A,B,C),(deref(A),deref(B)),(ground(A),ground(B)),true,n).
'$ skip_1'(Stream, Number, Goal) :-
	'$ integer_is'(Char, Number), nonnegative(Char), Char =< 127, !,
	'$ skip 1'(Stream, Char, Goal).
'$ skip_1'(_, Number, Goal) :-
	'$ handle_error'(105, [Number], Goal).
:- mode('$ skip 1'(A,B,C),(deref(A),deref(B)),(ground(A),nonnegative(B)),true,
	n).
'$ skip 1'(Stream, Char, Goal) :-
	( '$ at_end_of_file'(Stream) ->
	    '$ handle_error'(680, [], Goal)
	; '$ is_terminal'(Stream, LinePosition) ->
	    '$ prompt'(Prompt),
	    ( LinePosition =:= 0 ->
		display(Prompt)
	    ; true
	    ),
	    '$ skip_2'(Prompt, Char, Goal)
	; '$ skip_2'(_, Char, Goal)
	).
:- mode('$ skip_2'(A,B,C),deref(B),nonnegative(B),true,n).
'$ skip_2'(Prompt, Char, Goal) :-
	'# repeat',
	    '@ get0'(X),
	    ( X =:= Char
	    ; X =:= -1, '$ handle_error'(680, [], Goal)
	    ; X =:= 10,
	      nonvar(Prompt),
	      display(Prompt),
	      fail
	    ),
	!.
:- entry(prompt(A,B),(deref(A),deref(B)),true,atom(A),n).
prompt(Old, New) :-
	var(New), !,
	( '$ compare 1'(=, New, Old) ->
	    '$ prompt'(X), Old = X
	; '$ handle_error'(500, [], prompt(Old, New))
	).
prompt(Old, New) :-
	atom(New), !,
	'$ prompt 2'(Old, New).
prompt(Old, New) :-
	'$ handle_error'(160, [New], prompt(Old, New)).
:- mode('$ prompt 2'(A,B),(deref(A),deref(B)),atom(B),true,n).
'$ prompt 2'(Old, New) :-
	'# recorded 1 *2 *3'('$ prompt', P, RefId), !, Old = P,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ prompt', New, _)
	).
'$ prompt 2'('|: ', '|: ') :- !.
'$ prompt 2'('|: ', New) :-
	'$ record 1 *3'(a, '$ prompt', New, _).
:- mode('$ prompt'(A),uninit(A),true,(atom(A),deref(A)),n).
'$ prompt'(Prompt) :-
	'# recorded 1 *2 *3'('$ prompt', Prompt, _), !.
'$ prompt'('|: ').
:- entry(put(A),deref(A),true,true,n).
put(Number) :-
	'$ put'(Number, put(Number)).
:- entry(put(A,B),(deref(A),deref(B)),true,true,n).
put(Stream, Number) :-
	'$ current_output *1'(Output),
	Goal = put(Stream, Number),
	'$ set_output'(Stream, Goal),
	( '$ put'(Number, Goal) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).
:- entry(ttyput(A),deref(A),true,true,n).
ttyput(Number) :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	( '$ put'(Number, ttyput(Number)) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).
:- mode('$ put'(A,B),deref(A),true,true,n).
'$ put'(Number, Goal) :-
	ground(Number), !,
	'$ put_1'(Number, Goal).
'$ put'(_, Goal) :-
	'$ handle_error'(500, [], Goal).
:- entry('$ put_1'(A,B),deref(A),ground(A),true,n).
'$ put_1'(Number, _) :-
	'$ integer_is'(Char, Number), nonnegative(Char), Char =< 127, !,
	'@ put'(Char).
'$ put_1'(Number, Goal) :-
	'$ handle_error'(135, [Number], Goal).
nl :-	'@ put'(10).
:- entry(nl(A),deref(A),true,true,n).
nl(Stream) :-
	'$ current_output *1'(Output),
	'$ set_output'(Stream, nl(Stream)),
	'@ put'(10),
	'$ set_output 1'(Output).
ttynl :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	'@ put'(10),
	'$ set_output 1'(Output).
:- entry(tab(A),deref(A),true,true,n).
tab(Number) :-
	'$ tab'(Number, tab(Number)).
:- entry(tab(A,B),(deref(A),deref(B)),true,true,n).
tab(Stream, Number) :-
	'$ current_output *1'(Output),
	Goal = tab(Stream, Number),
	'$ set_output'(Stream, Goal),
	( '$ tab'(Number, Goal) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).
:- entry(ttytab(A),deref(A),true,true,n).
ttytab(Number) :-
	'$ current_output *1'(Output),
	'$ set_output 1'(user_output),
	( '$ tab'(Number, ttytab(Number)) ->
	    '$ set_output 1'(Output)
	; % type failure ->
	    '$ set_output 1'(Output),
	    fail
	).
:- mode('$ tab'(A,B),deref(A),true,true,n).
'$ tab'(Number, Goal) :-
	ground(Number), !,
	'$ tab_1'(Number, Goal).
'$ tab'(_, Goal) :-
	'$ handle_error'(500, [], Goal).
:- entry('$ tab_1'(A,B),deref(A),ground(A),true,n).
'$ tab_1'(Number, _) :-
	'$ integer_is'(I, Number), !,
	'$ tab'(I).
'$ tab_1'(Number, Goal) :-
	'$ handle_error'(105, [Number], Goal).
:- mode('$ tab'(A),deref(A),integer(A),true,n).
'$ tab'(I) :- I =< 0.
'$ tab'(I) :- I > 0,
	'@ put'(0' ),
	I1 is I-1,
	'$ tab'(I1).
:- mode('$ is_built_in'(A),deref(A),(atom(A);compound(A)),true,n).
'$ is_built_in'(!).
'$ is_built_in'('# call_compiled'(_,_)).
'$ is_built_in'('# clause 1 *2 *3'(_,_,_)).
'$ is_built_in'('# compare'(_,_,_,_)).
'$ is_built_in'('# compare_args'(_,_,_,_,_)).
'$ is_built_in'('# compare_names'(_,_,_)).
'$ is_built_in'('# ensure_functor_block'(_,_,_,_)).
'$ is_built_in'('# erase_item'(_,_,_,_,_,_)).
'$ is_built_in'('# get_atom'(_,_)).
'$ is_built_in'('# get_atom'(_,_,_,_,_)).
'$ is_built_in'('# hash_arg'(_,_)).
'$ is_built_in'('# hash_name'(_,_,_,_)).
'$ is_built_in'('# indexed_clause'(_,_,_,_,_)).
'$ is_built_in'('# indexed_clause'(_,_,_,_,_,_,_,_)).
'$ is_built_in'('# indexed_clause'(_,_,_,_,_,_,_,_,_,_)).
'$ is_built_in'('# merge'(_,_,_,_,_)).
'$ is_built_in'('# nonindexed_clause'(_,_,_,_)).
'$ is_built_in'('# nonindexed_clause'(_,_,_,_,_,_,_)).
'$ is_built_in'('# recorded'(_,_,_)).
'$ is_built_in'('# recorded'(_,_,_,_,_,_)).
'$ is_built_in'('# recorded 1 *2 *3'(_,_,_)).
'$ is_built_in'('# repeat').
'$ is_built_in'('# sweep_call_stack'(_,_,_)).
'$ is_built_in'('# type_number'(_,_)).
'$ is_built_in'('$ =.. *1'(_,_)).
'$ is_built_in'('$ =.. *1 2'(_,_,_,_)).
'$ is_built_in'('$ =.. *1 car(2)'(_,_,_)).
'$ is_built_in'('$ =.. 1'(_,_)).
'$ is_built_in'('$ =.. 1 2'(_,_,_)).
'$ is_built_in'('$ =.. 1 car(2)'(_,_,_)).
'$ is_built_in'('$ =.._args'(_,_,_)).
'$ is_built_in'('$ =.._args'(_,_,_,_)).
'$ is_built_in'('$ abolish'(_)).
'$ is_built_in'('$ abolish'(_,_)).
'$ is_built_in'('$ abolish'(_,_,_)).
'$ is_built_in'('$ abolish'(_,_,_,_)).
'$ is_built_in'('$ abolish 1'(_,_)).
'$ is_built_in'('$ abolish_1'(_,_)).
'$ is_built_in'('$ absolute_file_name'(_,_,_)).
'$ is_built_in'('$ absolute_file_name *2'(_,_,_)).
'$ is_built_in'('$ absolute_file_name 1 *2'(_,_,_)).
'$ is_built_in'('$ absolute_library_file_name 1 *2'(_,_,_)).
'$ is_built_in'('$ add'(_,_,_)).
'$ is_built_in'('$ add_error'(_,_)).
'$ is_built_in'('$ add_to_ref_id_hash_table'(_,_,_)).
'$ is_built_in'('$ and'(_,_,_)).
'$ is_built_in'('$ and_error'(_,_)).
'$ is_built_in'('$ arg *3'(_,_,_)).
'$ is_built_in'('$ arg 1'(_,_,_)).
'$ is_built_in'('$ arg 1 *3'(_,_,_)).
'$ is_built_in'('$ arg 1 2'(_,_,_)).
'$ is_built_in'('$ arg 1 2 *3'(_,_,_)).
'$ is_built_in'('$ arg 2'(_,_,_)).
'$ is_built_in'('$ arg 2 *3'(_,_,_)).
'$ is_built_in'('$ assert'(_,_,_)).
'$ is_built_in'('$ assert *2'(_,_,_,_)).
'$ is_built_in'('$ assert 1'(_,_,_,_,_)).
'$ is_built_in'('$ assert 1 *2'(_,_,_,_)).
'$ is_built_in'('$ assert_1'(_,_,_)).
'$ is_built_in'('$ asserta'(_)).
'$ is_built_in'('$ assertz'(_)).
'$ is_built_in'('$ at_end_of_file'(_)).
'$ is_built_in'('$ atom_chars *1'(_,_)).
'$ is_built_in'('$ atom_chars *1 2'(_,_)).
'$ is_built_in'('$ atom_chars *2'(_,_)).
'$ is_built_in'('$ atom_chars 1'(_,_)).
'$ is_built_in'('$ atom_chars 1 *2'(_,_)).
'$ is_built_in'('$ bagof'(_,_,_,_,_)).
'$ is_built_in'('$ bagof *3'(_,_,_)).
'$ is_built_in'('$ between'(_,_,_)).
'$ is_built_in'('$ break'(_)).
'$ is_built_in'('$ break'(_,_)).
'$ is_built_in'('$ c_strings_to_prolog_names'(_,_)).
'$ is_built_in'('$ call'(_,_)).
'$ is_built_in'('$ call_compiled'(_)).
'$ is_built_in'('$ call_disjunction'(_,_,_)).
'$ is_built_in'('$ call_dynamic'(_)).
'$ is_built_in'('$ call_foreign'(_)).
'$ is_built_in'('$ call_foreign'(_,_,_,_)).
'$ is_built_in'('$ cancel_op'(_,_)).
'$ is_built_in'('$ chars_to_fraction'(_,_,_,_,_)).
'$ is_built_in'('$ chars_to_fraction_1'(_,_,_,_,_)).
'$ is_built_in'('$ chars_to_integer'(_,_,_)).
'$ is_built_in'('$ chars_to_integer_1'(_,_,_)).
'$ is_built_in'('$ chars_to_number'(_,_,_,_)).
'$ is_built_in'('$ chars_to_number_1'(_,_,_,_)).
'$ is_built_in'('$ chars_to_number_2'(_,_,_,_)).
'$ is_built_in'('$ check_expression'(_)).
'$ is_built_in'('$ classify_alpha_tail'(_)).
'$ is_built_in'('$ classify_first_and_last'(_,_,_)).
'$ is_built_in'('$ classify_last'(_,_)).
'$ is_built_in'('$ classify_name'(_,_)).
'$ is_built_in'('$ classify_symbol_tail'(_)).
'$ is_built_in'('$ clause *1'(_,_,_)).
'$ is_built_in'('$ clause *1 *2 3'(_,_,_)).
'$ is_built_in'('$ clause *3'(_,_,_)).
'$ is_built_in'('$ clause 1'(_,_,_)).
'$ is_built_in'('$ clause 3'(_,_,_)).
'$ is_built_in'('$ close'(_,_)).
'$ is_built_in'('$ close_file_name 1'(_)).
'$ is_built_in'('$ close_stream 1'(_)).
'$ is_built_in'('$ code_status_property'(_,_)).
'$ is_built_in'('$ compare *1'(_,_,_)).
'$ is_built_in'('$ compare 1'(_,_,_)).
'$ is_built_in'('$ complete_expression'(_,_,_,_,_,_)).
'$ is_built_in'('$ complete_expression'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ complete_expression_1'(_,_,_,_,_,_)).
'$ is_built_in'('$ control_option'(_,_,_)).
'$ is_built_in'('$ control_option'(_,_,_,_,_,_)).
'$ is_built_in'('$ control_option_with_arg_?'(_,_,_,_,_)).
'$ is_built_in'('$ copy_term *2'(_,_)).
'$ is_built_in'('$ current_atom'(_,_)).
'$ is_built_in'('$ current_atom *1'(_)).
'$ is_built_in'('$ current_input *1'(_)).
'$ is_built_in'('$ current_integer_key'(_,_)).
'$ is_built_in'('$ current_key *1'(_,_)).
'$ is_built_in'('$ current_key *1 *2'(_,_)).
'$ is_built_in'('$ current_key *1 2'(_,_)).
'$ is_built_in'('$ current_key 1'(_,_)).
'$ is_built_in'('$ current_key 1 *2'(_,_)).
'$ is_built_in'('$ current_key 1 *2'(_,_,_)).
'$ is_built_in'('$ current_op'(_,_,_)).
'$ is_built_in'('$ current_op *1 *2 3'(_,_,_)).
'$ is_built_in'('$ current_op *1 2 3'(_,_,_)).
'$ is_built_in'('$ current_op *2 *3'(_,_,_)).
'$ is_built_in'('$ current_op *2 3'(_,_,_)).
'$ is_built_in'('$ current_op *3'(_,_,_)).
'$ is_built_in'('$ current_op 2 *3'(_,_,_)).
'$ is_built_in'('$ current_op 2 3'(_,_,_)).
'$ is_built_in'('$ current_op 3'(_,_,_)).
'$ is_built_in'('$ current_output *1'(_)).
'$ is_built_in'('$ current_predicate *1'(_,_)).
'$ is_built_in'('$ current_predicate *1 *2'(_,_)).
'$ is_built_in'('$ current_predicate *1 2'(_,_)).
'$ is_built_in'('$ current_predicate 1'(_,_)).
'$ is_built_in'('$ current_predicate 1 *2'(_,_)).
'$ is_built_in'('$ current_predicate 1 *2'(_,_,_)).
'$ is_built_in'('$ current_stream'(_)).
'$ is_built_in'('$ current_stream'(_,_)).
'$ is_built_in'('$ current_stream *1 *2 *3'(_,_,_)).
'$ is_built_in'('$ current_stream *1 *2 3'(_,_,_)).
'$ is_built_in'('$ current_stream *2 *3'(_,_,_)).
'$ is_built_in'('$ current_stream *2 3'(_,_,_)).
'$ is_built_in'('$ current_stream *3'(_,_,_)).
'$ is_built_in'('$ current_stream 3'(_,_,_)).
'$ is_built_in'('$ declare_dynamic'(_)).
'$ is_built_in'('$ declare_dynamic'(_,_,_,_)).
'$ is_built_in'('$ declare_dynamic'(_,_,_,_,_,_)).
'$ is_built_in'('$ declare_dynamic_1'(_)).
'$ is_built_in'('$ declare_dynamic_1'(_,_,_,_)).
'$ is_built_in'('$ define_op'(_,_,_)).
'$ is_built_in'('$ delete_call'(_,_,_,_)).
'$ is_built_in'('$ delete_item'(_,_,_)).
'$ is_built_in'('$ delete_from_ref_id_hash_table'(_)).
'$ is_built_in'('$ delete_stream'(_)).
'$ is_built_in'('$ detokenise'(_,_)).
'$ is_built_in'('$ digit_to_integer'(_,_)).
'$ is_built_in'('$ display_break_prompt'(_)).
'$ is_built_in'('$ display_solution'(_,_)).
'$ is_built_in'('$ div'(_,_,_)).
'$ is_built_in'('$ div_error'(_,_)).
'$ is_built_in'('$ ensure_functor_block'(_,_)).
'$ is_built_in'('$ enumerate_bags'(_,_,_)).
'$ is_built_in'('$ enumerate_bags'(_,_,_,_)).
'$ is_built_in'('$ enumerate_bags'(_,_,_,_,_)).
'$ is_built_in'('$ enumerate_flags'(_)).
'$ is_built_in'('$ eq'(_,_)).
'$ is_built_in'('$ eq_error'(_,_)).
'$ is_built_in'('$ erase'(_,_)).
'$ is_built_in'('$ erase 1'(_)).
'$ is_built_in'('$ erase_item'(_,_)).
'$ is_built_in'('$ error_data'(_,_,_,_)).
'$ is_built_in'('$ escape_substitution'(_,_)).
'$ is_built_in'('$ expand_arithmetic'(_,_)).
'$ is_built_in'('$ expand_arithmetic_1'(_,_)).
'$ is_built_in'('$ expand_body'(_,_,_,_,_,_)).
'$ is_built_in'('$ expand_expression'(_,_,_,_)).
'$ is_built_in'('$ expand_goal'(_,_)).
'$ is_built_in'('$ expand_goal'(_,_,_,_,_,_)).
'$ is_built_in'('$ expand_head'(_,_,_,_,_)).
'$ is_built_in'('$ expand_head'(_,_,_,_,_,_)).
'$ is_built_in'('$ expand_terminals'(_,_,_,_,_)).
'$ is_built_in'('$ expect_token'(_,_,_)).
'$ is_built_in'('$ exponent_to_chars'(_,_,_)).
'$ is_built_in'('$ fadd_error'(_,_)).
'$ is_built_in'('$ fdiv_error'(_,_)).
'$ is_built_in'('$ feq_error'(_,_)).
'$ is_built_in'('$ fge_error'(_,_)).
'$ is_built_in'('$ fgt_error'(_,_)).
'$ is_built_in'('$ find_in_ref_id_hash_table'(_,_)).
'$ is_built_in'('$ find_in_ref_id_hash_table'(_,_,_)).
'$ is_built_in'('$ find_stream_block'(_,_)).
'$ is_built_in'('$ find_stream_block'(_,_,_)).
'$ is_built_in'('$ findall *3'(_,_,_)).
'$ is_built_in'('$ fle_error'(_,_)).
'$ is_built_in'('$ float_to_chars'(_,_,_,_)).
'$ is_built_in'('$ float_to_chars_1'(_,_,_,_)).
'$ is_built_in'('$ float_to_mantissa_and_exponent'(_,_,_,_)).
'$ is_built_in'('$ float_to_mantissa_and_exponent_1'(_,_,_,_)).
'$ is_built_in'('$ flt'(_,_)).
'$ is_built_in'('$ flt_error'(_)).
'$ is_built_in'('$ flt_error'(_,_)).
'$ is_built_in'('$ flush_output 1'(_)).
'$ is_built_in'('$ fmul_error'(_,_)).
'$ is_built_in'('$ fne_error'(_,_)).
'$ is_built_in'('$ foreign_to_prolog'(_,_,_,_,_,_)).
'$ is_built_in'('$ foreign_to_prolog_1'(_,_,_,_,_)).
'$ is_built_in'('$ format'(_,_,_)).
'$ is_built_in'('$ format 1'(_,_,_)).
'$ is_built_in'('$ format_1'(_,_,_)).
'$ is_built_in'('$ fraction_to_chars'(_,_,_,_,_)).
'$ is_built_in'('$ free_var'(_,_,_,_,_,_)).
'$ is_built_in'('$ free_vars'(_,_,_,_,_,_)).
'$ is_built_in'('$ free_vars'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ fsub_error'(_,_)).
'$ is_built_in'('$ functor *1'(_,_,_)).
'$ is_built_in'('$ functor *1 2'(_,_,_)).
'$ is_built_in'('$ functor *1 2 3'(_,_,_)).
'$ is_built_in'('$ functor *1 3'(_,_,_)).
'$ is_built_in'('$ functor *2'(_,_,_)).
'$ is_built_in'('$ functor *2 *3'(_,_,_)).
'$ is_built_in'('$ functor *3'(_,_,_)).
'$ is_built_in'('$ functor 1'(_,_,_)).
'$ is_built_in'('$ functor 1 *2'(_,_,_)).
'$ is_built_in'('$ functor 1 *2 *3'(_,_,_)).
'$ is_built_in'('$ functor 1 *2 3'(_,_,_)).
'$ is_built_in'('$ functor 1 *3'(_,_,_)).
'$ is_built_in'('$ functor 1 2'(_,_,_)).
'$ is_built_in'('$ functor 1 2 *3'(_,_,_)).
'$ is_built_in'('$ functor 1 2 3'(_,_,_)).
'$ is_built_in'('$ functor 1 3'(_,_,_)).
'$ is_built_in'('$ functor 2'(_,_,_)).
'$ is_built_in'('$ functor 2 3'(_,_,_)).
'$ is_built_in'('$ functor 3'(_,_,_)).
'$ is_built_in'('$ ge'(_,_)).
'$ is_built_in'('$ ge_error'(_,_)).
'$ is_built_in'('$ ge_radix_to_mantissa_and_exponent'(_,_,_,_,_)).
'$ is_built_in'('$ get'(_,_)).
'$ is_built_in'('$ get'(_,_,_)).
'$ is_built_in'('$ get *1'(_,_,_)).
'$ is_built_in'('$ get0'(_,_,_)).
'$ is_built_in'('$ get0 *1'(_,_,_)).
'$ is_built_in'('$ get_state_block'(_,_)).
'$ is_built_in'('$ get_state_block'(_,_,_,_)).
'$ is_built_in'('$ ground'(_,_)).
'$ is_built_in'('$ gt'(_,_)).
'$ is_built_in'('$ gt_error'(_,_)).
'$ is_built_in'('$ halve'(_,_,_,_)).
'$ is_built_in'('$ handle_error'(_,_,_)).
'$ is_built_in'('$ handle_syntax_error'(_)).
'$ is_built_in'('$ handle_syntax_error'(_,_)).
'$ is_built_in'('$ handle_syntax_error'(_,_,_)).
'$ is_built_in'('$ hash_name'(_,_,_,_)).
'$ is_built_in'('$ id_stream'(_,_)).
'$ is_built_in'('$ infix_op'(_,_,_,_)).
'$ is_built_in'('$ instance'(_,_,_)).
'$ is_built_in'('$ instance 1'(_,_)).
'$ is_built_in'('$ int'(_,_)).
'$ is_built_in'('$ int_error'(_)).
'$ is_built_in'('$ integer_is'(_,_)).
'$ is_built_in'('$ integer_key_record'(_,_,_,_,_,_)).
'$ is_built_in'('$ integer_key_recorded'(_,_,_,_)).
'$ is_built_in'('$ integer_key_tree_traverse'(_,_)).
'$ is_built_in'('$ integer_to_chars'(_,_,_,_)).
'$ is_built_in'('$ integer_to_chars_1'(_,_,_,_)).
'$ is_built_in'('$ integer_to_digit'(_,_,_)).
'$ is_built_in'('$ integer_to_digit_with_rounding'(_,_,_,_)).
'$ is_built_in'('$ is'(_,_)).
'$ is_built_in'('$ is *1'(_,_)).
'$ is_built_in'('$ is_1'(_,_)).
'$ is_built_in'('$ is_built_in'(_)).
'$ is_built_in'('$ is_chars'(_)).
'$ is_built_in'('$ is_current_input_stream'(_)).
'$ is_built_in'('$ is_current_output_stream'(_)).
'$ is_built_in'('$ is_current_stream'(_)).
'$ is_built_in'('$ is_escape_candidate'(_,_)).
'$ is_built_in'('$ is_key-value_list'(_)).
'$ is_built_in'('$ is_legal_dynamic_clause'(_,_,_,_)).
'$ is_built_in'('$ is_legal_dynamic_head'(_,_)).
'$ is_built_in'('$ is_legal_flag'(_)).
'$ is_built_in'('$ is_legal_flag_value'(_,_)).
'$ is_built_in'('$ is_legal_key'(_)).
'$ is_built_in'('$ is_legal_mode'(_)).
'$ is_built_in'('$ is_legal_op_type'(_)).
'$ is_built_in'('$ is_legal_predicate_property'(_)).
'$ is_built_in'('$ is_legal_statistics_specifier'(_)).
'$ is_built_in'('$ is_partial_chars'(_)).
'$ is_built_in'('$ is_partial_key-value_list'(_)).
'$ is_built_in'('$ is_proper_chars'(_)).
'$ is_built_in'('$ is_proper_key-value_list'(_)).
'$ is_built_in'('$ is_standard_stream'(_)).
'$ is_built_in'('$ is_terminal'(_,_)).
'$ is_built_in'('$ keysort *2'(_,_)).
'$ is_built_in'('$ keysort 1'(_,_)).
'$ is_built_in'('$ keysort 1 *2'(_,_)).
'$ is_built_in'('$ le'(_,_)).
'$ is_built_in'('$ le_error'(_,_)).
'$ is_built_in'('$ leading_zeroes_and_decimal_point'(_,_,_)).
'$ is_built_in'('$ length *2'(_,_)).
'$ is_built_in'('$ length 1'(_,_)).
'$ is_built_in'('$ length 1 *2'(_,_,_)).
'$ is_built_in'('$ length 1 2'(_,_)).
'$ is_built_in'('$ length 2'(_,_)).
'$ is_built_in'('$ list_instances'(_,_)).
'$ is_built_in'('$ list_instances'(_,_,_)).
'$ is_built_in'('$ list_instances'(_,_,_,_)).
'$ is_built_in'('$ list_instances'(_,_,_,_,_)).
'$ is_built_in'('$ listing'(_)).
'$ is_built_in'('$ listing_1'(_)).
'$ is_built_in'('$ listing_2'(_)).
'$ is_built_in'('$ load'(_,_,_,_)).
'$ is_built_in'('$ load_1'(_,_,_,_)).
'$ is_built_in'('$ load_file'(_,_,_)).
'$ is_built_in'('$ load_file_1'(_,_,_)).
'$ is_built_in'('$ load_files'(_,_,_)).
'$ is_built_in'('$ lt'(_,_)).
'$ is_built_in'('$ lt_1_to_mantissa_and_exponent'(_,_,_,_,_)).
'$ is_built_in'('$ lt_error'(_,_)).
'$ is_built_in'('$ make_master_key'(_,_,_)).
'$ is_built_in'('$ make_master_key_1'(_,_,_,_,_)).
'$ is_built_in'('$ maybe_close_parenthesis'(_,_,_,_)).
'$ is_built_in'('$ maybe_open_parenthesis'(_,_,_,_)).
'$ is_built_in'('$ maybe_prompt'(_,_)).
'$ is_built_in'('$ maybe_space'(_,_)).
'$ is_built_in'('$ mod_error'(_,_)).
'$ is_built_in'('$ msort *2'(_,_)).
'$ is_built_in'('$ msort 1'(_,_)).
'$ is_built_in'('$ msort 1 *2'(_,_)).
'$ is_built_in'('$ mul'(_,_,_)).
'$ is_built_in'('$ mul_error'(_,_)).
'$ is_built_in'('$ name *1'(_,_)).
'$ is_built_in'('$ name *1 2'(_,_)).
'$ is_built_in'('$ name *2'(_,_)).
'$ is_built_in'('$ name 1'(_,_)).
'$ is_built_in'('$ name 1 *2'(_,_)).
'$ is_built_in'('$ names_to_args'(_,_)).
'$ is_built_in'('$ ne'(_,_)).
'$ is_built_in'('$ ne_error'(_,_)).
'$ is_built_in'('$ neg'(_,_)).
'$ is_built_in'('$ not'(_,_)).
'$ is_built_in'('$ not_error'(_)).
'$ is_built_in'('$ number_chars *1'(_,_)).
'$ is_built_in'('$ number_chars *1 2'(_,_)).
'$ is_built_in'('$ number_chars *2'(_,_)).
'$ is_built_in'('$ number_chars 1'(_,_)).
'$ is_built_in'('$ number_chars 1 *2'(_,_)).
'$ is_built_in'('$ numbervars *3'(_,_,_)).
'$ is_built_in'('$ numbervars 2'(_,_,_)).
'$ is_built_in'('$ numbervars 2 *3'(_,_,_)).
'$ is_built_in'('$ numbervars_args'(_,_,_,_,_)).
'$ is_built_in'('$ op'(_,_,_,_)).
'$ is_built_in'('$ op 1'(_,_,_,_)).
'$ is_built_in'('$ op 1 2'(_,_,_,_)).
'$ is_built_in'('$ op 1 2 3'(_,_,_)).
'$ is_built_in'('$ op_1'(_,_,_,_)).
'$ is_built_in'('$ open'(_,_,_,_)).
'$ is_built_in'('$ open 1'(_,_,_,_)).
'$ is_built_in'('$ open 1 2'(_,_,_,_)).
'$ is_built_in'('$ open 1 2 *3'(_,_,_,_)).
'$ is_built_in'('$ open_standard_stream'(_)).
'$ is_built_in'('$ or'(_,_,_)).
'$ is_built_in'('$ or_error'(_,_)).
'$ is_built_in'('$ parse_args'(_,_,_)).
'$ is_built_in'('$ parse_expression'(_,_,_,_)).
'$ is_built_in'('$ parse_expression'(_,_,_,_,_)).
'$ is_built_in'('$ parse_prefix_op_expression'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ parse_tail'(_,_,_)).
'$ is_built_in'('$ phrase'(_,_,_,_)).
'$ is_built_in'('$ portray_body'(_,_,_,_)).
'$ is_built_in'('$ portray_clause'(_,_)).
'$ is_built_in'('$ postfix_op'(_,_,_)).
'$ is_built_in'('$ predicate_property *1'(_,_)).
'$ is_built_in'('$ predicate_property *1 *2'(_,_)).
'$ is_built_in'('$ predicate_property *1 *2'(_,_,_,_)).
'$ is_built_in'('$ predicate_property 1'(_,_)).
'$ is_built_in'('$ predicate_property 1 *2'(_,_)).
'$ is_built_in'('$ prefix_op'(_,_,_)).
'$ is_built_in'('$ prefix_op_may_parse_as_atom'(_,_,_)).
'$ is_built_in'('$ prefix_op_may_parse_as_atom'(_,_,_,_)).
'$ is_built_in'('$ process_quantifier'(_,_,_,_)).
'$ is_built_in'('$ prolog_clause'(_,_,_)).
'$ is_built_in'('$ prolog_flag 1'(_,_)).
'$ is_built_in'('$ prolog_flag 1'(_,_,_)).
'$ is_built_in'('$ prolog_flag 1 3'(_,_,_)).
'$ is_built_in'('$ prolog_to_foreign'(_,_,_,_,_,_)).
'$ is_built_in'('$ prolog_to_foreign'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ prompt'(_)).
'$ is_built_in'('$ prompt 2'(_,_)).
'$ is_built_in'('$ punctuation_char'(_)).
'$ is_built_in'('$ put'(_,_)).
'$ is_built_in'('$ put_1'(_,_)).
'$ is_built_in'('$ quo'(_,_,_)).
'$ is_built_in'('$ read'(_,_,_,_)).
'$ is_built_in'('$ read_1'(_,_,_)).
'$ is_built_in'('$ read_after_.'(_,_,_,_,_)).
'$ is_built_in'('$ read_after_/'(_,_,_,_,_)).
'$ is_built_in'('$ read_after_['(_,_,_,_,_)).
'$ is_built_in'('$ read_after_atom'(_,_,_,_,_)).
'$ is_built_in'('$ read_after_{'(_,_,_,_,_)).
'$ is_built_in'('$ read_alphanumeric'(_,_,_)).
'$ is_built_in'('$ read_escaped'(_,_,_)).
'$ is_built_in'('$ read_escaped'(_,_,_,_)).
'$ is_built_in'('$ read_fraction'(_,_,_,_,_)).
'$ is_built_in'('$ read_integer'(_,_,_,_)).
'$ is_built_in'('$ read_integer'(_,_,_,_,_,_)).
'$ is_built_in'('$ read_integer'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ read_number'(_,_,_,_,_,_)).
'$ is_built_in'('$ read_octal_2'(_,_,_,_)).
'$ is_built_in'('$ read_octal_3'(_,_,_,_)).
'$ is_built_in'('$ read_quoted'(_,_,_,_,_)).
'$ is_built_in'('$ read_quoted_1'(_,_,_,_,_)).
'$ is_built_in'('$ read_symbol'(_,_,_)).
'$ is_built_in'('$ read_tokens'(_,_,_,_)).
'$ is_built_in'('$ read_tokens'(_,_,_,_,_,_)).
'$ is_built_in'('$ record'(_,_,_)).
'$ is_built_in'('$ record 1 *3'(_,_,_,_)).
'$ is_built_in'('$ recorda *3'(_,_,_)).
'$ is_built_in'('$ recorda 1'(_,_,_)).
'$ is_built_in'('$ recorded *1'(_,_,_)).
'$ is_built_in'('$ recorded *1 *2 3'(_,_,_)).
'$ is_built_in'('$ recorded *3'(_,_,_)).
'$ is_built_in'('$ recorded 1'(_,_,_)).
'$ is_built_in'('$ recorded 3'(_,_,_)).
'$ is_built_in'('$ recordz *3'(_,_,_)).
'$ is_built_in'('$ recordz 1'(_,_,_)).
'$ is_built_in'('$ rem'(_,_,_)).
'$ is_built_in'('$ reset').
'$ is_built_in'('$ restore_free_variables'(_,_,_,_)).
'$ is_built_in'('$ retractall 1'(_)).
'$ is_built_in'('$ rounding_direction'(_,_,_)).
'$ is_built_in'('$ save_instances'(_,_)).
'$ is_built_in'('$ scale_float'(_,_,_)).
'$ is_built_in'('$ section_number'(_,_)).
'$ is_built_in'('$ see_file_name 1'(_)).
'$ is_built_in'('$ see_library_file_name 1'(_)).
'$ is_built_in'('$ see_user').
'$ is_built_in'('$ seeing *1'(_)).
'$ is_built_in'('$ sense'(_,_,_)).
'$ is_built_in'('$ set_input'(_,_)).
'$ is_built_in'('$ set_input 1'(_)).
'$ is_built_in'('$ set_output'(_,_)).
'$ is_built_in'('$ set_output 1'(_)).
'$ is_built_in'('$ setarg 1'(_,_,_)).
'$ is_built_in'('$ setarg 1 2'(_,_,_)).
'$ is_built_in'('$ setarg 2'(_,_,_)).
'$ is_built_in'('$ setof *3'(_,_,_)).
'$ is_built_in'('$ significant_digits'(_,_,_)).
'$ is_built_in'('$ skip'(_,_,_)).
'$ is_built_in'('$ skip 1'(_,_,_)).
'$ is_built_in'('$ skip_1'(_,_,_)).
'$ is_built_in'('$ skip_2'(_,_,_)).
'$ is_built_in'('$ skip_comment'(_,_,_,_,_)).
'$ is_built_in'('$ skip_comment_1'(_,_,_,_,_)).
'$ is_built_in'('$ sll'(_,_,_)).
'$ is_built_in'('$ sll_error'(_,_)).
'$ is_built_in'('$ sort'(_,_,_,_)).
'$ is_built_in'('$ sort *2'(_,_)).
'$ is_built_in'('$ sort 1'(_,_)).
'$ is_built_in'('$ sort 1 *2'(_,_)).
'$ is_built_in'('$ source_file'(_)).
'$ is_built_in'('$ source_file'(_,_)).
'$ is_built_in'('$ source_file 1'(_,_)).
'$ is_built_in'('$ sra'(_,_,_)).
'$ is_built_in'('$ sra_error'(_,_)).
'$ is_built_in'('$ statistics_gc'(_,_)).
'$ is_built_in'('$ statistics_integer'(_)).
'$ is_built_in'('$ statistics_memory'(_,_,_)).
'$ is_built_in'('$ statistics_time'(_)).
'$ is_built_in'('$ steparg 1'(_,_,_)).
'$ is_built_in'('$ steparg 1 2'(_,_,_)).
'$ is_built_in'('$ steparg 2'(_,_,_)).
'$ is_built_in'('$ stream_id'(_,_)).
'$ is_built_in'('$ stream_property'(_,_,_,_)).
'$ is_built_in'('$ stream_property 1'(_,_,_,_)).
'$ is_built_in'('$ stream_property 1 *2'(_,_,_)).
'$ is_built_in'('$ strip_trailing_zeroes'(_,_)).
'$ is_built_in'('$ strip_trailing_zeroes'(_,_,_)).
'$ is_built_in'('$ sub'(_,_,_)).
'$ is_built_in'('$ sub_error'(_,_)).
'$ is_built_in'('$ symbol_char'(_)).
'$ is_built_in'('$ syntax_error_data'(_,_)).
'$ is_built_in'('$ tab'(_)).
'$ is_built_in'('$ tab'(_,_)).
'$ is_built_in'('$ tab_1'(_,_)).
'$ is_built_in'('$ table_to_list'(_,_)).
'$ is_built_in'('$ table_to_list'(_,_,_)).
'$ is_built_in'('$ table_to_list_1'(_,_,_)).
'$ is_built_in'('$ table_to_list_1'(_,_,_,_)).
'$ is_built_in'('$ table_to_list_2'(_,_,_)).
'$ is_built_in'('$ tell_file_name 1'(_)).
'$ is_built_in'('$ tell_library_file_name 1'(_)).
'$ is_built_in'('$ tell_user').
'$ is_built_in'('$ telling *1'(_)).
'$ is_built_in'('$ terminate_list'(_)).
'$ is_built_in'('$ top_level').
'$ is_built_in'('$ unify_args'(_,_,_)).
'$ is_built_in'('$ var_in_free_vars'(_,_)).
'$ is_built_in'('$ var_in_term'(_,_)).
'$ is_built_in'('$ var_in_term'(_,_,_)).
'$ is_built_in'('$ var_table'(_,_,_)).
'$ is_built_in'('$ var_table'(_,_,_,_)).
'$ is_built_in'('$ write'(_,_,_,_,_)).
'$ is_built_in'('$ write'(_,_,_,_,_,_)).
'$ is_built_in'('$ write'(_,_,_,_,_,_,_,_)).
'$ is_built_in'('$ write_args'(_,_,_,_,_,_)).
'$ is_built_in'('$ write_atom'(_,_,_,_,_)).
'$ is_built_in'('$ write_infix_op'(_,_,_,_,_)).
'$ is_built_in'('$ write_name'(_)).
'$ is_built_in'('$ write_name'(_,_)).
'$ is_built_in'('$ write_postfix_op'(_,_,_,_,_)).
'$ is_built_in'('$ write_prefix'(_,_)).
'$ is_built_in'('$ write_prefix_op'(_,_,_,_,_)).
'$ is_built_in'('$ write_tail'(_,_,_)).
'$ is_built_in'('$ write_token'(_,_,_)).
'$ is_built_in'('$ write_token_sequence'(_,_)).
'$ is_built_in'('$ write_token_sequence'(_,_,_)).
'$ is_built_in'('$ write_var'(_)).
'$ is_built_in'(','(_,_)).
'$ is_built_in'(->(_,_)).
'$ is_built_in'(:-(_,_)).
'$ is_built_in'(;(_,_)).
'$ is_built_in'(<(_,_)).
'$ is_built_in'(=..(_,_)).
'$ is_built_in'(=:=(_,_)).
'$ is_built_in'(=<(_,_)).
'$ is_built_in'(==(_,_)).
'$ is_built_in'(=\=(_,_)).
'$ is_built_in'(>(_,_)).
'$ is_built_in'(>=(_,_)).
'$ is_built_in'(@<(_,_)).
'$ is_built_in'(@=<(_,_)).
'$ is_built_in'(@>(_,_)).
'$ is_built_in'(@>=(_,_)).
'$ is_built_in'(\+(_)).
'$ is_built_in'(\==(_,_)).
'$ is_built_in'(abolish(_)).
'$ is_built_in'(abolish(_,_)).
'$ is_built_in'(abort).
'$ is_built_in'(absolute_file_name(_,_)).
'$ is_built_in'(arg(_,_,_)).
'$ is_built_in'(assert(_)).
'$ is_built_in'(assert(_,_)).
'$ is_built_in'(asserta(_)).
'$ is_built_in'(asserta(_,_)).
'$ is_built_in'(assertz(_)).
'$ is_built_in'(assertz(_,_)).
'$ is_built_in'(atom_chars(_,_)).
'$ is_built_in'(bagof(_,_,_)).
'$ is_built_in'(break).
'$ is_built_in'(call(_)).
'$ is_built_in'(character_count(_,_)).
'$ is_built_in'(clause(_,_)).
'$ is_built_in'(clause(_,_,_)).
'$ is_built_in'(close(_)).
'$ is_built_in'(compare(_,_,_)).
'$ is_built_in'(consult(_)).
'$ is_built_in'(copy_term(_,_)).
'$ is_built_in'(current_atom(_)).
'$ is_built_in'(current_input(_)).
'$ is_built_in'(current_key(_,_)).
'$ is_built_in'(current_op(_,_,_)).
'$ is_built_in'(current_output(_)).
'$ is_built_in'(current_predicate(_,_)).
'$ is_built_in'(current_stream(_,_,_)).
'$ is_built_in'(display(_)).
'$ is_built_in'(ensure_loaded(_)).
'$ is_built_in'(erase(_)).
'$ is_built_in'(error_data(_,_,_,_)).
'$ is_built_in'(expand_term(_,_)).
'$ is_built_in'(fail).
'$ is_built_in'(false).
'$ is_built_in'(file_error_condition(_)).
'$ is_built_in'(fileerrors).
'$ is_built_in'(findall(_,_,_)).
'$ is_built_in'(flush_output(_)).
'$ is_built_in'(foreign(_,_,_)).
'$ is_built_in'(format(_,_)).
'$ is_built_in'(format(_,_,_)).
'$ is_built_in'(functor(_,_,_)).
'$ is_built_in'(garbage_collect).
'$ is_built_in'(get(_)).
'$ is_built_in'(get(_,_)).
'$ is_built_in'(get0(_)).
'$ is_built_in'(get0(_,_)).
'$ is_built_in'(ground(_)).
'$ is_built_in'(halt).
'$ is_built_in'(instance(_,_)).
'$ is_built_in'(is(_,_)).
'$ is_built_in'(is_list(_)).
'$ is_built_in'(is_partial_list(_)).
'$ is_built_in'(is_proper_list(_)).
'$ is_built_in'(keysort(_,_)).
'$ is_built_in'(length(_,_)).
'$ is_built_in'(line_count(_,_)).
'$ is_built_in'(line_position(_,_)).
'$ is_built_in'(listing).
'$ is_built_in'(listing(_)).
'$ is_built_in'(msort(_,_)).
'$ is_built_in'(name(_,_)).
'$ is_built_in'(nl).
'$ is_built_in'(nl(_)).
'$ is_built_in'(nofileerrors).
'$ is_built_in'(number_chars(_,_)).
'$ is_built_in'(numbervars(_,_,_)).
'$ is_built_in'(op(_,_,_)).
'$ is_built_in'(open(_,_,_)).
'$ is_built_in'(open_null_stream(_)).
'$ is_built_in'(otherwise).
'$ is_built_in'(phrase(_,_)).
'$ is_built_in'(phrase(_,_,_)).
'$ is_built_in'(portray_clause(_)).
'$ is_built_in'(predicate_property(_,_)).
'$ is_built_in'(print(_)).
'$ is_built_in'(print(_,_)).
'$ is_built_in'(prolog_flag(_,_)).
'$ is_built_in'(prolog_flag(_,_,_)).
'$ is_built_in'(prompt(_,_)).
'$ is_built_in'(put(_)).
'$ is_built_in'(put(_,_)).
'$ is_built_in'(read(_)).
'$ is_built_in'(read(_,_)).
'$ is_built_in'(reconsult(_)).
'$ is_built_in'(recorda(_,_,_)).
'$ is_built_in'(recorded(_,_,_)).
'$ is_built_in'(recordz(_,_,_)).
'$ is_built_in'(repeat).
'$ is_built_in'(retract(_)).
'$ is_built_in'(retractall(_)).
'$ is_built_in'(see(_)).
'$ is_built_in'(seeing(_)).
'$ is_built_in'(seen).
'$ is_built_in'(set_input(_)).
'$ is_built_in'(set_output(_)).
'$ is_built_in'(setarg(_,_,_)).
'$ is_built_in'(setof(_,_,_)).
'$ is_built_in'(skip(_)).
'$ is_built_in'(skip(_,_)).
'$ is_built_in'(sort(_,_)).
'$ is_built_in'(source_file(_)).
'$ is_built_in'(source_file(_,_)).
'$ is_built_in'(statistics).
'$ is_built_in'(statistics(_,_)).
'$ is_built_in'(step).
'$ is_built_in'(steparg(_,_,_)).
'$ is_built_in'(tab(_)).
'$ is_built_in'(tab(_,_)).
'$ is_built_in'(tell(_)).
'$ is_built_in'(telling(_)).
'$ is_built_in'(told).
'$ is_built_in'(true).
'$ is_built_in'(ttyflush).
'$ is_built_in'(ttyget(_)).
'$ is_built_in'(ttyget0(_)).
'$ is_built_in'(ttynl).
'$ is_built_in'(ttyput(_)).
'$ is_built_in'(ttyskip(_)).
'$ is_built_in'(ttytab(_)).
'$ is_built_in'(type_failure_condition(_)).
'$ is_built_in'(unix(_)).
'$ is_built_in'(unknown(_,_)).
'$ is_built_in'(unknown_predicate_condition(_)).
'$ is_built_in'(write(_)).
'$ is_built_in'(write(_,_)).
'$ is_built_in'(write_canonical(_)).
'$ is_built_in'(write_canonical(_,_)).
'$ is_built_in'(writeq(_)).
'$ is_built_in'(writeq(_,_)).
'$ is_built_in'([_|_]).
:- entry(consult(A),deref(A),true,true,n).
consult(Files) :-
	'$ load_files'(Files, consult, consult(Files)).
:- entry(reconsult(A),deref(A),true,true,n).
reconsult(Files) :-
	'$ load_files'(Files, reconsult, reconsult(Files)).
:- entry([A|B],true,true,true,n).
[File|Files] :-
	'$ load_files'([File|Files], ., [File|Files]).
:- entry(ensure_loaded(A),deref(A),true,true,n).
ensure_loaded(Files) :-
	'$ load_files'(Files, ensure_loaded, ensure_loaded(Files)).
:- mode('$ load_files'(A,B,C),(deref(A),deref(B)),atom(B),true,n).
'$ load_files'(File, _, Goal) :-
	var(File), !,
	'$ handle_error'(500, [], Goal).
'$ load_files'([File], consult, Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'([File], reconsult, Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'([-File], ., Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'([File], ., Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'([-File], ensure_loaded, Goal) :- !,
	'$ load_file'(File, reconsult_check, Goal).
'$ load_files'([File], ensure_loaded, Goal) :- !,
	'$ load_file'(File, consult_check, Goal).
'$ load_files'([File|Files], consult, Goal) :- !,
	'$ load_file'(File, consult, Goal),
	'$ load_files'(Files, consult, Goal).
'$ load_files'([File|Files], reconsult, Goal) :- !,
	'$ load_file'(File, reconsult, Goal),
	'$ load_files'(Files, reconsult, Goal).
'$ load_files'([-File|Files], ., Goal) :- !,
	'$ load_file'(File, reconsult, Goal),
	'$ load_files'(Files, ., Goal).
'$ load_files'([File|Files], ., Goal) :- !,
	'$ load_file'(File, consult, Goal),
	'$ load_files'(Files, ., Goal).
'$ load_files'([-File|Files], ensure_loaded, Goal) :- !,
	'$ load_file'(File, reconsult_check, Goal),
	'$ load_files'(Files, ensure_loaded, Goal).
'$ load_files'([File|Files], ensure_loaded, Goal) :- !,
	'$ load_file'(File, consult_check, Goal),
	'$ load_files'(Files, ensure_loaded, Goal).
'$ load_files'(File, consult, Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'(File, reconsult, Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'(-File, ., Goal) :- !,
	'$ load_file'(File, reconsult, Goal).
'$ load_files'(File, ., Goal) :- !,
	'$ load_file'(File, consult, Goal).
'$ load_files'(-File, ensure_loaded, Goal) :- !,
	'$ load_file'(File, reconsult_check, Goal).
'$ load_files'(File, ensure_loaded, Goal) :-
	'$ load_file'(File, consult_check, Goal).
:- mode('$ load_file'(A,B,C),(deref(A),deref(B)),atom(B),true,n).
'$ load_file'(File, Mode, Goal) :-
	'$ absolute_file_name *2'(File, AbsoluteFile, Goal),
	'$ open 1 2 *3'(AbsoluteFile, read, Stream, Goal),
	'$ load_file_1'(AbsoluteFile, Stream, Mode),
	'$ close'(Stream, _).
:- mode('$ load_file_1'(A,B,C),(deref(A),deref(B),deref(C)),
	(atom(A),ground(B),atom(C)),true,n).
'$ load_file_1'(AbsoluteFile, Stream, consult) :-
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    '$ load'(AbsoluteFile, Stream, consult, _)
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, consult, _)
	).
'$ load_file_1'(AbsoluteFile, Stream, consult_check) :-
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    true
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, consult, _)
	).
'$ load_file_1'(AbsoluteFile, Stream, reconsult) :-
	( '# recorded 1 *2 *3'('$ reconsult_level', I0, _) -> true ; I0 = 0 ),
	I is I0+1,
	'$ record 1 *3'(a, '$ reconsult_level', I, RefId),
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    '$ load'(AbsoluteFile, Stream, reconsult, I)
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, reconsult, I)
	),
	'$ erase 1'(RefId).
'$ load_file_1'(AbsoluteFile, Stream, reconsult_check) :-
	( '$ call_dynamic'('$ source_file'(AbsoluteFile)) ->
	    true
	; '$ assert 1 *2'(z, '$ source_file'(AbsoluteFile), true, _),
	  '$ load'(AbsoluteFile, Stream, reconsult, _)
	).
:- mode('$ load'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(atom(A),ground(B),atom(C)),true,n).
'$ load'(user, _, Mode, Level) :- !,
	'# repeat',
	    ( '$ at_end_of_file'(user_input) ->
		'$ handle_error'(685, [], Mode)
	    ; '$ current_input *1'(Input),
	      '$ set_input 1'(user_input),
	      display('| '),
	      '$ read'('| ', '     ', Term1, _),
	      '$ set_input 1'(Input)
	    ),
	    expand_term(Term1, Term2),
	    ( '$ prolog_flag 1'(arithmetic_expansion, on) ->
		'$ expand_arithmetic'(Term2, Term3)
	    ; Term3 = Term2
	    ),
	    '$ load_1'(Term3, user, Mode, Level),
	    Term3 == end_of_file,
	!,
	ttynl.
'$ load'(AbsoluteFile, Stream, Mode, Level) :-
	'# repeat',
	    ( '$ at_end_of_file'(Stream) ->
		'$ handle_error'(680, [], Mode)
	    ; '$ current_input *1'(Input),
	      '$ set_input 1'(Stream),
	      '$ read'(_, _, Term1, _),
	      '$ set_input 1'(Input)
	    ),
	    expand_term(Term1, Term2),
	    ( '$ prolog_flag 1'(arithmetic_expansion, on) ->
		'$ expand_arithmetic'(Term2, Term3)
	    ; Term3 = Term2
	    ),
	    '$ load_1'(Term3, AbsoluteFile, Mode, Level),
	    Term3 == end_of_file,
	!.
:- mode('$ load_1'(A,B,C,D),(deref(B),deref(C)),(atom(B),atom(C)),true,n).
'$ load_1'(Term, _, Mode, _) :-
	var(Term), !,
	'$ handle_error'(500, [], Mode).
'$ load_1'((:- option(_)), _, _, _) :- !.	    % compiler compatibility
'$ load_1'((:- notoption(_)), _, _, _) :- !.	    % "
'$ load_1'((:- options), _, _, _) :- !.		    % "
'$ load_1'((:- helpoptions), _, _, _) :- !.	    % "
'$ load_1'((:- mode(_)), _, _, _) :- !.		    % "
'$ load_1'((:- entry(_)), _, _, _) :- !.	    % "
'$ load_1'((:- mode(_,_,_,_,_)), _, _, _) :- !.     % "
'$ load_1'((:- entry(_,_,_,_,_)), _, _, _) :- !.    % "
'$ load_1'((:- macro(_)), _, _, _) :- !.	    % "
'$ load_1'((:- version), _, _, _) :- !.		    % "
'$ load_1'((:- statistics), _, _, _) :- !.	    % "
'$ load_1'((:- dynamic Predicates), AbsoluteFile, Mode, I) :- !,
	'$ declare_dynamic'(Predicates, AbsoluteFile, Mode, I).
'$ load_1'((:- include(File)), _, Mode, _) :- !,
	'$ load_file'(File, Mode, (:- include(File))).
'$ load_1'((:- Command), _, Mode, _) :- !,
	( call(Command) -> true
	; '$ handle_error'(400, [(:- Command)], Mode)
	).
'$ load_1'((?- Command), _, Mode, _) :- !,
	( call(Command) -> true
	; '$ handle_error'(400, [(?- Command)], Mode)
	).
'$ load_1'(end_of_file, _, consult, _) :- !.
'$ load_1'(end_of_file, _, reconsult, I) :- !,
	( '# recorded 1 *2 *3'('$ reconsult_open', X, RefId), (_, I) = X,
	  '$ erase 1'(RefId),
	  fail
	; true
	).
'$ load_1'(Clause, AbsoluteFile, consult, _) :- !,
	'$ is_legal_dynamic_clause'(Clause, Head, Body, consult),
	( '$ call_dynamic'('$ source_file'(Head, AbsoluteFile)) -> true
	; '$ functor 1 *2 *3'(Head, Symbol, Arity),
	  '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _)
	),
	'$ assert 1 *2'(z, Head, Body, _).
'$ load_1'(Clause, AbsoluteFile, reconsult, I) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, reconsult),
	( '# recorded 1 *2 *3'('$ reconsult_open', X, RefId), (Head, J) = X,
	  ( J < I ->
	      '$ erase 1'(RefId),
	      fail
	  ; !
	  )
	; '$ retractall 1'('$ source_file'(Head, _)),
	  '$ functor 1 *2 *3'(Head, Symbol, Arity),
	  '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _),
	  '$ record 1 *3'(a, '$ reconsult_open', (Head1, I), _),
	  '$ abolish'(Head1)
	),
	'$ assert 1 *2'(z, Head, Body, _).
:- mode('$ declare_dynamic'(A,B,C,D),(deref(B),deref(C)),(atom(B),atom(C)),
	true,n).
'$ declare_dynamic'(Predicate, _, Mode, _) :-
	var(Predicate), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic'((Predicate, Predicates), AbsoluteFile, Mode, I) :- !,
	'$ declare_dynamic_1'(Predicate, AbsoluteFile, Mode, I),
	'$ declare_dynamic'(Predicates, AbsoluteFile, Mode, I).
'$ declare_dynamic'(Predicate, AbsoluteFile, Mode, I) :-
	'$ declare_dynamic_1'(Predicate, AbsoluteFile, Mode, I).
:- mode('$ declare_dynamic_1'(A,B,C,D),(deref(B),deref(C)),(atom(B),atom(C)),
	true,n).
'$ declare_dynamic_1'(Predicate, _, Mode, _) :-
	var(Predicate), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic_1'(Symbol/_, _, Mode, _) :-
	var(Symbol), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic_1'(_/Arity, _, Mode, _) :-
	var(Arity), !,
	'$ handle_error'(500, [], Mode).
'$ declare_dynamic_1'(Symbol/Arity, AbsoluteFile, Mode, I) :-
	atom(Symbol),
	nonnegative(Arity), Arity =< 255, !,
	'$ functor *1 2 3'(Head, Symbol, Arity),
	'$ declare_dynamic'(Head, Symbol, Arity, AbsoluteFile, Mode, I).
'$ declare_dynamic_1'(Symbol/Arity, _, Mode, _) :-
	atom(Symbol),
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], Mode).
'$ declare_dynamic_1'(Predicate, _, Mode, _) :-
	'$ handle_error'(250, [Predicate], Mode).
:- mode('$ declare_dynamic'(A,B,C,D,E,F),(deref(B),deref(C),deref(D),deref(E)),
	(functor(A,B,C),rderef(A),atom(B),nonnegative(C),atom(D),atom(E)),true,
	n).
'$ declare_dynamic'(Head, Symbol, Arity, _, Mode, _) :-
	'$ predicate_property 1 *2'(Head, Property),
	(  Property == built_in, ForErrorMessage = 'built-in'
	;  Property == compiled, ForErrorMessage = compiled
	), !,
	'$ handle_error'(700, [Symbol/Arity, ForErrorMessage], Mode).
'$ declare_dynamic'(Head, Symbol, Arity, AbsoluteFile, consult, _) :- !,
	( '$ call_dynamic'('$ source_file'(Head, AbsoluteFile)) -> true
	; '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _)
	),
	'$ declare_dynamic_1'(Head).
'$ declare_dynamic'(Head, Symbol, Arity, AbsoluteFile, reconsult, I) :-
	( '# recorded 1 *2 *3'('$ reconsult_open', X, RefId), (Head, J) = X,
	  ( J < I ->
	      '$ erase 1'(RefId),
	      fail
	  ; !
	  )
	; '$ retractall 1'('$ source_file'(Head, _)),
	  '$ functor *1 2 3'(Head1, Symbol, Arity),
	  '$ assert 1 *2'(z, '$ source_file'(Head1, AbsoluteFile), true, _),
	  '$ record 1 *3'(a, '$ reconsult_open', (Head1, I), _),
	  '$ abolish'(Head1)
	),
	'$ declare_dynamic_1'(Head).
:- mode('$ declare_dynamic_1'(A),true,((atom(A);structure(A)),rderef(A)),true,
	n).
'$ declare_dynamic_1'(Head) :-
	atom(Head),
	'# get_atom_block'(Head, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       X),
	( X \== 0 ->
	    '# set_databases_block_arg'(0,
					X,
					1)
	; '# make_databases_block'(1, 0, 0, Databases),
	  '# set_atom_block_arg'(2,
				 AtomBlock,
				 Databases)
	).
'$ declare_dynamic_1'(Head) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  X),
	( X \== 0 ->
	    '# set_databases_block_arg'(0,
					X,
					1)
	; '# make_databases_block'(1, 0, 0, Databases),
	  '# set_functor_block_arg'(1,
				    FunctorBlock,
				    Databases)
	).
:- entry(source_file(A),deref(A),true,atom(A),n).
source_file(AbsoluteFile) :-
	var(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(AbsoluteFile)).
source_file(AbsoluteFile) :-
	atom(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(AbsoluteFile)).
source_file(AbsoluteFile) :-
	'$ handle_error'(345, [AbsoluteFile], source_file(AbsoluteFile)).
:- entry(source_file(A,B),(deref(A),deref(B)),true,
	 ((atom(A);compound(A)),atom(B)),n).
source_file(Head, AbsoluteFile) :-
	number(Head), !,
	'$ handle_error'(240, Head, source_file(Head, AbsoluteFile)).
source_file(Head, AbsoluteFile) :-
	'$ source_file 1'(Head, AbsoluteFile).
:- mode('$ source_file 1'(A,B),(deref(A),deref(B)),true,
	((atom(A);compound(A)),atom(B)),n).
'$ source_file 1'(Head, AbsoluteFile) :-
	var(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(Head, AbsoluteFile)).
'$ source_file 1'(Head, AbsoluteFile) :-
	atom(AbsoluteFile), !,
	'$ call_dynamic'('$ source_file'(Head, AbsoluteFile)).
'$ source_file 1'(Head, AbsoluteFile) :-
	'$ handle_error'(345, [AbsoluteFile], source_file(Head, AbsoluteFile)).
:- entry(op(A,B,C),(deref(A),deref(B),deref(C)),true,true,n).
op(Precedence, Type, Ops) :-
	'$ op'(Precedence, Type, Ops, op(Precedence, Type, Ops)).
:- mode('$ op'(A,B,C,D),(deref(A),deref(B),deref(C)),true,true,n).
'$ op'(Precedence, Type, Op, Goal) :-
	var(Op), !,
	'$ handle_error'(500, [], Goal).
'$ op'(Precedence, Type, [Op], Goal) :- !,
	'$ op_1'(Precedence, Type, Op, Goal).
'$ op'(Precedence, Type, [Op|Ops], Goal) :- !,
	'$ op_1'(Precedence, Type, Op, Goal),
	'$ op'(Precedence, Type, Ops, Goal).
'$ op'(Precedence, Type, Op, Goal) :-
	'$ op_1'(Precedence, Type, Op, Goal).
:- mode('$ op_1'(A,B,C,D),(deref(A),deref(B),deref(C)),true,true,n).
'$ op_1'(Precedence, _, _, Goal) :-
	var(Precedence), !,
	'$ handle_error'(500, [], Goal).
'$ op_1'(Precedence, Type, Op, Goal) :-
	nonnegative(Precedence), Precedence =< 1200, !,
	'$ op 1'(Precedence, Type, Op, Goal).
'$ op_1'(Precedence, _, _, Goal) :-
	'$ handle_error'(290, [Precedence], Goal).
:- mode('$ op 1'(A,B,C,D),(deref(A),deref(B),deref(C)),nonnegative(A),true,n).
'$ op 1'(_, Type, _, Goal) :-
	var(Type), !,
	'$ handle_error'(500, [], Goal).
'$ op 1'(Precedence, Type, Op, Goal) :-
	'$ is_legal_op_type'(Type), !,
	'$ op 1 2'(Precedence, Type, Op, Goal).
'$ op 1'(_, Type, _, Goal) :-
	'$ handle_error'(300, [Type], Goal).
:- mode('$ op 1 2'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(nonnegative(A),atom(B)),true,n).
'$ op 1 2'(_, _, Op, Goal) :-
	var(Op), !,
	'$ handle_error'(500, [], Goal).
'$ op 1 2'(Precedence, Type, Op, _) :-
	atom(Op), !,
	'$ op 1 2 3'(Precedence, Type, Op).
'$ op 1 2'(_, _, Op, Goal) :-
	'$ handle_error'(160, [Op], Goal).
:- mode('$ op 1 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonnegative(A),atom(B),atom(C)),true,n).
'$ op 1 2 3'(Precedence, Type, Op) :-
	'# get_atom_block'(Op, AtomBlock),
	'# get_atom_block_arg'(3,
			       AtomBlock,
			       X),
	( X \== 0 ->
	    ( Precedence =\= 0 ->
		'$ define_op'(Precedence, Type, X)
	    ; '$ cancel_op'(Type, X)
	    )
	; Precedence =\= 0 ->
	    '# make_ops_block'(Ops),
	    '$ define_op'(Precedence, Type, Ops),
	    '# set_atom_block_arg'(3,
				   AtomBlock,
				   Ops)
	; true
	).
:- mode('$ define_op'(A,B,C),(deref(A),deref(B)),
	(nonnegative(A),atom(B),ground(C),rderef(C)),true,n).
'$ define_op'(Precedence, fx, Ops) :-
	'# set_ops_block_args'(0,
			       Ops,
			       fx,
			       Precedence).
'$ define_op'(Precedence, fy, Ops) :-
	'# set_ops_block_args'(0,
			       Ops,
			       fy,
			       Precedence).
'$ define_op'(Precedence, xfx, Ops) :-
	'# set_ops_block_args'(2,
			       Ops,
			       xfx,
			       Precedence).
'$ define_op'(Precedence, xfy, Ops) :-
	'# set_ops_block_args'(2,
			       Ops,
			       xfy,
			       Precedence).
'$ define_op'(Precedence, yfx, Ops) :-
	'# set_ops_block_args'(2,
			       Ops,
			       yfx,
			       Precedence).
'$ define_op'(Precedence, xf, Ops) :-
	'# set_ops_block_args'(4,
			       Ops,
			       xf,
			       Precedence).
'$ define_op'(Precedence, yf, Ops) :-
	'# set_ops_block_args'(4,
			       Ops,
			       yf,
			       Precedence).
:- mode('$ cancel_op'(A,B),deref(A),(atom(A),ground(B),rderef(B)),true,n).
'$ cancel_op'(fx, Ops) :-
	'# set_ops_block_args'(0, Ops, 0, 0).
'$ cancel_op'(fy, Ops) :-
	'# set_ops_block_args'(0, Ops, 0, 0).
'$ cancel_op'(xfx, Ops) :-
	'# set_ops_block_args'(2, Ops, 0, 0).
'$ cancel_op'(xfy, Ops) :-
	'# set_ops_block_args'(2, Ops, 0, 0).
'$ cancel_op'(yfx, Ops) :-
	'# set_ops_block_args'(2, Ops, 0, 0).
'$ cancel_op'(xf, Ops) :-
	'# set_ops_block_args'(4, Ops, 0, 0).
'$ cancel_op'(yf, Ops) :-
	'# set_ops_block_args'(4, Ops, 0, 0).
:- entry(current_op(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (nonnegative(A),atom(B),atom(C)),n).
current_op(Precedence, Type, Op) :-
	var(Op), !,
	'$ current_op *3'(Precedence, Type, X), Op = X.
current_op(Precedence, Type, Op) :-
	atom(Op), !,
	'$ current_op 3'(Precedence, Type, Op).
current_op(Precedence, Type, Op) :-
	'$ handle_error'(160, [Op], current_op(Precedence, Type, Op)).
:- mode('$ current_op *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(nonnegative(A),atom(B),atom(C),deref(C)),n).
'$ current_op *3'(Precedence, Type, Op) :-
	var(Type), !,
	'$ current_op *2 *3'(Precedence, X, Op), Type = X.
'$ current_op *3'(Precedence, Type, Op) :-
	'$ is_legal_op_type'(Type), !,
	'$ current_op 2 *3'(Precedence, Type, Op).
'$ current_op *3'(Precedence, Type, _) :-
	'$ handle_error'(300, [Type], current_op(Precedence, Type, _)).
:- mode('$ current_op 3'(A,B,C),(deref(A),deref(B),deref(C)),atom(C),
	(nonnegative(A),atom(B)),n).
'$ current_op 3'(Precedence, Type, Op) :-
	var(Type), !,
	'$ current_op *2 3'(Precedence, X, Op), Type = X.
'$ current_op 3'(Precedence, Type, Op) :-
	'$ is_legal_op_type'(Type), !,
	'$ current_op 2 3'(Precedence, Type, Op).
'$ current_op 3'(Precedence, Type, Op) :-
	'$ handle_error'(300, [Type], current_op(Precedence, Type, Op)).
:- mode('$ current_op *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),true,
	(nonnegative(A),atom(B),deref(B),atom(C),deref(C)),n).
'$ current_op *2 *3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_atom *1'(Op),
	'$ current_op *1 *2 3'(X, Type, Op), Precedence = X.
'$ current_op *2 *3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_atom *1'(Op),
	'$ current_op *1 *2 3'(X, Type, Op), Precedence =:= X.
'$ current_op *2 *3'(Precedence, _, _) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, _, _)).
:- mode('$ current_op 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),atom(B),
	(nonnegative(A),atom(C),deref(C)),n).
'$ current_op 2 *3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_atom *1'(Op),
	'$ current_op *1 2 3'(X, Type, Op), Precedence = X.
'$ current_op 2 *3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_atom *1'(Op),
	'$ current_op *1 2 3'(X, Type, Op), Precedence =:= X.
'$ current_op 2 *3'(Precedence, Type, _) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, Type, _)).
:- mode('$ current_op *2 3'(A,B,C),(deref(A),uninit(B),deref(C)),atom(C),
	(nonnegative(A),atom(B),deref(B)),n).
'$ current_op *2 3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_op *1 *2 3'(X, Type, Op), Precedence = X.
'$ current_op *2 3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_op *1 *2 3'(X, Type, Op), Precedence =:= X.
'$ current_op *2 3'(Precedence, _, Op) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, _, Op)).
:- mode('$ current_op 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(atom(B),atom(C)),nonnegative(A),n).
'$ current_op 2 3'(Precedence, Type, Op) :-
	var(Precedence), !,
	'$ current_op *1 2 3'(X, Type, Op), Precedence = X.
'$ current_op 2 3'(Precedence, Type, Op) :-
	integer(Precedence), Precedence > 0, Precedence =< 1200, !,
	'$ current_op *1 2 3'(X, Type, Op), Precedence =:= X.
'$ current_op 2 3'(Precedence, Type, Op) :-
	'$ handle_error'(295, [Precedence], current_op(Precedence, Type, Op)).
:- mode('$ current_op *1 *2 3'(A,B,C),(uninit(A),uninit(B),deref(C)),atom(C),
	(nonnegative(A),deref(A),atom(B),deref(B)),n).
'$ current_op *1 *2 3'(Precedence, Type, Op) :-
	'# get_atom_block'(Op, AtomBlock),
	'# get_atom_block_arg'(3,
			       AtomBlock,
			       Ops),
	Ops \== 0,
	( '# get_ops_block_args'(0,
				 Ops,
				 X,
				 Y), Y =\= 0, Type = X, Precedence = Y
	; '# get_ops_block_args'(2,
				 Ops,
				 X,
				 Y), Y =\= 0, Type = X, Precedence = Y
	; '# get_ops_block_args'(4,
				 Ops,
				 X,
				 Y), Y =\= 0, Type = X, Precedence = Y
	).
:- mode('$ current_op *1 2 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	(atom(B),atom(C)),(nonnegative(A),deref(A)),n).
'$ current_op *1 2 3'(Precedence, Type, Op) :-
	'# get_atom_block'(Op, AtomBlock),
	'# get_atom_block_arg'(3,
			       AtomBlock,
			       Ops),
	Ops \== 0,
	'$ current_op'(Precedence, Type, Ops).
:- mode('$ current_op'(A,B,C),(uninit(A),deref(B)),
	(atom(B),ground(C),rderef(C)),(nonnegative(A),deref(A)),n).
'$ current_op'(Precedence, fx, Ops) :-
	'# get_ops_block_args'(0,
			       Ops,
			       X,
			       Y), X == fx, Precedence = Y.
'$ current_op'(Precedence, fy, Ops) :-
	'# get_ops_block_args'(0,
			       Ops,
			       X,
			       Y), X == fy, Precedence = Y.
'$ current_op'(Precedence, xfx, Ops) :-
	'# get_ops_block_args'(2,
			       Ops,
			       X,
			       Y), X == xfx, Precedence = Y.
'$ current_op'(Precedence, xfy, Ops) :-
	'# get_ops_block_args'(2,
			       Ops,
			       X,
			       Y), X == xfy, Precedence = Y.
'$ current_op'(Precedence, yfx, Ops) :-
	'# get_ops_block_args'(2,
			       Ops,
			       X,
			       Y), X == yfx, Precedence = Y.
'$ current_op'(Precedence, xf, Ops) :-
	'# get_ops_block_args'(4,
			       Ops,
			       X,
			       Y), X == xf, Precedence = Y.
'$ current_op'(Precedence, yf, Ops) :-
	'# get_ops_block_args'(4,
			       Ops,
			       X,
			       Y), X == yf, Precedence = Y.
:- mode('$ is_legal_op_type'(A),deref(A),nonvar(A),(atom(A),deref(A)),n).
'$ is_legal_op_type'(fx).
'$ is_legal_op_type'(fy).
'$ is_legal_op_type'(xfx).
'$ is_legal_op_type'(xfy).
'$ is_legal_op_type'(yfx).
'$ is_legal_op_type'(xf).
'$ is_legal_op_type'(yf).
:- entry(setof(A,B,C),(deref(A),deref(B),deref(C)),true,cons(C),n).
setof(Template, Generator, Set) :-
	is_list(Set), !,
	'$ setof *3'(Template, Generator, X), Set = X.
setof(Template, Generator, Set) :-
	'$ handle_error'(175, [Set], setof(Template, Generator, Set)).
:- entry('$ setof *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,cons(C),n).
'$ setof *3'(Template, Generator, Set) :-
	'$ bagof *3'(Template, Generator, Bag),
	'$ sort 1 *2'(Bag, Set).
:- entry(bagof(A,B,C),(deref(A),deref(B),deref(C)),true,cons(C),n).
bagof(Template, Generator, Bag) :-
	is_list(Bag), !,
	'$ bagof *3'(Template, Generator, X), Bag = X.
bagof(Template, Generator, Bag) :-
	'$ handle_error'(175, [Bag], bagof(Template, Generator, Bag)).
:- entry('$ bagof *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (cons(C),deref(C)),n).
'$ bagof *3'(Template, Generator, Bag) :-
	'$ free_vars'(Generator, Template, [], FreeVars, 0, HowMany),
	'$ bagof'(Template, Generator, Bag, FreeVars, HowMany).
:- mode('$ bagof'(A,B,C,D,E),(deref(A),deref(B),uninit(C),deref(E)),
	(list(D),rderef(D),nonnegative(E)),(cons(C),deref(C)),n).
'$ bagof'(Template, Generator, Bag, _, HowMany) :-
	HowMany =:= 0,
	'$ save_instances'(-Template, Generator),
	'$ list_instances'([], Bag),
	Bag \== [].
'$ bagof'(Template, Generator, Bag, FreeVars, HowMany) :-
	HowMany =\= 0,
	'$ make_master_key'(HowMany, FreeVars, MasterKey),
	'$ save_instances'(MasterKey-Template, Generator),
	'$ list_instances'(MasterKey, HowMany, [], List),
	'$ keysort 1 *2'(List, List1),
	'$ enumerate_bags'(List1, MasterKey, Bag).
:- entry(findall(A,B,C),(deref(A),deref(B),deref(C)),true,list(C),n).
findall(Template, Generator, List) :-
	is_list(List), !,
	'$ findall *3'(Template, Generator, X), List = X.
findall(Template, Generator, List) :-
	'$ handle_error'(175, [List], findall(Template, Generator, List)).
:- entry('$ findall *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (list(C),rderef(C)),n).
'$ findall *3'(Template, Generator, List) :-
	'$ save_instances'(-Template, Generator),
	'$ list_instances'([], List).
:- mode('$ free_vars'(A,B,C,D,E,F),(deref(A),deref(B),uninit(D),deref(E),
	uninit(F)),(list(C),rderef(C),nonnegative(E)),(list(D),rderef(D),
	nonnegative(F),deref(F)),n).
'$ free_vars'(Generator, Template, FreeVars0, FreeVars, I0, I) :-
	var(Generator), !,
	'$ free_var'(Generator, Template, FreeVars0, FreeVars, I0, I).
'$ free_vars'(Generator, Template, FreeVars0, FreeVars, I0, I) :-
	'$ process_quantifier'(Generator, Template, Generator1, Template1), !,
	'$ free_vars'(Generator1, Template1, FreeVars0, FreeVars, I0, I).
'$ free_vars'(Generator, Template, FreeVars0, FreeVars, I0, I) :-
	'$ functor 1 *2 *3'(Generator, _, Arity),
	'$ free_vars'(Arity, Generator, Template, FreeVars0, FreeVars, I0, I).
:- mode('$ free_vars'(A,B,C,D,E,F,G),(deref(A),deref(B),deref(C),uninit(E),
	deref(F),uninit(G)),(nonnegative(A),nonvar(B),list(D),rderef(D),
	nonnegative(F)),true,n).
'$ free_vars'(J, _, _, FreeVars, FreeVars, I, I) :-
	J =:= 0.
'$ free_vars'(J, Generator, Template, FreeVars0, FreeVars, I0, I) :-
	J =\= 0,
	'$ arg 1 2 *3'(J, Generator, Arg),
	'$ free_vars'(Arg, Template, FreeVars0, FreeVars1, I0, I1),
	J1 is J-1,
	'$ free_vars'(J1, Generator, Template, FreeVars1, FreeVars, I1, I).
:- mode('$ free_var'(A,B,C,D,E,F),(deref(A),deref(B),uninit(D),deref(E),
	uninit(F)),(var(A),list(C),rderef(C),nonnegative(E)),true,n).
'$ free_var'(Var, Template, FreeVars, FreeVars, I, I) :-
	'$ var_in_term'(Var, Template), !.
'$ free_var'(Var, _, FreeVars, FreeVars, I, I) :-
	'$ var_in_free_vars'(Var, FreeVars), !.
'$ free_var'(Var, _, FreeVars0, [Var|FreeVars0], I0, I) :-
	I is I0+1.
:- mode('$ var_in_term'(A,B),(deref(A),deref(B)),var(A),true,n).
'$ var_in_term'(Var, Term) :-
	var(Term), !,
	'# compare_vars'(Var, Term, X), X == = .
'$ var_in_term'(Var, Term) :-
	'$ functor 1 *2 *3'(Term, _, Arity),
	'$ var_in_term'(Arity, Var, Term).
:- mode('$ var_in_term'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonnegative(A),var(B),nonvar(C)),true,n).
'$ var_in_term'(I, _, _) :-
	I =:= 0.
'$ var_in_term'(I, Var, Term) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Term, Arg),
	( '$ var_in_term'(Var, Arg) ->
	    true
	; I1 is I-1,
	  '$ var_in_term'(I1, Var, Term)
	).
:- mode('$ var_in_free_vars'(A,B),deref(A),(var(A),list(B),rderef(B)),true,n).
'$ var_in_free_vars'(Var, [FreeVar|_]) :-
	'# compare_vars'(Var, FreeVar, X), X == =, !.
'$ var_in_free_vars'(Var, [_|FreeVars]) :-
	'$ var_in_free_vars'(Var, FreeVars).
:- mode('$ process_quantifier'(A,B,C,D),
	(deref(A),deref(B),uninit(C),uninit(D)),nonvar(A),deref(D),n).
'$ process_quantifier'(X^G,	       Template0, G,	Template0+X).
'$ process_quantifier'(findall(T,G,L), Template0, G+L,	Template0+T).
'$ process_quantifier'(bagof(T,G,B),   Template0, G+B,	Template0+T).
'$ process_quantifier'(setof(T,G,S),   Template0, G+S,	Template0+T).
'$ process_quantifier'(\+_,	       Template,  fail,	Template).
:- mode('$ make_master_key'(A,B,C),(deref(A),uninit(C)),
	(nonnegative(A),cons(B),rderef(B)),(structure(C),deref(C)),n).
'$ make_master_key'(HowMany, FreeVars, MasterKey) :-
	HowMany < 255,
	'$ functor *1 2 3'(MasterKey, '$ key', HowMany),
	'$ make_master_key_1'(0, HowMany, MasterKey, FreeVars, X), X=[].
'$ make_master_key'(HowMany, FreeVars, MasterKey) :-
	HowMany >= 255,
	'$ functor *1 2 3'(MasterKey, '$ key', 255),
	'$ make_master_key_1'(0, 254, MasterKey, FreeVars, FreeVars1),
	HowMany1 is HowMany-254,
	'$ make_master_key'(HowMany1, FreeVars1, MasterKey1),
	'# get_structure_arg'(255, MasterKey, X), MasterKey1 = X.
:- mode('$ make_master_key_1'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(E)),(nonnegative(A),nonnegative(B),structure(C),
	cons(D),rderef(D)),(list(E),rderef(E)),n).
'$ make_master_key_1'(I, IMax, _, FreeVars, FreeVars) :-
	I =:= IMax.
'$ make_master_key_1'(I, IMax, MasterKey, [FreeVar|FreeVars1], FreeVars2) :-
	I =\= IMax,
	I1 is I+1,
	'# get_structure_arg'(I1, MasterKey, X), FreeVar = X,
	'$ make_master_key_1'(I1, IMax, MasterKey, FreeVars1, FreeVars2).
:- mode('$ save_instances'(A,B),(deref(A),deref(B)),true,true,n).
'$ save_instances'(Term, Generator) :-
	'$ record 1 *3'(a, '$ instance', -, _),
	call(Generator),
	'$ record 1 *3'(a, '$ instance', Term, _),
	fail.
'$ save_instances'(_, _).
:- mode('$ list_instances'(A,B),uninit(B),(list(A),rderef(A)),
	(list(B),rderef(B)),n).
'$ list_instances'(List0, List) :-
	'# recorded 1 *2 *3'('$ instance', Term, RefId), !,
	'$ erase 1'(RefId),
	'$ list_instances'(Term, List0, List).
:- mode('$ list_instances'(A,B,C),uninit(C),(rderef(A),list(B),rderef(B)),true,
	n).
'$ list_instances'(-, List, List) :- !.
'$ list_instances'(-Template, List0, List) :-
	'$ list_instances'([Template|List0], List).
:- mode('$ list_instances'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(structure(A),nonnegative(B),list(C)),(list(D),deref(D)),n).
'$ list_instances'(MasterKey, HowMany, List0, List) :-
	'# recorded 1 *2 *3'('$ instance', Term, RefId), !,
	'$ erase 1'(RefId),
	'$ list_instances'(Term, MasterKey, HowMany, List0, List).
:- mode('$ list_instances'(A,B,C,D,E),(deref(B),deref(C),deref(D),uninit(E)),
	(rderef(A),structure(B),nonnegative(C),list(D)),true,n).
'$ list_instances'(-, _, _, List, List) :- !.
'$ list_instances'(Key-Template, MasterKey, HowMany, List0, List) :-
	'$ restore_free_variables'(0, HowMany, MasterKey, Key),
	'$ list_instances'(MasterKey, HowMany, [Key-Template|List0], List).
:- mode('$ restore_free_variables'(A,B,C,D),(deref(A),deref(B),deref(C),
	deref(D)),(nonnegative(A),nonnegative(B),structure(C),structure(D)),
	true,n).
'$ restore_free_variables'(IMax, IMax, _, _) :- !.
'$ restore_free_variables'(254, IMax, MasterKey, Key) :- !,
	IMax1 is IMax-254,
	'# get_structure_arg'(255, MasterKey, MasterKey1),
	'# get_structure_arg'(255, Key, Key1),
	'$ restore_free_variables'(0, IMax1, MasterKey1, Key1).
'$ restore_free_variables'(I, IMax, MasterKey, Key) :-
	I1 is I+1,
	'# get_structure_arg'(I1, Key, X),
	( var(X) ->
	    '# get_structure_arg'(I1, MasterKey, Y), Y = X
	; true
	),
	'$ restore_free_variables'(I1, IMax, MasterKey, Key).
:- mode('$ enumerate_bags'(A,B,C),(deref(B),uninit(C)),(list(A),structure(B)),
	true,n).
'$ enumerate_bags'([Key-Val|More], MasterKey, Bag) :-
	'$ enumerate_bags'(More, Key, Vals, Rest),
	'$ enumerate_bags'(Rest, Key, MasterKey, [Val|Vals], Bag).
:- mode('$ enumerate_bags'(A,B,C,D),(uninit(C),uninit_reg(D)),
	(list(A),structure(B)),(list(C),deref(C),list(D)),n).
'$ enumerate_bags'([Key-Val|More], Clavis, [Val|Vals], Rest) :-
	'$ compare 1'(=, Key, Clavis), !,
	'$ enumerate_bags'(More, Clavis, Vals, Rest).
'$ enumerate_bags'(Rest, _, [], Rest).
:- mode('$ enumerate_bags'(A,B,C,D,E),(deref(C),deref(D),uninit(E)),
	(list(A),structure(B),structure(C),cons(D)),true,n).
'$ enumerate_bags'([], MasterKey, MasterKey, Bag, Bag) :- !.
'$ enumerate_bags'(_,  MasterKey, MasterKey, Bag, Bag).
'$ enumerate_bags'(Rest, _, MasterKey, _, Bag) :-
	'$ enumerate_bags'(Rest, MasterKey, Bag).
:- entry(current_atom(A),deref(A),true,atom(A),n).
current_atom(Atom) :-
	var(Atom),
	'$ current_atom *1'(X), Atom = X.
current_atom(Atom) :-
	atom(Atom).
:- mode('$ current_atom *1'(A),uninit(A),true,(atom(A),deref(A)),n).
'$ current_atom *1'(Atom) :-
	'$ between'(0, 1023, I),
	'# get_name_hash_bucket'(I, Bucket),
	Bucket \== 0,
	'$ current_atom'(Bucket, Atom).
:- mode('$ current_atom'(A,B),uninit(B),(ground(A),rderef(A)),
	(atom(B),deref(B)),n).
'$ current_atom'(AtomBlock, Atom) :-
	'# get_atom_block_arg'(0,
			       AtomBlock,
			       X), Atom = X.
'$ current_atom'(AtomBlock, Atom) :-
	'# get_atom_block_arg'(4,
			       AtomBlock,
			       NextAtomBlock),
	NextAtomBlock \== 0,
	'$ current_atom'(NextAtomBlock, Atom).
:- mode('$ between'(A,B,C),(deref(A),deref(B),uninit(C)),
	(nonnegative(A),nonnegative(B)),(nonnegative(C),deref(C)),n).
'$ between'(U, U, U) :- !.
'$ between'(L, _, L).
'$ between'(L, U, I) :-
	L1 is L+1,
	'$ between'(L1, U, I).
:- entry(current_predicate(A,B),(deref(A),deref(B)),true,
	 (atom(A),(atom(B);structure(B))),n).
current_predicate(Symbol, Head) :-
	var(Symbol),
	'$ current_predicate *1'(X, Head), Symbol = X.
current_predicate(Symbol, Head) :-
	atom(Symbol),
	'$ current_predicate 1'(Symbol, Head).
:- mode('$ current_predicate *1'(A,B),(uninit(A),deref(B)),true,
	(atom(A),deref(A),(atom(B);structure(B))),n).
'$ current_predicate *1'(Symbol, Head) :-
	var(Head),
	'$ current_predicate *1 *2'(Symbol, X), Head = X.
'$ current_predicate *1'(Symbol, Head) :-
	atom(Head),
	'$ current_predicate *1 2'(Symbol, Head).
'$ current_predicate *1'(Symbol, Head) :-
	structure(Head),
	'$ current_predicate *1 2'(Symbol, Head).
:- mode('$ current_predicate 1'(A,B),(deref(A),deref(B)),atom(A),
	(atom(B);structure(B)),n).
'$ current_predicate 1'(Symbol, Head) :-
	var(Head),
	'$ current_predicate 1 *2'(Symbol, X), Head = X.
'$ current_predicate 1'(Symbol, Head) :-
	atom(Head),
	'$ current_predicate *1 2'(X, Head), Symbol = X.
'$ current_predicate 1'(Symbol, Head) :-
	structure(Head),
	'$ current_predicate *1 2'(X, Head), Symbol = X.
:- mode('$ current_predicate *1 *2'(A,B),(uninit(A),uninit(B)),true,
	(atom(A),deref(A),(atom(B);structure(B)),rderef(B)),n).
'$ current_predicate *1 *2'(Symbol, Head) :-
	'$ current_atom *1'(Symbol),
	'$ current_predicate 1 *2'(Symbol, Head).
:- mode('$ current_predicate *1 2'(A,B),(uninit(A),deref(B)),
	(atom(B);structure(B)),(atom(A),deref(A)),n).
'$ current_predicate *1 2'(_, Head) :-
	'$ is_built_in'(Head), !,
	fail.
'$ current_predicate *1 2'(Symbol, Head) :-
	atom(Head),
	'# get_atom_block'(Head, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(0,
				    Databases,
				    CodeStatus),
	CodeStatus =\= 0,
	Symbol = Head.
'$ current_predicate *1 2'(Symbol, Head) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(0,
				    Databases,
				    CodeStatus),
	CodeStatus =\= 0,
	'# get_functor_atom'(Functor, X), Symbol = X.
:- mode('$ current_predicate 1 *2'(A,B),(deref(A),uninit(B)),atom(A),
	((atom(B);structure(B)),rderef(B)),n).
'$ current_predicate 1 *2'(Symbol, Head) :-
	'# get_atom_block'(Symbol, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       Databases),
	( Databases \== 0,
	  '# get_databases_block_arg'(0,
				      Databases,
				      CodeStatus),
	  CodeStatus =\= 0,
	  ( '$ is_built_in'(Symbol) ->
	      fail
	  ; Head = Symbol
	  )
	; % Databases == 0,
	  '# get_atom_block_arg'(5,
			         AtomBlock,
			         FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ current_predicate 1 *2'(FirstFunctorBlock, Symbol, Head)
	).
:- mode('$ current_predicate 1 *2'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),atom(B)),(structure(C),deref(C)),n).
'$ current_predicate 1 *2'(FunctorBlock, Symbol, Head) :-
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	( Databases \== 0,
	  '# get_databases_block_arg'(0,
				      Databases,
				      CodeStatus),
	  CodeStatus =\= 0,
	  '# get_functor_block_arg'(0,
				    FunctorBlock,
				    Arity),
	  ( Symbol == '.', Arity =:= 2 ->
	      fail
	  ; '# make_functor'(Symbol, Arity, Functor),
	    '# make_structure'(Functor, X),
	    ( '$ is_built_in'(X) ->
	        fail
	    ; Head = X
	    )
	  )
	; % Databases == 0,
	  '# get_functor_block_arg'(2,
				    FunctorBlock,
				    NextFunctorBlock),
	  NextFunctorBlock \== 0,
	  '$ current_predicate 1 *2'(NextFunctorBlock, Symbol, Head)
	).
:- entry(predicate_property(A,B),(deref(A),deref(B)),true,
	 ((atom(A);compound(A)),atom(B)),n).
predicate_property(Head, Property) :-
	var(Head), !,
	'$ predicate_property *1'(X, Property), Head = X.
predicate_property(Head, Property) :-
	number(Head), !,
	'$ handle_error'(240, Head, predicate_property(Head, Property)).
predicate_property(Head, Property) :-
	'$ predicate_property 1'(Head, Property).
:- mode('$ predicate_property *1'(A,B),(uninit(A),deref(B)),true,
	((atom(A);compound(A)),rderef(A),atom(B)),n).
'$ predicate_property *1'(Head, Property) :-
	var(Property), !,
	'$ predicate_property *1 *2'(Head, X), Property = X.
'$ predicate_property *1'(Head, Property) :-
	'$ is_legal_predicate_property'(Property), !,
	'$ predicate_property *1 *2'(Head, X), Property = X.
'$ predicate_property *1'(_, Property) :-
	'$ handle_error'(280, [Property], predicate_property(_, Property)).
:- mode('$ predicate_property 1'(A,B),(deref(A),deref(B)),
	(atom(A);compound(A)),atom(B),n).
'$ predicate_property 1'(Head, Property) :-
	var(Property), !,
	'$ predicate_property 1 *2'(Head, X), Property = X.
'$ predicate_property 1'(Head, Property) :-
	'$ is_legal_predicate_property'(Property), !,
	'$ predicate_property 1 *2'(Head, X), Property = X.
'$ predicate_property 1'(Head, Property) :-
	'$ handle_error'(280, [Property], predicate_property(Head, Property)).
:- mode('$ predicate_property *1 *2'(A,B),(uninit(A),uninit(B)),true,
	((atom(A);compound(A)),rderef(A),atom(B),deref(B)),n).
'$ predicate_property *1 *2'(Head, Property) :-
	'$ current_atom *1'(Symbol),
	( Head = Symbol,
	  '$ predicate_property 1 *2'(Head, Property)
	; '# get_atom_block'(Symbol, AtomBlock),
	  '# get_atom_block_arg'(5,
				 AtomBlock,
				 FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ predicate_property *1 *2'(FirstFunctorBlock, Symbol, Head,
				       Property)
	).
:- mode('$ predicate_property *1 *2'(A,B,C,D),(deref(B),uninit(C),uninit(D)),
	(ground(A),rderef(A),atom(B)),((atom(C);compound(C)),rderef(C),
	atom(D),deref(D)),n).
'$ predicate_property *1 *2'(FunctorBlock, Symbol, Head, Property) :-
	'# get_functor_block_arg'(0,
				  FunctorBlock,
				  Arity),
	( Symbol == '.', Arity =:= 2 ->
	    Head = [_|_]
	; '# make_functor'(Symbol, Arity, Functor),
	  '# make_structure'(Functor, X), Head = X
	),
	'$ predicate_property 1 *2'(Head, Property).
'$ predicate_property *1 *2'(FunctorBlock, Symbol, Head, Property) :-
	'# get_functor_block_arg'(2,
				  FunctorBlock,
				  NextFunctorBlock),
	NextFunctorBlock \== 0,
	'$ predicate_property *1 *2'(NextFunctorBlock, Symbol, Head, Property).
	  
:- mode('$ predicate_property 1 *2'(A,B),(deref(A),uninit(B)),
	(atom(A);compound(A)),(atom(B),deref(B)),n).
'$ predicate_property 1 *2'(Head, built_in) :-
	'$ is_built_in'(Head).
'$ predicate_property 1 *2'(Head, Property) :-
	atom(Head),
	'# get_atom_block'(Head, AtomBlock),
	'# get_atom_block_arg'(2,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(0,
				    Databases,
				    CodeStatus),
	'$ code_status_property'(CodeStatus, Property).
'$ predicate_property 1 *2'(Head, Property) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(0,
				    Databases,
				    CodeStatus),
	'$ code_status_property'(CodeStatus, Property).
'$ predicate_property 1 *2'(Head, Property) :-
	cons(Head),
	'# make_functor'(., 2, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(1,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(0,
				    Databases,
				    CodeStatus),
	'$ code_status_property'(CodeStatus, Property).
:- mode('$ code_status_property'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(atom(B),deref(B)),n).
'$ code_status_property'(1,   (dynamic)).
'$ code_status_property'(1, interpreted).
'$ code_status_property'(2,   compiled).
'$ code_status_property'(3,     foreign).
:- mode('$ is_legal_predicate_property'(A),deref(A),nonvar(A),
	(atom(A),deref(A)),n).
'$ is_legal_predicate_property'(built_in).
'$ is_legal_predicate_property'((dynamic)).
'$ is_legal_predicate_property'(interpreted).
'$ is_legal_predicate_property'(compiled).
listing :-
	'$ current_predicate *1 *2'(_, Head),
	'$ predicate_property 1 *2'(Head, Property), Property = (dynamic),
	'$ listing_1'(Head),
	fail.
listing.
:- entry(listing(A),deref(A),true,true,n).
listing(Predicate) :-
	var(Predicate), !,
	listing.
listing([Predicate]) :- !,
	'$ listing'(Predicate).
listing([Predicate|Predicates]) :- !,
	'$ listing'(Predicate),
	listing(Predicates).
listing(Predicate) :-
	'$ listing'(Predicate).
:- mode('$ listing'(A),deref(A),true,true,n).
'$ listing'(Predicate) :-
	var(Predicate), !,
	listing.
'$ listing'(Symbol) :-
	atom(Symbol),
	'$ current_predicate 1 *2'(Symbol, Head),
	'$ findall *3'(Property, '$ predicate_property 1 *2'(Head, Property),
		       Properties),
	Properties = [(dynamic), interpreted],
	'$ listing_1'(Head),
	fail.
'$ listing'(Symbol/Arity) :-
	( var(Symbol) ->
	    '$ current_atom *1'(X), Symbol = X
	; atom(Symbol)
	),
	( var(Arity) ->
	    '$ current_predicate 1 *2'(Symbol, Head)
	; nonnegative(Arity), Arity =< 255 ->
	    '$ functor *1 2 3'(Head, Symbol, Arity)
	),
	'$ findall *3'(Property, '$ predicate_property 1 *2'(Head, Property),
		       Properties),
	Properties = [(dynamic), interpreted],
	'$ listing_1'(Head),
	fail.
'$ listing'(_).
:- mode('$ listing_1'(A),deref(A),(atom(A);structure(A)),true,n).
'$ listing_1'(Head) :-
	'$ findall *3'((Head :- Body), '# clause 1 *2 *3'(Head, Body, _),
		       Clauses),
	( Clauses \== [] ->
	    nl,
	    '$ listing_2'(Clauses)
	; true
	).
:- mode('$ listing_2'(A),true,(list(A),rderef(A)),true,n).
'$ listing_2'([]).
'$ listing_2'([Clause|Clauses]) :-
	portray_clause(Clause),
	'$ listing_2'(Clauses).
:- entry(prolog_flag(A,B,C),(deref(A),deref(B),deref(C)),true,atom(B),n).
prolog_flag(Flag, Old, New) :-
	var(Flag), !,
	'$ handle_error'(500, [], prolog_flag(Flag, Old, New)).
prolog_flag(Flag, Old, New) :-
	'$ is_legal_flag'(Flag), !,
	'$ prolog_flag 1'(Flag, Old, New).
prolog_flag(Flag, Old, New) :-
	'$ handle_error'(330, [Flag], prolog_flag(Flag, Old, New)).
:- mode('$ is_legal_flag'(A),deref(A),nonvar(A),(atom(A),deref(A)),n).
'$ is_legal_flag'(arithmetic_expansion).
'$ is_legal_flag'(character_escapes).
'$ is_legal_flag'(unknown_predicate).
'$ is_legal_flag'(unknown).
'$ is_legal_flag'(type_failure).
'$ is_legal_flag'(file_error).
'$ is_legal_flag'(fileerrors).
:- mode('$ prolog_flag 1'(A,B,C),(deref(A),deref(B),deref(C)),atom(A),atom(B),
	n).
'$ prolog_flag 1'(Flag, Old, New) :-
	var(New), !,
	( '$ compare 1'(=, New, Old) ->
	    '$ prolog_flag 1'(Flag, Old)
	; '$ handle_error'(500, [], prolog_flag(Flag, Old, New))
	).
'$ prolog_flag 1'(Flag, Old, New) :-
	'$ is_legal_flag_value'(Flag, New), !,
	'$ prolog_flag 1 3'(Flag, Old, New).
'$ prolog_flag 1'(Flag, Old, New) :-
	'$ handle_error'(335, [New, Flag], prolog_flag(Flag, Old, New)).
:- mode('$ is_legal_flag_value'(A,B),(deref(A),deref(B)),(atom(A),nonvar(B)),
	(atom(A),atom(B),deref(B)),n).
'$ is_legal_flag_value'(arithmetic_expansion, on     ).
'$ is_legal_flag_value'(arithmetic_expansion, off    ).
'$ is_legal_flag_value'(character_escapes,    off    ).
'$ is_legal_flag_value'(character_escapes,    on     ).
'$ is_legal_flag_value'(unknown_predicate,    warning).
'$ is_legal_flag_value'(unknown_predicate,    fail   ).
'$ is_legal_flag_value'(unknown,	      trace  ).
'$ is_legal_flag_value'(unknown,	      fail   ).
'$ is_legal_flag_value'(type_failure,	      warning).
'$ is_legal_flag_value'(type_failure,	      fail   ).
'$ is_legal_flag_value'(file_error,	      error  ).
'$ is_legal_flag_value'(file_error,	      fail   ).
'$ is_legal_flag_value'(fileerrors,	      on     ).
'$ is_legal_flag_value'(fileerrors,	      off    ).
:- mode('$ prolog_flag 1 3'(A,B,C),(deref(A),deref(B),deref(C)),
	(atom(A),atom(C)),atom(B),n).
'$ prolog_flag 1 3'(arithmetic_expansion, Old, New) :-
	'# recorded 1 *2 *3'('$ arithmetic_expansion', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ arithmetic_expansion', New, _)
	).
'$ prolog_flag 1 3'(arithmetic_expansion, on, on).
'$ prolog_flag 1 3'(arithmetic_expansion, on, off) :-
	'$ record 1 *3'(a, '$ arithmetic_expansion', off, _).
'$ prolog_flag 1 3'(character_escapes, Old, New) :-
	'# recorded 1 *2 *3'('$ character_escapes', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ character_escapes', New, _)
	).
'$ prolog_flag 1 3'(character_escapes, off, off).
'$ prolog_flag 1 3'(character_escapes, off, on) :-
	'$ record 1 *3'(a, '$ character_escapes', on, _).
'$ prolog_flag 1 3'(unknown_predicate, Old, New) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ unknown_predicate', New, _)
	).
'$ prolog_flag 1 3'(unknown_predicate, warning, warning).
'$ prolog_flag 1 3'(unknown_predicate, warning, fail) :-
	'$ record 1 *3'(a, '$ unknown_predicate', fail, _).
'$ prolog_flag 1 3'(unknown, Old, New) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, RefId), !,
	( V == warning -> Old = trace
	; V == fail    -> Old = fail
	),
	( New == Old -> true
	; '$ erase 1'(RefId),
	  ( New == trace ->
	      '$ record 1 *3'(a, '$ unknown_predicate', warning, _)
	  ; New == fail  ->
	      '$ record 1 *3'(a, '$ unknown_predicate', fail, _)
	  )
	).
'$ prolog_flag 1 3'(unknown, trace, trace).
'$ prolog_flag 1 3'(unknown, trace, fail) :-
	'$ record 1 *3'(a, '$ unknown_predicate', fail, _).
'$ prolog_flag 1 3'(type_failure, Old, New) :-
	'# recorded 1 *2 *3'('$ type_failure', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ type_failure', New, _)
	).
'$ prolog_flag 1 3'(type_failure, warning, warning).
'$ prolog_flag 1 3'(type_failure, warning, fail) :-
	'$ record 1 *3'(a, '$ type_failure', fail, _).
'$ prolog_flag 1 3'(file_error, Old, New) :-
	'# recorded 1 *2 *3'('$ file_error', V, RefId), !, Old = V,
	( New == Old -> true
	; '$ erase 1'(RefId),
	  '$ record 1 *3'(a, '$ file_error', New, _)
	).
'$ prolog_flag 1 3'(file_error, error, error).
'$ prolog_flag 1 3'(file_error, error, fail) :-
	'$ record 1 *3'(a, '$ file_error', fail, _).
'$ prolog_flag 1 3'(fileerrors, Old, New) :-
	'# recorded 1 *2 *3'('$ file_error', V, RefId), !,
	( V == error -> Old = on
	; V == fail  -> Old = off
	),
	( New == Old -> true
	; '$ erase 1'(RefId),
	  ( New == on  ->
	      '$ record 1 *3'(a, '$ file_error', error, _)
	  ; New == off ->
	      '$ record 1 *3'(a, '$ file_error', fail, _)
	  )
	).
'$ prolog_flag 1 3'(fileerrors, on, on).
'$ prolog_flag 1 3'(fileerrors, on, off) :-
	'$ record 1 *3'(a, '$ file_error', fail, _).
:- entry(prolog_flag(A,B),(deref(A),deref(B)),true,atom(B),n).
prolog_flag(Flag, Value) :-
	var(Flag), !,
	'$ enumerate_flags'(Flag),
	'$ prolog_flag 1'(Flag, Value).
prolog_flag(Flag, Value) :-
	'$ is_legal_flag'(Flag), !,
	'$ prolog_flag 1'(Flag, Value).
prolog_flag(Flag, Value) :-
	'$ handle_error'(330, [Flag], prolog_flag(Flag, Value)).
:- mode('$ enumerate_flags'(A),deref(A),var(A),atom(A),n).
'$ enumerate_flags'(arithmetic_expansion).
'$ enumerate_flags'(character_escapes).
'$ enumerate_flags'(unknown_predicate).
'$ enumerate_flags'(type_failure).
'$ enumerate_flags'(file_error).
:- mode('$ prolog_flag 1'(A,B),(deref(A),deref(B)),atom(A),atom(B),n).
'$ prolog_flag 1'(arithmetic_expansion, Value) :-
	'# recorded 1 *2 *3'('$ arithmetic_expansion', V, _), !, Value = V.
'$ prolog_flag 1'(arithmetic_expansion, on).
'$ prolog_flag 1'(character_escapes, Value) :-
	'# recorded 1 *2 *3'('$ character_escapes', V, _), !, Value = V.
'$ prolog_flag 1'(character_escapes, off).
'$ prolog_flag 1'(unknown_predicate, Value) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, _), !, Value = V.
'$ prolog_flag 1'(unknown_predicate, warning).
'$ prolog_flag 1'(unknown, Value) :-
	'# recorded 1 *2 *3'('$ unknown_predicate', V, _), !,
	( V == warning -> Value = trace
	; V == fail    -> Value = fail
	).
'$ prolog_flag 1'(unknown, trace).
'$ prolog_flag 1'(type_failure, Value) :-
	'# recorded 1 *2 *3'('$ type_failure', V, _), !, Value = V.
'$ prolog_flag 1'(type_failure, warning).
'$ prolog_flag 1'(file_error, Value) :-
	'# recorded 1 *2 *3'('$ file_error', V, _), !, Value = V.
'$ prolog_flag 1'(file_error, error).
'$ prolog_flag 1'(fileerrors, Value) :-
	'# recorded 1 *2 *3'('$ file_error', V, _), !,
	( V == error -> Value = on
	; V == fail  -> Value = off
	).
'$ prolog_flag 1'(fileerrors, on).
:- entry(unknown(A,B),(deref(A),deref(B)),true,atom(A),n).
unknown(Old, New) :-
	var(New), !,
	( '$ compare 1'(=, New, Old) ->
	    '$ prolog_flag 1'(unknown, Old)
	; '$ handle_error'(500, [], unknown(Old, New))
	).
unknown(Old, trace) :- !,
	'$ prolog_flag 1 3'(unknown, Old, trace),
	display('[unknown predicates will fail with a warning message]'), nl.
unknown(Old, fail) :- !,
	'$ prolog_flag 1 3'(unknown, Old, fail),
	display('[unknown predicates will simply fail]'), nl.
unknown(Old, New) :-
	'$ handle_error'(335, [New, unknown], unknown(Old, New)).
fileerrors :-
	'$ prolog_flag 1 3'(fileerrors, _, on).
nofileerrors :-
	'$ prolog_flag 1 3'(fileerrors, _, off).
:- entry(open(A,B,C),(deref(A),deref(B),deref(C)),true,ground(C),n).
open(FileName, Mode, Stream) :-
	'$ open'(FileName, Mode, Stream, open(FileName, Mode, Stream)).
:- mode('$ open'(A,B,C,D),(deref(A),deref(B),deref(C)),true,ground(C),n).
'$ open'(FileName, Mode, Stream, Goal) :-
	'$ absolute_file_name *2'(FileName, AbsoluteFileName, Goal),
	'$ open 1'(AbsoluteFileName, Mode, Stream, Goal).
:- mode('$ open 1'(A,B,C,D),(deref(A),deref(B),deref(C)),atom(A),ground(C),n).
'$ open 1'(_, Mode, _, Goal) :-
	var(Mode), !,
	'$ handle_error'(500, [], Goal).
'$ open 1'(AbsoluteFileName, Mode, Stream, Goal) :-
	'$ is_legal_mode'(Mode), !,
	'$ open 1 2'(AbsoluteFileName, Mode, Stream, Goal).
'$ open 1'(_, Mode, _, Goal) :-
	'$ handle_error'(380, [Mode], Goal).
:- mode('$ open 1 2'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(atom(A),(B==read;B==write;B==append)),ground(C),n).
'$ open 1 2'(AbsoluteFileName, Mode, Stream, Goal) :-
	( var(Stream) ->
	    '$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal),
	    ( Stream = X -> true
	    ; '$ close'(X, _)
	    )
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal), Stream = X
	    ; nonnegative(StreamId) ->
		'$ open 1 2 *3'(AbsoluteFileName, Mode, X, Goal),
		( Stream = X -> true
		; '$ close'(X, _)
		)
	    ; '$ handle_error'(360, Stream, Goal)
	    )
	; '$ handle_error'(360, [Stream], Goal)
	).
:- mode('$ open 1 2 *3'(A,B,C,D),(deref(A),deref(B),uninit(C)),
	(atom(A),(B==read;B==write;B==append)),(ground(C),rderef(C)),n).
'$ open 1 2 *3'(user, read,   user_input,  _) :- !.
'$ open 1 2 *3'(user, write,  user_output, _) :- !.
'$ open 1 2 *3'(user, append, user_output, _) :- !.
'$ open 1 2 *3'(AbsoluteFileName, Mode, '$ stream'(StreamId), _) :-
	'$ call_foreign'('! open_stream'(AbsoluteFileName, Mode, File)),
	File \== 0, !,
	'# get_clock, increment_clock'(X), StreamId = X,
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, AbsoluteFileName, Mode, StreamId,
			      StateBlock, 0, List, StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      5,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).
'$ open 1 2 *3'(AbsoluteFileName, read, _, Goal) :-
	'$ call_foreign'('! is_present'(AbsoluteFileName, no)), !,
	'$ handle_error'(610, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, read, _, Goal) :-
	'$ call_foreign'('! is_readable'(AbsoluteFileName, no)), !,
	'$ handle_error'(620, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, write, _, Goal) :-
	'$ call_foreign'('! is_writable'(AbsoluteFileName, no)), !,
	'$ handle_error'(630, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, append, _, Goal) :-
	'$ call_foreign'('! is_writable'(AbsoluteFileName, no)), !,
	'$ handle_error'(630, AbsoluteFileName, Goal).
'$ open 1 2 *3'(AbsoluteFileName, _, _, Goal) :-
	'$ handle_error'(600, AbsoluteFileName, Goal).
:- mode('$ open_standard_stream'(A),deref(A),
	(A==user_input;A==user_output;A==user_error),true,n).
'$ open_standard_stream'(user_input) :-
	'$ call_foreign'('! input_stream'(File)),
	'$ stream_id'(user_input, StreamId),
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, user, read, StreamId, StateBlock, 0, List,
			      StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      5,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).
'$ open_standard_stream'(user_output) :-
	'$ call_foreign'('! output_stream'(File)),
	'$ stream_id'(user_output, StreamId),
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, user, write, StreamId, StateBlock, 0, List,
			      StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      5,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).
'$ open_standard_stream'(user_error) :-
	'$ call_foreign'('! error_stream'(File)),
	'$ stream_id'(user_error, StreamId),
	'$ get_state_block'(File, StateBlock),
	'# get_stream_list'(List),
	'# make_stream_block'(File, user, write, StreamId, StateBlock, 0, List,
			      StreamBlock),
	( List \== 0 ->
	    '# set_stream_block_arg'(
	      5,
	      List,
	      StreamBlock)
	; true
	),
	'# set_stream_list'(StreamBlock).
:- mode('$ get_state_block'(A,B),uninit(B),(ground(A),rderef(A)),
	(ground(B),rderef(B)),n).
'$ get_state_block'(File, StateBlock) :-
	'$ call_foreign'('! terminal'(File, Terminal)), Terminal =\= 0, !,
	'# get_terminal_list'(List),
	'$ get_state_block'(List, 0, Terminal, StateBlock).
'$ get_state_block'(_, StateBlock) :-
	'# make_state_block'(0, 0, 0, 1, 0, X), StateBlock = X.
:- mode('$ get_state_block'(A,B,C,D),(deref(C),uninit(D)),
	(ground(A),rderef(A),ground(B),rderef(B),integer(C)),true,n).
'$ get_state_block'(TerminalBlock, PrecedingTerminalBlock, Terminal,
		    StateBlock) :-
	TerminalBlock == 0, !,
	'# make_state_block'(1, 0, 0, 1, 0, X), StateBlock = X,
	'# make_terminal_block'(Terminal, StateBlock, PrecedingTerminalBlock,
				NewTerminalBlock),
	'# set_state_block_arg'(1,
				StateBlock,
				NewTerminalBlock),
	( PrecedingTerminalBlock \== 0 ->
	    '# set_terminal_block_arg'(
	      3,
	      PrecedingTerminalBlock,
	      NewTerminalBlock)
	; '# set_terminal_list'(NewTerminalBlock)
	).
'$ get_state_block'(TerminalBlock, _, Terminal, StateBlock) :-
	'# get_terminal_block_arg'(0,
				   TerminalBlock,
				   Terminal1),
	( Terminal =:= Terminal1 ->
	    '# get_terminal_block_arg'(1,
				       TerminalBlock,
				       X), StateBlock = X,
	    '# get_state_block_arg'(0,
				    StateBlock,
				    ReferenceCount),
	    ReferenceCount1 is ReferenceCount+1,
	    '# set_state_block_arg'(0,
				    StateBlock,
				    ReferenceCount1)
	; % Terminal =\= Terminal1 ->
	    '# get_terminal_block_arg'(
	      3,
	      TerminalBlock,
	      NextTerminalBlock),
	    '$ get_state_block'(NextTerminalBlock, TerminalBlock, Terminal,
				StateBlock)
	).
:- entry(open_null_stream(A),deref(A),true,ground(A),n).
open_null_stream(Stream) :-
	'$ call_foreign'('! null_device_name'(NullDeviceName)),
	'$ open 1 2'(NullDeviceName, append, Stream, open_null_stream(Stream)).
:- entry(set_input(A),deref(A),true,true,n).
set_input(Stream) :-
	'$ set_input'(Stream, set_input(Stream)).
:- mode('$ set_input'(A,B),deref(A),true,true,n).
'$ set_input'(Stream, Goal) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_input_stream'(Stream) ->
		    '$ set_input 1'(Stream)
		; '$ handle_error'(660, Stream, Goal)
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_input_stream'(Stream) ->
			    '$ set_input 1'(Stream)
			; '$ handle_error'(660, Stream, Goal)
			)
		    ; '$ handle_error'(360, Stream, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(360, [Stream], Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).
:- mode('$ set_input 1'(A),deref(A),ground(A),true,n).
'$ set_input 1'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# set_current_input_stream'(StreamBlock).
:- entry(set_output(A),deref(A),true,true,n).
set_output(Stream) :-
	'$ set_output'(Stream, set_output(Stream)).
:- mode('$ set_output'(A,B),deref(A),true,true,n).
'$ set_output'(Stream, Goal) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_output_stream'(Stream) ->
		    '$ set_output 1'(Stream)
		; '$ handle_error'(670, Stream, Goal)
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_output_stream'(Stream) ->
			    '$ set_output 1'(Stream)
			; '$ handle_error'(670, Stream, Goal)
			)
		    ; '$ handle_error'(360, Stream, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(360, [Stream], Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).
:- mode('$ set_output 1'(A),deref(A),ground(A),true,n).
'$ set_output 1'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# set_current_output_stream'(StreamBlock).
:- entry(current_input(A),deref(A),true,ground(A),n).
current_input(Stream) :-
	( var(Stream) ->
	    '$ current_input *1'(X), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ current_input *1'(X), Stream = X
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ current_input *1'(X), Stream = X
	    ; nonnegative(StreamId) ->
		'$ current_input *1'(X), Stream = X
	    ; '$ handle_error'(360, Stream, Goal)
	    )
	; '$ handle_error'(360, [Stream], Goal)
	).
:- mode('$ current_input *1'(A),uninit(A),true,ground(A),n).
'$ current_input *1'(Stream) :-
	'# get_current_input_stream'(StreamBlock),
	'# get_stream_block_arg'(3,
				 StreamBlock,
				 StreamId),
	'$ id_stream'(StreamId, Stream).
:- entry(current_output(A),deref(A),true,ground(A),n).
current_output(Stream) :-
	( var(Stream) ->
	    '$ current_output *1'(X), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ current_output *1'(X), Stream = X
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ current_output *1'(X), Stream = X
	    ; nonnegative(StreamId) ->
		'$ current_output *1'(X), Stream = X
	    ; '$ handle_error'(360, Stream, Goal)
	    )
	; '$ handle_error'(360, [Stream], Goal)
	).
:- mode('$ current_output *1'(A),uninit(A),true,ground(A),n).
'$ current_output *1'(Stream) :-
	'# get_current_output_stream'(StreamBlock),
	'# get_stream_block_arg'(3,
				 StreamBlock,
				 StreamId),
	'$ id_stream'(StreamId, Stream).
:- entry(flush_output(A),deref(A),true,true,n).
flush_output(Stream) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_output_stream'(Stream) ->
		    '$ flush_output 1'(Stream)
		; '$ handle_error'(670, Stream, flush_output(Stream))
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_output_stream'(Stream) ->
			    '$ flush_output 1'(Stream)
			; '$ handle_error'(670, Stream, flush_output(Stream))
			)
		    ; '$ handle_error'(360, Stream, flush_output(Stream))
		    )
		; '$ handle_error'(500, [], flush_output(Stream))
		)
	    ; '$ handle_error'(360, [Stream], flush_output(Stream))
	    )
	; '$ handle_error'(500, [], flush_output(Stream))
	).
:- mode('$ flush_output 1'(A),deref(A),ground(A),true,n).
'$ flush_output 1'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(0,
				 StreamBlock,
				 File),
	'$ call_foreign'('! flush_stream'(File)).
ttyflush :-
	'$ flush_output 1'(user_output).
:- entry(close(A),deref(A),true,true,n).
close(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ handle_error'(500, [], close(FileNameOrStream)).
close(Stream) :-
	'$ is_standard_stream'(Stream), !,
	'$ close_stream 1'(Stream).
close(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( nonvar(StreamId) ->
	    ( nonnegative(StreamId) ->
		( '$ is_current_stream'(Stream) ->
		    '$ close_stream 1'(Stream)
		; true
		)
	    ; '$ handle_error'(360, Stream, close(Stream))
	    )
	; '$ handle_error'(500, [], close(Stream))
	).
close(FileName) :-
	atom(FileName), !,
	'$ close_file_name 1'(FileName).
close(FileName) :-
	FileName = library(LibraryName), !,
	( nonvar(LibraryName) ->
	    ( atom(LibraryName) ->
		'$ close_file_name 1'(FileName)
	    ; '$ handle_error'(340, FileName, close(FileName))
	    )
	; '$ handle_error'(500, [], close(FileName))
	).
close(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], close(FileNameOrStream)).
:- mode('$ close_stream 1'(A),deref(A),ground(A),true,n).
'$ close_stream 1'(Stream) :-
	'$ close'(Stream, Flag),
	( Flag == yes ->
	    ( '# recorded 1 *2 *3'('$ seeing', X1, RefId1),
	      (_, Stream) = X1 ->
		'$ erase 1'(RefId1)
	    ; true
	    ),
	    ( '# recorded 1 *2 *3'('$ telling', X2, RefId2),
	      (_, Stream) = X2 ->
		'$ erase 1'(RefId2)
	    ; true
	    )
	; true
	).
:- mode('$ close_file_name 1'(A),deref(A),ground(A),true,n).
'$ close_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ seeing', X1, RefId1),
	(FileName, Stream1) = X1, !,
	'$ close'(Stream1, Flag1),
	( Flag1 == yes ->
	    '$ erase 1'(RefId1)
	; true
	),
	( '# recorded 1 *2 *3'('$ telling', X2, RefId2),
	  (FileName, Stream2) = X2 ->
	    '$ close'(Stream2, Flag2),
	    ( Flag2 == yes ->
		'$ erase 1'(RefId2)
	    ; true
	    )
	; true
	).
'$ close_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ telling', X1, RefId1),
	(FileName, Stream1) = X1, !,
	'$ close'(Stream1, Flag1),
	( Flag1 == yes ->
	    '$ erase 1'(RefId1)
	; true
	),
	( '# recorded 1 *2 *3'('$ seeing', X2, RefId2),
	  (FileName, Stream2) = X2 ->
	    '$ close'(Stream2, Flag2),
	    ( Flag2 == yes ->
		'$ erase 1'(RefId2)
	    ; true
	    )
	; true
	).
'$ close_file_name 1'(FileName) :-
	'$ handle_error'(390, FileName, close(FileName)).
:- mode('$ close'(A,B),(deref(A),uninit(B)),ground(A),
	((B==yes;B==no),deref(B)),n).
'$ close'(user_input,  no) :- !.
'$ close'(user_output, no) :- !.
'$ close'(user_error,  no) :- !.
'$ close'(Stream, yes) :-
	'$ find_stream_block'(Stream, StreamBlock), !,
	'# get_stream_block_arg'(2,
				 StreamBlock,
				 Mode),
	( Mode == read ->
	    '# get_current_input_stream'(X),
	    ( '# compare_addresses'(X, StreamBlock, Y), Y == = ->
		'$ find_stream_block'(user_input, UserInputBlock),
		'# set_current_input_stream'(UserInputBlock)
	    ; true
	    )
	; % ( Mode == write ; Mode == append ) ->
	    '# get_current_output_stream'(X),
	    ( '# compare_addresses'(X, StreamBlock, Y), Y == = ->
		'$ find_stream_block'(user_output, UserOutputBlock),
		'# set_current_output_stream'(UserOutputBlock)
	    ; true
	    )
	),
	'# get_stream_block_arg'(0,
				 StreamBlock,
				 File),
	'$ call_foreign'('! close_stream'(File)),
	'$ delete_stream'(StreamBlock).
'$ close'(_, no).
:- mode('$ delete_stream'(A),true,(ground(A),rderef(A)),true,n).
'$ delete_stream'(StreamBlock) :-
	'# get_stream_block_arg'(5,
				 StreamBlock,
				 PrecedingStreamBlock),
	'# get_stream_block_arg'(6,
				 StreamBlock,
				 NextStreamBlock),
	( PrecedingStreamBlock \== 0 ->
	  '# set_stream_block_arg'(6,
				   PrecedingStreamBlock,
				   NextStreamBlock)
	; '# set_stream_list'(NextStreamBlock)
	),
	( NextStreamBlock \== 0 ->
	  '# set_stream_block_arg'(5,
				   NextStreamBlock,
				   PrecedingStreamBlock)
	; true
	),
	'# get_stream_block_arg'(4,
				 StreamBlock,
				 StateBlock),
	'# free_stream_block'(StreamBlock),
	'# get_state_block_arg'(0,
				StateBlock,
				ReferenceCount),
	( ReferenceCount =:= 0 ->
	    '# free_state_block'(StateBlock)
	; ReferenceCount =:= 1 ->
	    '# get_state_block_arg'(1,
				    StateBlock,
				    TerminalBlock),
	    '# free_state_block'(StateBlock),
	    '# get_terminal_block_arg'(
	      2,
	      TerminalBlock,
	      PrecedingTerminalBlock),
	    '# get_terminal_block_arg'(
	      3,
	      TerminalBlock,
	      NextTerminalBlock),
	    ( PrecedingTerminalBlock \== 0 ->
		'# set_terminal_block_arg'(
		  3,
		  PrecedingTerminalBlock,
		  NextTerminalBlock)
	    ; '# set_terminal_list'(NextTerminalBlock)
	    ),
	    ( NextTerminalBlock \== 0 ->
		'# set_terminal_block_arg'(
		  2,
		  NextTerminalBlock,
		  PrecedingTerminalBlock)
	    ; true
	    ),
	    '# free_terminal_block'(TerminalBlock)
	; % ReferenceCount > 1 ->
	    ReferenceCount1 is ReferenceCount-1,
	    '# set_state_block_arg'(0,
				    StateBlock,
				    ReferenceCount1)
	).
:- entry(current_stream(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (atom(A),(B==read;B==write;B==append),ground(C)),n).
current_stream(AbsoluteFileName, Mode, Stream) :-
	( var(Stream) ->
	    '$ current_stream *3'(AbsoluteFileName, Mode, X), Stream = X
	; '$ is_standard_stream'(Stream) ->
	    '$ current_stream 3'(AbsoluteFileName, Mode, Stream)
	; Stream = '$ stream'(StreamId) ->
	    ( var(StreamId) ->
		'$ current_stream *3'(AbsoluteFileName, Mode, X), Stream = X
	    ; nonnegative(StreamId) ->
		'$ current_stream 3'(AbsoluteFileName, Mode, Stream)
	    ; '$ handle_error'(360, Stream,
			       current_stream(AbsoluteFileName, Mode, Stream))
	    )
	; '$ handle_error'(360, [Stream],
			   current_stream(AbsoluteFileName, Mode, Stream))
	).
:- mode('$ current_stream *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	(atom(A),(B==read;B==write;B==append),ground(C),rderef(C)),n).
'$ current_stream *3'(AbsoluteFileName, Mode, Stream) :-
	var(Mode), !,
	'$ current_stream *2 *3'(AbsoluteFileName, X, Stream), Mode = X.
'$ current_stream *3'(AbsoluteFileName, Mode, Stream) :-
	'$ is_legal_mode'(Mode), !,
	'$ current_stream *2 *3'(AbsoluteFileName, X, Stream), Mode == X.
'$ current_stream *3'(AbsoluteFileName, Mode, _) :-
	'$ handle_error'(380, [Mode],
			 current_stream(AbsoluteFileName, Mode, _)).
:- mode('$ current_stream 3'(A,B,C),(deref(A),deref(B),deref(C)),ground(C),
	(atom(A),(B==read;B==write;B==append)),n).
'$ current_stream 3'(AbsoluteFileName, Mode, Stream) :-
	var(Mode), !,
	'$ current_stream *2 3'(AbsoluteFileName, X, Stream), Mode = X.
'$ current_stream 3'(AbsoluteFileName, Mode, Stream) :-
	'$ is_legal_mode'(Mode), !,
	'$ current_stream *2 3'(AbsoluteFileName, X, Stream), Mode == X.
'$ current_stream 3'(AbsoluteFileName, Mode, Stream) :-
	'$ handle_error'(380, [Mode],
			 current_stream(AbsoluteFileName, Mode, Stream)).
:- mode('$ current_stream *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),true,
	(atom(A),(B==read;B==write;B==append),deref(B),ground(C),rderef(C)),n).
'$ current_stream *2 *3'(AbsoluteFileName, Mode, Stream) :-
	var(AbsoluteFileName), !,
	'$ current_stream *1 *2 *3'(X, Mode, Stream), AbsoluteFileName = X.
'$ current_stream *2 *3'(AbsoluteFileName, Mode, Stream) :-
	atom(AbsoluteFileName), !,
	'$ current_stream *1 *2 *3'(X, Mode, Stream), AbsoluteFileName == X.
'$ current_stream *2 *3'(AbsoluteFileName, _, _) :-
	'$ handle_error'(345, [AbsoluteFileName],
			 current_stream(AbsoluteFileName, _, _)).
:- mode('$ current_stream *2 3'(A,B,C),(deref(A),uninit(B),deref(C)),ground(C),
	(atom(A),(B==read;B==write;B==append),deref(B)),n).
'$ current_stream *2 3'(AbsoluteFileName, Mode, Stream) :-
	var(AbsoluteFileName), !,
	'$ current_stream *1 *2 3'(X, Mode, Stream), AbsoluteFileName = X.
'$ current_stream *2 3'(AbsoluteFileName, Mode, Stream) :-
	atom(AbsoluteFileName), !,
	'$ current_stream *1 *2 3'(X, Mode, Stream), AbsoluteFileName == X.
'$ current_stream *2 3'(AbsoluteFileName, _, Stream) :-
	'$ handle_error'(345, [AbsoluteFileName],
			 current_stream(AbsoluteFileName, _, Stream)).
:- mode('$ current_stream *1 *2 *3'(A,B,C),(uninit(A),uninit(B),uninit(C)),
	true,(atom(A),deref(A),(B==read;B==write;B==append),deref(B),
	ground(C),rderef(C)),n).
'$ current_stream *1 *2 *3'(AbsoluteFileName, Mode, Stream) :-
	'$ current_stream'(StreamBlock),
	'# get_stream_block_arg'(1,
				 StreamBlock,
				 X), AbsoluteFileName = X,
	'# get_stream_block_arg'(2,
				 StreamBlock,
				 Y), Mode = Y,
	'# get_stream_block_arg'(3,
				 StreamBlock,
				 StreamId),
	'$ id_stream'(StreamId, Stream).
:- mode('$ current_stream *1 *2 3'(A,B,C),(uninit(A),uninit(B),deref(C)),
	ground(C),(atom(A),deref(A),(B==read;B==write;B==append),deref(B)),n).
'$ current_stream *1 *2 3'(AbsoluteFileName, Mode, Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(1,
				 StreamBlock,
				 X), AbsoluteFileName = X,
	'# get_stream_block_arg'(2,
				 StreamBlock,
				 Y), Mode = Y.
:- mode('$ current_stream'(A),uninit(A),true,(ground(A),rderef(A)),n).
'$ current_stream'(StreamBlock) :-
	'# get_stream_list'(List),
	List \== 0,
	'$ current_stream'(List, StreamBlock).
:- mode('$ current_stream'(A,B),uninit(B),(ground(A),rderef(A)),true,n).
'$ current_stream'(CurrentStreamBlock, StreamBlock) :-
	StreamBlock = CurrentStreamBlock.
'$ current_stream'(CurrentStreamBlock, StreamBlock) :-
	'# get_stream_block_arg'(6,
				 CurrentStreamBlock,
				 NextStreamBlock),
	NextStreamBlock \== 0,
	'$ current_stream'(NextStreamBlock, StreamBlock).
:- entry(character_count(A,B),(deref(A),deref(B)),true,nonnegative(B),n).
character_count(Stream, CharacterCount) :-
	'$ stream_property'(Stream, character_count, CharacterCount,
			    character_count(Stream, CharacterCount)).
:- entry(line_count(A,B),(deref(A),deref(B)),true,nonnegative(B),n).
line_count(Stream, LineCount) :-
	'$ stream_property'(Stream, line_count, LineCount,
			    line_count(Stream, LineCount)).
:- entry(line_position(A,B),(deref(A),deref(B)),true,nonnegative(B),n).
line_position(Stream, LinePosition) :-
	'$ stream_property'(Stream, line_position, LinePosition,
			    line_position(Stream, LinePosition)).
:- mode('$ stream_property'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(B==character_count;B==line_count;B==line_position),true,n).
'$ stream_property'(Stream, Property, Value, Goal) :-
	( nonvar(Stream) ->
	    ( '$ is_standard_stream'(Stream) ->
		( '$ is_current_stream'(Stream) ->
		    '$ stream_property 1'(Stream, Property, Value, Goal)
		; '$ handle_error'(650, Stream, Goal)
		)
	    ; Stream = '$ stream'(StreamId) ->
		( nonvar(StreamId) ->
		    ( nonnegative(StreamId) ->
			( '$ is_current_stream'(Stream) ->
			  '$ stream_property 1'(Stream, Property, Value, Goal)
			; '$ handle_error'(650, Stream, Goal)
			)
		    ; '$ handle_error'(360, Stream, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(360, [Stream], Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).
:- mode('$ stream_property 1'(A,B,C,D),(deref(A),deref(B),deref(C)),
	(ground(A),(B==character_count;B==line_count;B==line_position)),true,
	n).
'$ stream_property 1'(Stream, Property, Value, _) :-
	var(Value), !,
	'$ stream_property 1 *2'(Stream, Property, X), Value = X.
'$ stream_property 1'(Stream, Property, Value, _) :-
	nonnegative(Value), !,
	'$ stream_property 1 *2'(Stream, Property, X), Value =:= X.
'$ stream_property 1'(_, _, Value, Goal) :-
	'$ handle_error'(110, [Value], Goal).
:- mode('$ stream_property 1 *2'(A,B,C),(deref(A),deref(B),uninit(C)),
	(ground(A),(B==character_count;B==line_count;B==line_position)),true,
	n).
'$ stream_property 1 *2'(Stream, Property, Value) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(4,
				 StreamBlock,
				 StateBlock),
	( Property == character_count ->
	    '# get_state_block_arg'(2,
				    StateBlock,
				    X), Value = X
	; Property == line_count ->
	    '# get_state_block_arg'(3,
				    StateBlock,
				    X), Value = X
	; % Property == line_position ->
	    '# get_state_block_arg'(4,
				    StateBlock,
				    X), Value = X
	).
:- mode('$ at_end_of_file'(A),deref(A),ground(A),true,n).
'$ at_end_of_file'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(0,
				 StreamBlock,
				 File),
	'# get_stream_block_arg'(4,
				 StreamBlock,
				 StateBlock),
	'# get_state_block_arg'(0,
				StateBlock,
				ReferenceCount),
	( ReferenceCount =:= 0 ->
	    '$ call_foreign'('! at_end_of_file'(File, yes))
	; % ReferenceCount > 0 ->
	    '$ call_foreign'('! clear_end_of_file'(File)),
	    fail
	).
:- mode('$ is_terminal'(A,B),(deref(A),uninit(B)),ground(A),true,n).
'$ is_terminal'(Stream, LinePosition) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(4,
				 StreamBlock,
				 StateBlock),
	'# get_state_block_arg'(0,
				StateBlock,
				ReferenceCount),
	ReferenceCount > 0,
	'# get_state_block_arg'(4,
				StateBlock,
				X), LinePosition = X.
:- entry(see(A),deref(A),true,true,n).
see(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ handle_error'(500, [], see(FileNameOrStream)).
see(Stream) :-
	'$ is_standard_stream'(Stream), !,
	( '$ is_current_input_stream'(Stream) ->
	    '$ set_input 1'(Stream)
	; '$ handle_error'(660, Stream, see(Stream))
	).
see(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( nonvar(StreamId) ->
	    ( nonnegative(StreamId) ->
		( '$ is_current_input_stream'(Stream) ->
		    '$ set_input 1'(Stream)
		; '$ handle_error'(660, Stream, see(Stream))
		)
	    ; '$ handle_error'(360, Stream, see(Stream))
	    )
	; '$ handle_error'(500, [], see(Stream))
	).
see(FileName) :-
	atom(FileName), !,
	'$ see_file_name 1'(FileName).
see(FileName) :-
	FileName = library(LibraryName), !,
	( nonvar(LibraryName) ->
	    ( atom(LibraryName) ->
		'$ see_library_file_name 1'(FileName)
	    ; '$ handle_error'(340, FileName, see(FileName))
	    )
	; '$ handle_error'(500, [], see(FileName))
	).
see(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], see(FileNameOrStream)).
:- mode('$ see_file_name 1'(A),deref(A),atom(A),true,n).
'$ see_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ seeing', X, _), (FileName, Stream) = X, !,
	'$ set_input 1'(Stream).
'$ see_file_name 1'(FileName) :-
	Goal = see(FileName),
	'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal),
	'$ open 1 2 *3'(AbsoluteFileName, read, Stream, Goal),
	'$ record 1 *3'(a, '$ seeing', (FileName, Stream), _),
	'$ set_input 1'(Stream).
:- mode('$ see_library_file_name 1'(A),deref(A),(A=library(A1),atom(A1)),true,
	n).
'$ see_library_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ seeing', X, _), (FileName, Stream) = X, !,
	'$ set_input 1'(Stream).
'$ see_library_file_name 1'(FileName) :-
	Goal = see(FileName),
	'$ arg 1 2 *3'(1, FileName, LibraryName),
	'$ absolute_library_file_name 1 *2'(LibraryName, AbsoluteFileName,
					    Goal),
	'$ open 1 2 *3'(AbsoluteFileName, read, Stream, Goal),
	'$ record 1 *3'(a, '$ seeing', (FileName, Stream), _),
	'$ set_input 1'(Stream).
'$ see_user' :-
	'$ open_standard_stream'(user_input),
	'$ record 1 *3'(a, '$ seeing', (user, user_input), _),
	'$ set_input 1'(user_input).
:- entry(tell(A),deref(A),true,true,n).
tell(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ handle_error'(500, [], tell(FileNameOrStream)).
tell(Stream) :-
	'$ is_standard_stream'(Stream), !,
	( '$ is_current_output_stream'(Stream) ->
	    '$ set_output 1'(Stream)
	; '$ handle_error'(660, Stream, see(Stream))
	).
tell(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( nonvar(StreamId) ->
	    ( nonnegative(StreamId) ->
		( '$ is_current_output_stream'(Stream) ->
		    '$ set_output 1'(Stream)
		; '$ handle_error'(670, Stream, tell(Stream))
		)
	    ; '$ handle_error'(360, Stream, tell(Stream))
	    )
	; '$ handle_error'(500, [], tell(Stream))
	).
tell(FileName) :-
	atom(FileName), !,
	'$ tell_file_name 1'(FileName).
tell(FileName) :-
	FileName = library(LibraryName), !,
	( nonvar(LibraryName) ->
	    ( atom(LibraryName) ->
		'$ tell_library_file_name 1'(FileName)
	    ; '$ handle_error'(340, FileName, tell(FileName))
	    )
	; '$ handle_error'(500, [], tell(FileName))
	).
tell(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], tell(FileNameOrStream)).
:- mode('$ tell_file_name 1'(A),deref(A),atom(A),true,n).
'$ tell_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ telling', X, _), (FileName, Stream) = X, !,
	'$ set_output 1'(Stream).
'$ tell_file_name 1'(FileName) :-
	Goal = tell(FileName),
	'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal),
	'$ open 1 2 *3'(AbsoluteFileName, write, Stream, Goal),
	'$ record 1 *3'(a, '$ telling', (FileName, Stream), _),
	'$ set_output 1'(Stream).
:- mode('$ tell_library_file_name 1'(A),deref(A),(A=library(A1),atom(A1)),true,
	n).
'$ tell_library_file_name 1'(FileName) :-
	'# recorded 1 *2 *3'('$ telling', X, _), (FileName, Stream) = X, !,
	'$ set_output 1'(Stream).
'$ tell_library_file_name 1'(FileName) :-
	Goal = tell(FileName),
	'$ arg 1 2 *3'(1, FileName, LibraryName),
	'$ absolute_library_file_name 1 *2'(LibraryName, AbsoluteFileName,
					    Goal),
	'$ open 1 2 *3'(AbsoluteFileName, write, Stream, Goal),
	'$ record 1 *3'(a, '$ telling', (FileName, Stream), _),
	'$ set_output 1'(Stream).
'$ tell_user' :-
	'$ open_standard_stream'(user_output),
	'$ record 1 *3'(a, '$ telling', (user, user_output), _),
	'$ set_output 1'(user_output).
:- entry(seeing(A),deref(A),true,ground(A),n).
seeing(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ seeing *1'(X), FileNameOrStream = X.
seeing(FileNameOrStream) :-
	atom(FileNameOrStream), !,
	'$ seeing *1'(X), FileNameOrStream = X.
seeing(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( var(StreamId) ->
	    '$ seeing *1'(X), Stream = X
	; nonnegative(StreamId) ->
	    '$ seeing *1'(X), Stream = X
	; '$ handle_error'(360, Stream, seeing(Stream))
	).
seeing(FileName) :-
	FileName = library(LibraryName), !,
	( var(LibraryName) ->
	    '$ seeing *1'(X), FileName = X
	; atom(LibraryName) ->
	    '$ seeing *1'(X), FileName = X
	; '$ handle_error'(340, FileName, seeing(FileName))
	).
seeing(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], seeing(FileNameOrStream)).
:- mode('$ seeing *1'(A),uninit(A),true,(ground(A),rderef(A)),n).
'$ seeing *1'(FileNameOrStream) :-
	'$ current_input *1'(Stream),
	( '# recorded 1 *2 *3'('$ seeing', X, _), (FileName, Stream) = X ->
	    FileNameOrStream = FileName
	; FileNameOrStream = Stream
	).
:- entry(telling(A),deref(A),true,ground(A),n).
telling(FileNameOrStream) :-
	var(FileNameOrStream), !,
	'$ telling *1'(X), FileNameOrStream = X.
telling(FileNameOrStream) :-
	atom(FileNameOrStream), !,
	'$ telling *1'(X), FileNameOrStream = X.
telling(Stream) :-
	Stream = '$ stream'(StreamId), !,
	( var(StreamId) ->
	    '$ telling *1'(X), Stream = X
	; nonnegative(StreamId) ->
	    '$ telling *1'(X), Stream = X
	; '$ handle_error'(360, Stream, telling(Stream))
	).
telling(FileName) :-
	FileName = library(LibraryName), !,
	( var(LibraryName) ->
	    '$ telling *1'(X), FileName = X
	; atom(LibraryName) ->
	    '$ telling *1'(X), FileName = X
	; '$ handle_error'(340, FileName, telling(FileName))
	).
telling(FileNameOrStream) :-
	'$ handle_error'(370, [FileNameOrStream], telling(FileNameOrStream)).
:- mode('$ telling *1'(A),uninit(A),true,(ground(A),rderef(A)),n).
'$ telling *1'(FileNameOrStream) :-
	'$ current_output *1'(Stream),
	( '# recorded 1 *2 *3'('$ telling', X, _), (FileName, Stream) = X ->
	    FileNameOrStream = FileName
	; FileNameOrStream = Stream
	).
seen :-
	'$ current_input *1'(Stream),
	'$ close_stream 1'(Stream),
	'$ set_input 1'(user_input).
told :-
	'$ current_output *1'(Stream),
	'$ close_stream 1'(Stream),
	'$ set_output 1'(user_output).
:- mode('$ is_legal_mode'(A),deref(A),nonvar(A),
	((A==read;A==write;A==append),deref(A)),n).
'$ is_legal_mode'(read).
'$ is_legal_mode'(write).
'$ is_legal_mode'(append).
:- mode('$ is_standard_stream'(A),deref(A),nonvar(A),(atom(A),deref(A)),n).
'$ is_standard_stream'(user_input ).
'$ is_standard_stream'(user_output).
'$ is_standard_stream'(user_error ).
:- mode('$ stream_id'(A,B),(deref(A),uninit(B)),ground(A),integer(B),n).
'$ stream_id'(user_input,  -1).
'$ stream_id'(user_output, -2).
'$ stream_id'(user_error,  -3).
'$ stream_id'('$ stream'(StreamId), StreamId).
:- mode('$ id_stream'(A,B),(deref(A),uninit(B)),integer(A),
	(ground(B),rderef(B)),n).
'$ id_stream'(-1, user_input ) :- !.
'$ id_stream'(-2, user_output) :- !.
'$ id_stream'(-3, user_error ) :- !.
'$ id_stream'(StreamId, '$ stream'(StreamId)).
:- mode('$ is_current_stream'(A),deref(A),ground(A),deref(A),n).
'$ is_current_stream'(Stream) :-
	'$ find_stream_block'(Stream, _).
:- mode('$ is_current_input_stream'(A),deref(A),ground(A),deref(A),n).
'$ is_current_input_stream'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(2,
				 StreamBlock,
				 X), X == read.
:- mode('$ is_current_output_stream'(A),deref(A),ground(A),deref(A),n).
'$ is_current_output_stream'(Stream) :-
	'$ find_stream_block'(Stream, StreamBlock),
	'# get_stream_block_arg'(2,
				 StreamBlock,
				 X), ( X == write ; X == append ).
:- mode('$ find_stream_block'(A,B),(deref(A),uninit(B)),ground(A),
	(ground(B),rderef(B)),n).
'$ find_stream_block'(Stream, StreamBlock) :-
	'$ stream_id'(Stream, StreamId),
	'# get_stream_list'(List),
	List \== 0,
	'$ find_stream_block'(List, StreamId, StreamBlock).
:- mode('$ find_stream_block'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),integer(B)),true,n).
'$ find_stream_block'(CurrentStreamBlock, StreamId, StreamBlock) :-
	'# get_stream_block_arg'(3,
				 CurrentStreamBlock,
				 X), X =:= StreamId, !,
	StreamBlock = CurrentStreamBlock.
'$ find_stream_block'(CurrentStreamBlock, StreamId, StreamBlock) :-
	'# get_stream_block_arg'(6,
				 CurrentStreamBlock,
				 NextStreamBlock),
	NextStreamBlock \== 0,
	'$ find_stream_block'(NextStreamBlock, StreamId, StreamBlock).
:- entry(absolute_file_name(A,B),(deref(A),deref(B)),true,atom(B),n).
absolute_file_name(FileName, AbsoluteFileName) :-
	'$ absolute_file_name'(FileName, AbsoluteFileName,
			       absolute_file_name(FileName, AbsoluteFileName)).
:- mode('$ absolute_file_name'(A,B,C),(deref(A),deref(B)),true,atom(B),n).
'$ absolute_file_name'(FileName, AbsoluteFileName, Goal) :-
	var(AbsoluteFileName), !,
	'$ absolute_file_name *2'(FileName, X, Goal), AbsoluteFileName = X.
'$ absolute_file_name'(FileName, AbsoluteFileName, Goal) :-
	atom(AbsoluteFileName), !,
	'$ absolute_file_name *2'(FileName, X, Goal), AbsoluteFileName == X.
'$ absolute_file_name'(_, AbsoluteFileName, Goal) :-
	'$ handle_error'(345, [AbsoluteFileName], Goal).
:- mode('$ absolute_file_name *2'(A,B,C),(deref(A),uninit(B)),true,
	(atom(B),deref(B)),n).
'$ absolute_file_name *2'(FileName, AbsoluteFileName, Goal) :-
	( nonvar(FileName) ->
	    ( atom(FileName) ->
		'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal)
	    ; FileName = library(LibraryName) ->
		( nonvar(LibraryName) ->
		    ( atom(LibraryName) ->
			'$ absolute_library_file_name 1 *2'(LibraryName, 
							    AbsoluteFileName,
							    Goal)
		    ; '$ handle_error'(340, FileName, Goal)
		    )
		; '$ handle_error'(500, [], Goal)
		)
	    ; '$ handle_error'(340, FileName, Goal)
	    )
	; '$ handle_error'(500, [], Goal)
	).
:- mode('$ absolute_file_name 1 *2'(A,B,C),(deref(A),uninit(B)),atom(A),
	(atom(B),deref(B)),n).
'$ absolute_file_name 1 *2'(user, user, _) :- !.
'$ absolute_file_name 1 *2'(FileName, AbsoluteFileName, Goal) :-
	'$ call_foreign'('! absolute_file_name'(FileName, AbsoluteFileName)),
	( AbsoluteFileName \== '' ->
	    true
	; '$ handle_error'(695, FileName, Goal)
	).
:- mode('$ absolute_library_file_name 1 *2'(A,B,C),(deref(A),uninit(B)),
	atom(A),(atom(B),deref(B)),n).
'$ absolute_library_file_name 1 *2'(LibraryName, AbsoluteFileName, _) :-
	'$ current_predicate *1 2'(_, library_directory(_)),
	call(library_directory(LibraryDirectory)),
	atom(LibraryDirectory),
	'$ call_foreign'('! file_name'(LibraryDirectory, LibraryName,
				       LibraryFileName)),
	'$ call_foreign'('! absolute_file_name'(LibraryFileName,
						AbsoluteFileName)),
	'$ call_foreign'('! is_present'(AbsoluteFileName, yes)), !.
'$ absolute_library_file_name 1 *2'(LibraryName, _, Goal) :-
	'$ handle_error'(350, LibraryName, Goal).
:- entry(ground(A),deref(A),true,(ground(A),deref(A)),n).
ground(Term) :-
	nonvar(Term),
	'$ functor 1 *2 *3'(Term, _, Arity),
	'$ ground'(Arity, Term).
:- mode('$ ground'(A,B),(deref(A),deref(B)),(nonnegative(A),nonvar(B)),true,n).
'$ ground'(I, _) :-
	I =:= 0.
'$ ground'(I, Term) :-
	I =\= 0,
	'$ arg 1 2 *3'(I, Term, Arg),
	ground(Arg),
	I1 is I-1,
	'$ ground'(I1, Term).
:- entry(is_list(A),deref(A),true,((list(A);var(A)),deref(A)),n).
is_list(X) :-
	var(X), !.
is_list([]).
is_list([_|X]) :-
	is_list(X).
:- entry(is_partial_list(A),deref(A),true,((cons(A);var(A)),deref(A)),n).
is_partial_list(X) :-
	var(X), !.
is_partial_list([_|X]) :-
	is_partial_list(X).
:- entry(is_proper_list(A),deref(A),true,(list(A),deref(A)),n).
is_proper_list(X) :-
	var(X), !,
	fail.
is_proper_list([]).
is_proper_list([_|X]) :-
	is_proper_list(X).
:- entry(functor(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255),n).
functor(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1'(X, Symbol, Arity), Term = X.
functor(Term, Symbol, Arity) :-
	'$ functor 1'(Term, Symbol, Arity).
:- entry('$ functor *1'(A,B,C),(uninit(A),deref(B),deref(C)),true,
	 (functor(A,B,C),rderef(A),atomic(B),nonnegative(C),C=<255),n).
'$ functor *1'(_, Symbol, Arity) :-
	var(Symbol), !,
	'$ handle_error'(500, [], functor(_, Symbol, Arity)).
'$ functor *1'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor *1 2'(Term, Symbol, Arity).
'$ functor *1'(_, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(_, Symbol, Arity)).
:- entry('$ functor 1'(A,B,C),(deref(A),deref(B),deref(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255),n).
'$ functor 1'(Term, Symbol, Arity) :-
	var(Symbol), !,
	'$ functor 1 *2'(Term, X, Arity), Symbol = X.
'$ functor 1'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor 1 2'(Term, Symbol, Arity).
'$ functor 1'(Term, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(Term, Symbol, Arity)).
:- entry('$ functor *2'(A,B,C),(deref(A),uninit(B),deref(C)),true,
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255),n).
'$ functor *2'(Term, _, Arity) :-
	var(Term), !,
	'$ handle_error'(500, [], functor(Term, _, Arity)).
'$ functor *2'(Term, Symbol, Arity) :-
	'$ functor 1 *2'(Term, Symbol, Arity).
:- entry('$ functor *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor *3'(Term, Symbol, _) :-
	var(Term), !,
	'$ handle_error'(500, [], functor(Term, Symbol, _)).
'$ functor *3'(Term, Symbol, Arity) :-
	'$ functor 1 *3'(Term, Symbol, Arity).
:- entry('$ functor 2'(A,B,C),(deref(A),deref(B),deref(C)),atomic(B),
	 (functor(A,B,C),nonnegative(C),C=<255),n).
'$ functor 2'(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1 2'(X, Symbol, Arity), Term = X.
'$ functor 2'(Term, Symbol, Arity) :-
	'$ functor 1 2'(Term, Symbol, Arity).
:- entry('$ functor 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonnegative(C),C=<255),(functor(A,B,C),atomic(B)),n).
'$ functor 3'(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1 3'(X, Symbol, Arity), Term = X.
'$ functor 3'(Term, Symbol, Arity) :-
	'$ functor 1 3'(Term, Symbol, Arity).
:- entry('$ functor *1 2'(A,B,C),(uninit(A),deref(B),deref(C)),atomic(B),
	 (functor(A,B,C),rderef(A),nonnegative(C),C=<255),n).
'$ functor *1 2'(_, Symbol, Arity) :-
	var(Arity), !,
	'$ handle_error'(500, [], functor(_, Symbol, Arity)).
'$ functor *1 2'(Term, Symbol, Arity) :-
	nonnegative(Arity), Arity =< 255, !,
	'$ functor *1 2 3'(Term, Symbol, Arity).
'$ functor *1 2'(_, Symbol, Arity) :-
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], functor(_, Symbol, Arity)).
'$ functor *1 2'(_, Symbol, Arity) :-
	'$ handle_error'(110, [Arity], functor(_, Symbol, Arity)).
:- entry('$ functor 1 *2'(A,B,C),(deref(A),uninit(B),deref(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255),n).
'$ functor 1 *2'(Term, Symbol, Arity) :-
	var(Arity), !,
	'$ functor 1 *2 *3'(Term, Symbol, X), Arity = X.
'$ functor 1 *2'(Term, Symbol, Arity) :-
	nonnegative(Arity), Arity =< 255, !,
	'$ functor 1 *2 3'(Term, Symbol, Arity).
'$ functor 1 *2'(Term, Symbol, Arity) :-
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], functor(Term, _, Arity)).
'$ functor 1 *2'(Term, _, Arity) :-
	'$ handle_error'(110, [Arity], functor(Term, _, Arity)).
:- entry('$ functor 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),atomic(B)),(functor(A,B,C),nonnegative(C),C=<255),n).
'$ functor 1 2'(Term, Symbol, Arity) :-
	var(Arity), !,
	'$ functor 1 2 *3'(Term, Symbol, X), Arity = X.
'$ functor 1 2'(Term, Symbol, Arity) :-
	nonnegative(Arity), Arity =< 255, !,
	'$ functor 1 2 3'(Term, Symbol, Arity).
'$ functor 1 2'(Term, Symbol, Arity) :-
	nonnegative(Arity), !,
	'$ handle_error'(510, [Arity], functor(Term, Symbol, Arity)).
'$ functor 1 2'(Term, Symbol, Arity) :-
	'$ handle_error'(110, [Arity], functor(Term, Symbol, Arity)).
:- entry('$ functor *1 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	 (nonnegative(C),C=<255),(functor(A,B,C),rderef(A),atomic(B)),n).
'$ functor *1 3'(_, Symbol, Arity) :-
	var(Symbol), !,
	'$ handle_error'(500, [], functor(_, Symbol, Arity)).
'$ functor *1 3'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor *1 2 3'(Term, Symbol, Arity).
'$ functor *1 3'(_, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(_, Symbol, Arity)).
:- entry('$ functor 1 *3'(A,B,C),(deref(A),deref(B),uninit(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor 1 *3'(Term, Symbol, Arity) :-
	var(Symbol), !,
	'$ functor 1 *2 *3'(Term, X, Arity), Symbol = X.
'$ functor 1 *3'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor 1 2 *3'(Term, Symbol, Arity).
'$ functor 1 *3'(Term, Symbol, _) :-
	'$ handle_error'(165, [Symbol], functor(Term, Symbol, _)).
:- entry('$ functor 1 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),nonnegative(C),C=<255),(functor(A,B,C),atomic(B)),n).
'$ functor 1 3'(Term, Symbol, Arity) :-
	var(Symbol), !,
	'$ functor 1 *2 3'(Term, X, Arity), Symbol = X.
'$ functor 1 3'(Term, Symbol, Arity) :-
	atomic(Symbol), !,
	'$ functor 1 2 3'(Term, Symbol, Arity).
'$ functor 1 3'(Term, Symbol, Arity) :-
	'$ handle_error'(165, [Symbol], functor(Term, Symbol, Arity)).
:- entry('$ functor *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),true,
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor *2 *3'(Term, _, _) :-
	var(Term), !,
	'$ handle_error'(500, [], functor(Term, _, _)).
'$ functor *2 *3'(Term, Symbol, Arity) :-
	'$ functor 1 *2 *3'(Term, Symbol, Arity).
:- entry('$ functor 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (atomic(B),nonnegative(C),C=<255),functor(A,B,C),n).
'$ functor 2 3'(Term, Symbol, Arity) :-
	var(Term), !,
	'$ functor *1 2 3'(X, Symbol, Arity), Term = X.
'$ functor 2 3'(Term, Symbol, Arity) :-
	'$ functor 1 2 3'(Term, Symbol, Arity).
:- entry('$ functor *1 2 3'(A,B,C),(uninit(A),deref(B),deref(C)),
	 (atomic(B),nonnegative(C),C=<255),(functor(A,B,C),rderef(A)),n).
'$ functor *1 2 3'(Term, Symbol, Arity) :-
	Arity =:= 0, !,
	Term = Symbol.
'$ functor *1 2 3'(Term, Symbol, Arity) :-
	Arity =:= 2,
	Symbol == ., !,
	Term = [_|_].
'$ functor *1 2 3'(Term, Symbol, Arity) :-
	atom(Symbol),
	'# make_functor'(Symbol, Arity, Functor),
	'# make_structure'(Functor, X), Term = X,
	'$ ensure_functor_block'(Symbol, Arity).
:- entry('$ functor 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),nonvar(A),
	 (functor(A,B,C),atomic(B),deref(B),nonnegative(C),C=<255,deref(C)),n).
'$ functor 1 *2 *3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 *2 *3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 *2 *3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.
:- entry('$ functor 1 *2 3'(A,B,C),(deref(A),uninit(B),deref(C)),(nonvar(A),
	 nonnegative(C),C=<255),(functor(A,B,C),atomic(B),deref(B)),n).
'$ functor 1 *2 3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 *2 3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 *2 3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.
:- entry('$ functor 1 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),(nonvar(A),
	 atomic(B)),(functor(A,B,C),nonnegative(C),C=<255,deref(C)),n).
'$ functor 1 2 *3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 2 *3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 2 *3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.
:- entry('$ functor 1 2 3'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),atomic(B),nonnegative(C),C=<255),functor(A,B,C),n).
'$ functor 1 2 3'(Term, Symbol, Arity) :-
	atomic(Term),
	Symbol = Term,
	Arity = 0.
'$ functor 1 2 3'(Term, Symbol, Arity) :-
	cons(Term),
	Symbol = .,
	Arity = 2.
'$ functor 1 2 3'(Term, Symbol, Arity) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_atom'(Functor, X), Symbol = X,
	'# get_functor_arity'(Functor, Y), Arity = Y.
:- mode('$ ensure_functor_block'(A,B),(deref(A),deref(B)),
	(atom(A),integer(B),B>0),true,n).
'$ ensure_functor_block'(Atom, Arity) :-
	'# get_atom_block'(Atom, AtomBlock),
	'# get_atom_block_arg'(5,
			       AtomBlock,
			       FirstFunctorBlock),
	'# ensure_functor_block'(FirstFunctorBlock, AtomBlock, 0, Arity).
:- entry(arg(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (integer(A),A>0,compound(B)),n).
arg(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, Arg)).
arg(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1'(Number, Term, Arg).
arg(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], arg(Number, Term, Arg)).
:- entry('$ arg 1'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),A>0),
	 compound(B),n).
'$ arg 1'(Number, Term, Arg) :-
	var(Term),
	'$ handle_error'(500, [], arg(Number, Term, Arg)).
'$ arg 1'(Number, Term, Arg) :-
	compound(Term),
	'$ arg 1 2'(Number, Term, Arg).
'$ arg 1'(Number, Term, Arg) :-
	number(Term),
	'$ handle_error'(200, [Term], arg(Number, Term, Arg)).
:- entry('$ arg 2'(A,B,C),(deref(A),deref(B),deref(C)),compound(B),
	 (integer(A),A>0),n).
'$ arg 2'(Number, Term, Arg) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, Arg)).
'$ arg 2'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1 2'(Number, Term, Arg).
'$ arg 2'(Number, Term, Arg) :-
	'$ handle_error'(120, [Number], arg(Number, Term, Arg)).
:- entry('$ arg 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	 (integer(A),A>0,compound(B)),true,n).
'$ arg 1 2'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# get_cons_car'(Term, X), Arg = X
	; Number =:= 2 ->
	    '# get_cons_cdr'(Term, X), Arg = X
	).
'$ arg 1 2'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# get_structure_arg'(Number, Term, X), Arg = X.
:- entry('$ arg *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (integer(A),A>0,compound(B),deref(C)),n).
'$ arg *3'(Number, Term, _) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, _)).
'$ arg *3'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1 *3'(Number, Term, Arg).
'$ arg *3'(Number, Term, _) :-
	'$ handle_error'(120, [Number], arg(Number, Term, _)).
:- entry('$ arg 1 *3'(A,B,C),(deref(A),deref(B),uninit(C)),(integer(A),A>0),
	 (compound(B),deref(C)),n).
'$ arg 1 *3'(Number, Term, _) :-
	var(Term),
	'$ handle_error'(500, [], arg(Number, Term, _)).
'$ arg 1 *3'(Number, Term, Arg) :-
	compound(Term),
	'$ arg 1 2 *3'(Number, Term, Arg).
'$ arg 1 *3'(Number, Term, _) :-
	number(Term),
	'$ handle_error'(200, [Term], arg(Number, Term, _)).
:- entry('$ arg 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),compound(B),
	 (integer(A),A>0,deref(C)),n).
'$ arg 2 *3'(Number, Term, _) :-
	var(Number), !,
	'$ handle_error'(500, [], arg(Number, Term, _)).
'$ arg 2 *3'(Number, Term, Arg) :-
	integer(Number), Number > 0, !,
	'$ arg 1 2 *3'(Number, Term, Arg).
'$ arg 2 *3'(Number, Term, _) :-
	'$ handle_error'(120, [Number], arg(Number, Term, _)).
:- entry('$ arg 1 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),
	 (integer(A),A>0,compound(B)),deref(C),n).
'$ arg 1 2 *3'(Number, Term, Arg) :-
	cons(Term),
	( Number =:= 1 ->
	    '# get_cons_car'(Term, X), Arg = X
	; Number =:= 2 ->
	    '# get_cons_cdr'(Term, X), Arg = X
	).
'$ arg 1 2 *3'(Number, Term, Arg) :-
	structure(Term),
	'# get_structure_functor'(Term, Functor),
	'# get_functor_arity'(Functor, Arity),
	Number =< Arity,
	'# get_structure_arg'(Number, Term, X), Arg = X.
:- entry(A=..B,(deref(A),deref(B)),true,
	 (nonvar(A),B=[B1|B2],atomic(B1),list(B2)),n).
Term =.. List :-
	var(Term), !,
	'$ =.. *1'(X, List), Term = X.
Term =.. List :-
	'$ =.. 1'(Term, List).
:- entry('$ =.. *1'(A,B),(uninit(A),deref(B)),true,
	 (nonvar(A),rderef(A),B=[B1|B2],atomic(B1),list(B2)),n).
'$ =.. *1'(Term, List) :-
	( nonvar(List) ->
	    ( List = [Symbol|Args] ->
		( nonvar(Symbol) ->
		    ( atomic(Symbol) ->
			'$ =.. *1 car(2)'(Term, Symbol, Args)
		    ; '$ handle_error'(165, [Symbol], _ =.. List)
		    )
		; '$ handle_error'(500, [], _ =.. List)
		)
	    ; '$ handle_error'(180, [List], _ =.. List)
	    )
	; '$ handle_error'(500, [], _ =.. List)
	).
:- entry('$ =.. 1'(A,B),(deref(A),deref(B)),nonvar(A),
	 (B=[B1|B2],atomic(B1),list(B2)),n).
'$ =.. 1'(Term, List) :-
	( List = [Symbol|Args] ->
	    ( simple(Symbol) ->
		'$ =.. 1 car(2)'(Term, Symbol, Args)
	    ; '$ handle_error'(165, [Symbol], Term =.. List)
	    )
	; '$ handle_error'(180, [List], Term =.. List)
	).
:- entry('$ =.. *1 car(2)'(A,B,C),(uninit(A),deref(B),deref(C)),atomic(B),
	 (nonvar(A),rderef(A),list(C)),n).
'$ =.. *1 car(2)'(Term, Symbol, Args) :-
	is_proper_list(Args),
	'$ length 1 *2'(Args, 0, Arity), Arity =< 255, !,
	'$ =.. *1 2'(Term, Symbol, Args, Arity).
'$ =.. *1 car(2)'(_, Symbol, Args) :-
	is_partial_list(Args), !,
	'$ handle_error'(500, [], _ =.. [Symbol|Args]).
'$ =.. *1 car(2)'(_, Symbol, Args) :-
	is_list(Args), !,
	'$ length 1 *2'(Args, 0, Arity),
	'$ handle_error'(510, [Arity], _ =.. [Symbol|Args]).
'$ =.. *1 car(2)'(_, Symbol, Args) :-
	'$ handle_error'(175, [Args], _ =.. [Symbol|Args]).
:- entry('$ =.. 1 car(2)'(A,B,C),(deref(A),deref(B),deref(C)),
	 (nonvar(A),simple(B)),(atomic(B),list(C)),n).
'$ =.. 1 car(2)'(Term, Symbol, Args) :-
	is_list(Args), !,
	'$ =.. 1 2'(Term, Symbol, Args).
'$ =.. 1 car(2)'(Term, Symbol, Args) :-
	'$ handle_error'(175, [Args], Term =.. [Symbol|Args]).
:- mode('$ =.. *1 2'(A,B,C,D),(uninit(A),deref(B),deref(C),deref(D)),
	(atomic(B),list(C),nonnegative(D),D=<255),(nonvar(A),rderef(A)),n).
'$ =.. *1 2'(Term, Symbol, Args, Arity) :-
	'$ functor *1 2 3'(Term, Symbol, Arity),
	'$ =.._args'(Term, Arity, Args).
:- mode('$ =.. 1 2'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),simple(B),(list(C);var(C))),(atomic(B),list(C)),n).
'$ =.. 1 2'(Term, Symbol, Args) :-
	'$ functor 1 *2 *3'(Term, X, Arity), Symbol = X,
	'$ =.._args'(Term, Arity, Args).
:- mode('$ =.._args'(A,B,C),(deref(A),deref(B),deref(C)),
	(nonvar(A),nonnegative(B),B=<255,(list(C);var(C))),list(C),n).
'$ =.._args'(Term, _, []) :-
	atomic(Term).
'$ =.._args'(Term, _, [Car, Cdr]) :-
	cons(Term),
	'# get_cons_car'(Term, X), Car = X,
	'# get_cons_cdr'(Term, Y), Cdr = Y.
'$ =.._args'(Term, Arity, Args) :-
	structure(Term),
	'$ =.._args'(0, Arity, Term, Args).
:- mode('$ =.._args'(A,B,C,D),(deref(A),deref(B),deref(C),deref(D)),
	(nonnegative(A),nonnegative(B),B=<255,structure(C),(list(D);var(D))),
	list(D),n).
'$ =.._args'(Done, Arity, _, []) :-
	Done =:= Arity.
'$ =.._args'(Done, Arity, Term, [Arg|Args]) :-
	Done =\= Arity,
	Next is Done+1,
	'# get_structure_arg'(Next, Term, X), Arg = X,
	'$ =.._args'(Next, Arity, Term, Args).
:- entry(length(A,B),(deref(A),deref(B)),true,(list(A),nonnegative(B)),n).
length(List, Length) :-
	is_list(List), !,
	'$ length 1'(List, Length).
length(List, Length) :-
	'$ handle_error'(175, [List], length(List, Length)).
:- mode('$ length 1'(A,B),(deref(A),deref(B)),(list(A);var(A)),
	(list(A),nonnegative(B)),n).
'$ length 1'(List, Length) :-
	var(Length), !,
	'$ length 1 *2'(List, 0, X), Length = X.
'$ length 1'(List, Length) :-
	nonnegative(Length), !,
	'$ length 1 2'(List, Length).
'$ length 1'(List, Length) :-
	'$ handle_error'(110, [Length], length(List, Length)).
:- entry('$ length *2'(A,B),(deref(A),uninit(B)),true,
	 (list(A),nonnegative(B),deref(B)),n).
'$ length *2'(List, Length) :-
	is_list(List), !,
	'$ length 1 *2'(List, 0, Length).
'$ length *2'(List, _) :-
	'$ handle_error'(175, [List], length(List, _)).
:- entry('$ length 2'(A,B),(deref(A),deref(B)),nonnegative(B),list(A),n).
'$ length 2'(List, Length) :-
	is_list(List), !,
	'$ length 1 2'(List, Length).
'$ length 2'(List, Length) :-
	'$ handle_error'(175, [List], length(List, Length)).
:- mode('$ length 1 *2'(A,B,C),(deref(A),deref(B),uninit(C)),
	((list(A);var(A)),nonnegative(B)),(list(A),nonnegative(C),deref(C)),n).
'$ length 1 *2'([], Length, Length).
'$ length 1 *2'([_|Tail], Length0, Length) :-
	Length1 is Length0+1,
	'$ length 1 *2'(Tail, Length1, Length).
:- mode('$ length 1 2'(A,B),(deref(A),deref(B)),
	((list(A);var(A)),nonnegative(B)),list(A),n).
'$ length 1 2'([], I) :-
	I =:= 0.
'$ length 1 2'([_|Tail], I) :-
	I =\= 0,
	I1 is I-1,
	'$ length 1 2'(Tail, I1).
:- entry(atom_chars(A,B),(deref(A),deref(B)),true,(atom(A),list(B),ground(B)),
	 n).
atom_chars(Atom, Chars) :-
	var(Atom), !,
	'$ atom_chars *1'(X, Chars), Atom = X.
atom_chars(Atom, Chars) :-
	atom(Atom), !,
	'$ atom_chars 1'(Atom, Chars).
atom_chars(Atom, Chars) :-
	'$ handle_error'(160, [Atom], atom_chars(Atom, Chars)).
:- entry('$ atom_chars *1'(A,B),(uninit(A),deref(B)),true,
	 (atom(A),deref(A),list(B),ground(B)),n).
'$ atom_chars *1'(Atom, Chars) :-
	'$ is_proper_chars'(Chars), !,
	'$ atom_chars *1 2'(Atom, Chars).
'$ atom_chars *1'(_, Chars) :-
	'$ is_partial_chars'(Chars), !,
	'$ handle_error'(500, [], atom_chars(_, Chars)).
'$ atom_chars *1'(_, Chars) :-
	'$ handle_error'(190, [Chars], atom_chars(_, Chars)).
:- entry('$ atom_chars 1'(A,B),(deref(A),deref(B)),atom(A),(list(B),ground(B)),
	 n).
'$ atom_chars 1'(Atom, Chars) :-
	'$ is_chars'(Chars), !,
	'$ atom_chars 1 *2'(Atom, X), Chars = X.
'$ atom_chars 1'(Atom, Chars) :-
	'$ handle_error'(190, [Chars], atom_chars(Atom, Chars)).
:- entry('$ atom_chars *2'(A,B),(deref(A),uninit(B)),true,
	 (atom(A),list(B),ground(B),rderef(B)),n).
'$ atom_chars *2'(Atom, _) :-
	var(Atom), !,
	'$ handle_error'(500, [], atom_chars(Atom, _)).
'$ atom_chars *2'(Atom, Chars) :-
	atom(Atom), !,
	'$ atom_chars 1 *2'(Atom, Chars).
'$ atom_chars *2'(Atom, _) :-
	'$ handle_error'(160, [Atom], atom_chars(Atom, _)).
:- mode('$ atom_chars *1 2'(A,B),(uninit(A),deref(B)),(list(B),ground(B)),
	(atom(A),deref(A)),n).
'$ atom_chars *1 2'(Atom, Chars) :-
	'# get_atom'(Chars, Atom).
:- entry('$ atom_chars 1 *2'(A,B),(deref(A),uninit(B)),atom(A),
	 (list(B),ground(B),rderef(B)),n).
'$ atom_chars 1 *2'(Atom, Chars) :-
	'# get_atom_block'(Atom, AtomBlock),
	'# get_atom_block_arg'(1,
			       AtomBlock,
			       FirmName),
	Chars = FirmName.
:- entry(number_chars(A,B),(deref(A),deref(B)),true,
	 (number(A),list(B), ground(B)),n).
number_chars(Number, Chars) :-
	var(Number), !,
	'$ number_chars *1'(X, Chars), Number = X.
number_chars(Number, Chars) :-
	number(Number), !,
	'$ number_chars 1'(Number, Chars).
number_chars(Number, Chars) :-
	'$ handle_error'(150, [Number], number_chars(Number, Chars)).
:- entry('$ number_chars *1'(A,B),(uninit(A),deref(B)),true,
	 (number(A),deref(A),list(B),ground(B)),n).
'$ number_chars *1'(Number, Chars) :-
	'$ is_proper_chars'(Chars), !,
	'$ number_chars *1 2'(Number, Chars).
'$ number_chars *1'(_, Chars) :-
	'$ is_partial_chars'(Chars), !,
	'$ handle_error'(500, [], number_chars(_, Chars)).
'$ number_chars *1'(_, Chars) :-
	'$ handle_error'(190, [Chars], number_chars(_, Chars)).
:- entry('$ number_chars 1'(A,B),(deref(A),deref(B)),number(A),
	 (list(B),ground(B)),n).
'$ number_chars 1'(Number, Chars) :-
	'$ is_chars'(Chars), !,
	'$ number_chars 1 *2'(Number, X), Chars = X.
'$ number_chars 1'(Number, Chars) :-
	'$ handle_error'(190, [Chars], number_chars(Number, Chars)).
:- entry('$ number_chars *2'(A,B),(deref(A),uninit(B)),true,
	 (number(A),list(B),ground(B)),n).
'$ number_chars *2'(Number, _) :-
	var(Number), !,
	'$ handle_error'(500, [], number_chars(Number, _)).
'$ number_chars *2'(Number, Chars) :-
	number(Number), !,
	'$ number_chars 1 *2'(Number, Chars).
'$ number_chars *2'(Number, _) :-
	'$ handle_error'(150, [Number], number_chars(Number, _)).
:- mode('$ number_chars *1 2'(A,B),(uninit(A),deref(B)),(list(B),ground(B)),
	(number(A),deref(A)),n).
'$ number_chars *1 2'(Number, Chars) :-
	'$ chars_to_number'(Chars, Number).
:- entry('$ number_chars 1 *2'(A,B),(deref(A),uninit(B)),number(A),
	 (list(B),ground(B)),n).
'$ number_chars 1 *2'(Number, Chars) :-
	float(Number),
	'$ float_to_chars'(Number, default, [], Chars).
'$ number_chars 1 *2'(Number, Chars) :-
	integer(Number),
	'$ integer_to_chars'(Number, default, [], Chars).
	
:- mode('$ chars_to_number'(A,D),(deref(A),uninit(D)),
	(list(A),ground(A)),(number(D),deref(D)),n).
'$ chars_to_number'([0'-|Chars], Number) :- !,
	'$ chars_to_number_1'(Chars, 0, 0.0, Number0),
	Number is -Number0.
'$ chars_to_number'(Chars, Number) :-
	'$ chars_to_number_1'(Chars, 0, 0.0, Number).
:- mode('$ chars_to_number_1'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(list(A),ground(A),nonnegative(B),float(C)),(number(D),deref(D)),n).
'$ chars_to_number_1'([Digit|Chars], Integer0, Float0, Number) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	Float1 is (Float0*10.0)+I,
	'$ chars_to_number_2'(Chars, Integer1, Float1, Number).
:- mode('$ chars_to_number_2'(A,B,C,D),(deref(A),deref(B),deref(C),uninit(D)),
	(list(A),ground(A),nonnegative(B),float(C)),true,n).
'$ chars_to_number_2'([0'.|Chars], _, Float0, Number) :- !,
	'$ chars_to_fraction'(Chars, -1, 0.0, Fraction, Chars1),
	( ( Chars1 = [0'e|Chars2]
	  ; Chars1 = [0'E|Chars2] ) ->
	    ( Chars2 = [0'-|Chars3] ->
		'$ chars_to_integer'(Chars3, 0, Exponent),
		Float1 is Float0+Fraction,
		Exponent1 is -Exponent,
		'$ scale_float'(Float1, Exponent1, Number)
	    ; Chars2 = [0'+|Chars3] ->
		'$ chars_to_integer'(Chars3, 0, Exponent),
		Float1 is Float0+Fraction,
		'$ scale_float'(Float1, Exponent, Number)
	    ; '$ chars_to_integer'(Chars2, 0, Exponent),
	      Float1 is Float0+Fraction,
	      '$ scale_float'(Float1, Exponent, Number)
	    )
	; Chars1 == [] ->
	    Number is Float0+Fraction
	).
'$ chars_to_number_2'([Digit|Chars], Integer0, Float0, Number) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	Float1 is (Float0*10.0)+I,
	'$ chars_to_number_2'(Chars, Integer1, Float1, Number).
'$ chars_to_number_2'([], Integer, _, Integer).
	
:- mode('$ chars_to_fraction'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(D),uninit(E)),(list(A),ground(A),integer(B),float(C)),
	(number(D),deref(D),list(E),ground(E),deref(E)),n).
'$ chars_to_fraction'([Digit|Chars0], Exponent, Fraction0, Fraction, Chars) :-
	'$ digit_to_integer'(Digit, I),
	Float0 is float(I),
	'$ scale_float'(Float0, Exponent, Float),
	Exponent1 is Exponent-1,
	Fraction1 is Fraction0+Float,
	'$ chars_to_fraction_1'(Chars0, Exponent1, Fraction1, Fraction, Chars).
:- mode('$ chars_to_fraction_1'(A,B,C,D,E),(deref(A),deref(B),deref(C),
	uninit(D),uninit(E)),(list(A),ground(A),integer(B),float(C)),true,n).
'$ chars_to_fraction_1'([Digit|Chars0], Exponent, Fraction0, Fraction, Chars)
:-	'$ digit_to_integer'(Digit, I), !,
	Float0 is float(I),
	'$ scale_float'(Float0, Exponent, Float),
	Exponent1 is Exponent-1,
	Fraction1 is Fraction0+Float,
	'$ chars_to_fraction_1'(Chars0, Exponent1, Fraction1, Fraction, Chars).
'$ chars_to_fraction_1'(Chars, _, Fraction, Fraction, Chars).
:- mode('$ chars_to_integer'(A,B,C),(deref(A),deref(B),uninit(C)),
	(list(A),ground(A),nonnegative(B)),(nonnegative(C),deref(C)),n).
'$ chars_to_integer'([Digit|Chars], Integer0, Integer) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	'$ chars_to_integer_1'(Chars, Integer1, Integer).
:- mode('$ chars_to_integer_1'(A,B,C),(deref(A),deref(B),uninit(C)),
	(list(A),ground(A),nonnegative(B)),true,n).
'$ chars_to_integer_1'([Digit|Chars], Integer0, Integer) :-
	'$ digit_to_integer'(Digit, I),
	Integer1 is (Integer0*10)+I,
	'$ chars_to_integer_1'(Chars, Integer1, Integer).
'$ chars_to_integer_1'([], Integer, Integer).
:- mode('$ scale_float'(A,B,C),(deref(A),deref(B),uninit(C)),(float(A),
	integer(B)),(float(C),deref(C)),n).
'$ scale_float'(Float, Exponent, Float) :-
	Exponent =:= 0.
'$ scale_float'(Float0, Exponent, Float) :-
	Exponent < 0,
	Float1 is Float0/10.0,
	Exponent1 is Exponent+1,
	'$ scale_float'(Float1, Exponent1, Float).
'$ scale_float'(Float0, Exponent, Float) :-
	Exponent > 0,
	Float1 is Float0*10.0,
	Exponent1 is Exponent-1,
	'$ scale_float'(Float1, Exponent1, Float).
:- mode('$ digit_to_integer'(A,B),(deref(A),uninit_reg(B)),nonnegative(A),
	(nonnegative(B),deref(B)),n).
'$ digit_to_integer'(0'0, 0).
'$ digit_to_integer'(0'1, 1).
'$ digit_to_integer'(0'2, 2).
'$ digit_to_integer'(0'3, 3).
'$ digit_to_integer'(0'4, 4).
'$ digit_to_integer'(0'5, 5).
'$ digit_to_integer'(0'6, 6).
'$ digit_to_integer'(0'7, 7).
'$ digit_to_integer'(0'8, 8).
'$ digit_to_integer'(0'9, 9).
:- mode('$ float_to_chars'(A,B,C,D),(deref(A),deref(C),uninit(D)),(float(A),
	(atom(B);structure(B)),rderef(B),C==[]),(cons(D),ground(D),rderef(D)),
	n).
'$ float_to_chars'(Float, Style, Chars0, Chars) :-
	Float < 0.0,
	Chars = [0'-|Chars1],
	Float1 is -Float,
	'$ float_to_chars_1'(Float1, Style, Chars0, Chars1).
'$ float_to_chars'(Float, Style, Chars0, Chars) :-
	Float >= 0.0,
	'$ float_to_chars_1'(Float, Style, Chars0, Chars).
:- mode('$ float_to_chars_1'(A,B,C,D),(deref(A),deref(C),uninit(D)),(float(A),
	(atom(B);structure(B)),rderef(B),C==[]),(cons(D),ground(D),rderef(D)),
	n).
'$ float_to_chars_1'(Float, f(N), Chars0, Chars) :- !,
	Integer0 is integer(Float),
	( N >= 1 ->
	    Fraction is Float-integer(Float), % avoids bug 921015.1
	    '$ fraction_to_chars'(Fraction, N, RoundUp, Chars0, Chars2),
	    ( RoundUp == yes ->
		Integer is Integer0+1
	    ; Integer = Integer0
	    ),
	    Chars1 = [0'.|Chars2]
	; Integer = Integer0,
	  Chars1 = Chars0
	),
	'$ integer_to_chars'(Integer, default, Chars1, Chars).
'$ float_to_chars_1'(Float, Style, Chars0, Chars) :-
	( Style = e(N) ; Style = 'E'(N) ), !,
	'$ float_to_mantissa_and_exponent'(Float, 10.0, Mantissa, Exponent0),
	Integer is integer(Mantissa),
	Fraction is Mantissa-integer(Mantissa), % avoids bug 921015.1
	'$ fraction_to_chars'(Fraction, N, RoundUp0, Chars2, Chars1),
	'$ integer_to_digit_with_rounding'(RoundUp0, Integer, Digit0, RoundUp),
	( RoundUp == yes ->
	    Digit = 0'1,
	    Exponent is Exponent0+1
	; Digit = Digit0,
	  Exponent = Exponent0
	),
	Chars = [Digit, 0'.|Chars1],
	( Style = e(_) ->
	    Chars2 = [0'e|Chars3]
	; % Style = 'E'(_) ->
	    Chars2 = [0'E|Chars3]
	),
	'$ exponent_to_chars'(Exponent, Chars0, Chars3).
'$ float_to_chars_1'(Float, _, Chars0, Chars) :- !,
	( Float =:= 0.0 ->
	    Chars = [0'0, 0'., 0'0|Chars0]
	; 1.0e-03 =< Float, Float < 1.0e+05 ->
	    Integer0 is integer(Float),
	    '$ significant_digits'(Integer0, 0, SignificantDigits0),
	    MaximumPrecision0 is 6-SignificantDigits0,
	    Fraction is Float-integer(Float), % avoids bug 921015.1
	    '$ fraction_to_chars'(Fraction, MaximumPrecision0, RoundUp, Chars0,
				  Chars1_0),
	    ( RoundUp == yes ->
		Integer is Integer0+1,
		'$ significant_digits'(Integer, 0, SignificantDigits),
		MaximumPrecision is 6-SignificantDigits,
		( MaximumPrecision >= 1 ->
		    '$ integer_to_chars'(Integer, default, [0'., 0'0|Chars0],
					 Chars)
		; Chars = "1.0e+05"
		)
	    ; '$ strip_trailing_zeroes'(Chars1_0, Chars1),
	      '$ integer_to_chars'(Integer0, default, [0'.|Chars1], Chars)
	    )
	; '$ float_to_mantissa_and_exponent'(Float, 10.0, Mantissa, Exponent0),
	  Integer is integer(Mantissa),
	  Fraction is Mantissa-integer(Mantissa), % avoids bug 921015.1
	  '$ fraction_to_chars'(Fraction, 5, RoundUp0, Chars2, Chars1_0),
	  ( RoundUp0 == yes ->
	    Chars1 = [0'0|Chars2]
	  ; '$ strip_trailing_zeroes'(Chars1_0, Chars1)
	  ),
	  '$ integer_to_digit_with_rounding'(RoundUp0, Integer, Digit0,
					     RoundUp),
	  ( RoundUp == yes ->
	      Digit = 0'1,
	      Exponent is Exponent0+1
	  ; Digit = Digit0,
	    Exponent = Exponent0
	  ),
	  Chars = [Digit, 0'.|Chars1],
	  Chars2 = [0'e|Chars3],
	  '$ exponent_to_chars'(Exponent, Chars0, Chars3)
	).
:- mode('$ fraction_to_chars'(A,B,C,D,E),(deref(A),deref(B),uninit(C),deref(D),
	uninit(E)),(float(A),nonnegative(B),(D==[];var(D))),((C==yes;C==no),
	deref(C),cons(E),rderef(E)),n).
'$ fraction_to_chars'(Fraction, Precision, RoundUp, Chars0, Chars) :-
	F is Fraction*10.0,
	I is integer(F),
	Fraction1 is F-integer(F), % avoids bug 921015.1
	Precision1 is Precision-1,
	( Precision1 =:= 0 ->
	    '$ rounding_direction'(Fraction1, 4, RoundUp0),
	    '$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp),
	    Chars = [Digit|Chars0]
	; '$ fraction_to_chars'(Fraction1, Precision1, RoundUp0, Chars0,
				Chars1),
	  '$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp),
	  Chars = [Digit|Chars1]
	).
:- mode('$ rounding_direction'(A,B,C),(deref(A),deref(B),uninit(C)),(float(A),
	nonnegative(B)),((C==yes;C==no),deref(C)),n).
'$ rounding_direction'(_, RoundScanMaximum, RoundUp) :-
	RoundScanMaximum =:= 0,
	RoundUp = no.
'$ rounding_direction'(Fraction, RoundScanMaximum, RoundUp) :-
	RoundScanMaximum =\= 0,
	F is Fraction*10.0,
	I is integer(F),
	( I >= 5 ->
	    RoundUp = yes
	; I =:= 4 ->
	    Fraction1 is F-I,
	    RoundScanMaximum1 is RoundScanMaximum-1,
	    '$ rounding_direction'(Fraction1, RoundScanMaximum1, RoundUp)
	; % I =< 3 ->
	    RoundUp = no
	).
:- mode('$ integer_to_digit_with_rounding'(A,B,C,D),(deref(A),deref(B),
	uninit(C),uninit(D)),((A==yes;A==no),nonnegative(B)),(nonnegative(C),
	deref(C),(D==yes;D==no),deref(D)),n).
'$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp) :-
	RoundUp0 == yes,
	( I =:= 9 ->
	    Digit = 0'0,
	    RoundUp = yes
	; I1 is I+1,
	  '$ integer_to_digit'(I1, default, Digit),
	  RoundUp = no
	).
'$ integer_to_digit_with_rounding'(RoundUp0, I, Digit, RoundUp) :-
	RoundUp0 == no,
	'$ integer_to_digit'(I, default, Digit),
	RoundUp = no.
:- mode('$ exponent_to_chars'(A,B,C),(deref(A),deref(B),deref(C)),(integer(A),
	B==[],var(C)),(cons(C),ground(C),rderef(C)),n).
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	Exponent >= 0, Exponent =< 9, !,
	'$ integer_to_digit'(Exponent, default, Digit),
	Chars = [0'+, 0'0, Digit|Chars0].
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	Exponent >= -9, Exponent < 0, !,
	Exponent1 is -Exponent,
	'$ integer_to_digit'(Exponent1, default, Digit),
	Chars = [0'-, 0'0, Digit|Chars0].
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	Exponent > 9, !,
	'$ integer_to_chars_1'(Exponent, default, Chars0, Chars1),
	Chars = [0'+|Chars1].
'$ exponent_to_chars'(Exponent, Chars0, Chars) :-
	'$ integer_to_chars_1'(Exponent, default, Chars0, Chars1),
	Chars = [0'-|Chars1].
:- mode('$ significant_digits'(A,B,C),(deref(A),deref(B),uninit(C)),
	(nonnegative(A),nonnegative(B)),(nonnegative(C),deref(C)),n).
'$ significant_digits'(Integer, SignificantDigits, SignificantDigits) :-
	Integer =:= 0.
'$ significant_digits'(Integer, SignificantDigits0, SignificantDigits) :-
	Integer =\= 0,
	Integer1 is Integer//10,
	SignificantDigits1 is SignificantDigits0+1,
	'$ significant_digits'(Integer1, SignificantDigits1,
			       SignificantDigits).
:- mode('$ strip_trailing_zeroes'(A,B),uninit(B),(cons(A),rderef(A)),
	(cons(B),rderef(B)),n).
'$ strip_trailing_zeroes'([Digit|Chars0], [Digit|Chars]) :-
	'$ strip_trailing_zeroes'(Chars0, Chars, _).
:- mode('$ strip_trailing_zeroes'(A,B,C),(uninit(B),uninit(C)),
	((list(A);var(A)),rderef(A)),((list(B);var(B)),rderef(B),
	(C==yes;C==no),deref(C)),n).
'$ strip_trailing_zeroes'(Chars0, Chars, Trailing) :-
	simple(Chars0), !,
	Chars = Chars0,
	Trailing = yes.
'$ strip_trailing_zeroes'([Digit|Chars1], Chars, Trailing) :-
	'$ strip_trailing_zeroes'(Chars1, Chars2, Trailing0),
	( Trailing0 == yes,
	  Digit =:= 0'0 ->
	    Chars = Chars2,
	    Trailing = yes
	; Chars = [Digit|Chars2],
	  Trailing = no
	).
:- mode('$ float_to_mantissa_and_exponent'(A,B,C,D),(deref(A),deref(B),
	uninit(C),uninit(D)),(float(A),float(B)),(float(C),deref(C),
	integer(D),deref(D)),n).
'$ float_to_mantissa_and_exponent'(Float, _, 0.0, 0) :-
	Float =:= 0.0.
'$ float_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent) :-
	Float < 0.0,
	Float1 is -Float,
	'$ float_to_mantissa_and_exponent_1'(Float1, Radix, Mantissa0,
					     Exponent),
	Mantissa is -Mantissa0.
'$ float_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent) :-
	Float > 0.0,
	'$ float_to_mantissa_and_exponent_1'(Float, Radix, Mantissa, Exponent).
:- mode('$ float_to_mantissa_and_exponent_1'(A,B,C,D),(deref(A),deref(B),
	uninit(C),uninit(D)),(float(A),float(B)),(float(C),deref(C),
	integer(D),deref(D)),n).
'$ float_to_mantissa_and_exponent_1'(Float, Radix, Mantissa, Exponent) :-
	Float < 1.0, !,
	'$ lt_1_to_mantissa_and_exponent'(Float, Radix, Mantissa, 0, Exponent).
'$ float_to_mantissa_and_exponent_1'(Float, Radix, Mantissa, Exponent) :-
	Float >= Radix, !,
	'$ ge_radix_to_mantissa_and_exponent'(Float, Radix, Mantissa, 0,
					      Exponent).
'$ float_to_mantissa_and_exponent_1'(Float, _, Float, 0).
:- mode('$ lt_1_to_mantissa_and_exponent'(A,B,C,D,E),(deref(A),deref(B),
	uninit(C),deref(D),uninit(E)),(float(A),float(B),integer(D)),(float(C),
	deref(C),integer(E),deref(E)),n).
'$ lt_1_to_mantissa_and_exponent'(Float, _, Float, Exponent, Exponent) :-
	Float >= 1.0, !.
'$ lt_1_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent0, Exponent)
:-	Float1 is Float*Radix,
	Exponent1 is Exponent0-1,
	'$ lt_1_to_mantissa_and_exponent'(Float1, Radix, Mantissa, Exponent1,
					  Exponent).
:- mode('$ ge_radix_to_mantissa_and_exponent'(A,B,C,D,E),(deref(A),deref(B),
	uninit(C),deref(D),uninit(E)),(float(A),float(B),integer(D)),(float(C),
	deref(C),integer(E),deref(E)),n).
'$ ge_radix_to_mantissa_and_exponent'(Float, Radix, Float, Exponent, Exponent)
:-	Float < Radix, !.
'$ ge_radix_to_mantissa_and_exponent'(Float, Radix, Mantissa, Exponent0,
				      Exponent) :-
	Float1 is Float/Radix,
	Exponent1 is Exponent0+1,
	'$ ge_radix_to_mantissa_and_exponent'(Float1, Radix, Mantissa,
					      Exponent1, Exponent).
:- mode('$ integer_to_chars'(A,B,C,D),(deref(A),uninit(D)),(integer(A),
	(atom(B);structure(B)),rderef(B),list(C),ground(C),rderef(C)),
	(cons(D),ground(D),rderef(D)),n).
'$ integer_to_chars'(Integer, Style, Chars0, Chars) :-
	Integer =:= 0,
	( ( Style = d(N) ; Style = 'D'(N) ), N > 0 ->
	    '$ leading_zeroes_and_decimal_point'(N, Chars0, Chars)
	; Chars = [0'0|Chars0]
	).
'$ integer_to_chars'(Integer, Style, Chars0, Chars) :-
	Integer < 0,
	Chars = [0'-|Chars1],
	'$ integer_to_chars_1'(Integer, Style, Chars0, Chars1).
'$ integer_to_chars'(Integer, Style, Chars0, Chars) :-
	Integer > 0,
	'$ integer_to_chars_1'(Integer, Style, Chars0, Chars).
:- mode('$ integer_to_chars_1'(A,B,C,D),(deref(A),uninit(D)),(integer(A),
	(atom(B);structure(B)),rderef(B),list(C),ground(C),rderef(C)),
	(cons(D),ground(D),rderef(D)),n).
'$ integer_to_chars_1'(Integer, Style, Chars0, Chars) :-
	Integer =:= 0,
	( ( Style = d(N) ; Style = 'D'(N) ) ->
	    '$ leading_zeroes_and_decimal_point'(N, Chars0, Chars)
	; Chars = Chars0
	).
'$ integer_to_chars_1'(Integer, Style, Chars0, Chars) :-
	Integer =\= 0,
	( Style = 'D'(N) ->
	    ( N < 1 ->
		( N =:= -3 ->
		    Chars1 = [0',|Chars0],
		    Style1 = 'D'(-1)
		; Chars1 = Chars0,
		  N1 is N-1,
		  Style1 = 'D'(N1)
		)
	    ; Chars1 = Chars0,
	      Style1 = Style
	    )
	; Chars1 = Chars0,
	  Style1 = Style
	),
	( ( Style1 = r(Radix) ; Style1 = 'R'(Radix) ) ->
	    true
	; Radix = 10
	),
	( Integer > 0 ->
	    I is Integer mod Radix
	; % Integer < 0 ->
	    I is -(Integer mod Radix)
	),
	'$ integer_to_digit'(I, Style1, Digit),
	Chars2 = [Digit|Chars1],
	( Style1 = d(N) ->
	    ( N >= 1 ->
		( N =:= 1 ->
		    Chars3 = [0'.|Chars2]
		; Chars3 = Chars2
		),
		N1 is N-1,
		Style2 = d(N1)
	    ; Chars3 = Chars2,
	      Style2 = Style1
	    )
	; Style1 = 'D'(N) ->
	    ( N >= 1 ->
		( N =:= 1 ->
		    Chars3 = [0'.|Chars2]
		; Chars3 = Chars2
		),
		N1 is N-1,
		Style2 = 'D'(N1)
	    ; Chars3 = Chars2,
	      Style2 = Style1
	    )
	; Chars3 = Chars2,
	  Style2 = Style1
	),
	Integer1 is Integer//Radix,
	'$ integer_to_chars_1'(Integer1, Style2, Chars3, Chars).
:- mode('$ leading_zeroes_and_decimal_point'(A,B,C),(deref(A),uninit(C)),
	(integer(A),list(B),ground(B),rderef(B)),(list(D),ground(D),rderef(D)),
	n).
'$ leading_zeroes_and_decimal_point'(_, [0'.|Chars1], Chars) :- !,
	Chars = [0'0, 0'.|Chars1].
'$ leading_zeroes_and_decimal_point'(N, Chars, Chars) :-
	N =< 0.
'$ leading_zeroes_and_decimal_point'(N, Chars0, Chars) :-
	N =:= 1,
	Chars = [0'0, 0'., 0'0|Chars0].
'$ leading_zeroes_and_decimal_point'(N, Chars0, Chars) :-
	N > 1,
	N1 is N-1,
	'$ leading_zeroes_and_decimal_point'(N1, [0'0|Chars0], Chars).
:- mode('$ integer_to_digit'(A,B,C),(deref(A),uninit_reg(C)),(nonnegative(A),
	(atom(B);structure(B)),rderef(B)),(nonnegative(C),deref(C)),n).
'$ integer_to_digit'(0, _, 0'0).
'$ integer_to_digit'(1, _, 0'1).
'$ integer_to_digit'(2, _, 0'2).
'$ integer_to_digit'(3, _, 0'3).
'$ integer_to_digit'(4, _, 0'4).
'$ integer_to_digit'(5, _, 0'5).
'$ integer_to_digit'(6, _, 0'6).
'$ integer_to_digit'(7, _, 0'7).
'$ integer_to_digit'(8, _, 0'8).
'$ integer_to_digit'(9, _, 0'9).
'$ integer_to_digit'(10, r(_),   0'a).
'$ integer_to_digit'(10, 'R'(_), 0'A).
'$ integer_to_digit'(11, r(_),   0'b).
'$ integer_to_digit'(11, 'R'(_), 0'B).
'$ integer_to_digit'(12, r(_),   0'c).
'$ integer_to_digit'(12, 'R'(_), 0'C).
'$ integer_to_digit'(13, r(_),   0'd).
'$ integer_to_digit'(13, 'R'(_), 0'D).
'$ integer_to_digit'(14, r(_),   0'e).
'$ integer_to_digit'(14, 'R'(_), 0'E).
'$ integer_to_digit'(15, r(_),   0'f).
'$ integer_to_digit'(15, 'R'(_), 0'F).
'$ integer_to_digit'(16, r(_),   0'g).
'$ integer_to_digit'(16, 'R'(_), 0'G).
'$ integer_to_digit'(17, r(_),   0'h).
'$ integer_to_digit'(17, 'R'(_), 0'H).
'$ integer_to_digit'(18, r(_),   0'i).
'$ integer_to_digit'(18, 'R'(_), 0'I).
'$ integer_to_digit'(19, r(_),   0'j).
'$ integer_to_digit'(19, 'R'(_), 0'J).
'$ integer_to_digit'(20, r(_),   0'k).
'$ integer_to_digit'(20, 'R'(_), 0'K).
'$ integer_to_digit'(21, r(_),   0'l).
'$ integer_to_digit'(21, 'R'(_), 0'L).
'$ integer_to_digit'(22, r(_),   0'm).
'$ integer_to_digit'(22, 'R'(_), 0'M).
'$ integer_to_digit'(23, r(_),   0'n).
'$ integer_to_digit'(23, 'R'(_), 0'N).
'$ integer_to_digit'(24, r(_),   0'o).
'$ integer_to_digit'(24, 'R'(_), 0'O).
'$ integer_to_digit'(25, r(_),   0'p).
'$ integer_to_digit'(25, 'R'(_), 0'P).
'$ integer_to_digit'(26, r(_),   0'q).
'$ integer_to_digit'(26, 'R'(_), 0'Q).
'$ integer_to_digit'(27, r(_),   0'r).
'$ integer_to_digit'(27, 'R'(_), 0'R).
'$ integer_to_digit'(28, r(_),   0's).
'$ integer_to_digit'(28, 'R'(_), 0'S).
'$ integer_to_digit'(29, r(_),   0't).
'$ integer_to_digit'(29, 'R'(_), 0'T).
'$ integer_to_digit'(30, r(_),   0'u).
'$ integer_to_digit'(30, 'R'(_), 0'U).
'$ integer_to_digit'(31, r(_),   0'v).
'$ integer_to_digit'(31, 'R'(_), 0'V).
'$ integer_to_digit'(32, r(_),   0'w).
'$ integer_to_digit'(32, 'R'(_), 0'W).
'$ integer_to_digit'(33, r(_),   0'x).
'$ integer_to_digit'(33, 'R'(_), 0'X).
'$ integer_to_digit'(34, r(_),   0'y).
'$ integer_to_digit'(34, 'R'(_), 0'Y).
'$ integer_to_digit'(35, r(_),   0'z).
'$ integer_to_digit'(35, 'R'(_), 0'Z).
:- entry(name(A,B),(deref(A),deref(B)),true,(atomic(A),list(B),ground(B)),n).
name(Constant, Chars) :-
	var(Constant), !,
	'$ name *1'(X, Chars), Constant = X.
name(Constant, Chars) :-
	atomic(Constant), !,
	'$ name 1'(Constant, Chars).
name(Constant, Chars) :-
	'$ handle_error'(165, [Constant], name(Constant, Chars)).
:- entry('$ name *1'(A,B),(uninit(A),deref(B)),true,
	 (atomic(A),deref(A),list(B),ground(B)),n).
'$ name *1'(Constant, Chars) :-
	'$ is_proper_chars'(Chars), !,
	'$ name *1 2'(Constant, Chars).
'$ name *1'(_, Chars) :-
	'$ is_partial_chars'(Chars), !,
	'$ handle_error'(500, [], name(_, Chars)).
'$ name *1'(_, Chars) :-
	'$ handle_error'(190, [Chars], name(_, Chars)).
:- entry('$ name 1'(A,B),(deref(A),deref(B)),atomic(A),(list(B),ground(B)),n).
'$ name 1'(Constant, Chars) :-
	'$ is_chars'(Chars), !,
	'$ name 1 *2'(Constant, X), Chars = X.
'$ name 1'(Constant, Chars) :-
	'$ handle_error'(190, [Chars], name(Constant, Chars)).
:- entry('$ name *2'(A,B),(deref(A),uninit(B)),true,
	 (atomic(A),list(B),ground(B)),n).
'$ name *2'(Constant, _) :-
	var(Constant), !,
	'$ handle_error'(500, [], name(Constant, _)).
'$ name *2'(Constant, Chars) :-
	atomic(Constant), !,
	'$ name 1 *2'(Constant, Chars).
'$ name *2'(Constant, _) :-
	'$ handle_error'(165, [Constant], name(Constant, _)).
:- mode('$ name *1 2'(A,B),(uninit(A),deref(B)),(list(B),ground(B)),
	(atomic(A),deref(A)),n).
'$ name *1 2'(Constant, Chars) :-
	'$ number_chars *1 2'(Constant, Chars), !.
'$ name *1 2'(Constant, Chars) :-
	'$ atom_chars *1 2'(Constant, Chars).
:- entry('$ name 1 *2'(A,B),(deref(A),uninit(B)),atomic(A),
	 (list(B),ground(B)),n).
'$ name 1 *2'(Constant, Chars) :-
	number(Constant),
	'$ number_chars 1 *2'(Constant, Chars).
'$ name 1 *2'(Constant, Chars) :-
	atom(Constant),
	'$ atom_chars 1 *2'(Constant, Chars).
:- mode('$ is_chars'(A),deref(A),true,((list(A);var(A)),deref(A)),n).
'$ is_chars'(X) :-
	var(X), !.
'$ is_chars'([]).
'$ is_chars'([C|Cs]) :-
	var(C),
	'$ is_chars'(Cs).
'$ is_chars'([C|Cs]) :-
	nonnegative(C),
	C =< 255,
	'$ is_chars'(Cs).
:- mode('$ is_partial_chars'(A),deref(A),true,((cons(A);var(A)),deref(A)),n).
'$ is_partial_chars'(X) :-
	var(X), !.
'$ is_partial_chars'([X|Xs]) :-
	var(X),
	'$ is_chars'(Xs).
'$ is_partial_chars'([C|Xs]) :-
	nonnegative(C),
	C =< 255,
	'$ is_partial_chars'(Xs).
:- mode('$ is_proper_chars'(A),deref(A),true,((list(A),ground(A)),deref(A)),n).
'$ is_proper_chars'(X) :-
	var(X), !,
	fail.
'$ is_proper_chars'([]).
'$ is_proper_chars'([C|Xs]) :-
	nonnegative(C),
	C =< 255,
	'$ is_proper_chars'(Xs).
:- entry(numbervars(A,B,C),(deref(A),deref(B),deref(C)),true,
	 (ground(A),integer(B),integer(C)),n).
numbervars(Term, FirstVar, LastVar) :-
	var(FirstVar), !,
	'$ handle_error'(500, [], numbervars(Term, FirstVar, LastVar)).
numbervars(Term, FirstVar, LastVar) :-
	integer(FirstVar), !,
	'$ numbervars 2'(Term, FirstVar, LastVar).
numbervars(Term, FirstVar, LastVar) :-
	'$ handle_error'(100, [FirstVar], numbervars(Term, FirstVar, LastVar)).
:- entry('$ numbervars 2'(A,B,C),(deref(A),deref(B),deref(C)),integer(B),
	 (ground(A),integer(C)),n).
'$ numbervars 2'(Term, FirstVar, LastVar) :-
	var(LastVar), !,
	'$ numbervars 2 *3'(Term, FirstVar, X), LastVar = X.
'$ numbervars 2'(Term, FirstVar, LastVar) :-
	integer(LastVar), !,
	'$ numbervars 2 *3'(Term, FirstVar, X), LastVar =:= X.
'$ numbervars 2'(Term, FirstVar, LastVar) :-
	'$ handle_error'(100, [LastVar], numbervars(Term, FirstVar, LastVar)).
:- entry('$ numbervars *3'(A,B,C),(deref(A),deref(B),uninit(C)),true,
	 (ground(A),integer(B),integer(C),deref(C)),n).
'$ numbervars *3'(Term, FirstVar, _) :-
	var(FirstVar), !,
	'$ handle_error'(500, [], numbervars(Term, FirstVar, _)).
'$ numbervars *3'(Term, FirstVar, LastVar) :-
	integer(FirstVar), !,
	'$ numbervars 2 *3'(Term, FirstVar, LastVar).
'$ numbervars *3'(Term, FirstVar, _) :-
	'$ handle_error'(100, [FirstVar], numbervars(Term, FirstVar, _)).
:- entry('$ numbervars 2 *3'(A,B,C),(deref(A),deref(B),uninit(C)),integer(B),
	 (ground(A),integer(C),deref(C)),n).
'$ numbervars 2 *3'(Term, FirstVar, LastVar) :- var(Term), !,
	Term = '$VAR'(FirstVar),
	LastVar is FirstVar + 1.
'$ numbervars 2 *3'(Term, FirstVar, LastVar) :- nonvar(Term), !,
	'$ functor 1 *2 *3'(Term, _, Arity),
	'$ numbervars_args'(0, Arity, Term, FirstVar, LastVar).
:- mode('$ numbervars_args'(A,B,C,D,E),(deref(A),deref(B),deref(C),deref(D),
	uninit(E)),(nonnegative(A),nonnegative(B),nonvar(C),integer(D)),true,
	n).
'$ numbervars_args'(Done, Arity, _, Var, Var) :-
	Done =:= Arity.
'$ numbervars_args'(Done, Arity, Term, Var0, Var) :-
	Done =\= Arity,
	Next is Done+1,
	'$ arg 1 2 *3'(Next, Term, Arg),
	'$ numbervars 2 *3'(Arg, Var0, Var1),
	'$ numbervars_args'(Next, Arity, Term, Var1, Var).
:- entry(copy_term(A,B),(deref(A),deref(B)),true,true,n).
copy_term(Term, Copy) :-
	'$ copy_term *2'(Term, X), Copy = X.
:- entry('$ copy_term *2'(A,B),(deref(A),uninit(B)),true,rderef(B),n).
'$ copy_term *2'(Term, Copy) :-
	'@ make_copy'(Term, X), Copy = X.
:- entry(unix(A),deref(A),true,true,n).
unix(Specifier) :-
	var(Specifier), !,
	'$ handle_error'(500, [], unix(Specifier)).
unix(argv(Args)) :- !,
	( is_list(Args) ->
	    '$ call_foreign'('! prolog_arg_names'(Names)),
	    '$ names_to_args'(Names, Args)
	; '$ handle_error'(175, [Args], unix(argv(Args)))
	).
unix(cd) :- !,
	( '$ call_foreign'('! change_directory'(~, yes)) ->
	    true
	; '$ handle_error'(690, ~, unix(cd))
	).
unix(cd(Directory)) :- !,
	( nonvar(Directory) ->
	    ( atom(Directory) ->
		( '$ call_foreign'('! change_directory'(Directory, yes)) ->
		    true
		; '$ handle_error'(690, Directory, unix(cd(Directory)))
		)
	    ; '$ handle_error'(160, [Directory], unix(cd(Directory)))
	    )
	; '$ handle_error'(500, [], unix(cd(Directory)))
	).
unix(shell) :- !,
	'$ call_foreign'('! execute_shell_command'('', yes)).
unix(shell(Command)) :- !,
	( nonvar(Command) ->
	    ( atom(Command) ->
		'$ call_foreign'('! execute_shell_command'(Command, yes))
	    ; '$ handle_error'(160, [Command], unix(shell(Command)))
	    )
	; '$ handle_error'(500, [], unix(shell(Command)))
	).
unix(system(Command)) :- !,
	( nonvar(Command) ->
	    ( atom(Command) ->
		'$ call_foreign'('! execute_sh_command'(Command, yes))
	    ; '$ handle_error'(160, [Command], unix(system(Command)))
	    )
	; '$ handle_error'(500, [], unix(system(Command)))
	).
unix(Specifier) :-
	'$ handle_error'(410, [Specifier], unix(Specifier)).
:- mode('$ names_to_args'(A,B),deref(B),(list(A),ground(A),rderef(A)),true,n).
'$ names_to_args'([], []).
'$ names_to_args'([Name|Names], [Arg|Args]) :-
	'$ name *1 2'(X, Name), Arg = X,
	'$ names_to_args'(Names, Args).
