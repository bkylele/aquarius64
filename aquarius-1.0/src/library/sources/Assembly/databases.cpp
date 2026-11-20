/*
 * library/sources/Assembly/databases.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"
#include "tags.h"

:- bam_input.

% '# erase_item'(+Call, +ItemNumber, +BirthTime, +ItemType, +Item, +Items)
% :- mode('# erase_item'(A,B,C,D,E,F),(deref(B),deref(C),deref(D)),
%	  (ground(A),rderef(A),integer(B),nonnegative(C),
%	  (D==record;D==clause),ground(E),rderef(E)),true,n).
% '# erase_item'/6 is compiled by hand from '$ erase_item'/6:
% '$ erase_item'(Call, _, _, ItemType, Item, Items) :-
%	Call == 0, !, % empty call stack
%	'$ delete_item'(ItemType, Item, Items).
% '$ erase_item'(Call, ItemNumber, BirthTime, ItemType, Item, Items) :-
%	'@ get_choice_point'(ChoicePoint),
%	'# get_call_block_arg'(CALL_BLOCK_CHOICE_POINT_OFFSET,
%			       Call,
%			       ChoicePoint1),
%	(  '# compare_addresses'(ChoicePoint, ChoicePoint1, X), X == <
%	;  '@ get_retry_address'(ChoicePoint1, RetryAddress1),
%	   '# get_call_block_arg'(CALL_BLOCK_RETRY_ADDRESS_OFFSET,
%				  Call,
%				  RetryAddress),
%	   '# compare_addresses'(RetryAddress, RetryAddress1, X), X \== =
%	), !, % Call not alive
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%			       Call,
%			       NextCall),
%	'$ delete_call'(ItemType, Call, NextCall, Items),
%	'$ erase_item'(NextCall, ItemNumber, BirthTime, ItemType, Item, Items).
% '$ erase_item'(Call, ItemNumber, BirthTime, ItemType, Item, Items) :-
%	'# get_call_block_arg'(CALL_BLOCK_ITEM_NUMBER_OFFSET,
%			       Call,
%			       ItemNumber1),
%	ItemNumber =< ItemNumber1, !, % Item not within scope of potential
%				      % backtracking for Call
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%			       Call,
%			       NextCall),
%	'$ erase_item'(NextCall, ItemNumber, BirthTime, ItemType, Item, Items).
% '$ erase_item'(Call, _, BirthTime, ItemType, Item, Items) :-
%	'# get_call_block_arg'(CALL_BLOCK_CALL_TIME_OFFSET,
%			       Call,
%			       CallTime),
%	BirthTime >= CallTime, !, % Item not alive for Call or any call lower
%				  % down in call stack
%	'$ delete_item'(ItemType, Item, Items).
% '$ erase_item'(_, _, _, ItemType, Item, _) :- % cannot delete Item
%	'$ erase_item'(ItemType, Item).

procedure('# erase_item'/6).
	entry('# erase_item'/6,6).
	equal(r(0),tint^0,l('# erase_item'/6,1)).
	move(r(3),r(0)).
	move(r(4),r(1)).
	move(r(5),r(2)).
	jump('$ delete_item'/3).
label(l('# erase_item'/6,1)).
	move(r(0),r(6)).
	move(r(1),r(7)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(6),0)).
	move([r(6)+CALL_BLOCK_CHOICE_POINT_OFFSET],r(1)).
	jump(nt,ltu,r(0),r(1),l('# erase_item'/6,2)).
	move(r(1),r(0)).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(6),0)).
	move([r(6)+CALL_BLOCK_RETRY_ADDRESS_OFFSET],r(0)).
	jump(nt,eq,r(0),r(1),l('# erase_item'/6,3)).
label(l('# erase_item'/6,2)).
	allocate(6).
	move(r(2),p(0)).
	move(r(3),r(0)).
	move(r(0),p(1)).
	move(r(4),p(2)).
	move(r(5),r(3)).
	move(r(3),p(3)).
	move(r(6),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	move(r(2),p(4)).
	move(r(7),p(5)).
	call('$ delete_call'/4).
	move(p(4),r(0)).
	move(p(5),r(1)).
	move(p(0),r(2)).
	move(p(1),r(3)).
	move(p(2),r(4)).
	move(p(3),r(5)).
	deallocate(6).
	jump('# erase_item'/6).
label(l('# erase_item'/6,3)).
	move(r(6),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+CALL_BLOCK_ITEM_NUMBER_OFFSET],r(1)).
	jump(ti,gts,r(7),r(1),l('# erase_item'/6,4)).
	pragma(tag(r(0),0)).
	move([r(0)+CALL_BLOCK_NEXT_CALL_OFFSET],r(0)).
	move(r(7),r(1)).
	jump('# erase_item'/6).
label(l('# erase_item'/6,4)).
	pragma(tag(r(0),0)).
	move([r(0)+CALL_BLOCK_CALL_TIME_OFFSET],r(1)).
	jump(ti,lts,r(2),r(1),l('# erase_item'/6,5)).
	move(r(3),r(0)).
	move(r(4),r(1)).
	move(r(5),r(2)).
	jump('$ delete_item'/3).
label(l('# erase_item'/6,5)).
	move(r(3),r(0)).
	move(r(4),r(1)).
	jump('$ erase_item'/2).

% '# clause 1 *2 *3'(+Head, -Body, -RefId)
% :- mode('# clause 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),
%	  (atom(A);structure(A)),(rderef(B),nonnegative(C),deref(C)),n).
% '# clause 1 *2 *3'/3 is compiled by hand from '$ clause 1 *2 *3'/3:
% '$ clause 1 *2 *3'(Head, Body, RefId) :-
%	atom(Head),
%	'# get_atom_block'(Head, AtomBlock),
%	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
%			       AtomBlock,
%			       Databases),
%	Databases \== 0,
%	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
%				    Databases,
%				    Clauses),
%	Clauses \== 0,
%	'# nonindexed_clause'(Head, Body, RefId, Clauses).
% '$ clause 1 *2 *3'(Head, Body, RefId) :-
%	structure(Head),
%	'# get_structure_functor'(Head, Functor),
%	'# get_functor_block'(Functor, FunctorBlock),
%	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
%				  FunctorBlock,
%				  Databases),
%	Databases \== 0,
%	'# get_databases_block_arg'(DATABASES_BLOCK_CODE_OFFSET,
%				    Databases,
%				    Clauses),
%	Clauses \== 0,
%	'# get_structure_arg'(1, Head, Arg),
%	( var(Arg) ->
%	    '# nonindexed_clause'(Head, Body, RefId, Clauses)
%	; '# hash_arg'(Arg, I),
%	  '# indexed_clause'(Head, Body, RefId, Clauses, I)
%	).

procedure('# clause 1 *2 *3'/3).
	entry('# clause 1 *2 *3'/3,3).
#if BAM_MODS
	switch(r(0),[tatm-l('# clause 1 *2 *3'/3,10)],
		l('# clause 1 *2 *3'/3,2)).
label(l('# clause 1 *2 *3'/3,10)).
#else
	test(ne,tatm,r(0),l('# clause 1 *2 *3'/3,2)).
#endif
	move(r(0),r(3)).
	ord(atom,r(3),r(3)).
	adda(r(atom_table),r(3),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)],r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+ATOM_BLOCK_DATABASES_OFFSET],r(3)).
	equal(r(3),tint^0,l('# clause 1 *2 *3'/3,1)).
	fail.
label(l('# clause 1 *2 *3'/3,1)).
	pragma(tag(r(3),0)).
	move([r(3)+DATABASES_BLOCK_CODE_OFFSET],r(3)).
	equal(r(3),tint^0,'# nonindexed_clause'/4).
	fail.
label(l('# clause 1 *2 *3'/3,2)).
	move(r(0),r(3)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(3)).
	ord(arity,r(3),r(4)).
	val(tint,r(4),r(4)).
	ord(atom,r(3),r(3)).
	adda(r(atom_table),r(3),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)],r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET],r(3)).
label(l('# clause 1 *2 *3'/3,3)).
	pragma(tag(r(3),0)).
	move([r(3)+FUNCTOR_BLOCK_ARITY_OFFSET],r(5)).
	jump(ti,eq,r(4),r(5),l('# clause 1 *2 *3'/3,4)).
	pragma(tag(r(3),0)).
	move([r(3)+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET],r(3)).
	jump(l('# clause 1 *2 *3'/3,3)).
label(l('# clause 1 *2 *3'/3,4)).
	pragma(tag(r(3),0)).
	move([r(3)+FUNCTOR_BLOCK_DATABASES_OFFSET],r(3)).
	equal(r(3),tint^0,l('# clause 1 *2 *3'/3,5)).
	fail.
label(l('# clause 1 *2 *3'/3,5)).
	pragma(tag(r(3),0)).
	move([r(3)+DATABASES_BLOCK_CODE_OFFSET],r(3)).
	equal(r(3),tint^0,l('# clause 1 *2 *3'/3,6)).
	fail.
label(l('# clause 1 *2 *3'/3,6)).
	pragma(tag(r(0),tstr)).
	move([r(0)+1],r(4)).
	deref(r(4),r(4)).
#if BAM_MODS
	switch(r(4),[tvar-'# nonindexed_clause'/4,
		     tint-l('# clause 1 *2 *3'/3,7),
		     tflt-l('# clause 1 *2 *3'/3,8),
		     tatm-l('# clause 1 *2 *3'/3,9),
		     tstr-l('# clause 1 *2 *3'/3,11)],
		l('# clause 1 *2 *3'/3,12)).
label(l('# clause 1 *2 *3'/3,7)).
#else
	test(eq,tvar,r(4),'# nonindexed_clause'/4).
label(l('# clause 1 *2 *3'/3,7)).
	test(ne,tint,r(4),l('# clause 1 *2 *3'/3,8)).
#endif
	and(ti,r(4),tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(4)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,8)).
#if !BAM_MODS
	test(ne,tflt,r(4),l('# clause 1 *2 *3'/3,9)).
#endif
	f2i(r(4),r(4)).
	and(ti,r(4),tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(4)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,9)).
#if !BAM_MODS
	test(ne,tatm,r(4),l('# clause 1 *2 *3'/3,11)).
#endif
	move(r(0),r(5)).
	move(r(1),r(6)).
	move(r(2),r(7)).
	move(r(3),r(8)).
	ord(atom,r(4),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+ATOM_BLOCK_NAME_OFFSET],r(0)).
%	simple_call('@ make_name_copy'/2).
%	move(r(1),r(0)).
	move(tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	move(r(3),r(4)).
	move(r(8),r(3)).
	move(r(7),r(2)).
	move(r(6),r(1)).
	move(r(5),r(0)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,11)).
#if !BAM_MODS
	test(ne,tstr,r(4),l('# clause 1 *2 *3'/3,12)).
#endif
	move(r(0),r(5)).
	move(r(1),r(6)).
	move(r(2),r(7)).
	move(r(3),r(8)).
	pragma(tag(r(4),tstr)).
	move([r(4)],r(0)).
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+ATOM_BLOCK_NAME_OFFSET],r(0)).
	move(tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	move(r(3),r(4)).
	move(r(8),r(3)).
	move(r(7),r(2)).
	move(r(6),r(1)).
	move(r(5),r(0)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,12)).
	move(tint^0,r(4)).
	jump('# indexed_clause'/5).

% '# nonindexed_clause'(+Head, -Body, -RefId, +Clauses)
% :- mode('# nonindexed_clause'(A,B,C,D),(deref(A),uninit(B),uninit(C)),
%	  ((atom(A);structure(A)),ground(D),rderef(D)),
%	  (rderef(B),nonnegative(C),deref(C)),n).
% '# nonindexed_clause'/4 is compiled by hand from '$ nonindexed_clause'/4:
% '$ nonindexed_clause'(Head, Body, RefId, Clauses) :-
%	'# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET,
%				  Clauses,
%				  FirstClause),
%	FirstClause \== 0,
%	'# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
%				  Clauses,
%				  FirstCall),
%	'# sweep_call_stack'(FirstCall, clause, Clauses),
%	'# get_clock'(CallTime),
%	'# make_call_block'(CallTime, Call),
%	'# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
%				  Clauses,
%				  FirstLiveCall),
%	( FirstLiveCall \== 0 ->
%	    '# set_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				   Call,
%				   FirstLiveCall),
%	    '# set_call_block_arg'(CALL_BLOCK_PRECEDING_CALL_OFFSET,
%				   FirstLiveCall,
%				   Call)
%	; true
%	),
%	'# set_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
%				  Clauses,
%				  Call),
%	'# nonindexed_clause'(FirstClause, CallTime, Call, Clauses, Head, Body,
%			      RefId).

procedure('# nonindexed_clause'/4).
	entry('# nonindexed_clause'/4,4).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET],r(4)).
	equal(r(4),tint^0,l('# nonindexed_clause'/4,1)).
	fail.
label(l('# nonindexed_clause'/4,1)).
	allocate(5).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSES_BLOCK_FIRST_CALL_OFFSET],r(0)).
	move(tatm^clause,r(1)).
	move(r(3),r(2)).
	call('# sweep_call_stack'/3).
	move(r(clock),r(1)).
	move(r(call_block_free),r(2)).
	equal(r(2),tint^0,l('# nonindexed_clause'/4,2)).
	move(r(system_heap_next),r(2)).
	adda(r(2),CALL_BLOCK_SIZE,r(system_heap_next)).
	jump(l('# nonindexed_clause'/4,3)).
label(l('# nonindexed_clause'/4,2)).
	pragma(tag(r(2),0)).
	move([r(2)],r(call_block_free)).
label(l('# nonindexed_clause'/4,3)).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+CALL_BLOCK_CALL_TIME_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_CHOICE_POINT_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_RETRY_ADDRESS_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_ITEM_NUMBER_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_NEXT_ITEM_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_PRECEDING_CALL_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_NEXT_CALL_OFFSET]).
	move(p(3),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSES_BLOCK_FIRST_CALL_OFFSET],r(0)).
	equal(r(0),tint^0,l('# nonindexed_clause'/4,4)).
	jump(l('# nonindexed_clause'/4,5)).
label(l('# nonindexed_clause'/4,4)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+CALL_BLOCK_NEXT_CALL_OFFSET]).
	pragma(tag(r(0),0)).
	move(r(2),[r(0)+CALL_BLOCK_PRECEDING_CALL_OFFSET]).
label(l('# nonindexed_clause'/4,5)).
	pragma(tag(r(3),0)).
	move(r(2),[r(3)+CLAUSES_BLOCK_FIRST_CALL_OFFSET]).
	move(p(0),r(4)).
	move(p(1),r(5)).
	move(p(2),r(6)).
	move(p(4),r(0)).
	deallocate(5).
	jump('# nonindexed_clause'/7).

% '# nonindexed_clause'(+Clause, +CallTime, +Call, +Clauses, +Head, -Body,
%			-RefId)
% :- mode('# nonindexed_clause'(A,B,C,D,E,F,G),(deref(B),deref(E),uninit(F),
%	  uninit(G)),(ground(A),rderef(A),nonnegative(B),ground(C),rderef(C),
%	  ground(D),rderef(D),(atom(E);structure(E))),true,n).
% '# nonindexed_clause'/7 is compiled by hand from '$ nonindexed_clause'/7:
% '$ nonindexed_clause'(Clause, CallTime, Call, Clauses, Head, Body, RefId) :-
%	'# get_clause_block_arg'(CLAUSE_BLOCK_BIRTH_TIME_OFFSET,
%				 Clause,
%				 BirthTime),
%	( BirthTime >= CallTime, !,
%	  '# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				 Call,
%				 NextCall),
%	  '$ delete_call'(clause, Call, NextCall, Clauses),
%	  fail
%	; true
%	),
%	'# get_clause_block_arg'(CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET,
%				 Clause,
%				 NextClause),
%	( NextClause == 0, !,
%	  '# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				 Call,
%				 NextCall),
%	  '$ delete_call'(clause, Call, NextCall, Clauses)
%	; '# set_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%				 Call,
%				 NextClause)
%	),
%	'# get_clause_block_arg'(CLAUSE_BLOCK_DEATH_TIME_OFFSET,
%				 Clause,
%				 DeathTime),
%	DeathTime >= CallTime,
%	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
%				 Clause,
%				 FirmHead),
%	'@ make_copy'(FirmHead, X), Head = X,
%	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
%				 Clause,
%				 FirmBody),
%	'@ continue_copy'(FirmBody, Y), Body = Y,
% /*
%  * WARNING: The preceding eight lines assume garbage collection never occurs
%  * during general unification, else confusion could result between the calls
%  * to '@ make_copy'/2 and '@ continue_copy'/2.  If this assumption is not
%  * satisfied, this sequence should be reordered to the less efficient form:
%  * 	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
%  * 				 Clause,
%  * 				 FirmHead),
%  * 	'@ make_copy'(FirmHead, X),
%  * 	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
%  * 				 Clause,
%  * 				 FirmBody),
%  * 	'@ continue_copy'(FirmBody, Y),
%  *	Head = X,
%  *	Body = Y,
%  */
%	'# get_clause_block_arg'(CLAUSE_BLOCK_REF_ID_OFFSET,
%				 Clause,
%				 Z), RefId = Z,
%	( NextClause == 0 -> true
%	; '@ get_choice_point'(ChoicePoint),
%	  '# set_call_block_arg'(CALL_BLOCK_CHOICE_POINT_OFFSET,
%				 Call,
%				 ChoicePoint),
%	  '@ get_retry_address'(ChoicePoint, RetryAddress),
%	  '# set_call_block_arg'(CALL_BLOCK_RETRY_ADDRESS_OFFSET,
%				 Call,
%				 RetryAddress),
%	  '# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
%				   Clause,
%				   ClauseNumber),
%	  '# set_call_block_arg'(CALL_BLOCK_ITEM_NUMBER_OFFSET,
%				 Call,
%				 ClauseNumber)
%	).
% '$ nonindexed_clause'(_, CallTime, Call, Clauses, Head, Body, RefId) :-
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%			       Call,
%			       NextClause),
%	'$ nonindexed_clause'(NextClause, CallTime, Call, Clauses, Head, Body,
%			      RefId).

procedure('# nonindexed_clause'/7).
	entry('# nonindexed_clause'/7,7).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_BIRTH_TIME_OFFSET],r(7)).
	jump(ti,gts,r(1),r(7),l('# nonindexed_clause'/7,1)).
	move(tatm^clause,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	call('$ delete_call'/4).
	fail.
label(l('# nonindexed_clause'/7,1)).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET],r(7)).
	equal(r(7),tint^0,l('# nonindexed_clause'/7,2)).
	allocate(7).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(4),p(3)).
	move(r(5),p(4)).
	move(r(6),p(5)).
	move(r(7),p(6)).
	move(tatm^clause,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	call('$ delete_call'/4).
	move(p(0),r(0)).
	move(p(1),r(1)).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_DEATH_TIME_OFFSET],r(2)).
	jump(ti,lts,r(2),r(1),fail).
	move(p(2),r(2)).
	move(p(3),r(4)).
	move(p(4),r(5)).
	move(p(5),r(6)).
	move(p(6),r(7)).
	deallocate(7).
	jump(l('# nonindexed_clause'/7,3)).
label(l('# nonindexed_clause'/7,2)).
	pragma(tag(r(2),0)).
	move(r(7),[r(2)+CALL_BLOCK_NEXT_ITEM_OFFSET]).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_DEATH_TIME_OFFSET],r(8)).
	jump(ti,lts,r(8),r(1),l('# nonindexed_clause'/7,6)).
	choice(1/2,[1,2,3,4,5,6],l('# nonindexed_clause'/7,5)).
label(l('# nonindexed_clause'/7,3)).
	move(r(0),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSE_BLOCK_HEAD_OFFSET],r(0)).
	simple_call('@ make_copy'/2).
	unify(r(4),r(1),nonvar,nonvar,fail).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSE_BLOCK_BODY_OFFSET],r(0)).
	simple_call('@ continue_copy'/2).
	pragma(tag(r(5),tvar)).
	move(r(1),[r(5)]).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSE_BLOCK_REF_ID_OFFSET],r(0)).
	pragma(tag(r(6),tvar)).
	move(r(0),[r(6)]).
	equal(r(7),tint^0,l('# nonindexed_clause'/7,4)).
	return.
label(l('# nonindexed_clause'/7,4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+CALL_BLOCK_CHOICE_POINT_OFFSET]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+CALL_BLOCK_RETRY_ADDRESS_OFFSET]).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET],r(0)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+CALL_BLOCK_ITEM_NUMBER_OFFSET]).
	return.
label(l('# nonindexed_clause'/7,5)).
	choice(2/2,[1,2,3,4,5,6],fail).
label(l('# nonindexed_clause'/7,6)).
	pragma(tag(r(2),0)).
	move([r(2)+CALL_BLOCK_NEXT_ITEM_OFFSET],r(0)).
	jump('# nonindexed_clause'/7).

% '# indexed_clause'(+Head, -Body, -RefId, +Clauses, +I)
% :- mode('# indexed_clause'(A,B,C,D,E),(deref(A),uninit(B),uninit(C),
%	  deref(E)),((atom(A);structure(A)),ground(D),rderef(D),
%	  nonnegative(E)),true,n).
% '# indexed_clause'/5 is compiled by hand from '$ indexed_clause'/5:
% '# indexed_clause'(Head, Body, RefId, Clauses, I) :-
%	'# get_clauses_block_arg'(CLAUSES_BLOCK_VAR_ARG_BUCKET_OFFSET,
%				  Clauses,
%				  VarArgBucket),
%	( VarArgBucket \== 0 ->
%	    '# get_arg_hash_bucket_block_arg'(
%	      ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET,
%	      VarArgBucket,
%	      FirstInVarArgBucket)
%	; FirstInVarArgBucket = 0
%	),
%	'# get_clauses_block_arg'(CLAUSES_BLOCK_ARG_HASH_TABLE_OFFSET,
%				  Clauses,
%				  Table),
%	'# get_arg_hash_table_block_arg'(I,
%					 Table,
%					 BucketI),
%	( BucketI \== 0 ->
%	    '# get_arg_hash_bucket_block_arg'(
%	      ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET,
%	      BucketI,
%	      FirstInBucketI)
%	; FirstInBucketI = 0
%	),
%	( ( FirstInVarArgBucket \== 0 ; FirstInBucketI \== 0 ) ->
%	    '# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
%				      Clauses,
%				      FirstCall),
%	    '# sweep_call_stack'(FirstCall, clause, Clauses),
%	    '# get_clock'(CallTime),
%	    '# make_call_block'(CallTime, Call),
%	    '# get_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
%				      Clauses,
%				      FirstLiveCall),
%	    ( FirstLiveCall \== 0 ->
%		'# set_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				       Call,
%				       FirstLiveCall),
%		'# set_call_block_arg'(CALL_BLOCK_PRECEDING_CALL_OFFSET,
%				       FirstLiveCall,
%				       Call)
%	    ; true
%	    ),
%	    '# set_clauses_block_arg'(CLAUSES_BLOCK_FIRST_CALL_OFFSET,
%				      Clauses,
%				      Call)
%	),
%	( FirstInVarArgBucket == 0 ->
%	    '# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
%				     FirstInBucketI,
%				     FirstInBucketINumber),
%	    '# indexed_clause'(FirstInBucketI, FirstInBucketINumber,
%			       CallTime, Call, Clauses, Head, Body, RefId)
%	; FirstInBucketI == 0 ->
%	    '# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
%				     FirstInVarArgBucket,
%				     FirstInVarArgBucketNumber),
%	    '# indexed_clause'(FirstInVarArgBucket, FirstInVarArgBucketNumber,
%			       CallTime, Call, Clauses, Head, Body, RefId)
%	; '# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
%				   FirstInBucketI,
%				   FirstInBucketINumber),
%	  '# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
%				   FirstInVarArgBucket,
%				   FirstInVarArgBucketNumber),
%	  ( FirstInVarArgBucketNumber < FirstInBucketINumber ->
%	    '# indexed_clause'(FirstInVarArgBucket, FirstInVarArgBucketNumber,
%			       FirstInBucketI, FirstInBucketINumber,
%			       CallTime, Call, Clauses, Head, Body, RefId)
%	  ; % FirstInVarArgBucketNumber > FirstInBucketINumber ->
%	    '# indexed_clause'(FirstInBucketI, FirstInBucketINumber,
%			       FirstInVarArgBucket, FirstInVarArgBucketNumber,
%			       CallTime, Call, Clauses, Head, Body, RefId)
%	  )
%	).

procedure('# indexed_clause'/5).
	entry('# indexed_clause'/5,5).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSES_BLOCK_VAR_ARG_BUCKET_OFFSET],r(5)).
	equal(r(5),tint^0,l('# indexed_clause'/5,1)).
	jump(l('# indexed_clause'/5,2)).
label(l('# indexed_clause'/5,1)).
	pragma(tag(r(5),0)).
	move([r(5)+ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET],r(5)).
label(l('# indexed_clause'/5,2)).
	ord(integer,r(4),r(4)).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSES_BLOCK_ARG_HASH_TABLE_OFFSET],r(6)).
	adda(r(6),r(4),r(4)).
	pragma(tag(r(4),0)).
	move([r(4)],r(4)).
	equal(r(4),tint^0,l('# indexed_clause'/5,3)).
	jump(l('# indexed_clause'/5,4)).
label(l('# indexed_clause'/5,3)).
	pragma(tag(r(4),0)).
	move([r(4)+ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET],r(4)).
label(l('# indexed_clause'/5,4)).
	equal(r(5),tint^0,l('# indexed_clause'/5,5)).
	equal(r(4),tint^0,l('# indexed_clause'/5,5)).
	jump(fail).
label(l('# indexed_clause'/5,5)).
	allocate(6).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	move(r(5),p(5)).
	pragma(tag(r(3),0)).
	move([r(3)+CLAUSES_BLOCK_FIRST_CALL_OFFSET],r(0)).
	move(tatm^clause,r(1)).
	move(r(3),r(2)).
	call('# sweep_call_stack'/3).
	move(r(clock),r(0)).
	move(r(call_block_free),r(1)).
	equal(r(1),tint^0,l('# indexed_clause'/5,6)).
	move(r(system_heap_next),r(1)).
	adda(r(1),CALL_BLOCK_SIZE,r(system_heap_next)).
	jump(l('# indexed_clause'/5,7)).
label(l('# indexed_clause'/5,6)).
	pragma(tag(r(1),0)).
	move([r(1)],r(call_block_free)).
label(l('# indexed_clause'/5,7)).
	pragma(tag(r(1),0)).
	move(r(0),[r(1)+CALL_BLOCK_CALL_TIME_OFFSET]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+CALL_BLOCK_CHOICE_POINT_OFFSET]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+CALL_BLOCK_RETRY_ADDRESS_OFFSET]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+CALL_BLOCK_ITEM_NUMBER_OFFSET]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+CALL_BLOCK_NEXT_ITEM_OFFSET]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+CALL_BLOCK_PRECEDING_CALL_OFFSET]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+CALL_BLOCK_NEXT_CALL_OFFSET]).
	move(p(3),r(2)).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSES_BLOCK_FIRST_CALL_OFFSET],r(3)).
	equal(r(3),tint^0,l('# indexed_clause'/5,8)).
	jump(l('# indexed_clause'/5,9)).
label(l('# indexed_clause'/5,8)).
	pragma(tag(r(1),0)).
	move(r(3),[r(1)+CALL_BLOCK_NEXT_CALL_OFFSET]).
	pragma(tag(r(3),0)).
	move(r(1),[r(3)+CALL_BLOCK_PRECEDING_CALL_OFFSET]).
label(l('# indexed_clause'/5,9)).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+CLAUSES_BLOCK_FIRST_CALL_OFFSET]).
	equal(p(5),tint^0,l('# indexed_clause'/5,11)).
	move(p(2),r(7)).
	move(p(1),r(6)).
	move(p(0),r(5)).
	move(r(2),r(4)).
	move(r(1),r(3)).
	move(r(0),r(2)).
	move(p(4),r(0)).
	deallocate(6).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET],r(1)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/5,11)).
	equal(p(4),tint^0,l('# indexed_clause'/5,12)).
	move(p(2),r(7)).
	move(p(1),r(6)).
	move(p(0),r(5)).
	move(r(2),r(4)).
	move(r(1),r(3)).
	move(r(0),r(2)).
	move(p(5),r(0)).
	deallocate(6).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET],r(1)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/5,12)).
	move(p(2),r(9)).
	move(p(1),r(8)).
	move(p(0),r(7)).
	move(r(2),r(6)).
	move(r(1),r(5)).
	move(r(0),r(4)).
	move(p(4),r(0)).
	move(p(5),r(2)).
	deallocate(6).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET],r(1)).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET],r(3)).
	jump(ti,gts,r(1),r(3),l('# indexed_clause'/5,13)).
	jump('# indexed_clause'/10).
label(l('# indexed_clause'/5,13)).
	move(r(0),r(10)).
	move(r(2),r(0)).
	move(r(10),r(2)).
	move(r(1),r(10)).
	move(r(3),r(1)).
	move(r(10),r(3)).
	jump('# indexed_clause'/10).

% '# indexed_clause'(+Clause, +ClauseNumber, +CallTime, +Call, +Clauses, +Head,
%		     -Body, -RefId)
% :- mode('# indexed_clause'(A,B,C,D,E,F,G,H),(deref(B),deref(C),deref(F),
%	  uninit(G),uninit(H)),(ground(A),rderef(A),integer(B),nonnegative(C),
%	  ground(D),rderef(D),ground(E),rderef(E),(atom(F);structure(F))),true,
%	  n).
% '# indexed_clause'/8 is compiled by hand from '$ indexed_clause'/8:
% '$ indexed_clause'(Clause, ClauseNumber, CallTime, Call, Clauses, Head, Body,
%		     RefId) :-
%	'# get_clause_block_arg'(CLAUSE_BLOCK_BIRTH_TIME_OFFSET,
%				 Clause,
%				 BirthTime),
%	( BirthTime >= CallTime, !,
%	  '# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				 Call,
%				 NextCall),
%	  '$ delete_call'(clause, Call, NextCall, Clauses),
%	  fail
%	; true
%	),
%	'# get_clause_block_arg'(CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET,
%				 Clause,
%				 NextInBucket),
%	( NextInBucket == 0, !,
%	  '# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				 Call,
%				 NextCall),
%	  '$ delete_call'(clause, Call, NextCall, Clauses)
%	; '# set_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%				 Call,
%				 NextInBucket)
%	),
%	'# get_clause_block_arg'(CLAUSE_BLOCK_DEATH_TIME_OFFSET,
%				 Clause,
%				 DeathTime),
%	DeathTime >= CallTime,
%	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
%				 Clause,
%				 FirmHead),
%	'@ make_copy'(FirmHead, X), Head = X,
%	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
%				 Clause,
%				 FirmBody),
%	'@ continue_copy'(FirmBody, Y), Body = Y,
% /*
%  * WARNING: The preceding eight lines assume garbage collection never occurs
%  * during general unification, else confusion could result between the calls
%  * to '@ make_copy'/2 and '@ continue_copy'/2.  If this assumption is not
%  * satisfied, this sequence should be reordered to the less efficient form:
%  * 	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
%  * 				 Clause,
%  * 				 FirmHead),
%  * 	'@ make_copy'(FirmHead, X),
%  * 	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
%  * 				 Clause,
%  * 				 FirmBody),
%  * 	'@ continue_copy'(FirmBody, Y),
%  *	Head = X,
%  *	Body = Y,
%  */
%	'# get_clause_block_arg'(CLAUSE_BLOCK_REF_ID_OFFSET,
%				 Clause,
%				 Z), RefId = Z,
%	( NextInBucket == 0 -> true
%	; '@ get_choice_point'(ChoicePoint),
%	  '# set_call_block_arg'(CALL_BLOCK_CHOICE_POINT_OFFSET,
%				 Call,
%				 ChoicePoint),
%	  '@ get_retry_address'(ChoicePoint, RetryAddress),
%	  '# set_call_block_arg'(CALL_BLOCK_RETRY_ADDRESS_OFFSET,
%				 Call,
%				 RetryAddress),
%	  '# set_call_block_arg'(CALL_BLOCK_ITEM_NUMBER_OFFSET,
%				 Call,
%				 ClauseNumber)
%	).
% '$ indexed_clause'(_, _, CallTime, Call, Clauses, Head, Body, RefId) :-
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%			       Call,
%			       NextInBucket),
%	'# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
%				 NextInBucket,
%				 NextInBucketNumber),	
%	'$ indexed_clause'(NextInBucket, NextInBucketNumber, CallTime, Call,
%			   Clauses, Head, Body, RefId).

procedure('# indexed_clause'/8).
	entry('# indexed_clause'/8,8).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_BIRTH_TIME_OFFSET],r(8)).
	jump(ti,gts,r(2),r(8),l('# indexed_clause'/8,1)).
	move(tatm^clause,r(0)).
	move(r(3),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	move(r(4),r(3)).
	call('$ delete_call'/4).
	fail.
label(l('# indexed_clause'/8,1)).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET],r(8)).
	equal(r(8),tint^0,l('# indexed_clause'/8,2)).
	allocate(8).
	move(r(0),p(0)).
	move(r(2),p(1)).
	move(r(1),p(2)).
	move(r(3),p(3)).
	move(r(5),p(4)).
	move(r(6),p(5)).
	move(r(7),p(6)).
	move(r(8),p(7)).
	move(tatm^clause,r(0)).
	move(r(3),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	move(r(4),r(3)).
	call('$ delete_call'/4).
	move(p(0),r(0)).
	move(p(1),r(2)).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_DEATH_TIME_OFFSET],r(1)).
	jump(ti,lts,r(1),r(2),fail).
	move(p(2),r(1)).
	move(p(3),r(3)).
	move(p(4),r(5)).
	move(p(5),r(6)).
	move(p(6),r(7)).
	move(p(7),r(8)).
	deallocate(8).
	jump(l('# indexed_clause'/8,3)).
label(l('# indexed_clause'/8,2)).
	pragma(tag(r(3),0)).
	move(r(8),[r(3)+CALL_BLOCK_NEXT_ITEM_OFFSET]).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_DEATH_TIME_OFFSET],r(9)).
	jump(ti,lts,r(9),r(2),l('# indexed_clause'/8,6)).
	choice(1/2,[2,3,4,5,6,7],l('# indexed_clause'/8,5)).
label(l('# indexed_clause'/8,3)).
	move(r(0),r(2)).
	move(r(1),r(4)).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSE_BLOCK_HEAD_OFFSET],r(0)).
	simple_call('@ make_copy'/2).
	unify(r(5),r(1),nonvar,nonvar,fail).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSE_BLOCK_BODY_OFFSET],r(0)).
	simple_call('@ continue_copy'/2).
	pragma(tag(r(6),tvar)).
	move(r(1),[r(6)]).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSE_BLOCK_REF_ID_OFFSET],r(0)).
	pragma(tag(r(7),tvar)).
	move(r(0),[r(7)]).
	equal(r(8),tint^0,l('# indexed_clause'/8,4)).
	return.
label(l('# indexed_clause'/8,4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(3),0)).
	move(r(0),[r(3)+CALL_BLOCK_CHOICE_POINT_OFFSET]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(3),0)).
	move(r(1),[r(3)+CALL_BLOCK_RETRY_ADDRESS_OFFSET]).
	pragma(tag(r(3),0)).
	move(r(4),[r(3)+CALL_BLOCK_ITEM_NUMBER_OFFSET]).
	return.
label(l('# indexed_clause'/8,5)).
	choice(2/2,[2,3,4,5,6,7],fail).
label(l('# indexed_clause'/8,6)).
	pragma(tag(r(3),0)).
	move([r(3)+CALL_BLOCK_NEXT_ITEM_OFFSET],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET],r(1)).
	jump('# indexed_clause'/8).

% '# indexed_clause'(+Clause, +ClauseNumber, +Alternate, +AlternateNumber,
%		     +CallTime, +Call, +Clauses, +Head, -Body, -RefId)
% :- mode('# indexed_clause'(A,B,C,D,E,F,G,H,I,J),(deref(B),deref(D),deref(E),
%	  deref(H),uninit(I),uninit(J)),(ground(A),rderef(A),integer(B),
%	  ground(C),rderef(C),integer(D),nonnegative(E),ground(F),rderef(F),
%	  ground(G),rderef(G),(atom(H);structure(H))),true,n).
% '# indexed_clause'/10 is compiled by hand from '$ indexed_clause'/10:
% '$ indexed_clause'(Clause, ClauseNumber, Alternate, AlternateNumber,
%		     CallTime, Call, Clauses, Head, Body, RefId) :-
%	'# get_clause_block_arg'(CLAUSE_BLOCK_BIRTH_TIME_OFFSET,
%				 Clause,
%				 BirthTime),
%	( BirthTime >= CallTime, !,
%	  '$ indexed_clause'(Alternate, AlternateNumber, CallTime, Call,
%			     Clauses, Head, Body, RefId)
%	; '# get_clause_block_arg'(CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET,
%				   Clause,
%				   NextInBucket),
%	  '# set_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%				 Call,
%				 NextInBucket),
%	  '# get_clause_block_arg'(CLAUSE_BLOCK_DEATH_TIME_OFFSET,
%				   Clause,
%				   DeathTime),
%	  DeathTime >= CallTime,
%	  '# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
%				   Clause,
%				   FirmHead),
%	  '@ make_copy'(FirmHead, X), Head = X,
%	  '# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
%				   Clause,
%				   FirmBody),
%	  '@ continue_copy'(FirmBody, Y), Body = Y,
% /*
%  * WARNING: The preceding eight lines assume garbage collection never occurs
%  * during general unification, else confusion could result between the calls
%  * to '@ make_copy'/2 and '@ continue_copy'/2.  If this assumption is not
%  * satisfied, this sequence should be reordered to the less efficient form:
%  * 	'# get_clause_block_arg'(CLAUSE_BLOCK_HEAD_OFFSET,
%  * 				 Clause,
%  * 				 FirmHead),
%  * 	'@ make_copy'(FirmHead, X),
%  * 	'# get_clause_block_arg'(CLAUSE_BLOCK_BODY_OFFSET,
%  * 				 Clause,
%  * 				 FirmBody),
%  * 	'@ continue_copy'(FirmBody, Y),
%  *	Head = X,
%  *	Body = Y,
%  */
%	  '# get_clause_block_arg'(CLAUSE_BLOCK_REF_ID_OFFSET,
%				   Clause,
%				   Z), RefId = Z,
%	  '@ get_choice_point'(ChoicePoint),
%	  '# set_call_block_arg'(CALL_BLOCK_CHOICE_POINT_OFFSET,
%				 Call,
%				 ChoicePoint),
%	  '@ get_retry_address'(ChoicePoint, RetryAddress),
%	  '# set_call_block_arg'(CALL_BLOCK_RETRY_ADDRESS_OFFSET,
%				 Call,
%				 RetryAddress),
%	  '# set_call_block_arg'(CALL_BLOCK_ITEM_NUMBER_OFFSET,
%				 Call,
%				 ClauseNumber)
%	).
% '$ indexed_clause'(_, _, NextInBucketB, NextInBucketBNumber, CallTime, Call,
%		     Clauses, Head, Body, RefId) :-
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%			       Call,
%			       NextInBucketA),
%	( NextInBucketA == 0 ->
%	    '$ indexed_clause'(NextInBucketB, NextInBucketBNumber,
%			       CallTime, Call, Clauses, Head, Body, RefId)
%	; '# get_clause_block_arg'(CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET,
%				   NextInBucketA,
%				   NextInBucketANumber),
%	  ( NextInBucketANumber < NextInBucketBNumber ->
%	      '$ indexed_clause'(NextInBucketA, NextInBucketANumber,
%				 NextInBucketB, NextInBucketBNumber,
%				 CallTime, Call, Clauses, Head, Body, RefId)
%	  ; % NextInBucketANumber > NextInBucketBNumber ->
%	      '$ indexed_clause'(NextInBucketB, NextInBucketBNumber,
%				 NextInBucketA, NextInBucketANumber,
%				 CallTime, Call, Clauses, Head, Body, RefId)
%	  )
%	).

procedure('# indexed_clause'/10).
	entry('# indexed_clause'/10,10).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_BIRTH_TIME_OFFSET],r(10)).
	jump(ti,gts,r(4),r(10),l('# indexed_clause'/10,1)).
	move(r(2),r(0)).
	move(r(3),r(1)).
	move(r(4),r(2)).
	move(r(5),r(3)).
	move(r(6),r(4)).
	move(r(7),r(5)).
	move(r(8),r(6)).
	move(r(9),r(7)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/10,1)).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET],r(10)).
	pragma(tag(r(5),0)).
	move(r(10),[r(5)+CALL_BLOCK_NEXT_ITEM_OFFSET]).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_DEATH_TIME_OFFSET],r(11)).
	jump(ti,lts,r(11),r(4),l('# indexed_clause'/10,3)).
	choice(1/2,[2,3,4,5,6,7,8,9],l('# indexed_clause'/10,2)).
	move(r(0),r(2)).
	move(r(1),r(3)).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSE_BLOCK_HEAD_OFFSET],r(0)).
	simple_call('@ make_copy'/2).
	unify(r(7),r(1),nonvar,nonvar,fail).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSE_BLOCK_BODY_OFFSET],r(0)).
	simple_call('@ continue_copy'/2).
	pragma(tag(r(8),tvar)).
	move(r(1),[r(8)]).
	pragma(tag(r(2),0)).
	move([r(2)+CLAUSE_BLOCK_REF_ID_OFFSET],r(0)).
	pragma(tag(r(9),tvar)).
	move(r(0),[r(9)]).
	simple_call('@ get_choice_point'/1).
	move(r(5),r(2)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+CALL_BLOCK_CHOICE_POINT_OFFSET]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+CALL_BLOCK_RETRY_ADDRESS_OFFSET]).
	pragma(tag(r(2),0)).
	move(r(3),[r(2)+CALL_BLOCK_ITEM_NUMBER_OFFSET]).
	return.
label(l('# indexed_clause'/10,2)).
	choice(2/2,[2,3,4,5,6,7,8,9],fail).
label(l('# indexed_clause'/10,3)).
	pragma(tag(r(5),0)).
	move([r(5)+CALL_BLOCK_NEXT_ITEM_OFFSET],r(0)).
	equal(r(0),tint^0,l('# indexed_clause'/10,4)).
	move(r(2),r(0)).
	move(r(3),r(1)).
	move(r(4),r(2)).
	move(r(5),r(3)).
	move(r(6),r(4)).
	move(r(7),r(5)).
	move(r(8),r(6)).
	move(r(9),r(7)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/10,4)).
	pragma(tag(r(0),0)).
	move([r(0)+CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET],r(1)).
	jump(ti,gts,r(3),r(1),l('# indexed_clause'/10,5)).
	move(r(0),r(10)).
	move(r(1),r(11)).
	move(r(2),r(0)).
	move(r(3),r(1)).
	move(r(10),r(2)).
	move(r(11),r(3)).
label(l('# indexed_clause'/10,5)).
	jump('# indexed_clause'/10).

% '# hash_arg'(+Arg, -I)
% :- mode('# hash_arg'(A,B),(deref(A),uninit(B)),nonvar(A),
%	  (nonnegative(B),deref(B)),n).
% '# hash_arg'/2 is compiled by hand from '$ hash_arg'/2:
% '$ hash_arg'(Arg, I) :-
%	integer(Arg),
%	I is Arg /\ ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1.
% '$ hash_arg'(Arg, I) :-
%	float(Arg),
%	I is integer(Arg) /\ ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1.
% '$ hash_arg'(Arg, I) :-
%	atom(Arg),
%	'# get_atom_block'(Arg, AtomBlock),
%	'# get_atom_block_arg'(ATOM_BLOCK_NAME_OFFSET,
%			       AtomBlock,
%			       FirmName),
%	'@ make_name_copy'(FirmName, Name),
%	'# hash_name'(Name, ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1, 0, I).
% '$ hash_arg'(Arg, I) :-
%	structure(Arg),
%	'# get_structure_functor'(Arg, Functor),
%	'# get_functor_atom'(Functor, Atom),
%	'# get_atom_block'(Atom, AtomBlock),
%	'# get_atom_block_arg'(ATOM_BLOCK_NAME_OFFSET,
%			       AtomBlock,
%			       FirmName),
%	'@ make_name_copy'(FirmName, Name),
%	'# hash_name'(Name, ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1, 0, I).
% '$ hash_arg'(Arg, I) :-
%	cons(Arg),
%	I = 0.

procedure('# hash_arg'/2).
	entry('# hash_arg'/2,2).
#if BAM_MODS
	switch(r(0),[tint-l('# hash_arg'/2,10),
		     tflt-l('# hash_arg'/2,1),
		     tatm-l('# hash_arg'/2,2),
		     tstr-l('# hash_arg'/2,3)],l('# hash_arg'/2,4)).
label(l('# hash_arg'/2,10)).
#else
	test(ne,tint,r(0),l('# hash_arg'/2,1)).
#endif
	and(ti,r(0),tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(0)).
	pragma(tag(r(1),tvar)).
	move(r(0),[r(1)]).
	return.
label(l('# hash_arg'/2,1)).
#if !BAM_MODS
	test(ne,tflt,r(0),l('# hash_arg'/2,2)).
#endif
	f2i(r(0),r(0)).
	and(ti,r(0),tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(0)).
	pragma(tag(r(1),tvar)).
	move(r(0),[r(1)]).
	return.
label(l('# hash_arg'/2,2)).
#if !BAM_MODS
	test(ne,tatm,r(0),l('# hash_arg'/2,3)).
#endif
	move(r(1),r(4)).
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+ATOM_BLOCK_NAME_OFFSET],r(0)).
	move(tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	pragma(tag(r(4),tvar)).
	move(r(3),[r(4)]).
	return.
label(l('# hash_arg'/2,3)).
#if !BAM_MODS
	test(ne,tstr,r(0),l('# hash_arg'/2,4)).
#endif
	move(r(1),r(4)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(0)).
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+ATOM_BLOCK_NAME_OFFSET],r(0)).
	move(tint^ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	pragma(tag(r(4),tvar)).
	move(r(3),[r(4)]).
	return.
label(l('# hash_arg'/2,4)).
	pragma(tag(r(1),tvar)).
	move(tint^0,[r(1)]).
	return.

% '# recorded 1 *2 *3'(+Key, -Term, -RefId)
% :- mode('# recorded 1 *2 *3'(A,B,C),(deref(A),uninit(B),uninit(C)),
%	  (integer(A);atom(A);compound(A)),(nonnegative(C),deref(C)),n).
% '# recorded 1 *2 *3'/3 is compiled by hand from '$ recorded 1 *2 *3'/3:
% '$ recorded 1 *2 *3'(Key, Term, RefId) :-
%	integer(Key),
%	'# get_integer_key_tree'(Tree),
%	Tree \== 0,
%	'$ integer_key_recorded'(Tree, Key, Term, RefId).
% '$ recorded 1 *2 *3'(Key, Term, RefId) :-
%	atom(Key),
%	'# get_atom_block'(Key, AtomBlock),
%	'# get_atom_block_arg'(ATOM_BLOCK_DATABASES_OFFSET,
%			       AtomBlock,
%			       Databases),
%	Databases \== 0,
%	'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
%				    Databases,
%				    Records),
%	Records \== 0,
%	'# recorded'(Term, RefId, Records).
% '$ recorded 1 *2 *3'(Key, Term, RefId) :-
%	structure(Key),
%	'# get_structure_functor'(Key, Functor),
%	'# get_functor_block'(Functor, FunctorBlock),
%	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
%				  FunctorBlock,
%				  Databases),
%	Databases \== 0,
%	'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
%				    Databases,
%				    Records),
%	Records \== 0,
%	'# recorded'(Term, RefId, Records).
% '$ recorded 1 *2 *3'(Key, Term, RefId) :-
%	cons(Key),
%	'# make_functor'(., 2, Functor),
%	'# get_functor_block'(Functor, FunctorBlock),
%	'# get_functor_block_arg'(FUNCTOR_BLOCK_DATABASES_OFFSET,
%				  FunctorBlock,
%				  Databases),
%	Databases \== 0,
%	'# get_databases_block_arg'(DATABASES_BLOCK_RECORDS_OFFSET,
%				    Databases,
%				    Records),
%	Records \== 0,
%	'# recorded'(Term, RefId, Records).

procedure('# recorded 1 *2 *3'/3).
	entry('# recorded 1 *2 *3'/3,3).
#if BAM_MODS
	switch(r(0),[tint-l('# recorded 1 *2 *3'/3,10),
		     tatm-l('# recorded 1 *2 *3'/3,2),
		     tstr-l('# recorded 1 *2 *3'/3,3)],
		l('# recorded 1 *2 *3'/3,7)).
label(l('# recorded 1 *2 *3'/3,10)).
#else
	test(ne,tint,r(0),l('# recorded 1 *2 *3'/3,2)).
#endif
	move(r(integer_key_tree),r(4)).
	equal(r(4),tint^0,l('# recorded 1 *2 *3'/3,1)).
	fail.
label(l('# recorded 1 *2 *3'/3,1)).
	move(r(2),r(3)).
	move(r(1),r(2)).
	move(r(0),r(1)).
	move(r(4),r(0)).
	jump('$ integer_key_recorded'/4).
label(l('# recorded 1 *2 *3'/3,2)).
#if !BAM_MODS
	test(ne,tatm,r(0),l('# recorded 1 *2 *3'/3,3)).
#endif
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+ATOM_BLOCK_DATABASES_OFFSET],r(0)).
	equal(r(0),tint^0,l('# recorded 1 *2 *3'/3,8)).
	fail.
label(l('# recorded 1 *2 *3'/3,3)).
#if !BAM_MODS
	test(ne,tstr,r(0),l('# recorded 1 *2 *3'/3,7)).
#endif
	pragma(tag(r(0),tstr)).
	move([r(0)],r(0)).
	ord(arity,r(0),r(3)).
	val(tint,r(3),r(3)).
	ord(atom,r(0),r(0)).
label(l('# recorded 1 *2 *3'/3,4)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET],r(0)).
label(l('# recorded 1 *2 *3'/3,5)).
	pragma(tag(r(0),0)).
	move([r(0)+FUNCTOR_BLOCK_ARITY_OFFSET],r(4)).
	jump(ti,eq,r(3),r(4),l('# recorded 1 *2 *3'/3,6)).
	pragma(tag(r(0),0)).
	move([r(0)+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET],r(0)).
	jump(l('# recorded 1 *2 *3'/3,5)).
label(l('# recorded 1 *2 *3'/3,6)).
	pragma(tag(r(0),0)).
	move([r(0)+FUNCTOR_BLOCK_DATABASES_OFFSET],r(0)).
	equal(r(0),tint^0,l('# recorded 1 *2 *3'/3,8)).
	fail.
label(l('# recorded 1 *2 *3'/3,7)).
	move(2,r(3)).
	ord(atom,tatm^'.',r(0)).
	jump(l('# recorded 1 *2 *3'/3,4)).
label(l('# recorded 1 *2 *3'/3,8)).
	pragma(tag(r(0),0)).
	move([r(0)+DATABASES_BLOCK_RECORDS_OFFSET],r(3)).
	equal(r(3),tint^0,l('# recorded 1 *2 *3'/3,9)).
	fail.
label(l('# recorded 1 *2 *3'/3,9)).
	move(r(1),r(0)).
	move(r(2),r(1)).
	move(r(3),r(2)).
	jump('# recorded'/3).	

% '# recorded'(-Term, -RefId, +Records)
% :- mode('# recorded'(A,B,C),(uninit(A),uninit(B)),(ground(C),rderef(C)),true,
%	  n).
% '# recorded'/3 is compiled by hand from '$ recorded'/3:
% '$ recorded'(Term, RefId, Records) :-
%	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_RECORD_OFFSET,
%				  Records,
%				  FirstRecord),
%	FirstRecord \== 0,
%	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_CALL_OFFSET,
%				  Records,
%				  FirstCall),
%	'# sweep_call_stack'(FirstCall, record, Records),
%	'# get_clock'(CallTime),
%	'# make_call_block'(CallTime, Call),
%	'# get_records_block_arg'(RECORDS_BLOCK_FIRST_CALL_OFFSET,
%				  Records,
%				  FirstLiveCall),
%	( FirstLiveCall \== 0 ->
%	    '# set_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				   Call,
%				   FirstLiveCall),
%	    '# set_call_block_arg'(CALL_BLOCK_PRECEDING_CALL_OFFSET,
%				   FirstLiveCall,
%				   Call)
%	; true
%	),
%	'# set_records_block_arg'(RECORDS_BLOCK_FIRST_CALL_OFFSET,
%				  Records,
%				  Call),
%	'# recorded'(FirstRecord, CallTime, Call, Records, Term, RefId).

procedure('# recorded'/3).
	entry('# recorded'/3,3).
	pragma(tag(r(2),0)).
	move([r(2)+RECORDS_BLOCK_FIRST_RECORD_OFFSET],r(3)).
	equal(r(3),tint^0,l('# recorded'/3,1)).
	fail.
label(l('# recorded'/3,1)).
	allocate(4).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	pragma(tag(r(2),0)).
	move([r(2)+RECORDS_BLOCK_FIRST_CALL_OFFSET],r(0)).
	move(tatm^record,r(1)).
	call('# sweep_call_stack'/3).
	move(r(clock),r(1)).
	move(r(call_block_free),r(2)).
	equal(r(2),tint^0,l('# recorded'/3,2)).
	move(r(system_heap_next),r(2)).
	adda(r(2),CALL_BLOCK_SIZE,r(system_heap_next)).
	jump(l('# recorded'/3,3)).
label(l('# recorded'/3,2)).
	pragma(tag(r(2),0)).
	move([r(2)],r(call_block_free)).
label(l('# recorded'/3,3)).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+CALL_BLOCK_CALL_TIME_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_CHOICE_POINT_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_RETRY_ADDRESS_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_ITEM_NUMBER_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_NEXT_ITEM_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_PRECEDING_CALL_OFFSET]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+CALL_BLOCK_NEXT_CALL_OFFSET]).
	move(p(2),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+RECORDS_BLOCK_FIRST_CALL_OFFSET],r(0)).
	equal(r(0),tint^0,l('# recorded'/3,4)).
	jump(l('# recorded'/3,5)).
label(l('# recorded'/3,4)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+CALL_BLOCK_NEXT_CALL_OFFSET]).
	pragma(tag(r(0),0)).
	move(r(2),[r(0)+CALL_BLOCK_PRECEDING_CALL_OFFSET]).
label(l('# recorded'/3,5)).
	pragma(tag(r(3),0)).
	move(r(2),[r(3)+RECORDS_BLOCK_FIRST_CALL_OFFSET]).
	move(p(0),r(4)).
	move(p(1),r(5)).
	move(p(3),r(0)).
	deallocate(4).
	jump('# recorded'/6).

% '# recorded'(+Record, +CallTime, +Call, +Records, -Term, -RefId)
% :- mode('# recorded'(A,B,C,D,E,F),(deref(B),uninit(E),uninit(F)),(ground(A),
%	  rderef(A),nonnegative(B),ground(C),rderef(C),ground(D),rderef(D)),
%	  true,n).
% '# recorded'/6 is compiled by hand from '$ recorded'/6:
% '$ recorded'(Record, CallTime, Call, Records, Term, RefId) :-
%	'# get_record_block_arg'(RECORD_BLOCK_BIRTH_TIME_OFFSET,
%				 Record,
%				 BirthTime),
%	( BirthTime >= CallTime, !,
%	  '# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				 Call,
%				 NextCall),
%	  '$ delete_call'(record, Call, NextCall, Records),
%	  fail
%	; true
%	),
%	'# get_record_block_arg'(RECORD_BLOCK_NEXT_RECORD_OFFSET,
%				 Record,
%				 NextRecord),
%	( NextRecord == 0, !,
%	  '# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%				 Call,
%				 NextCall),
%	  '$ delete_call'(record, Call, NextCall, Records)
%	; '# set_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%				 Call,
%				 NextRecord)
%	),
%	'# get_record_block_arg'(RECORD_BLOCK_DEATH_TIME_OFFSET,
%				 Record,
%				 DeathTime),
%	DeathTime >= CallTime,
%	'# get_record_block_arg'(RECORD_BLOCK_TERM_OFFSET,
%				 Record,
%				 FirmTerm),
%	'@ make_copy'(FirmTerm, X), Term = X,
%	'# get_record_block_arg'(RECORD_BLOCK_REF_ID_OFFSET,
%				 Record,
%				 Y), RefId = Y,
%	( NextRecord == 0 -> true
%	; '@ get_choice_point'(ChoicePoint),
%	  '# set_call_block_arg'(CALL_BLOCK_CHOICE_POINT_OFFSET,
%				 Call,
%				 ChoicePoint),
%	  '@ get_retry_address'(ChoicePoint, RetryAddress),
%	  '# set_call_block_arg'(CALL_BLOCK_RETRY_ADDRESS_OFFSET,
%				 Call,
%				 RetryAddress),
%	  '# get_record_block_arg'(RECORD_BLOCK_RECORD_NUMBER_OFFSET,
%				   Record,
%				   RecordNumber),
%	  '# set_call_block_arg'(CALL_BLOCK_ITEM_NUMBER_OFFSET,
%				 Call,
%				 RecordNumber)
%	).
% '$ recorded'(_, CallTime, Call, Records, Term, RefId) :-
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_ITEM_OFFSET,
%			       Call,
%			       NextRecord),
%	'$ recorded'(NextRecord, CallTime, Call, Records, Term, RefId).

procedure('# recorded'/6).
	entry('# recorded'/6,6).
	pragma(tag(r(0),0)).
	move([r(0)+RECORD_BLOCK_BIRTH_TIME_OFFSET],r(6)).
	jump(ti,gts,r(1),r(6),l('# recorded'/6,1)).
	move(tatm^record,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	call('$ delete_call'/4).
	fail.
label(l('# recorded'/6,1)).
	pragma(tag(r(0),0)).
	move([r(0)+RECORD_BLOCK_NEXT_RECORD_OFFSET],r(6)).
	equal(r(6),tint^0,l('# recorded'/6,2)).
	allocate(6).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(4),p(3)).
	move(r(5),p(4)).
	move(r(6),p(5)).
	move(tatm^record,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	call('$ delete_call'/4).
	move(p(0),r(0)).
	move(p(1),r(1)).
	pragma(tag(r(0),0)).
	move([r(0)+RECORD_BLOCK_DEATH_TIME_OFFSET],r(2)).
	jump(ti,lts,r(2),r(1),fail).
	move(p(2),r(2)).
	move(p(3),r(4)).
	move(p(4),r(5)).
	move(p(5),r(6)).
	deallocate(6).
	jump(l('# recorded'/6,3)).
label(l('# recorded'/6,2)).
	pragma(tag(r(2),0)).
	move(r(6),[r(2)+CALL_BLOCK_NEXT_ITEM_OFFSET]).
	pragma(tag(r(0),0)).
	move([r(0)+RECORD_BLOCK_DEATH_TIME_OFFSET],r(7)).
	jump(ti,lts,r(7),r(1),l('# recorded'/6,6)).
	choice(1/2,[1,2,3,4,5],l('# recorded'/6,5)).
label(l('# recorded'/6,3)).
	move(r(0),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+RECORD_BLOCK_TERM_OFFSET],r(0)).
	simple_call('@ make_copy'/2).
	pragma(tag(r(4),tvar)).
	move(r(1),[r(4)]).
	pragma(tag(r(3),0)).
	move([r(3)+RECORD_BLOCK_REF_ID_OFFSET],r(0)).
	pragma(tag(r(5),tvar)).
	move(r(0),[r(5)]).
	equal(r(6),tint^0,l('# recorded'/6,4)).
	return.
label(l('# recorded'/6,4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+CALL_BLOCK_CHOICE_POINT_OFFSET]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+CALL_BLOCK_RETRY_ADDRESS_OFFSET]).
	pragma(tag(r(3),0)).
	move([r(3)+RECORD_BLOCK_RECORD_NUMBER_OFFSET],r(0)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+CALL_BLOCK_ITEM_NUMBER_OFFSET]).
	return.
label(l('# recorded'/6,5)).
	choice(2/2,[1,2,3,4,5],fail).
label(l('# recorded'/6,6)).
	pragma(tag(r(2),0)).
	move([r(2)+CALL_BLOCK_NEXT_ITEM_OFFSET],r(0)).
	jump('# recorded'/6).

% '# sweep_call_stack'(+Call, +ItemType, +Items)
% :- mode('# sweep_call_stack'(A,B,C),deref(B),(ground(A),rderef(A),
%	  (B==record;B==clause),ground(C),rderef(C)),true,n).
% '# sweep_call_stack'/3 is compiled by hand from '$ sweep_call_stack'/3:
% '$ sweep_call_stack'(Call, _, _) :-
%	Call == 0, !.
% '$ sweep_call_stack'(Call, ItemType, Items) :-
%	'@ get_choice_point'(ChoicePoint),
%	'# get_call_block_arg'(CALL_BLOCK_CHOICE_POINT_OFFSET,
%			       Call,
%			       ChoicePoint1),
%	(  '# compare_addresses'(ChoicePoint, ChoicePoint1, X), X == <
%	;  '@ get_retry_address'(ChoicePoint1, RetryAddress1),
%	   '# get_call_block_arg'(CALL_BLOCK_RETRY_ADDRESS_OFFSET,
%				  Call,
%				  RetryAddress),
%	   '# compare_addresses'(RetryAddress, RetryAddress1, X), X \== =
%	), !,
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%			       Call,
%			       NextCall),
%	'$ delete_call'(ItemType, Call, NextCall, Items),
%	'$ sweep_call_stack'(NextCall, ItemType, Items).
% '$ sweep_call_stack'(Call, ItemType, Items) :-
%	'# get_call_block_arg'(CALL_BLOCK_NEXT_CALL_OFFSET,
%			       Call,
%			       NextCall),
%	'$ sweep_call_stack'(NextCall, ItemType, Items).

procedure('# sweep_call_stack'/3).
	entry('# sweep_call_stack'/3,3).
	equal(r(0),tint^0,l('# sweep_call_stack'/3,1)).
	return.
label(l('# sweep_call_stack'/3,1)).
	move(r(0),r(3)).
	move(r(1),r(4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(3),0)).
	move([r(3)+CALL_BLOCK_CHOICE_POINT_OFFSET],r(1)).
	jump(nt,ltu,r(0),r(1),l('# sweep_call_stack'/3,2)).
	move(r(1),r(0)).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(3),0)).
	move([r(3)+CALL_BLOCK_RETRY_ADDRESS_OFFSET],r(0)).
	jump(nt,eq,r(0),r(1),l('# sweep_call_stack'/3,3)).
label(l('# sweep_call_stack'/3,2)).
	allocate(3).
	move(r(4),r(0)).
	move(r(0),p(0)).
	move(r(3),r(1)).
	move(r(2),p(1)).
	move(r(2),r(3)).
	pragma(tag(r(1),0)).
	move([r(1)+CALL_BLOCK_NEXT_CALL_OFFSET],r(2)).
	move(r(2),p(2)).
	call('$ delete_call'/4).
	move(p(2),r(0)).
	move(p(0),r(1)).
	move(p(1),r(2)).
	deallocate(3).
	jump('# sweep_call_stack'/3).
label(l('# sweep_call_stack'/3,3)).
	pragma(tag(r(3),0)).
	move([r(3)+CALL_BLOCK_NEXT_CALL_OFFSET],r(0)).
	move(r(4),r(1)).
	jump('# sweep_call_stack'/3).
