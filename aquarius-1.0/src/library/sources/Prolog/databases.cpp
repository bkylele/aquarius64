/*
 * library/sources/Prolog/databases.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"



% erase/1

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
	'# get_record_block_arg'(RECORD_BLOCK_BIRTH_TIME_OFFSET,
				 Record,
				 BirthTime),
	'# get_record_block_arg'(RECORD_BLOCK_RECORD_NUMBER_OFFSET,
				 Record,
				 RecordNumber),
	'# get_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
				 Record,
				 Records),
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_CALL_OFFSET,
				  Records,
				  FirstCall),
	'# erase_item'(FirstCall, RecordNumber, BirthTime, record, Record,
		       Records).
'$ erase'(1, Clause) :-
	'# get_clause_block_arg'(CLAUSE_BLOCK_BIRTH_TIME_OFFSET,
				 Clause,
				 BirthTime),
	'# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
				 Clause,
				 ClauseNumber),
	'# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSES_OFFSET,
				 Clause,
				 Clauses),
	'# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
				  Clauses,
				  FirstCall),
	'# erase_item'(FirstCall, ClauseNumber, BirthTime, clause, Clause,
		       Clauses).

:- entry('$ delete_item'(A,B,C),deref(A),((A==record;A==clause),
	 ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ delete_item'(record, Record, Records) :-
	'# get_record_block_arg'(RECORD_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Record,
				 RefIdHashBlock),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock),
	'# get_record_block_arg'(RECORD_BLOCK_PRECEDING_RECORD_OFFSET,
				 Record,
				 PrecedingRecord),
	'# get_record_block_arg'(RECORD_BLOCK_NEXT_RECORD_OFFSET,
				 Record,
				 NextRecord),
	( PrecedingRecord \== 0 ->
	    '# set_record_block_arg'(RECORD_BLOCK_NEXT_RECORD_OFFSET,
				     PrecedingRecord,
				     NextRecord)
	; '# set_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				    Records,
				    NextRecord)
	),
	( NextRecord \== 0 ->
	    '# set_record_block_arg'(RECORD_BLOCK_PRECEDING_RECORD_OFFSET,
				     NextRecord,
				     PrecedingRecord)
	; '# set_records_block_arg'(RECORDS_BLOCK_LAST_RECORD_OFFSET,
				    Records,
				    PrecedingRecord)
	),
	'# free_record_block'(Record).
'$ delete_item'(clause, Clause, Clauses) :-
	'# get_clause_block_arg'(CLAUSE_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Clause,
				 RefIdHashBlock),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock),
	'# get_clause_block_arg'(CLAUSE_BLOCK_PRECEDING_CLAUSE_OFFSET,
				 Clause,
				 PrecedingClause),
	'# get_clause_block_arg'(CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET,
				 Clause,
				 NextClause),
	( PrecedingClause \== 0 ->
	    '# set_clause_block_arg'(CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET,
				     PrecedingClause,
				     NextClause)
	; '# set_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET,
				    Clauses,
				    NextClause)
	),
	( NextClause \== 0 ->
	    '# set_clause_block_arg'(CLAUSE_BLOCK_PRECEDING_CLAUSE_OFFSET,
				     NextClause,
				     PrecedingClause)
	; '# set_clauses_block_arg'(CLAUSES_BLOCK_LAST_CLAUSE_OFFSET,
				    Clauses,
				    PrecedingClause)
	),
	'# get_clause_block_arg'(CLAUSE_BLOCK_BUCKET_OFFSET,
				 Clause,
				 Bucket),
	( Bucket \== 0 ->
	    '# get_clause_block_arg'(CLAUSE_BLOCK_PRECEDING_IN_BUCKET_OFFSET,
				     Clause,
				     PrecedingInBucket),
	    '# get_clause_block_arg'(CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET,
				     Clause,
				     NextInBucket),
	    ( PrecedingInBucket \== 0 ->
		'# set_clause_block_arg'(CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET,
					 PrecedingInBucket,
					 NextInBucket)
	    ; '# set_arg_hash_bucket_block_arg'(
		ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET,
		Bucket,
		NextInBucket)
	    ),
	    ( NextInBucket \== 0 ->
		'# set_clause_block_arg'(
		  CLAUSE_BLOCK_PRECEDING_IN_BUCKET_OFFSET,
		  NextInBucket,
		  PrecedingInBucket)
	    ; '# set_arg_hash_bucket_block_arg'(
		ARG_HASH_BUCKET_BLOCK_LAST_IN_BUCKET_OFFSET,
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
	'# set_record_block_arg'(RECORD_BLOCK_DEATH_TIME_OFFSET,
				 Record,
				 DeathTime),
	'# get_record_block_arg'(RECORD_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Record,
				 RefIdHashBlock),
	'# set_record_block_arg'(RECORD_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Record,
				 0),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock).
'$ erase_item'(clause, Clause) :-
	'# get_clock, increment_clock'(DeathTime),
	'# set_clause_block_arg'(CLAUSE_BLOCK_DEATH_TIME_OFFSET,
				 Clause,
				 DeathTime),
	'# get_clause_block_arg'(CLAUSE_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Clause,
				 RefIdHashBlock),
	'# set_clause_block_arg'(CLAUSE_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Clause,
				 0),
	'$ delete_from_ref_id_hash_table'(RefIdHashBlock).



% instance/2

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
	'# get_record_block_arg'(RECORD_BLOCK_TERM_OFFSET, Record, X),
	'@ make_copy'(X, Term),
	Instance = Term.
'$ instance'(1, Clause, Instance) :-
	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET, Clause, X),
	'@ make_copy'(X, Head),
	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET, Clause, Y),
	'@ continue_copy'(Y, Body),
	Instance = (Head :- Body).



% assert/1, asserta/1, assertz/1, assert/2, asserta/2, assertz/2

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
	'# set_clause_block_arg'(CLAUSE_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Clause,
				 RefIdHashBlock),
	( atom(Head) ->
	    '# get_atom_block'(Head, AtomBlock),
	    '# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
				   AtomBlock,
				   X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ assert'(Position, Clause, Y),
		    '# set_databases_block_arg'(
		      DATABASES_BLOCK_CODE_STATUS_OFFSET,
		      X,
		      CODE_STATUS_DYNAMIC)
		; '# make_clauses_block'(Clause, Clause, 0, 0, Clauses),
		  '# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSES_OFFSET,
					   Clause,
					   Clauses),
		  '# set_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
					      X,
					      Clauses),
		  '# set_databases_block_arg'(
		    DATABASES_BLOCK_CODE_STATUS_OFFSET,
		    X,
		    CODE_STATUS_DYNAMIC)
		)
	    ; '# make_clauses_block'(Clause, Clause, 0, 0, Clauses),
	      '# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSES_OFFSET,
				       Clause,
				       Clauses),
	      '# make_databases_block'(CODE_STATUS_DYNAMIC, Clauses, 0,
				       Databases),
	      '# set_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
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
	    '# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				      FunctorBlock,
				      X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
					    X,
					    Y),
		( Y \== 0 ->
		    ( nonvar(I) ->
			'# get_clauses_block_arg'(
			  CLAUSES_BLOCK_ARG_HASH_TABLE_OFFSET,
			  Y,
			  Table),
			'# get_arg_hash_table_block_arg'(I,
							 Table,
							 Z)
		    ; '# get_clauses_block_arg'(
			CLAUSES_BLOCK_VAR_ARG_BUCKET_OFFSET,
			Y,
			Z),
		      Table=0 % 10.11.92 TG Analyzer bug work-around
		    ),
		    ( Z \== 0 ->
			'$ assert_1'(Position, Clause, Z)
		    ; '# make_arg_hash_bucket_block'(Clause, Clause, Bucket),
		      '# set_clause_block_arg'(CLAUSE_BLOCK_BUCKET_OFFSET,
					       Clause,
					       Bucket),
		      ( nonvar(I) ->
			  '# set_arg_hash_table_block_arg'(I,
							   Table,
							   Bucket)
		      ; '# set_clauses_block_arg'(
			  CLAUSES_BLOCK_VAR_ARG_BUCKET_OFFSET,
			  Y,
			  Bucket)
		      )
		    ),
		    '$ assert'(Position, Clause, Y),
		    '# set_databases_block_arg'(
		      DATABASES_BLOCK_CODE_STATUS_OFFSET,
		      X,
		      CODE_STATUS_DYNAMIC)
		; '# make_arg_hash_bucket_block'(Clause, Clause, Bucket),
		  '# set_clause_block_arg'(CLAUSE_BLOCK_BUCKET_OFFSET,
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
		  '# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSES_OFFSET,
					   Clause,
					   Clauses),
		  '# set_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
					      X,
					      Clauses),
		  '# set_databases_block_arg'(
		    DATABASES_BLOCK_CODE_STATUS_OFFSET,
		    X,
		    CODE_STATUS_DYNAMIC)
		)
	    ; '# make_arg_hash_bucket_block'(Clause, Clause, Bucket),
	      '# set_clause_block_arg'(CLAUSE_BLOCK_BUCKET_OFFSET,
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
	      '# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSES_OFFSET,
				       Clause,
				       Clauses),
	      '# make_databases_block'(CODE_STATUS_DYNAMIC, Clauses, 0,
				       Databases),
	      '# set_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
					FunctorBlock,
					Databases)
	    )
	),
	'@ make_firm_copy'(Head, FirmHead),
	'# set_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
				 Clause,
				 FirmHead),
	'@ continue_firm_copy'(Body, FirmBody),
	'# set_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
				 Clause,
				 FirmBody).

:- mode('$ assert'(A,B,C),deref(A),
	((A==a;A==z),ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ assert'(a, Clause, Clauses) :-
	'# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CLAUSE_NUMBER_OFFSET,
				  Clauses,
				  FirstClauseNumber),
	ClauseNumber is FirstClauseNumber-1,
	'# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
				 Clause,
				 ClauseNumber),
	'# set_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CLAUSE_NUMBER_OFFSET,
				  Clauses,
				  ClauseNumber),
	'# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET,
				  Clauses,
				  FirstClause),
	( FirstClause \== 0 ->
	    '# set_clause_block_arg'(CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET,
				     Clause,
				     FirstClause),
	    '# set_clause_block_arg'(CLAUSE_BLOCK_PRECEDING_CLAUSE_OFFSET,
				     FirstClause,
				     Clause)
	; '# set_clauses_block_arg'(CLAUSES_BLOCK_LAST_CLAUSE_OFFSET,
				    Clauses,
				    Clause)
	),
	'# set_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET,
				  Clauses,
				  Clause),
	'# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSES_OFFSET,
				 Clause,
				 Clauses).
'$ assert'(z, Clause, Clauses) :-
	'# get_clauses_block_arg'(CLAUSES_BLOCK_LAST_CLAUSE_NUMBER_OFFSET,
				  Clauses,
				  LastClauseNumber),
	ClauseNumber is LastClauseNumber+1,
	'# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
				 Clause,
				 ClauseNumber),
	'# set_clauses_block_arg'(CLAUSES_BLOCK_LAST_CLAUSE_NUMBER_OFFSET,
				  Clauses,
				  ClauseNumber),
	'# get_clauses_block_arg'(CLAUSES_BLOCK_LAST_CLAUSE_OFFSET,
				  Clauses,
				  LastClause),
	( LastClause \== 0 ->
	    '# set_clause_block_arg'(CLAUSE_BLOCK_PRECEDING_CLAUSE_OFFSET,
				     Clause,
				     LastClause),
	    '# set_clause_block_arg'(CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET,
				     LastClause,
				     Clause)
	; '# set_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET,
				    Clauses,
				    Clause)
	),
	'# set_clauses_block_arg'(CLAUSES_BLOCK_LAST_CLAUSE_OFFSET,
				  Clauses,
				  Clause),
	'# set_clause_block_arg'(CLAUSE_BLOCK_CLAUSES_OFFSET,
				 Clause,
				 Clauses).

:- mode('$ assert_1'(A,B,C),deref(A),
	((A==a;A==z),ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ assert_1'(a, Clause, Bucket) :-
	'# get_arg_hash_bucket_block_arg'(
	  ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET,
	  Bucket,
	  FirstInBucket),
	( FirstInBucket \== 0 ->
	    '# set_clause_block_arg'(CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET,
				     Clause,
				     FirstInBucket),
	    '# set_clause_block_arg'(CLAUSE_BLOCK_PRECEDING_IN_BUCKET_OFFSET,
				     FirstInBucket,
				     Clause)
	; '# set_arg_hash_bucket_block_arg'(
	    ARG_HASH_BUCKET_BLOCK_LAST_IN_BUCKET_OFFSET,
	    Bucket,
	    Clause)
	),
	'# set_arg_hash_bucket_block_arg'(
	  ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET,
	  Bucket,
	  Clause),
	'# set_clause_block_arg'(CLAUSE_BLOCK_BUCKET_OFFSET,
				 Clause,
				 Bucket).
'$ assert_1'(z, Clause, Bucket) :-
	'# get_arg_hash_bucket_block_arg'(
	  ARG_HASH_BUCKET_BLOCK_LAST_IN_BUCKET_OFFSET,
	  Bucket,
	  LastInBucket),
	( LastInBucket \== 0 ->
	    '# set_clause_block_arg'(CLAUSE_BLOCK_PRECEDING_IN_BUCKET_OFFSET,
				     Clause,
				     LastInBucket),
	    '# set_clause_block_arg'(CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET,
				     LastInBucket,
				     Clause)
	; '# set_arg_hash_bucket_block_arg'(
	    ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET,
	    Bucket,
	    Clause)
	),
	'# set_arg_hash_bucket_block_arg'(
	  ARG_HASH_BUCKET_BLOCK_LAST_IN_BUCKET_OFFSET,
	  Bucket,
	  Clause),
	'# set_clause_block_arg'(CLAUSE_BLOCK_BUCKET_OFFSET,
				 Clause,
				 Bucket).



% clause/2, clause/3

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
	'# get_clause_block_arg'(CLAUSE_BLOCK_BIRTH_TIME_OFFSET,
				 Clause,
				 BirthTime),
	BirthTime < CallTime,
	'# get_clause_block_arg'(CLAUSE_BLOCK_DEATH_TIME_OFFSET,
				 Clause,
				 DeathTime),
	CallTime =< DeathTime,
	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
				 Clause,
				 FirmHead),
	'@ make_copy'(FirmHead, X), Head = X,
	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
				 Clause,
				 FirmBody),
	'@ continue_copy'(FirmBody, Y), Body = Y.
/*
 * WARNING: The preceding eight lines assume garbage collection never occurs
 * during general unification, else confusion could result between the calls
 * to '@ make_copy'/2 and '@ continue_copy'/2.  If this assumption is not
 * satisfied, this sequence should be reordered to the less efficient form:
 * 	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
 * 				 Clause,
 * 				 FirmHead),
 * 	'@ make_copy'(FirmHead, X),
 * 	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
 * 				 Clause,
 * 				 FirmBody),
 * 	'@ continue_copy'(FirmBody, Y),
 *	Head = X,
 *	Body = Y.
 */



% retract/1

:- entry(retract(A),deref(A),true,(atom(A);structure(A)),n).
retract(Clause) :-
	'$ is_legal_dynamic_clause'(Clause, Head, Body, retract(Clause)),
	'# clause 1 *2 *3'(Head, X, RefId), Body = X,
	'$ erase 1'(RefId).



% retractall/1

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



% abolish/1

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



% abolish/2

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
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
				    Databases,
				    Clauses),
	Clauses \== 0, !,
	( '# nonindexed_clause'(Head, _, RefId, Clauses),
	  '$ erase 1'(RefId),
	  fail
	; '# set_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				      Databases,
				      CODE_STATUS_UNDEFINED)
	).
'$ abolish'(Head) :-
	structure(Head),
	'# get_structure_functor'(Head, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
				    Databases,
				    Clauses),
	Clauses \== 0, !,
	( '# nonindexed_clause'(Head, _, RefId, Clauses),
	  '$ erase 1'(RefId),
	  fail
	; '# set_databases_block_arg'(DATABASES_BLOCK_CODE_STATUS_OFFSET,
				      Databases,
				      CODE_STATUS_UNDEFINED)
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



% recorda/3, recordz/3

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
	'# set_record_block_arg'(RECORD_BLOCK_REF_ID_HASH_BLOCK_OFFSET,
				 Record,
				 RefIdHashBlock),
	( integer(Key) ->
	    '# get_integer_key_tree'(Tree),
	    '$ integer_key_record'(Tree, _, 0, Key, Record, Position)
	; atom(Key) ->
	    '# get_atom_block'(Key, AtomBlock),
	    '# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
				   AtomBlock,
				   X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ record'(Position, Record, Y)
		; '# make_records_block'(Key, Record, Record, Records),
		  '# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
					   Record,
					   Records),
		  '# set_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
					      X,
					      Records)
		)
	    ; '# make_records_block'(Key, Record, Record, Records),
	      '# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
				       Record,
				       Records),
	      '# make_databases_block'(CODE_STATUS_UNDEFINED, 0, Records,
				       Databases),
	      '# set_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
				     AtomBlock,
				     Databases)
	    )
	; structure(Key) ->
	    '# get_structure_functor'(Key, Functor),
	    '# get_functor_block'(Functor, FunctorBlock),
	    '# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				      FunctorBlock,
				      X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ record'(Position, Record, Y)
		; '# make_firm_structure'(Functor, SignificantKey),
	  	  '# make_records_block'(SignificantKey, Record, Record,
					 Records),
		  '# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
					   Record,
					   Records),
		  '# set_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
					      X,
					      Records)
		)
	    ; '# make_firm_structure'(Functor, SignificantKey),
	      '# make_records_block'(SignificantKey, Record, Record, Records),
	      '# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
				       Record,
				       Records),
	      '# make_databases_block'(CODE_STATUS_UNDEFINED, 0, Records,
				       Databases),
	      '# set_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
					FunctorBlock,
					Databases)
	    )
	; cons(Key) ->
	    '# make_functor'(., 2, Functor),
	    '# get_functor_block'(Functor, FunctorBlock),
	    '# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				      FunctorBlock,
				      X),
	    ( X \== 0 ->
		'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
					    X,
					    Y),
		( Y \== 0 ->
		    '$ record'(Position, Record, Y)
		; '@ make_firm_copy'([_|_], SignificantKey),
		  '# make_records_block'(SignificantKey, Record, Record,
					 Records),
		  '# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
					   Record,
					   Records),
		  '# set_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
					      X,
					      Records)
		)
	    ; '@ make_firm_copy'([_|_], SignificantKey),
	      '# make_records_block'(SignificantKey, Record, Record, Records),
	      '# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
				       Record,
				       Records),
	      '# make_databases_block'(CODE_STATUS_UNDEFINED, 0, Records,
				       Databases),
	      '# set_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
					FunctorBlock,
					Databases)
	    )
	),
	'@ make_firm_copy'(Term, FirmTerm),
	'# set_record_block_arg'(RECORD_BLOCK_TERM_OFFSET,
				 Record,
				 FirmTerm).

:- mode('$ integer_key_record'(A,B,C,D,E,F),(deref(D),deref(F)),
	(ground(A),rderef(A),ground(C),rderef(C),integer(D),
	ground(E),rderef(E),(F==a;F==z)),true,n).
'$ integer_key_record'(IntegerKey, Branch, PrecedingIntegerKey, Integer,
		       Record, _) :-
	IntegerKey == 0, !,
	'# make_records_block'(Integer, Record, Record, Records),
	'# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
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
	'# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_INTEGER_OFFSET,
				      IntegerKey,
				      Integer1), 
	( Integer =:= Integer1 ->
	  '# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_RECORDS_OFFSET,
					IntegerKey,
					Records),
	  '$ record'(Position, Record, Records)
	; Integer < Integer1 ->
	  '# get_integer_key_block_arg'(
	    INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET,
	    IntegerKey,
	    LeftIntegerKey),
	  '$ integer_key_record'(LeftIntegerKey,
				 INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET,
				 IntegerKey, Integer, Record, Position)
	; % Integer > Integer1 ->
	  '# get_integer_key_block_arg'(
	    INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET,
	    IntegerKey,
	    RightIntegerKey),
	  '$ integer_key_record'(RightIntegerKey,
				 INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET,
				 IntegerKey, Integer, Record, Position)
	).

:- mode('$ record'(A,B,C),deref(A),
	((A==a;A==z),ground(B),rderef(B),ground(C),rderef(C)),true,n).
'$ record'(a, Record, Records) :-
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_NUMBER_OFFSET,
				  Records,
				  FirstRecordNumber),
	RecordNumber is FirstRecordNumber-1,
	'# set_record_block_arg'(RECORD_BLOCK_RECORD_NUMBER_OFFSET,
				 Record,
				 RecordNumber),
	'# set_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_NUMBER_OFFSET,
				  Records,
				  RecordNumber),
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				  Records,
				  FirstRecord),
	( FirstRecord \== 0 ->
	    '# set_record_block_arg'(RECORD_BLOCK_NEXT_RECORD_OFFSET,
				     Record,
				     FirstRecord),
	    '# set_record_block_arg'(RECORD_BLOCK_PRECEDING_RECORD_OFFSET,
				     FirstRecord,
				     Record)
	; '# set_records_block_arg'(RECORDS_BLOCK_LAST_RECORD_OFFSET,
				    Records,
				    Record)
	),
	'# set_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				  Records,
				  Record),
	'# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
				 Record,
				 Records).
'$ record'(z, Record, Records) :-
	'# get_records_block_arg'(RECORDS_BLOCK_LAST_RECORD_NUMBER_OFFSET,
				  Records,
				  LastRecordNumber),
	RecordNumber is LastRecordNumber+1,
	'# set_record_block_arg'(RECORD_BLOCK_RECORD_NUMBER_OFFSET,
				 Record,
				 RecordNumber),
	'# set_records_block_arg'(RECORDS_BLOCK_LAST_RECORD_NUMBER_OFFSET,
				  Records,
				  RecordNumber),
	'# get_records_block_arg'(RECORDS_BLOCK_LAST_RECORD_OFFSET,
				  Records,
				  LastRecord),
	( LastRecord \== 0 ->
	    '# set_record_block_arg'(RECORD_BLOCK_PRECEDING_RECORD_OFFSET,
				     Record,
				     LastRecord),
	    '# set_record_block_arg'(RECORD_BLOCK_NEXT_RECORD_OFFSET,
				     LastRecord,
				     Record)
	; '# set_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				    Records,
				    Record)
	),
	'# set_records_block_arg'(RECORDS_BLOCK_LAST_RECORD_OFFSET,
				  Records,
				  Record),
	'# set_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
				 Record,
				 Records).



% recorded/3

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
	'# get_record_block_arg'(RECORD_BLOCK_BIRTH_TIME_OFFSET,
				 Record,
				 BirthTime),
	BirthTime < CallTime,
	'# get_record_block_arg'(RECORD_BLOCK_DEATH_TIME_OFFSET,
				 Record,
				 DeathTime),
	CallTime =< DeathTime,
	'# get_record_block_arg'(RECORD_BLOCK_RECORDS_OFFSET,
				 Record,
				 Records),
	'# get_records_block_arg'(RECORDS_BLOCK_KEY_OFFSET,
				  Records,
				  FirmKey),
	'@ make_copy'(FirmKey, X), Key = X,
	'# get_record_block_arg'(RECORD_BLOCK_TERM_OFFSET,
				 Record,
				 FirmTerm),
	'@ make_copy'(FirmTerm, Y), Term = Y.

:- entry('$ integer_key_recorded'(A,B,C,D),(deref(B),uninit(C),uninit(D)),
	 (ground(A),rderef(A),integer(B)),true,n).
'$ integer_key_recorded'(IntegerKey, Integer, Term, RefId) :-
	'# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_INTEGER_OFFSET,
				      IntegerKey,
				      Integer1),
	( Integer =:= Integer1 ->
	    '# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_RECORDS_OFFSET,
					  IntegerKey,
					  Records),
	    Records \== 0,
	    '# recorded'(Term, RefId, Records)
	; Integer < Integer1 ->
	    '# get_integer_key_block_arg'(
	      INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET,
	      IntegerKey,
	      LeftIntegerKey),
	    LeftIntegerKey \== 0,
	    '$ integer_key_recorded'(LeftIntegerKey, Integer, Term, RefId)
	; % Integer > Integer1 ->
	    '# get_integer_key_block_arg'(
	      INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET,
	      IntegerKey,
	      RightIntegerKey),
	    RightIntegerKey \== 0,
	    '$ integer_key_recorded'(RightIntegerKey, Integer, Term, RefId)
	).



% current_key/2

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
	( '# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
				 AtomBlock,
				 Databases),
	  Databases \== 0,
	  '# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
				      Databases,
				      Records),
	  Records \== 0,
	  '# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				    Records,
				    FirstRecord),
	  FirstRecord \== 0,
	  KeyTerm = KeyName
	; '# get_atom_block_arg'(ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET,
				 AtomBlock,
				 FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ current_key 1 *2'(FirstFunctorBlock, KeyName, KeyTerm)
	).

:- mode('$ integer_key_tree_traverse'(A,B),uninit(B),(ground(A),rderef(A)),
	(integer(B),deref(B)),n).
'$ integer_key_tree_traverse'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_RECORDS_OFFSET,
				      IntegerKey,
				      Records),
	Records \== 0,
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	'# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_INTEGER_OFFSET,
				      IntegerKey,
				      X), Integer = X.
'$ integer_key_tree_traverse'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(
	  INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET,
	  IntegerKey,
	  LeftIntegerKey),
	LeftIntegerKey \== 0,
	'$ integer_key_tree_traverse'(LeftIntegerKey, Integer).
'$ integer_key_tree_traverse'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(
	  INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET,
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
	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
			       AtomBlock,
			       Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	KeyName = KeyTerm.
'$ current_key *1 2'(KeyName, KeyTerm) :-
	structure(KeyTerm),
	'# get_structure_functor'(KeyTerm, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	'# get_functor_atom'(Functor, X), KeyName = X.
'$ current_key *1 2'(KeyName, KeyTerm) :-
	cons(KeyTerm),
	'# make_functor'(., 2, Functor),
	'# get_functor_block'(Functor, FunctorBlock),
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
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
	( '# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
				 AtomBlock,
				 Databases),
	  Databases \== 0,
	  '# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
				      Databases,
				      Records),
	  Records \== 0,
	  '# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				    Records,
				    FirstRecord),
	  FirstRecord \== 0,
	  KeyTerm = KeyName
	; '# get_atom_block_arg'(ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET,
				 AtomBlock,
				 FirstFunctorBlock),
	  FirstFunctorBlock \== 0,
	  '$ current_key 1 *2'(FirstFunctorBlock, KeyName, KeyTerm)
	).

:- mode('$ current_key 1 *2'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),atom(B)),(compound(C),rderef(C)),n).
'$ current_key 1 *2'(FunctorBlock, KeyName, KeyTerm) :-
	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
				  FunctorBlock,
				  Databases),
	Databases \== 0,
	'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
				    Databases,
				    Records),
	Records \== 0,
	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				  Records,
				  FirstRecord),
	FirstRecord \== 0,
	'# get_functor_block_arg'(FUNCTOR_BLOCK_ARITY_OFFSET,
				  FunctorBlock,
				  Arity),
	( KeyName == '.', Arity =:= 2 ->
	    KeyTerm = [_|_]
	; '# make_functor'(KeyName, Arity, Functor),
	  '# make_structure'(Functor, X), KeyTerm = X
	).
'$ current_key 1 *2'(FunctorBlock, KeyName, KeyTerm) :-
	'# get_functor_block_arg'(FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET,
				  FunctorBlock,
				  NextFunctorBlock),
	NextFunctorBlock \== 0,
	'$ current_key 1 *2'(NextFunctorBlock, KeyName, KeyTerm).

:- mode('$ current_integer_key'(A,B),deref(B),(ground(A),rderef(A),integer(B)),
	true,n).
'$ current_integer_key'(IntegerKey, Integer) :-
	'# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_INTEGER_OFFSET,
				      IntegerKey,
				      Integer1),
	( Integer =:= Integer1 ->
	    '# get_integer_key_block_arg'(INTEGER_KEY_BLOCK_RECORDS_OFFSET,
					  IntegerKey,
					  Records),
	    Records \== 0,
	    '# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
				      Records,
				      FirstRecord),
	    FirstRecord \== 0
	; Integer < Integer1 ->
	    '# get_integer_key_block_arg'(
	      INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET,
	      IntegerKey,
	      LeftIntegerKey),
	    LeftIntegerKey \== 0,
	    '$ current_integer_key'(LeftIntegerKey, Integer)
	; % Integer > Integer1 ->
	    '# get_integer_key_block_arg'(
	      INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET,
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
	I is RefId /\ REF_ID_HASH_TABLE_SIZE_MINUS_1,
	'# get_ref_id_hash_bucket'(I, Bucket),
	'# make_ref_id_hash_block'(RefId, Item, I, X),
	RefIdHashBlock = X,
	( Bucket \== 0 ->
	    '# set_ref_id_hash_block_arg'(
	      REF_ID_HASH_BLOCK_NEXT_IN_BUCKET_OFFSET,
	      RefIdHashBlock,
	      Bucket),
	    '# set_ref_id_hash_block_arg'(
	      REF_ID_HASH_BLOCK_PRECEDING_IN_BUCKET_OFFSET,
	      Bucket,
	      RefIdHashBlock)
	; true
	),
	'# set_ref_id_hash_bucket'(I, RefIdHashBlock).


:- mode('$ find_in_ref_id_hash_table'(A,B),(deref(A),uninit(B)),nonnegative(A),
	(ground(B),rderef(B)),n).
'$ find_in_ref_id_hash_table'(RefId, Item) :-
	I is RefId /\ REF_ID_HASH_TABLE_SIZE_MINUS_1,
	'# get_ref_id_hash_bucket'(I, Bucket),
	( Bucket \== 0 ->
	    '$ find_in_ref_id_hash_table'(Bucket, RefId, Item)
	).

:- mode('$ find_in_ref_id_hash_table'(A,B,C),(deref(B),uninit(C)),
	(ground(A),rderef(A),nonnegative(B)),(ground(C),rderef(C)),n).
'$ find_in_ref_id_hash_table'(RefIdHashBlock, RefId, Item) :-
	'# get_ref_id_hash_block_arg'(REF_ID_HASH_BLOCK_REF_ID_OFFSET,
				      RefIdHashBlock,
				      X), RefId =:= X, !,
	'# get_ref_id_hash_block_arg'(REF_ID_HASH_BLOCK_ITEM_OFFSET,
				      RefIdHashBlock,
				      Y), Item = Y.
'$ find_in_ref_id_hash_table'(RefIdHashBlock, RefId, Item) :-
	'# get_ref_id_hash_block_arg'(REF_ID_HASH_BLOCK_NEXT_IN_BUCKET_OFFSET,
				      RefIdHashBlock,
				      NextRefIdHashBlock),
	( NextRefIdHashBlock \== 0 ->
	    '$ find_in_ref_id_hash_table'(NextRefIdHashBlock, RefId, Item)
	).


:- mode('$ delete_from_ref_id_hash_table'(A),true,(ground(A),rderef(A)),true,
	n).
'$ delete_from_ref_id_hash_table'(RefIdHashBlock) :-
	'# get_ref_id_hash_block_arg'(
	  REF_ID_HASH_BLOCK_NEXT_IN_BUCKET_OFFSET,
	  RefIdHashBlock,
	  NextRefIdHashBlock),
	'# get_ref_id_hash_block_arg'(
	  REF_ID_HASH_BLOCK_PRECEDING_IN_BUCKET_OFFSET,
	  RefIdHashBlock,
	  PrecedingRefIdHashBlock),
	( PrecedingRefIdHashBlock \== 0 ->
	    '# set_ref_id_hash_block_arg'(
	      REF_ID_HASH_BLOCK_NEXT_IN_BUCKET_OFFSET,
	      PrecedingRefIdHashBlock,
	      NextRefIdHashBlock)
	; '# get_ref_id_hash_block_arg'(REF_ID_HASH_BLOCK_BUCKET_NUMBER_OFFSET,
					RefIdHashBlock,
					I),
	  '# set_ref_id_hash_bucket'(I, NextRefIdHashBlock)
	),
	( NextRefIdHashBlock \== 0 ->
	    '# set_ref_id_hash_block_arg'(
	      REF_ID_HASH_BLOCK_PRECEDING_IN_BUCKET_OFFSET,
	      NextRefIdHashBlock,
	      PrecedingRefIdHashBlock)
	; true
	),
	'# free_ref_id_hash_block'(RefIdHashBlock).



:- entry('$ delete_call'(A,B,C,D),deref(A),((A==record;A==clause),
	 ground(B),rderef(B),ground(C),rderef(C),ground(D),rderef(D)),true,n).
'$ delete_call'(record, Call, NextCall, Records) :-
	'# get_call_block_arg'(CALL_BLOCK_PRECEDING_CALL_OFFSET,
			       Call,
			       PrecedingCall),
	( PrecedingCall \== 0 ->
	    '# set_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
				   PrecedingCall,
				   NextCall)
	; '# set_records_block_arg'(RECORDS_BLOCK_FIRST_CALL_OFFSET,
				    Records,
				    NextCall)
	),
	( NextCall \== 0 ->
	    '# set_call_block_arg'(CALL_BLOCK_PRECEDING_CALL_OFFSET,
				   NextCall,
				   PrecedingCall)	
	; true
	),
	'# free_call_block'(Call).
'$ delete_call'(clause, Call, NextCall, Clauses) :-
	'# get_call_block_arg'(CALL_BLOCK_PRECEDING_CALL_OFFSET,
			       Call,
			       PrecedingCall),
	( PrecedingCall \== 0 ->
	    '# set_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
				   PrecedingCall,
				   NextCall)
	; '# set_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
				    Clauses,
				    NextCall)
	),
	( NextCall \== 0 ->
	    '# set_call_block_arg'(CALL_BLOCK_PRECEDING_CALL_OFFSET,
				   NextCall,
				   PrecedingCall)	
	; true
	),
	'# free_call_block'(Call).
