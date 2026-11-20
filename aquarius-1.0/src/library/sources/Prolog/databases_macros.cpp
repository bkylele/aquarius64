/*
 * library/sources/Prolog/databases_macros.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"
#include "tags.h"

% '# make_arg_hash_bucket_block'(+FirstInBucket, +LastInBucket, -Bucket)
:- mode('# make_arg_hash_bucket_block'(A,B,C),(deref(A),deref(B),
	uninit_reg(C)),true,(ground(C),rderef(C)),y).
:- macro(('# make_arg_hash_bucket_block'(A,B,C) :-
	move(r(system_heap_next),R0),
	adda(R0,ARG_HASH_BUCKET_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+ARG_HASH_BUCKET_BLOCK_LAST_IN_BUCKET_OFFSET]),
	move(R0,C))).

% '# make_arg_hash_table_block'(-Table)
:- mode('# make_arg_hash_table_block'(A),uninit_reg(A),true,(ground(A),
	rderef(A)),y).
:- macro(('# make_arg_hash_table_block'(A) :-
	move(r(system_heap_next),R0),
	adda(R0,ARG_HASH_TABLE_BLOCK_SIZE,r(system_heap_next)),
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

% '# make_call_block'(+CallTime, -Call)
:- mode('# make_call_block'(A,B),(deref(A),uninit_reg(B)),true,(ground(B),
	rderef(B)),y).
:- macro(('# make_call_block'(A,B) :-
	move(r(call_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,CALL_BLOCK_SIZE,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(call_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+CALL_BLOCK_CALL_TIME_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CALL_BLOCK_CHOICE_POINT_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CALL_BLOCK_RETRY_ADDRESS_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CALL_BLOCK_ITEM_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CALL_BLOCK_NEXT_ITEM_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CALL_BLOCK_PRECEDING_CALL_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CALL_BLOCK_NEXT_CALL_OFFSET]),
	move(R0,B))).

% '# make_clause_block'(+RefId, +BirthTime, +DeathTime,	-Clause)
:- mode('# make_clause_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_clause_block'(A,B,C,D) :-
	move(r(clause_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,CLAUSE_BLOCK_SIZE,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(clause_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_HEAD_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_BODY_OFFSET]),
	pragma(tag(R0,0)),
	move(A,[R0+CLAUSE_BLOCK_REF_ID_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+CLAUSE_BLOCK_BIRTH_TIME_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+CLAUSE_BLOCK_DEATH_TIME_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_REF_ID_HASH_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_CLAUSES_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_PRECEDING_CLAUSE_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_BUCKET_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_PRECEDING_IN_BUCKET_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET]),
	move(R0,D))).

% '# make_clauses_block'(+FirstClause, +LastClause, +Table, +VarArgBucket,
%			 -Clauses)
:- mode('# make_clauses_block'(A,B,C,D,E),(deref(A),deref(B),deref(C),deref(D),
	uninit_reg(E)),true,(ground(E),rderef(E)),y).
:- macro(('# make_clauses_block'(A,B,C,D,E) :-
	move(r(system_heap_next),R0),
	adda(R0,CLAUSES_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+CLAUSES_BLOCK_LAST_CLAUSE_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+CLAUSES_BLOCK_ARG_HASH_TABLE_OFFSET]),
	pragma(tag(R0,0)),
	move(D,[R0+CLAUSES_BLOCK_VAR_ARG_BUCKET_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSES_BLOCK_FIRST_CLAUSE_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSES_BLOCK_LAST_CLAUSE_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+CLAUSES_BLOCK_FIRST_CALL_OFFSET]),
	move(R0,E))).

% '# make_databases_block'(+Type, +Code, +Records, -Databases)
:- mode('# make_databases_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_databases_block'(A,B,C,D) :-
	move(r(system_heap_next),R0),
	adda(R0,DATABASES_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+DATABASES_BLOCK_CODE_STATUS_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+DATABASES_BLOCK_CODE_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+DATABASES_BLOCK_RECORDS_OFFSET]),
	move(R0,D))).

% '# make_integer_key_block'(+Integer, +Records, -IntegerKey)
:- mode('# make_integer_key_block'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# make_integer_key_block'(A,B,C) :-
	move(r(system_heap_next),R0),
	adda(R0,INTEGER_KEY_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+INTEGER_KEY_BLOCK_INTEGER_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+INTEGER_KEY_BLOCK_RECORDS_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET]),
	move(R0,C))).

% '# make_record_block'(+RefId, +BirthTime, +DeathTime, -Record)
:- mode('# make_record_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_record_block'(A,B,C,D) :-
	move(r(record_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,RECORD_BLOCK_SIZE,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(record_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORD_BLOCK_TERM_OFFSET]),
	pragma(tag(R0,0)),
	move(A,[R0+RECORD_BLOCK_REF_ID_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+RECORD_BLOCK_BIRTH_TIME_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+RECORD_BLOCK_DEATH_TIME_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORD_BLOCK_REF_ID_HASH_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORD_BLOCK_RECORD_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORD_BLOCK_RECORDS_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORD_BLOCK_PRECEDING_RECORD_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORD_BLOCK_NEXT_RECORD_OFFSET]),
	move(R0,D))).

% '# make_records_block'(+Key, +FirstRecord, +LastRecord, -Records)
:- mode('# make_records_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_records_block'(A,B,C,D) :-
	move(r(system_heap_next),R0),
	adda(R0,RECORDS_BLOCK_SIZE,r(system_heap_next)),
	pragma(tag(R0,0)),
	move(A,[R0+RECORDS_BLOCK_KEY_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+RECORDS_BLOCK_FIRST_RECORD_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+RECORDS_BLOCK_LAST_RECORD_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORDS_BLOCK_FIRST_RECORD_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORDS_BLOCK_LAST_RECORD_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+RECORDS_BLOCK_FIRST_CALL_OFFSET]),
	move(R0,D))).

% '# make_ref_id_hash_block'(+RefId, +Item, +I, -RefIdHashBlock)
:- mode('# make_ref_id_hash_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_ref_id_hash_block'(A,B,C,D) :-
	move(r(ref_id_hash_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,REF_ID_HASH_BLOCK_SIZE,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(ref_id_hash_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+REF_ID_HASH_BLOCK_REF_ID_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+REF_ID_HASH_BLOCK_ITEM_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+REF_ID_HASH_BLOCK_BUCKET_NUMBER_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+REF_ID_HASH_BLOCK_PRECEDING_IN_BUCKET_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+REF_ID_HASH_BLOCK_NEXT_IN_BUCKET_OFFSET]),
	move(R0,D))).

% '# get_arg_hash_bucket_block_arg'(+Offset, +Bucket, -Arg)
:- mode('# get_arg_hash_bucket_block_arg'(A,B,C),(deref(A),deref(B),
	uninit_reg(C)),true,(ground(C),rderef(C)),y).
:- macro(('# get_arg_hash_bucket_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_arg_hash_table_block_arg'(+Offset, +Table, -Arg)
:- mode('# get_arg_hash_table_block_arg'(A,B,C),(deref(A),deref(B),
	uninit_reg(C)),true,(ground(C),rderef(C)),y).
:- macro(('# get_arg_hash_table_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_call_block_arg'(+Offset, +Call, -Arg)
:- mode('# get_call_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_call_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_clause_block_arg'(+Offset, +Clause, -Arg)
:- mode('# get_clause_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
/*
 * ground(C) may not be true if A =:= CLAUSE_BLOCK_HEAD_OFFSET or
 * CLAUSE_BLOCK_BODY_OFFSET, but it does no harm, and it prevents
 * erroneous dereferences of untagged pointers.
 */
:- macro(('# get_clause_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_clauses_block_arg'(+Offset, +Clauses, -Arg)
:- mode('# get_clauses_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_clauses_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_databases_block_arg'(+Offset, +Databases, -Arg)
:- mode('# get_databases_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_databases_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_integer_key_block_arg'(+Offset, +IntegerKey, -Arg)
:- mode('# get_integer_key_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_integer_key_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_record_block_arg'(+Offset, +Record, -Arg)
:- mode('# get_record_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
/*
 * ground(C) may not be true if A =:= RECORD_BLOCK_TERM_OFFSET, but it does
 * no harm, and it prevents erroneous dereferences of untagged pointers.
 */
:- macro(('# get_record_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_records_block_arg'(+Offset, +Records, -Arg)
:- mode('# get_records_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
/*
 * ground(C) may not be true if A =:= RECORDS_BLOCK_KEY_OFFSET, but it does
 * no harm, and it prevents erroneous dereferences of untagged pointers.
 */
:- macro(('# get_records_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_ref_id_hash_block_arg'(+Offset, +RefIdHashBlock, -Arg)
:- mode('# get_ref_id_hash_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_ref_id_hash_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# set_arg_hash_bucket_block_arg'(+Offset, +Bucket, +Arg)
:- mode('# set_arg_hash_bucket_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),
	true,true,y).
:- macro(('# set_arg_hash_bucket_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_arg_hash_table_block_arg'(+Offset, +Table, +Arg)
:- mode('# set_arg_hash_table_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),
	true,true,y).
:- macro(('# set_arg_hash_table_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_call_block_arg'(+Offset, +Call, +Arg)
:- mode('# set_call_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_call_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_clause_block_arg'(+Offset, +Clause, +Arg)
:- mode('# set_clause_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_clause_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_clauses_block_arg'(+Offset, +Clauses, +Arg)
:- mode('# set_clauses_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_clauses_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_databases_block_arg'(+Offset, +Databases, +Arg)
:- mode('# set_databases_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_databases_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_integer_key_block_arg'(+Offset, +IntegerKey, +Arg)
:- mode('# set_integer_key_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_integer_key_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_record_block_arg'(+Offset, +Record, +Arg)
:- mode('# set_record_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_record_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_records_block_arg'(+Offset, +Records, +Arg)
:- mode('# set_records_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_records_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_ref_id_hash_block_arg'(+Offset, +RefIdHashBlock, +Arg)
:- mode('# set_ref_id_hash_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_ref_id_hash_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# free_call_block'(+Call)
:- mode('# free_call_block'(A),deref(A),true,true,y).
:- macro(('# free_call_block'(A) :-
	pragma(tag(A,0)),
	move(r(call_block_free),[A]),
	move(A,r(call_block_free)))).

% '# free_clause_block'(+Clause)
:- mode('# free_clause_block'(A),deref(A),true,true,y).
:- macro(('# free_clause_block'(A) :-
	pragma(tag(A,0)),
	move(r(clause_block_free),[A]),
	move(A,r(clause_block_free)))).

% '# free_record_block'(+Record)
:- mode('# free_record_block'(A),deref(A),true,true,y).
:- macro(('# free_record_block'(A) :-
	pragma(tag(A,0)),
	move(r(record_block_free),[A]),
	move(A,r(record_block_free)))).

% '# free_ref_id_hash_block'(+RefIdHashBlock)
:- mode('# free_ref_id_hash_block'(A),deref(A),true,true,y).
:- macro(('# free_ref_id_hash_block'(A) :-
	pragma(tag(A,0)),
	move(r(ref_id_hash_block_free),[A]),
	move(A,r(ref_id_hash_block_free)))).

% '# get_integer_key_tree'(-Tree)
:- mode('# get_integer_key_tree'(A),uninit_reg(A),true,(ground(A),rderef(A)),
	y).
:- macro(('# get_integer_key_tree'(A) :-
	move(r(integer_key_tree),A))).

% '# set_integer_key_tree'(+IntegerKey)
:- mode('# set_integer_key_tree'(A),deref(A),true,true,y).
:- macro(('# set_integer_key_tree'(A) :-
	move(A,r(integer_key_tree)))).

% '# get_ref_id_hash_bucket'(+I, -Bucket)
:- mode('# get_ref_id_hash_bucket'(A,B),(deref(A),uninit_reg(B)),true,
	(ground(B),rderef(B)),y).
:- macro(('# get_ref_id_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(ref_id_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move([R0],B))).

% '# set_ref_id_hash_bucket'(+I, +RefIdHashBlock)
:- mode('# set_ref_id_hash_bucket'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# set_ref_id_hash_bucket'(A,B) :-
	ord(integer,A,R0),
	adda(r(ref_id_hash_table),R0,R0),
	pragma(tag(R0,0)),
	move(B,[R0]))).

% '# get_clock'(-Clock)
:- mode('# get_clock'(A),uninit_reg(A),true,(nonnegative(A),deref(A)),y).
:- macro(('# get_clock'(A) :-
	move(r(clock),A))).

% '# get_clock, increment_clock'(-Clock)
:- mode('# get_clock, increment_clock'(A),uninit_reg(A),true,(nonnegative(A),
	deref(A)),y).
:- macro(('# get_clock, increment_clock'(A) :-
	move(r(clock),A),
	add(ti,A,tint^1,r(clock)))).

% Note: This assumes a lot about the word size and integer tag size.
% '# get_maximum_clock'(-MaximumClock)
:- mode('# get_maximum_clock'(A),uninit_reg(A),true,(nonnegative(A),deref(A)),
	y).
:- macro(('# get_maximum_clock'(A) :-
	move(tint^16'3ffffff,A))).
