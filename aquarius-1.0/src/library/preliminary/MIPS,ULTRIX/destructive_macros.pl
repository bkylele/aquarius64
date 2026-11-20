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
