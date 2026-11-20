/*
 * library/sources/Prolog/destructive_macros.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

#if BDA
% '# bda_structure_arg'(+Number, +Structure, +Arg)
:- mode('# bda_structure_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,y).
:- macro(('# bda_structure_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,tstr)),
	trail_bda(R0),
	pragma(tag(R0,tstr)),
	move(C,[R0]))).

% '# bda_cons_car'(+Cons, +Car)
:- mode('# bda_cons_car'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# bda_cons_car'(A,B) :-
	pragma(tag(A,tlst)),
	trail_bda(A),
	pragma(tag(A,tlst)),
	move(B,[A]))).

% '# bda_cons_cdr'(+Cons, +Cdr)
:- mode('# bda_cons_cdr'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# bda_cons_cdr'(A,B) :-
	adda(A,1,R0),
	pragma(tag(R0,tlst)),
	trail_bda(R0),
	pragma(tag(R0,tlst)),
	move(B,[R0]))).
#endif

#if SDA
% '# sda_structure_arg'(+Number, +Structure, +Arg)
:- mode('# sda_structure_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,y).
:- macro(('# sda_structure_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,tstr)),
	queue_sda(R0,C))).

% '# sda_cons_car'(+Cons, +Car)
:- mode('# sda_cons_car'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# sda_cons_car'(A,B) :-
	pragma(tag(A,tstr)),
	queue_sda(A,B))).

% '# sda_cons_cdr'(+Cons, +Cdr)
:- mode('# sda_cons_cdr'(A,B),(deref(A),deref(B)),true,true,y).
:- macro(('# sda_cons_cdr'(A,B) :-
	adda(A,1,R0),
	pragma(tag(R0,tstr)),
	queue_sda(R0,B))).

% '# step'
:- mode('# step',true,true,true,y).
:- macro(('# step' :-
	step)).
#endif
