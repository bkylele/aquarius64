% :- o(analyze).

% This file is a self-contained version of the microcode compactor
% that compacts an S combinator.

% See the file Combinator/s.mic.script2 to see what the output looks like.

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%	a simple microcode compactor for a subset of 8600 microcode
%	uses branch and bound along with approximate trace compaction (Fisher).
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%
%	Data structures used:
%
%	microorder list (MOs)
%		Each element corresponds to an individual microorder.
%		The microorder is of the form:
%			microorder(MO_number,Operation,Dependencies)
%		The three parts of the microorder should be accessed
%		using microorder_num, microorder_op, and microorder_dep.
%		Operation is a generic operation--the program picks
%		a specific microoperation (e.g. MOV R[R0] R[T0] can
%		be done as is or as SHIFTA R[R0] R[T0], etc.).
%	solution list (Soln)
%		Each element is a list of microorders placed in a
%		microinstruction.
%		These microorders are just the operation done and this
%		may be different from 'Operation' given as input.
%	assignment list (Assign_in & Assign_out)
%		Each element contains a list of microorder numbers
%		assigned to a particular microinstruction number.
%		The elements are of the form:
%			assignment(MI_number,MO_number_list)
%		This info is needed to check dependencies for MOs still
%		being placed into MIs.
%	datapath usage (Datapath)
%		A structure that is used to prevent datapath usage
%		conflicts within a given microinstruction.
%		It is initialized to all unbound vars (using init_datapath),
%		then as microorders are added to the current microinstruction,
%		datapath usage is registered by binding.
%
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

:- dynamic(bound/1).

main :-
	main(MIcount).

main(MIcount) :-
	update_bound(999),
	% 24.9 Start_time is cputime,
	get_microorders(MOs),
	do_microinstruction(0,MOs,[],Soln,[assignment(0,[])],MIcount,MOs_old),
	update_bound(MIcount),
	% 24.9 Time is cputime - Start_time, nl, 
	write(MIcount), nl,
	output(Soln), nl,
	write(MIcount), nl,
	% 24.9 write(Time), nl,
	write('-------------------------'), nl.

update_bound(New_bound) :-
	bound(_),
	retract(bound(_)),
	assert(bound(New_bound)), !.
update_bound(New_bound) :-
	assert(bound(New_bound)), !.
	

do_microinstruction(MIcount,[],Soln,Soln,_,MIcount,_) :- !. 
do_microinstruction(MInum,MOs,Soln_in,[MIsoln|Soln_out],Assign_in,MIcount,
		MOs_old) :-
	init_datapath(Datapath),
	microinstruction(MOs,MOs_unused,MInum,Assign_in,Assign_out,Datapath,
		[],MIsoln),
	bound(MIbound), 
	MIbound1 is MIbound - 1,
	MInum < MIbound1,		% for branch and bound
%	MOs_old \== MOs_unused,		% two consecutive nops not allowed
%nl,write(MInum),write(':'),write(MIsoln),
	Next_MInum is MInum + 1,
	do_microinstruction(Next_MInum,MOs_unused,Soln_in,Soln_out,
		[assignment(Next_MInum,[])|Assign_out],MIcount,MOs).
	
microinstruction([],[],_,Assignments,Assignments,_,MIsoln,MIsoln).
microinstruction([MO|MOs],MOs_unused,MInum,Assign_in,Assign_out,Datapath,
		MIsoln,[MOname|MIsoln_new]) :-
	last_chance(MO,MInum,Assign_in), !,
	pack_microorder(MO,MInum,Assign_in,Datapath,MOname),
	microorder_num(MO,MOnum),
%write(MOnum),write('|'),
	add_assignment(MOnum,Assign_in,NewAssign),
	microinstruction(MOs,MOs_unused,MInum,NewAssign,Assign_out,Datapath,
		MIsoln,MIsoln_new).
microinstruction([MO|MOs],MOs_unused,MInum,Assign_in,Assign_out,Datapath,
		MIsoln,[MOname|MIsoln_new]) :-
	pack_microorder(MO,MInum,Assign_in,Datapath,MOname),
	microorder_num(MO,MOnum),
%write(MOnum),write('|'),
	add_assignment(MOnum,Assign_in,NewAssign),
	microinstruction(MOs,MOs_unused,MInum,NewAssign,Assign_out,Datapath,
		MIsoln,MIsoln_new).
microinstruction([MO|MOs],[MO|MOs_unused],MInum,Assign_in,Assign_out,
		Datapath,MIsoln,MIsoln_new) :-
	microinstruction(MOs,MOs_unused,MInum,Assign_in,Assign_out,Datapath,
		MIsoln,MIsoln_new).

last_chance(MO,MInum,Assign) :-
	microorder_dep(MO,Dependency),
	last_chance1(Dependency,Assign,MInum).

last_chance1([Dep|_],Assignments,MInum) :-
	last_chance2(Dep,Assignments,MInum).
last_chance1([_|Dep_tail],Assignments,MInum) :-
	last_chance1(Dep_tail,Assignments,MInum).

last_chance2(Dep,[assignment(MInum2,MOs)|_],MInum) :-
	dep_max_delay(Dep,Max_delay),
	MInum is MInum2 + Max_delay, !,
	dep_order_num(Dep,MOnum),
	member(MOnum,MOs).
last_chance2(Dep,[_|Assign_tail],MInum) :-
	last_chance2(Dep,Assign_tail,MInum).


pack_microorder(MO,MInum,Assignments,Datapath,MOname) :-
	microorder_dep(MO,Dependency),
	check_dep(Dependency,Assignments,MInum), !,
	microorder_op(MO,Op),
	check_microorder(Op),
	microorder(Op,Datapath,MOname).

check_microorder(Op) :-
	microorder(Op,_,_), !.
check_microorder(Op) :-
	nl, write('Unkown opcode:  '),
	write(Op), nl.
	
check_dep([],_,_).
check_dep([Dep|Dep_tail],Assignments,MInum) :-
	check_dep2(Dep,Assignments,MInum),
	check_dep(Dep_tail,Assignments,MInum).

check_dep2(Dep,[assignment(MInum2,MOs)|_],MInum) :-
	dep_min_delay(Dep,Min_delay),
	Tmin is MInum2 + Min_delay,
	Tmin =< MInum,
	dep_order_num(Dep,MOnum),
	member(MOnum,MOs), !.
check_dep2(Dep,[assignment(MInum2,MOs)|Assign_tail],MInum) :-
	dep_max_delay(Dep,Max_delay),
	Tmax is MInum2 + Max_delay,
	Tmax > MInum,
	check_dep2(Dep,Assign_tail,MInum).
	
add_assignment(MOnum,[assignment(MInum,MOs)|Assign_tail],
		     [assignment(MInum,[MOnum|MOs])|Assign_tail]).

dep_order_num(dependency(N,_,_),N).
dep_min_delay(dependency(_,M,_),M).
dep_max_delay(dependency(_,_,M),M).

microorder_num(microorder(N,_,_),N).
microorder_op(microorder(_,Op,_),Op).
microorder_dep(microorder(_,_,D),D).

member(M,[M|_]).
member(M,[_|T]) :- member(M,T).

output([]).
output([MI|Soln_tail]) :-
	outputMI(MI), !,
	output(Soln_tail).

outputMI([]) :- 
	outputMO(nop), nl, nl.
outputMI([MO]) :-  !,
	outputMO(MO), nl, nl.
outputMI([MO|MI_tail]) :-
	outputMO(MO),
	write(','), nl,
	outputMI(MI_tail).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

%	8600 datapath data structure

init_datapath(datapath(Abus,Bbus,ARbus,Wbus,ALUfunc,SHIFTfunc)).
abus(datapath(Abus,_,_,_,_,_),Abus).
bbus(datapath(_,Bbus,_,_,_,_),Bbus).
arbus(datapath(_,_,ARbus,_,_,_),ARbus).
wbus(datapath(_,_,_,Wbus,_,_),Wbus).
alufunc(datapath(_,_,_,_,ALUfunc,_),ALUfunc).
shiftfunc(datapath(_,_,_,_,_,SHIFTfunc),SHIFTfunc).
	
%	8600 microorder macros

microorder(			mov(r(X),r(Y)),
	Datapath,
	mov(r(X),r(Y))) :-
	abus(Datapath,r(X)),
	alufunc(Datapath,passa),
	arbus(Datapath,r(X)),
	wbus(Datapath,[r(X),r(Y)]).

microorder(			mov(r(X),r(Y)),
	Datapath,
	movb(r(X),r(Y))) :-
	bbus(Datapath,r(X)),
	alufunc(Datapath,passb),
	arbus(Datapath,r(X)),
	wbus(Datapath,[r(X),r(Y)]).

microorder(			mov(r(X),r(Y)),
	Datapath,
	shift(r(X),r(Y))) :-
	abus(Datapath,r(X)),
	shiftfunc(Datapath,0),
	arbus(Datapath,r(X)),
	wbus(Datapath,[r(X),r(Y)]).

microorder(			mov(r(X),r(Y)),
	Datapath,
	shiftb(r(X),r(Y))) :-
	bbus(Datapath,r(X)),
	shiftfunc(Datapath,32),
	abus(Datapath,T),
	arbus(Datapath,T),
	wbus(Datapath,[r(X),r(Y)]).

microorder(			mov(r(X),vmq),
	Datapath,
	mov(r(X),vmq)) :-
	abus(Datapath,r(X)),
	alufunc(Datapath,passa).

microorder(			mov(r(X),vmq),
	Datapath,
	movb(r(X),vmq)) :-
	bbus(Datapath,r(X)),
	alufunc(Datapath,passb).

microorder(			mov(vmq,r(X)),
	Datapath,
	mov(vmq,r(X))) :-
	abus(Datapath,vmq),
	alufunc(Datapath,passa),
	arbus(Datapath,vmq),
	wbus(Datapath,[vmq,r(X)]).

microorder(			mov(vmq,r(X)),
	Datapath,
	shifta(vmq,r(X))) :-
	abus(Datapath,vmq),
	arbus(Datapath,vmq),
	shiftfunc(Datapath,0),
	wbus(Datapath,[vmq,r(X)]).

microorder(			mov(opbus,r(X)),
	Datapath,
	mov(opbus,r(X))) :-
	bbus(Datapath,opbus),
	alufunc(Datapath,passb),
	arbus(Datapath,opbus),
	wbus(Datapath,[opbus,r(X)]).

microorder(			mov(opbus,r(X)),
	Datapath,
	shift(opbus,r(X))) :-
	bbus(Datapath,opbus),
	shiftfunc(Datapath,32),
	abus(Datapath,T),
	arbus(Datapath,T),
	wbus(Datapath,[opbus,r(X)]).

microorder(			mov(opbus,vmq),
	Datapath,
	mov(opbus,vmq)) :-
	bbus(Datapath,opbus),
	alufunc(Datapath,passb).

microorder(			mov(r(X),state),
	Datapath,
	mov(r(X),state)) :-
	abus(Datapath,r(X)),
	alufunc(Datapath,passa),
	arbus(Datapath,r(X)).

microorder(			mov(opbus,state),
	Datapath,
	mov(opbus,state)) :-
	bbus(Datapath,opbus),
	alufunc(Datapath,passb),
	arbus(Datapath,r(X)),
	wbus(Datapath,[opbus,r(state)]).

microorder(			mov(r(X),state),
	Datapath,
	shifta(r(X),state)) :-
	abus(Datapath,r(X)),
	shiftfunc(Datapath,passa),
	arbus(Datapath,r(X)),
	wbus(Datapath,[r(X),r(state)]).

microorder(			add(r(X),r(Y),r(Z)),
	Datapath,
	add(r(X),r(Y),r(Z))) :-
	abus(Datapath,r(X)),
	bbus(Datapath,r(Y)),
	alufunc(Datapath,add),
	arbus(Datapath,r(X)+r(Y)),
	wbus(Datapath,[r(X)+r(Y),r(Z)]).

microorder(			add(r(X),r(Y),vmq),
	Datapath,
	add(r(X),r(Y),vmq)) :-
	abus(Datapath,r(X)),
	bbus(Datapath,r(Y)),
	alufunc(Datapath,add).

microorder(			add(r(X),r(Y),nodest),
	Datapath,
	add(r(X),r(Y),nodest)) :-
	abus(Datapath,r(X)),
	bbus(Datapath,r(Y)),
	alufunc(Datapath,add).

microorder(			add(r(X),opbus,r(Y)),
	Datapath,
	add(r(X),opbus,r(Y))) :-
	abus(Datapath,r(X)),
	bbus(Datapath,opbus),
	alufunc(Datapath,add),
	arbus(Datapath,r(X)+opbus),
	wbus(Datapath,[r(X)+opbus,r(Y)]).

microorder(			add(r(X),opbus,nodest),
	Datapath,
	add(r(X),opbus,nodest)) :-
	abus(Datapath,r(X)),
	bbus(Datapath,opbus),
	alufunc(Datapath,add).

microorder(			sub(r(X),r(Y),nodest),
	Datapath,
	sub(r(X),r(Y),nodest)) :-
	abus(Datapath,r(X)),
	bbus(Datapath,r(Y)),
	alufunc(Datapath,sub).

microorder(			subneg(r(X),opbus,r(Y)),
	Datapath,
	subneg(r(X),opbus,r(Y))) :-
	abus(Datapath,r(X)),
	bbus(Datapath,opbus),
	alufunc(Datapath,subneg),
	arbus(Datapath,opbus-r(X)),
	wbus(Datapath,[opbus-r(X),r(Y)]).

microorder(			notand(r(X),r(Y),nodest),
	Datapath,
	notand(r(X),r(Y),nodest)) :-
	abus(Datapath,r(X)),
	bbus(Datapath,r(Y)),
	alufunc(Datapath,notand).

microorder(			add4(r(X),r(Y)),
	Datapath,
	add4(r(X),r(Y))) :-
	abus(Datapath,r(X)),
	alufunc(Datapath,add4),
	arbus(Datapath,r(X)+4),
	wbus(Datapath,[r(X)+4,r(Y)]).

microorder(			add4(r(X),vmq),
	Datapath,
	add4(r(X),vmq)) :-
	abus(Datapath,r(X)),
	alufunc(Datapath,add4).

microorder(			add4(vmq,vmq),
	Datapath,
	add4(vmq,vmq)) :-
	abus(Datapath,vmq),
	alufunc(Datapath,add4).

microorder(			add(r(X),opbus,vmq),
	Datapath,
	add(r(X),opbus,vmq)) :-
	abus(Datapath,r(X)),
	bbus(Datapath,opbus),
	alufunc(Datapath,add).

microorder(			sub4(r(X),r(Y)),
	Datapath,
	sub4(r(X),r(Y))) :-
	abus(Datapath,r(X)),
	alufunc(Datapath,sub4),
	arbus(Datapath,r(X)-4),
	wbus(Datapath,[r(X)-4,r(Y)]).

microorder(			sub4(r(X),vmq),
	Datapath,
	sub4(r(X),vmq)) :-
	abus(Datapath,r(X)),
	alufunc(Datapath,sub4).

microorder(			sub4(vmq,vmq),
	Datapath,
	sub4(vmq,vmq)) :-
	abus(Datapath,vmq),
	alufunc(Datapath,sub4).

microorder(			load(state),
	Datapath,
	load(state)).

microorder(			clock(ucc),
	Datapath,
	clock(ucc)).

microorder(			branch(on(X)),
	Datapath,
	branch(on(X))).

microorder(			write(long,cache),
	Datapath,
	write(long,cache)).

microorder(			read(long,cache),
	Datapath,
	read(long,cache)).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
%	8600 MO output routine

outputMO(MO) :-
	MO =.. [MOop|MOargs],
	write('	'),			% this is a tab--'\t'
	output_opbus(MOargs),
	write_uc(MOop),
	write(' '),
	outputargs(MOop,MOargs).

output_opbus(MOargs) :-
	member(opbus,MOargs), !,
	write('GET EMD,'), nl,
	write('	').
output_opbus(_).

write_uc(Word) :-
	name(Word,Word_list),
	upper_case(Word_list,UC_list),
	name(UC_word,UC_list),
	write(UC_word).

outputargs(mov,[opbus,state]) :- !,
	write('OPBUS R[STATE],'), nl,
	write('	'),
	write('LOAD STATE').
outputargs(shifta,[R,state]) :- !,
	write('SHIFTA '),
	writearg(R),
	write(' R[STATE],'), nl,
	write('	'),
	write('LOAD STATE').
outputargs(read,[Size,Cache]) :- !,
	write('['),
	write_uc(Size),
	write('] '),
	write_uc(Cache).
outputargs(write,[Size,Cache]) :- !,
	write('['),
	write_uc(Size),
	write('] '),
	write_uc(Cache).
outputargs(MOop,[]).
outputargs(MOop,[Arg]) :- !,
	writearg(Arg).
outputargs(MOop,[Arg|Arg_tail]) :-
	writearg(Arg), write(' '),
	outputargs(MOop,Arg_tail).

writearg(X) :-
	integer(X), !,
	write('.'),
	write(X).
writearg(r(X)) :-
	integer(X), !,
	write('R[.'),
	write(X),
	write(']').
writearg(r(X)) :- !,
	write('R['),
	write_uc(X),
	write(']').
writearg(on(X)) :- !,
	write('ON ['),
	write_uc(X),
	write(']').
writearg(X) :-
	write_uc(X).

upper_case([],[]).
upper_case([Ascii|Tail],[UC_ascii|UC_tail]) :-
	Ascii >= 97,
	Ascii =< 122, !,		% this char must be a lower case letter
	UC_ascii is Ascii - 32,
	upper_case(Tail,UC_tail).
upper_case([Ascii|Tail],[Ascii|UC_tail]) :-
	upper_case(Tail,UC_tail).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% generic code for S combinator

% register usage:
%	r0:	pointer to in-memory stack pointer
%	r1:	pointer to in-memory free cell pointer
%	r2:	symbol
%	r3:	stack pointer
%	r4:	top of stack
%	r5:	free cell pointer

get_microorders(
[
	microorder(0,	branch(on('state2-0')),		[]),

% correction for pntr predecrement
	microorder(70,	add4(r(r3),r(r3)),		[dependency(0,0,0)]),

% getfree cell--put pointer in t1
	microorder(1,	sub(r(0),r(r5),nodest),		[]),
	microorder(2,	clock(ucc),			[dependency(1,0,0)]),
	microorder(3,	branch(on(ucczero)),		[dependency(2,1,999)]),
	microorder(4,	mov(r(r5),vmq),			[dependency(3,1,999)]),
	microorder(5,	read(long,cache),		[dependency(4,0,0)]),
	microorder(7,	mov(r(r5),r(t1)),		[]),
	microorder(6,	mov(opbus,r(r5)),		[dependency(5,2,2),
							 dependency(7,0,999)]),

% getfree cell--put pointer in t2
	microorder(8,	sub(r(0),r(r5),nodest),		[dependency(6,1,999)]),
	microorder(9,	clock(ucc),			[dependency(8,0,0)]),
	microorder(10,	branch(on(ucczero)),		[dependency(9,1,999)]),
	microorder(11,	mov(r(r5),vmq),			[dependency(10,1,999)]),
	microorder(12,	read(long,cache),		[dependency(11,0,0)]),
	microorder(14,	mov(r(r5),r(t2)),		[dependency(6,1,999)]),
	microorder(13,	mov(opbus,r(r5)),		[dependency(12,2,2),
							 dependency(14,0,999)]),

% update in-memory free cell pointer
	microorder(15,	mov(r(r1),vmq),			[dependency(13,1,999)]),
	microorder(16,	mov(r(r5),r(push)),		[dependency(15,0,0)]),
	microorder(17,	write(long,cache),		[dependency(16,0,0)]),

% getright(0)--save it in r2 (it's the new symbol) then write it to *t1
	microorder(18,	add4(r(r4),vmq),		[dependency(0,1,999)]),
	microorder(19,	read(long,cache),		[dependency(18,0,0)]),
	microorder(21,	mov(opbus,r(r2)),		[dependency(19,2,2)]),
	microorder(20,	mov(r(t1),vmq),			[dependency(21,1,999),
							 dependency(3,1,999)]),
	microorder(49,	mov(r(r2),r(push)),		[dependency(20,0,0)]),
	microorder(22,	write(long,cache),		[dependency(49,0,0)]),

% getright(1)--then write it to *t2
	microorder(34,	add4(r(r3),vmq),		[dependency(0,1,999)]),
	microorder(50,	add4(r(r3),r(r3)),		[dependency(34,0,999)]),
	microorder(35,	read(long,cache),		[dependency(34,0,0)]),
	microorder(36,	mov(opbus,r(t0)),		[dependency(35,2,2)]),
	microorder(42,	add4(r(t0),vmq),		[dependency(36,1,999)]),
%%%%%%%
%  the following replacement for 36 and 42 does not help because of
%  complex dependencies in later code
%	microorder(42,	add(r(4),opbus,vmq),		[dependency(35,2,2)]),
%%%%%%%
	microorder(37,	read(long,cache),		[dependency(42,0,0)]),
	microorder(60,	mov(opbus,r(push)),		[dependency(37,2,2)]),
	microorder(39,	mov(r(t2),vmq),			[dependency(60,0,0),
							 dependency(10,1,999)]),
	microorder(40,	write(long,cache),		[dependency(39,0,0)]),

% getright(2)--save it in t3 (save stack[2] in t4)
	microorder(23,	add4(r(r3),vmq),		[dependency(50,1,999)]),
	microorder(24,	read(long,cache),		[dependency(23,0,0)]),
	microorder(25,	mov(opbus,r(t4)),		[dependency(24,2,2)]),
	microorder(41,	add(r(4),opbus,vmq),		[dependency(25,0,0)]),
	microorder(26,	read(long,cache),		[dependency(41,0,0)]),
	microorder(27,	mov(opbus,r(t3)),		[dependency(26,2,2)]),

% write t3 to *(t1+4)
	microorder(28,	add4(r(t1),vmq),		[dependency(7,1,999),
							 dependency(27,1,999),
							 dependency(3,1,999)]),
	microorder(29,	mov(r(t3),r(push)),		[dependency(28,0,0)]),
	microorder(30,	write(long,cache),		[dependency(29,0,0)]),

% write t3 to *(t2+4)
	microorder(31,	add4(r(t2),vmq),		[dependency(14,1,999),
							 dependency(27,1,999),
							 dependency(10,1,999)]),
	microorder(32,	mov(r(t3),r(push)),		[dependency(31,0,0)]),
	microorder(33,  write(long,cache),		[dependency(32,0,0)]),

% write t1 to *t4
	microorder(43,	mov(r(t4),vmq),			[dependency(25,1,999),
							 dependency(22,2,999),
							 dependency(26,2,999),
							 dependency(40,2,999)]),
	microorder(44,	mov(r(t1),r(push)),		[dependency(43,0,0)]),
	microorder(45,	write(long,cache),		[dependency(44,0,0)]),

% write t2 to *(t4+4)
	microorder(46,	add4(r(t4),vmq),		[dependency(45,1,999)]),
	microorder(47,	mov(r(t2),r(push)),		[dependency(46,0,0)]),
	microorder(48,	write(long,cache),		[dependency(47,0,0)]),

% write t1 to top of stack
	microorder(51,	mov(r(r3),vmq),			[dependency(50,1,999)]),
	microorder(52,	mov(r(t1),r(push)),		[dependency(51,0,0)]),
	microorder(53,	write(long,cache),		[dependency(52,0,0)]),

% write out new stack pointer
%	microorder(54,	mov(r(r0),vmq),			[dependency(50,1,999)]),
%	microorder(55,	mov(r(r3),r(push)),		[dependency(54,0,0)]),
%	microorder(56,	write(long,cache),		[dependency(55,0,0)]),

% update top of stack
	microorder(57,	mov(r(t1),r(r4)),		[dependency(18,0,999),
							 dependency(7,1,999)])

]).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
