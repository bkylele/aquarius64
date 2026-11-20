/*
 * library/sources/Assembly/comparison.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "tags.h"

:- bam_input.

% '# type_number'(+Term, -TypeNumber)
% :- mode('# type_number'(A,B),(deref(A),uninit_reg(B)),true,
%	  (deref(A),nonnegative(B),deref(B)),y).
% '# type_number'/2 is compiled by hand from '$ type_number'/2:
% '$ type_number'(Term, 0) :- var(Term).
% '$ type_number'(Term, 1) :- number(Term).
% '$ type_number'(Term, 2) :- atom(Term).
% '$ type_number'(Term, 3) :- compound(Term).

simple_procedure('# type_number'/2).
#if BAM_MODS
	switch(r(0),[tvar-l('# type_number'/2,4),
		     tstr-l('# type_number'/2,3),
		     tlst-l('# type_number'/2,3),
		     tatm-l('# type_number'/2,2)], l('# type_number'/2,1)).
label(l('# type_number'/2,1)).
	move(tint^1,r(1)).
	simple_return.
label(l('# type_number'/2,2)).
	move(tint^2,r(1)).
	simple_return.
label(l('# type_number'/2,3)).
	move(tint^3,r(1)).
	simple_return.
label(l('# type_number'/2,4)).
	move(tint^0,r(1)).
	simple_return.
#else
	test(ne,tvar,r(0),l('# type_number'/2,1)).
	move(tint^0,r(1)).
	simple_return.
label(l('# type_number'/2,1)).
	test(ne,tatm,r(0),l('# type_number'/2,2)).
	move(tint^2,r(1)).
	simple_return.
label(l('# type_number'/2,2)).
	test(ne,tstr,r(0),l('# type_number'/2,3)).
	move(tint^3,r(1)).
	simple_return.
label(l('# type_number'/2,3)).
	test(ne,tlst,r(0),l('# type_number'/2,4)).
	move(tint^3,r(1)).
	simple_return.
label(l('# type_number'/2,4)).
	move(tint^1,r(1)).
	simple_return.
#endif

% '# compare'(+TypeNumber, -Relation, +Term1, +Term2)
% :- mode('# compare'(A,B,C,D),(deref(A),uninit(B),deref(C),deref(D)),
%	  nonnegative(A),((B== >;B== <;B== =),deref(B),deref(C),deref(D)),n).
% '# compare'/4 is compiled by hand from '$ compare'/4:
% % var-var
% '$ compare'(0, Relation, Term1, Term2) :-
%	'# compare_vars'(Term1, Term2, X), Relation = X.
%
% % number-number
% '$ compare'(1, >, Term1, Term2) :-
%	Term1 > Term2, !.
% '$ compare'(1, <, Term1, Term2) :-
%	Term1 < Term2, !.
% '$ compare'(1, >, Term1, Term2) :-
%	float(Term1), integer(Term2), !.
% '$ compare'(1, <, Term1, Term2) :-
%	integer(Term1), float(Term2), !.
% '$ compare'(1, =, _, _).
%
% % atom-atom
% '$ compare'(2, Relation, Term1, Term2) :-
%	'$ atom_chars 1 *2'(Term1, Chars1),
%	'$ atom_chars 1 *2'(Term2, Chars2),
%	'# compare_names'(Relation, Chars1, Chars2).
%
% % compound-compound
% '$ compare'(3, Relation, Term1, Term2) :-
%	'$ functor 1 *2 *3'(Term1, Symbol1, Arity1),
%	'$ functor 1 *2 *3'(Term2, Symbol2, Arity2),
%	( Arity1 > Arity2 ->
%	    Relation = >
%	; Arity1 < Arity2 ->
%	    Relation = <
%	; '$ atom_chars 1 *2'(Symbol1, Chars1),
%	  '$ atom_chars 1 *2'(Symbol2, Chars2),
%	  '# compare_names'(SymbolRelation, Chars1, Chars2),
%	  ( SymbolRelation \== = ->
%	      Relation = SymbolRelation
%	  ; '# compare_args'(0, Arity1, Relation, Term1, Term2)
%	  )
%	).
procedure('# compare'/4).
	entry('# compare'/4,4).
	equal(r(0),tint^0,'# compare 1').
	jump(nt,leu,r(2),r(3),l('# compare'/4,1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare'/4,1)).
	jump(nt,eq,r(2),r(3),l('# compare'/4,2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare'/4,2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ =,[r(1)]).
	return.
label('# compare 1').
	equal(r(0),tint^1,'# compare 2').
#if FLOAT
# if BAM_MODS
	switch(r(2),[tflt-'# compare 1 B'],l('# compare 1',3)).
label(l('# compare 1',3)).
	switch(r(3),[tflt-'# compare 1 A'],l('# compare 1',4)).
label(l('# compare 1',4)).
# else
	test(eq,tflt,r(2),'# compare 1 B').
	test(eq,tflt,r(3),'# compare 1 A').
# endif
#endif
	jump(ti,les,r(2),r(3),l('# compare 1',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare 1',1)).
	jump(ti,eq,r(2),r(3),l('# compare 1',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare 1',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ =,[r(1)]).
	return.
#if FLOAT
label('# compare 1 A').
	i2f(r(2),r(2)).
	jump(tf,les,r(2),r(3),l('# compare 1 A',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare 1 A',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label('# compare 1 B').
# if BAM_MODS
	switch(r(3),[tflt-'# compare 1 C'],l('# compare 1 B',2)).
label(l('# compare 1 B',2)).
# else
	test(eq,tflt,r(3),'# compare 1 C').
# endif
	i2f(r(3),r(3)).
	jump(tf,ges,r(2),r(3),l('# compare 1 B',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare 1 B',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label('# compare 1 C').
	jump(tf,les,r(2),r(3),l('# compare 1 C',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare 1 C',1)).
	jump(tf,eq,r(2),r(3),l('# compare 1 C',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare 1 C',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ =,[r(1)]).
	return.
#endif
label('# compare 2').
	equal(r(0),tint^2,'# compare 3').
	allocate(3).
	move(r(1),p(0)).
	move(r(3),p(1)).
	move(r(2),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(r(1),p(2)).
	move(p(1),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(r(1),r(2)).
	move(p(2),r(1)).
	move(p(0),r(0)).
	deallocate(3).
	jump('# compare_names'/3).
label('# compare 3').
	allocate(7).
	move(r(1),p(0)).
	move(r(2),p(1)).
	move(r(3),p(2)).
	move(r(2),r(0)).
	call('$ functor 1 *2 *3'/3).
	move(r(1),p(3)).
	move(r(2),p(4)).
	move(p(2),r(0)).
	call('$ functor 1 *2 *3'/3).
	move(p(4),r(0)).
	jump(ti,les,r(0),r(2),l('# compare 3',1)).
	pragma(tag(p(0),tvar)).
	move(tatm^ >,[p(0)]).
	deallocate(7).
	return.
label(l('# compare 3',1)).
	jump(nt,eq,r(0),r(2),l('# compare 3',2)).
	pragma(tag(p(0),tvar)).
	move(tatm^ <,[p(0)]).
	deallocate(7).
	return.
label(l('# compare 3',2)).
	move(r(1),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(r(1),p(5)).
	move(p(3),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(tvar^r(h),r(0)).
#if HEAP_ALIGN_2
	adda(r(h),2,r(h)).	% Double-word alignment
#else
	adda(r(h),1,r(h)).
#endif
	move(r(0),p(6)).
	move(p(5),r(2)).
	call('# compare_names'/3).
	pragma(tag(p(6),tvar)).
	move([p(6)],r(0)).
	equal(r(0),tatm^ =,l('# compare 3',3)).
	move(tint^0,r(0)).
	move(p(4),r(1)).
	move(p(0),r(2)).
	move(p(1),r(3)).
	move(p(2),r(4)).
	deallocate(7).
	jump('# compare_args'/5).
label(l('# compare 3',3)).
	pragma(tag(p(0),tvar)).
	move(r(0),[p(0)]).
	deallocate(7).
	return.

% '# compare_names'(-Relation, +Chars1, +Chars2)
% :- mode('# compare_names'(A,B,C),uninit(A),(list(B),ground(B),rderef(B),
%	  list(C),ground(C),rderef(C)),((A == >;A == <;A == =),deref(A)),n).
% '# compare_names'/2 is compiled by hand from '$ compare_names'/2:
% '$ compare_names'(=, [], []).
% '$ compare_names'(<, [], Chars2) :-
%	Chars2 \== [].
% '$ compare_names'(>, Chars1, []) :-
%	Chars1 \== [].
% '$ compare_names'(Relation, [Char1|Chars1], [Char2|Chars2]) :-
%	( Char1 > Char2 ->
%	    Relation = >
%	; Char1 < Char2 ->
%	    Relation = <
%	; '$ compare_names'(Relation, Chars1, Chars2)
%	).
procedure('# compare_names'/3).
	entry('# compare_names'/3,3).
	equal(r(1),tatm^[],l('# compare_names'/3,2)).
	equal(r(2),tatm^[],l('# compare_names'/3,1)).
	pragma(tag(r(0),tvar)).
	move(tatm^ =,[r(0)]).
	return.
label(l('# compare_names'/3,1)).
	pragma(tag(r(0),tvar)).
	move(tatm^ <,[r(0)]).
	return.
label(l('# compare_names'/3,2)).
	equal(r(2),tatm^[],l('# compare_names'/3,3)).
	pragma(tag(r(0),tvar)).
	move(tatm^ >,[r(0)]).
	return.
label(l('# compare_names'/3,3)).
	pragma(tag(r(1),tlst)).
	move([r(1)],r(3)).
	pragma(tag(r(2),tlst)).
	move([r(2)],r(4)).
	jump(ti,les,r(3),r(4),l('# compare_names'/3,4)).
	pragma(tag(r(0),tvar)).
	move(tatm^ >,[r(0)]).
	return.
label(l('# compare_names'/3,4)).
	jump(ti,eq,r(3),r(4),l('# compare_names'/3,5)).
	pragma(tag(r(0),tvar)).
	move(tatm^ <,[r(0)]).
	return.
label(l('# compare_names'/3,5)).
	pragma(tag(r(1),tlst)).
	move([r(1)+1],r(1)).
	pragma(tag(r(2),tlst)).
	move([r(2)+1],r(2)).
	jump('# compare_names'/3).

% '# compare_args'(+Done, +Arity, -Relation, +Term1, +Term2)
% :- mode('# compare_args'(A,B,C,D,E),(deref(A),deref(B),uninit(C),deref(D),
%	  deref(E)),(nonnegative(A),nonnegative(B),compound(D),compound(E)),
%	  ((C == >;C == <;C == =),deref(C)),n).
% '# compare_args'/5 is compiled by hand from '$ compare_args'/5:
% '$ compare_args'(Done, Arity, =, _, _) :-
%	Done =:= Arity.
% '$ compare_args'(Done, Arity, Relation, Term1, Term2) :-
%	Done =\= Arity,
%	Next is Done+1,
%	'$ arg 1 2 *3'(Next, Term1, Arg1),
%	'$ arg 1 2 *3'(Next, Term2, Arg2),
%	'$ compare *1'(ArgRelation, Arg1, Arg2),
%	( ArgRelation \== = ->
%	    Relation = ArgRelation
%	; '$ compare_args'(Next, Arity, Relation, Term1, Term2)
%	).
procedure('# compare_args'/5).
	entry('# compare_args'/5,5).
	jump(ti,ne,r(0),r(1),l('# compare_args'/5,1)).
	pragma(tag(r(2),tvar)).
	move(tatm^ =,[r(2)]).
	return.
label(l('# compare_args'/5,1)).
	add(ti,r(0),tint^1,r(0)).
	allocate(7).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	move(r(3),r(1)).
	call('$ arg 1 2 *3'/3).
	move(r(2),p(5)).
	move(p(0),r(0)).
	move(p(4),r(1)).
	call('$ arg 1 2 *3'/3).
	move(tvar^r(h),r(0)).
#if HEAP_ALIGN_2
	adda(r(h),2,r(h)).
#else
	adda(r(h),1,r(h)).
#endif
	move(r(0),p(6)).
	move(p(5),r(1)).
	call('$ compare *1'/3).
	pragma(tag(p(6),tvar)).
	move([p(6)],r(0)).
	equal(r(0),tatm^ =,l('# compare_args'/5,2)).
	move(p(0),r(0)).
	move(p(1),r(1)).
	move(p(2),r(2)).
	move(p(3),r(3)).
	move(p(4),r(4)).
	deallocate(7).
	jump('# compare_args'/5).
label(l('# compare_args'/5,2)).
	pragma(tag(p(2),tvar)).
	move(r(0),[p(2)]).
	deallocate(7).
	return.

% '# merge'(+KeyPosition, +Order, +List1, +List2, -List)
% :- mode('# merge'(A,B,C,D,E),(deref(A),deref(B),uninit(E)),
%	  (nonnegative(A),atom(B),ground(C),ground(D)),true,n).
% '# merge'/5 is compiled by hand from '$ merge'/5:
% '$ merge'(_, _, [], [], []).
% '$ merge'(_, _, [], L, L) :- L \== [].
% '$ merge'(_, _, L, [], L) :- L \== [].
% '$ merge'(KeyPosition, Order, [X1|T1], [X2|T2], [X|T]) :-
%	( KeyPosition =:= 0 ->
%	    '$ compare *1'(KeyRelation, X1, X2)
%	; '$ arg 1 2 *3'(KeyPosition, X1, Key1),
%	  '$ arg 1 2 *3'(KeyPosition, X2, Key2),
%	  '$ compare *1'(KeyRelation, Key1, Key2)
%	),
%	'$ sense'(Order, KeyRelation, Sense),
%	( Sense =:= 2 ->
%	    X = X2, '$ merge'(KeyPosition, Order, [X1|T1], T2, T)
%	; Sense =:= 1 ->
%	    X = X1, '$ merge'(KeyPosition, Order, T1, [X2|T2], T)
%	; % Sense =:= 0 ->
%	    X = X1, '$ merge'(KeyPosition, Order, T1, T2, T)
%	).
procedure('# merge'/5).
	entry('# merge'/5,5).
	deref(r(2),r(2)).
	deref(r(3),r(3)).
	equal(r(2),tatm^[],l('# merge'/5,2)).
	equal(r(3),tatm^[],l('# merge'/5,1)).
	pragma(tag(r(4),tvar)).
	move(r(2),[r(4)]).
	return.
label(l('# merge'/5,1)).
	pragma(tag(r(4),tvar)).
	move(r(3),[r(4)]).
	return.
label(l('# merge'/5,2)).
	equal(r(3),tatm^[],l('# merge'/5,3)).
	pragma(tag(r(4),tvar)).
	move(r(2),[r(4)]).
	return.
label(l('# merge'/5,3)).
	pragma(tag(r(2),tlst)).
	deref([r(2)],r(5)).	% TG 12/22/92
	pragma(tag(r(3),tlst)).
	deref([r(3)],r(6)).	% TG 12/22/92
	allocate(9).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	move(r(5),p(5)).
	move(r(6),p(6)).
	equal(r(0),tint^0,l('# merge'/5,4)).
	move(tvar^r(h),r(0)).
#if HEAP_ALIGN_2
	adda(r(h),2,r(h)).
#else
	adda(r(h),1,r(h)).
#endif
	move(r(0),p(7)).
	move(r(5),r(1)).	% TG 12/22/92
	move(r(6),r(2)).	% TG 12/22/92
	call('$ compare *1'/3).
	jump(l('# merge'/5,5)).
label(l('# merge'/5,4)).
	move(r(5),r(1)).
	call('$ arg 1 2 *3'/3).
	move(r(2),p(8)).
	move(p(0),r(0)).
	move(p(6),r(1)).
	call('$ arg 1 2 *3'/3).
	move(tvar^r(h),r(0)).
#if HEAP_ALIGN_2
	adda(r(h),2,r(h)).
#else
	adda(r(h),1,r(h)).
#endif
	move(r(0),p(7)).
	move(p(8),r(1)).
	call('$ compare *1'/3).
label(l('# merge'/5,5)).
	move(p(1),r(0)).
	pragma(tag(p(7),tvar)).
	move([p(7)],r(1)).
	call('$ sense'/3).
	move(p(0),r(0)).
	move(p(1),r(1)).
	jump(ti,ne,r(2),tint^2,l('# merge'/5,6)).
	move(p(2),r(2)).
	pragma(tag(p(3),tlst)).
	move([p(3)+1],r(3)).
	pragma(tag(p(4),tvar)).
	move(tlst^r(h),[p(4)]).
	pragma(push(term(2))).
	pragma(push(cons)).
	push(p(6),r(h),1).
	move(tvar^r(h),r(4)).
	adda(r(h),1,r(h)).
	deallocate(9).
	jump('# merge'/5).
label(l('# merge'/5,6)).
	jump(ti,ne,r(2),tint^1,l('# merge'/5,7)).
	pragma(tag(p(2),tlst)).
	move([p(2)+1],r(2)).
	move(p(3),r(3)).
	pragma(tag(p(4),tvar)).
	move(tlst^r(h),[p(4)]).
	pragma(push(term(2))).
	pragma(push(cons)).
	push(p(5),r(h),1).
	move(tvar^r(h),r(4)).
	adda(r(h),1,r(h)).
	deallocate(9).
	jump('# merge'/5).
label(l('# merge'/5,7)).
	pragma(tag(p(2),tlst)).
	move([p(2)+1],r(2)).
	pragma(tag(p(3),tlst)).
	move([p(3)+1],r(3)).
	pragma(tag(p(4),tvar)).
	move(tlst^r(h),[p(4)]).
	pragma(push(term(2))).
	pragma(push(cons)).
	push(p(5),r(h),1).
	move(tvar^r(h),r(4)).
	adda(r(h),1,r(h)).
	deallocate(9).
	jump('# merge'/5).
