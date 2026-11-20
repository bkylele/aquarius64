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
