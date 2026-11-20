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
