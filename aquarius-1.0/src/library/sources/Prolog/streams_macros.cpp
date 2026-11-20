/*
 * library/sources/Prolog/streams_macros.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "memory.h"
#include "tags.h"

% '# make_state_block'(+ReferenceCount, +TerminalBlock, +CharacterCount,
%		       +LineCount, +LinePosition, -StateBlock)
:- mode('# make_state_block'(A,B,C,D,E,F),(deref(A),deref(B),deref(C),
	deref(D),deref(E),uninit_reg(F)),true,(ground(F),rderef(F)),y).
:- macro(('# make_state_block'(A,B,C,D,E,F) :-
	move(r(state_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,STATE_BLOCK_SIZE,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(state_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+STATE_BLOCK_REFERENCE_COUNT_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+STATE_BLOCK_TERMINAL_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+STATE_BLOCK_CHARACTER_COUNT_OFFSET]),
	pragma(tag(R0,0)),
	move(D,[R0+STATE_BLOCK_LINE_COUNT_OFFSET]),
	pragma(tag(R0,0)),
	move(E,[R0+STATE_BLOCK_LINE_POSITION_OFFSET]),
	move(R0,F))).

% '# make_stream_block'(+File, +AbsoluteFileName, +Mode, +StreamId, +State,
%			+Preceding, +Next, -StreamBlock)
:- mode('# make_stream_block'(A,B,C,D,E,F,G,H),(deref(A),deref(B),deref(C),
	deref(D),deref(E),deref(F),deref(G),uninit_reg(H)),true,(ground(H),
	rderef(H)),y).
:- macro(('# make_stream_block'(A,B,C,D,E,F,G,H) :-
	move(r(stream_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,STREAM_BLOCK_SIZE,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(stream_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+STREAM_BLOCK_FILE_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+STREAM_BLOCK_ABSOLUTE_FILE_NAME_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+STREAM_BLOCK_MODE_OFFSET]),
	pragma(tag(R0,0)),
	move(D,[R0+STREAM_BLOCK_STREAM_ID_OFFSET]),
	pragma(tag(R0,0)),
	move(E,[R0+STREAM_BLOCK_STATE_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(F,[R0+STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(G,[R0+STREAM_BLOCK_NEXT_STREAM_BLOCK_OFFSET]),
	move(R0,H))).

% '# make_terminal_block'(+Terminal, +State, +Preceding, -TerminalBlock)
:- mode('# make_terminal_block'(A,B,C,D),(deref(A),deref(B),deref(C),
	uninit_reg(D)),true,(ground(D),rderef(D)),y).
:- macro(('# make_terminal_block'(A,B,C,D) :-
	move(r(terminal_block_free),R0),
	equal(R0,tint^0,L1),
	move(r(system_heap_next),R0),
	adda(R0,TERMINAL_BLOCK_SIZE,r(system_heap_next)),
	jump(L2),
label(L1),
	pragma(tag(R0,0)),
	move([R0],r(terminal_block_free)),
label(L2),
	pragma(tag(R0,0)),
	move(A,[R0+TERMINAL_BLOCK_TERMINAL_OFFSET]),
	pragma(tag(R0,0)),
	move(B,[R0+TERMINAL_BLOCK_STATE_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(C,[R0+TERMINAL_BLOCK_PRECEDING_TERMINAL_BLOCK_OFFSET]),
	pragma(tag(R0,0)),
	move(tint^0,[R0+TERMINAL_BLOCK_NEXT_TERMINAL_BLOCK_OFFSET]),
	move(R0,D))).

% '# get_state_block_arg'(+Offset, +StateBlock, -Arg)
:- mode('# get_state_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_state_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_stream_block_arg'(+Offset, +StreamBlock, -Arg)
:- mode('# get_stream_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(ground(C),rderef(C)),y).
:- macro(('# get_stream_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# get_terminal_block_arg'(+Offset, +TerminalBlock, -Arg)
:- mode('# get_terminal_block_arg'(A,B,C),(deref(A),deref(B),uninit_reg(C)),
	true,(ground(C),rderef(C)),y).
:- macro(('# get_terminal_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move([R0],C))).

% '# set_state_block_arg'(+Offset, +StateBlock, +Arg)
:- mode('# set_state_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_state_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_stream_block_arg'(+Offset, +StreamBlock, +Arg)
:- mode('# set_stream_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,true,
	y).
:- macro(('# set_stream_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# set_terminal_block_arg'(+Offset, +TerminalBlock, +Arg)
:- mode('# set_terminal_block_arg'(A,B,C),(deref(A),deref(B),deref(C)),true,
	true,y).
:- macro(('# set_terminal_block_arg'(A,B,C) :-
	ord(integer,A,R0),
	adda(B,R0,R0),
	pragma(tag(R0,0)),
	move(C,[R0]))).

% '# free_state_block'(+StateBlock)
:- mode('# free_state_block'(A),deref(A),true,true,y).
:- macro(('# free_state_block'(A) :-
	pragma(tag(A,0)),
	move(r(state_block_free),[A]),
	move(A,r(state_block_free)))).

% '# free_stream_block'(+StreamBlock)
:- mode('# free_stream_block'(A),deref(A),true,true,y).
:- macro(('# free_stream_block'(A) :-
	pragma(tag(A,0)),
	move(r(stream_block_free),[A]),
	move(A,r(stream_block_free)))).

% '# free_terminal_block'(+TerminalBlock)
:- mode('# free_terminal_block'(A),deref(A),true,true,y).
:- macro(('# free_terminal_block'(A) :-
	pragma(tag(A,0)),
	move(r(terminal_block_free),[A]),
	move(A,r(terminal_block_free)))).

% '# get_stream_list'(-List)
:- mode('# get_stream_list'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- macro(('# get_stream_list'(A) :-
	move(r(stream_list),A))).

% '# set_stream_list'(+StreamBlock)
:- mode('# set_stream_list'(A),deref(A),true,true,y).
:- macro(('# set_stream_list'(A) :-
	move(A,r(stream_list)))).

% '# get_terminal_list'(-List)
:- mode('# get_terminal_list'(A),uninit_reg(A),true,(ground(A),rderef(A)),y).
:- macro(('# get_terminal_list'(A) :-
	move(r(terminal_list),A))).

% '# set_terminal_list'(+TerminalBlock)
:- mode('# set_terminal_list'(A),deref(A),true,true,y).
:- macro(('# set_terminal_list'(A) :-
	move(A,r(terminal_list)))).

% '# get_current_input_stream'(-StreamBlock)
:- mode('# get_current_input_stream'(A),uninit_reg(A),true,(ground(A),
	rderef(A)),y).
:- macro(('# get_current_input_stream'(A) :-
	move(r(current_input_stream),A))).

% '# set_current_input_stream'(+StreamBlock)
:- mode('# set_current_input_stream'(A),deref(A),true,true,y).
:- macro(('# set_current_input_stream'(A) :-
	move(A,r(current_input_stream)))).

% '# get_current_output_stream'(-StreamBlock)
:- mode('# get_current_output_stream'(A),uninit_reg(A),true,(ground(A),
	rderef(A)),y).
:- macro(('# get_current_output_stream'(A) :-
	move(r(current_output_stream),A))).

% '# set_current_output_stream'(+StreamBlock)
:- mode('# set_current_output_stream'(A),deref(A),true,true,y).
:- macro(('# set_current_output_stream'(A) :-
	move(A,r(current_output_stream)))).
