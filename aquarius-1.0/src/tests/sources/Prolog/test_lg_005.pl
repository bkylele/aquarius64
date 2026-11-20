% :- o(analyze).

% Peter's remarks :
% This program really exercises setof/3, especially the
% existential quantification X^Call.
% This program contains an entry declaration for opcode/18.

% Date: Tue, 29 Sep 92 17:12:48 CDT
% From: holmer@rose.eecs.nwu.edu (Bruce Holmer)
% 
% Here is the program that I wrote to generate the opcode decode
% table for the original version of Multisim (I was in charge
% of the '020 emulation code and Mike did the cache/bus/protocol code).
% 
% There are several predicates that can be executed:
% 
% test1/0, test2/0, gen_defs/0, and gen_map/0.
% 
% See the comments for more info.
% 
% --Bruce

main :-
	(test1 -> write('Test1 incorrect'), nl; write('Test1 correct'), nl),
	(test2 -> write('Test2 incorrect'), nl; write('Test2 correct'), nl),
	told,
	gen_defs,
	gen_map.

/*
   This prolog program is used to generate the opcode decode array.
   This array is used to translate a 16 bit opcode into a unique
   number (from 0 to ~100) indicating the instruction type.

   The arguments of the main predicate, opcode, are:
   the complete print name of the instruction type, 
   the constant name used in the generated C code,
   bit 15 of the opcode, ..., bit 0 of the opcode.
   Success of a clause indicates that the
   bits specified in the goal are one of the possible
   opcodes for the instruction type of that clause.

   test1 checks for overlap in the opcode space between two instruction types.
   test2 checks for duplicate define names.
   Both tests should fail with no output.

   gen_defs generates the file 'opcode.h' which contains the define
   statements for all the instruction type constant names.

   gen_map generates the file 'decode.c' which contains the code
   defining the decode array.
*/

/* test to make sure that opcodes values don't overlap */

test1 :-
	opcode(N1, X1,
		B15, B14, B13, B12,
		B11, B10, B9, B8, B7, B6,
		B5, B4, B3, B2, B1, B0),
	opcode(N2, X2,
		B15, B14, B13, B12,
		B11, B10, B9, B8, B7, B6,
		B5, B4, B3, B2, B1, B0),
	((\+ (N1 = N2)) ;
	 (\+ (X1 = X2))),
	write(N1/X1+N2/X2), nl,
	fail.

test2 :-
	opcode(X,N,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_),
	opcode(Y,N,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_,_),
	\+ (X = Y),
	write(X/Y/N), nl, fail.


/*
   Generate definitions for instruction indices
*/

gen_defs :-
%	tell('opcode.h'),
	tell('test_lg_005.output.1'),
	write('#define UNDF 0'), nl,
	functor(Op, op, 16),
	get_opcodes(Op, _, L),
	gen_def(L, 1),
	told.

gen_def([], _).
gen_def([X|L], N) :-
	write('#define '), write(X), write(' '), write(N), nl,
	N1 is N + 1,
	gen_def(L, N1).


/*
   Generate the entire opcode map
*/

gen_map :-
%	tell('decode.c'),
	tell('test_lg_005.output.2'),
	write('#include "opcode.h"'), nl, nl,
	write('unsigned char decode[] = {'),
	bit(B15), bit(B14), bit(B13), bit(B12),
	bit(B11), bit(B10), bit(B9), bit(B8),
	bit(B7), bit(B6), bit(B5), bit(B4),
	bit(B3), bit(B2), bit(B1), bit(B0),
	gen_map(_, X,
		B15, B14, B13, B12,
		B11, B10, B9, B8,
		B7, B6, B5, B4,
		B3, B2, B1, B0),
	((B2 = 0, B1 = 0, B0 = 0) -> nl, write('	'); true),
	write(X), write(', '),
	fail.
gen_map :-
	nl, write('};'), nl,
	told.

gen_map(N, X,
	B15, B14, B13, B12,
	B11, B10, B9, B8,
	B7, B6, B5, B4,
	B3, B2, B1, B0) :-
	opcode(N, X,
		B15, B14, B13, B12,
		B11, B10, B9, B8,
		B7, B6, B5, B4,
		B3, B2, B1, B0), !. 
gen_map(undef, 'UNDF',
		_, _, _, _, _, _, _, _,
		_, _, _, _, _, _, _, _).

bit(0).
bit(1).


:- entry((opcode(_,_,_,_,_, _,_,_,_,_, _,_,_,_,_, _,_,_) :- true)).

get_opcodes(Op, MnList, CnList) :-
	functor(InitCall, opcode, 18),
	arg(1, InitCall, X),
	arg(2, InitCall, Y),
	make_call(1, Op, InitCall, Call),
	setof(X, Y^Call, MnList),
	setof(Y, X^Call, CnList).

make_call(N, _, Call, Call) :- N > 16.
make_call(N, Op, CallIn, CallOut) :-
	N =< 16,
	N1 is N + 1,
	N2 is N + 2,
	arg(N, Op, A),
	arg(N2, CallIn, A),
	(var(A) -> 
		CallOut = A^Call
	;
		CallOut = Call),
	make_call(N1, Op, CallIn, Call).


/*
	opcode(FullName, ConstantLabel, Bit15, ..., Bit0)
*/

opcode(abcd, 'ABCD',
		1, 1, 0, 0,
		_, _, _, 1, 0, 0,
		0, 0, _, _, _, _).
opcode(add, ' ADD',
		1, 1, 0, 1,
		_, _, _, OM, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	(OM = 0, ea_all(M2, M1, M0, R2, R1, R0)
	;
	 OM = 1, ea_mem_alt(M2, M1, M0, R2, R1, R0)).
opcode(adda, 'ADDA',
		1, 1, 0, 1,
		_, _, _, _, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_all(M2, M1, M0, R2, R1, R0).
opcode(addi, 'ADDI',
		0, 0, 0, 0,
		0, 1, 1, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(addq, 'ADDQ',
		0, 1, 0, 1,
		_, _, _, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_alt(S1, S0, M2, M1, M0, R2, R1, R0).
opcode(addx, 'ADDX',
		1, 1, 0, 1,
		_, _, _, 1, S1, S0,
		0, 0, _, _, _, _) :-
	size(S1, S0).
opcode(and, ' AND',
		1, 1, 0, 0,
		_, _, _, OM, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	(OM = 0, ea_data(M2, M1, M0, R2, R1, R0)
	;
	 OM = 1, ea_mem_alt(M2, M1, M0, R2, R1, R0)).
opcode(andi, 'ANDI',
		0, 0, 0, 0,
		0, 0, 1, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(andi_to_ccr, 'AICR',
		0, 0, 0, 0,
		0, 0, 1, 0, 0, 0,
		1, 1, 1, 1, 0, 0).
opcode(andi_to_sr, 'AISR',
		0, 0, 0, 0,
		0, 0, 1, 0, 0, 1,
		1, 1, 1, 1, 0, 0).
opcode(asl/reg, 'ASLR',
		1, 1, 1, 0,
		_, _, _, 1, S1, S0,
		_, 0, 0, _, _, _) :-
	size(S1, S0).
opcode(asr/reg, 'ASRR',
		1, 1, 1, 0,
		_, _, _, 0, S1, S0,
		_, 0, 0, _, _, _) :-
	size(S1, S0).
opcode(lsl/reg, 'LSLR',
		1, 1, 1, 0,
		_, _, _, 1, S1, S0,
		_, 0, 1, _, _, _) :-
	size(S1, S0).
opcode(lsr/reg, 'LSRR',
		1, 1, 1, 0,
		_, _, _, 0, S1, S0,
		_, 0, 1, _, _, _) :-
	size(S1, S0).
opcode(asl/mem, 'ASLM',
		1, 1, 1, 0,
		0, 0, 0, 1, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(asr/mem, 'ASRM',
		1, 1, 1, 0,
		0, 0, 0, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(lsl/mem, 'LSLM',
		1, 1, 1, 0,
		0, 0, 1, 1, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(lsr/mem, 'LSRM',
		1, 1, 1, 0,
		0, 0, 1, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(bcc, ' BCC',				% includes bra
		0, 1, 1, 0,
		C3, C2, C1, C0, _, _,
		_, _, _, _, _, _) :-
	branch_cond(C3, C2, C1, C0).
opcode(btst/bchg/bclr/bset/dynam, 'BITD',
		0, 0, 0, 0,
		_, _, _, 1, T1, T0,
		M2, M1, M0, R2, R1, R0) :-
	(not_zero(T1, T0), ea_data_alt(M2, M1, M0, R2, R1, R0)
	;
	 zero(T1, T0), ea_data(M2, M1, M0, R2, R1, R0)).
opcode(btst/bchg/bclr/bset/static, 'BITS',
		0, 0, 0, 0,
		1, 0, 0, 0, T1, T0,
		M2, M1, M0, R2, R1, R0) :-
	(not_zero(T1, T0), ea_data_alt(M2, M1, M0, R2, R1, R0)
	;
	 zero(T1, T0), ea_data2(M2, M1, M0, R2, R1, R0)).
opcode(bftst/bfextu/bfchg/bfexts/bfclr/bfffo/bfset/bfins, '  BF',
		1, 1, 1, 0,
		1, T2, T1, T0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	(not_zero(T2, T1, T0), ea_control1_alt(M2, M1, M0, R2, R1, R0)
	;
	 zero(T2, T1, T0), ea_control5_alt(M2, M1, M0, R2, R1, R0)).
opcode(bkpt, 'BKPT',
		0, 1, 0, 0,
		1, 0, 0, 0, 0, 1,
		0, 0, 1, _, _, _).
%opcode(bra, ' BRA',		% included in bcc
%		0, 1, 1, 0,
%		0, 0, 0, 0, _, _,
%		_, _, _, _, _, _).
opcode(bsr, ' BSR',
		0, 1, 1, 0,
		0, 0, 0, 1, _, _,
		_, _, _, _, _, _).
opcode(callm, 'CALM',
		0, 0, 0, 0,
		0, 1, 1, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_control2_alt(M2, M1, M0, R2, R1, R0).
opcode(cas, ' CAS',
		0, 0, 0, 0,
		1, S1, S0, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	size2(S1, S0),
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(cas2, 'CAS2',
		0, 0, 0, 0,
		1, 1, _, 0, 1, 1,
		1, 1, 1, 1, 0, 0).
opcode(chk, ' CHK',
		0, 1, 0, 0,
		_, _, _, 1, _, 0,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(clr, ' CLR',
		0, 1, 0, 0,
		0, 0, 1, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(cmp, ' CMP',
		1, 0, 1, 1,
		_, _, _, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_all(M2, M1, M0, R2, R1, R0).
opcode(cmpa, 'CMPA',
		1, 0, 1, 1,
		_, _, _, _, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_all(M2, M1, M0, R2, R1, R0).
opcode(cmpi, 'CMPI',
		0, 0, 0, 0,
		1, 1, 0, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data2(M2, M1, M0, R2, R1, R0).
opcode(cmpm, 'CMPM',
		1, 0, 1, 1,
		_, _, _, 1, S1, S0,
		0, 0, 1, _, _, _) :-
	size(S1, S0).
opcode(cmp2/chk2, 'CMP2',
		0, 0, 0, 0,
		0, S1, S0, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_control2_alt(M2, M1, M0, R2, R1, R0).
opcode(cpbcc, 'CBCC',
		1, 1, 1, 1,
		_, _, _, 0, 1, _,
		_, _, _, _, _, _).
opcode(cpdbcc, 'CDBC',
		1, 1, 1, 1,
		_, _, _, 0, 0, 1,
		0, 0, 1, _, _, _).
opcode(cpgen, 'CGEN',
		1, 1, 1, 1,
		_, _, _, 0, 0, 0,
		_, _, _, _, _, _).
opcode(cprestore, 'CRST',
		1, 1, 1, 1,
		_, _, _, 1, 0, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_control3_alt(M2, M1, M0, R2, R1, R0).
opcode(cpsave, 'CSAV',
		1, 1, 1, 1,
		_, _, _, 1, 0, 0,
		M2, M1, M0, R2, R1, R0) :-
	ea_control4_alt(M2, M1, M0, R2, R1, R0).
opcode(cpscc, 'CSCC',
		1, 1, 1, 1,
		_, _, _, 0, 0, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(cptrapcc, 'CTRP',
		1, 1, 1, 1,
		_, _, _, 0, 0, 1,
		1, 1, 1, OM2, OM1, OM0) :-
	op_mode1(OM2, OM1, OM0).
opcode(dbcc, 'DBCC',
		0, 1, 0, 1,
		_, _, _, _, 1, 1,
		0, 0, 1, _, _, _).
opcode(divs, 'DIVS',
		1, 0, 0, 0,
		_, _, _, 1, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(divu, 'DIVU',
		1, 0, 0, 0,
		_, _, _, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(divsl/divul, 'DIVL',
		0, 1, 0, 0,
		1, 1, 0, 0, 0, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(eor, ' EOR',
		1, 0, 1, 1,
		_, _, _, 1, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(eori, 'EORI',
		0, 0, 0, 0,
		1, 0, 1, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(eori_to_ccr, 'EICR',
		0, 0, 0, 0,
		1, 0, 1, 0, 0, 0,
		1, 1, 1, 1, 0, 0).
opcode(eori_to_sr, 'EISR',
		0, 0, 0, 0,
		1, 0, 1, 0, 0, 1,
		1, 1, 1, 1, 0, 0).
opcode(exg, ' EXG',
		1, 1, 0, 0,
		_, _, _, 1, OM2, OM1,
		0, 0, OM0, _, _, _) :-
	op_mode2(OM2, OM1, OM0).
opcode(ext, ' EXT',
		0, 1, 0, 0,
		1, 0, 0, OM2, OM1, OM0,
		0, 0, 0, _, _, _) :-
	op_mode3(OM2, OM1, OM0).
opcode(illegal, 'ILGL',
		0, 1, 0, 0,
		1, 0, 1, 0, 1, 1,
		1, 1, 1, 1, 0, 0).
opcode(jmp, ' JMP',
		0, 1, 0, 0,
		1, 1, 1, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_control2_alt(M2, M1, M0, R2, R1, R0).
opcode(jsr, ' JSR',
		0, 1, 0, 0,
		1, 1, 1, 0, 1, 0,
		M2, M1, M0, R2, R1, R0) :-
	ea_control2_alt(M2, M1, M0, R2, R1, R0).
opcode(lea, ' LEA',
		0, 1, 0, 0,
		_, _, _, 1, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_control2_alt(M2, M1, M0, R2, R1, R0).
opcode(link/worddisp, 'LNKW',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		0, 1, 0, _, _, _).
opcode(link/longdisp, 'LNKL',
		0, 1, 0, 0,
		1, 0, 0, 0, 0, 0,
		0, 0, 1, _, _, _).
opcode(move, 'MOVE',
		0, 0, S1, S0,
		DR2, DR1, DR0, DM2, DM1, DM0,
		SM2, SM1, SM0, SR2, SR1, SR0) :-
	size2(S1, S0),
	ea_data_alt(DM2, DM1, DM0, DR2, DR1, DR0),
	ea_all(SM2, SM1, SM0, SR2, SR1, SR0).
opcode(movea, 'MOVA',
		0, 0, 1, _,
		_, _, _, 0, 0, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_all(M2, M1, M0, R2, R1, R0).
opcode(move_from_ccr, 'MFCR',
		0, 1, 0, 0,
		0, 0, 1, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(move_to_ccr, 'MTCR',
		0, 1, 0, 0,
		0, 1, 0, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(move_from_sr, 'MFSR',
		0, 1, 0, 0,
		0, 0, 0, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(move_to_sr, 'MTSR',
		0, 1, 0, 0,
		0, 1, 1, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(move_usp, 'MUSP',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 0, _, _, _, _).
opcode(movec, 'MOVC',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 1, 0, 1, _).
opcode(movem, 'MOVM',
		0, 1, 0, 0,
		1, D, 0, 0, 1, _,
		M2, M1, M0, R2, R1, R0) :-
	(D = 0, ea_control4_alt(M2, M1, M0, R2, R1, R0)
	;
	 D = 1, ea_control3_alt(M2, M1, M0, R2, R1, R0)).
opcode(movep, 'MOVP',
		0, 0, 0, 0,
		_, _, _, 1, _, _,
		0, 0, 1, _, _, _).
opcode(moveq, 'MOVQ',
		0, 1, 1, 1,
		_, _, _, 0, _, _,
		_, _, _, _, _, _).
opcode(moves, 'MOVS',
		0, 0, 0, 0,
		1, 1, 1, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(muls/word, 'MULS',
		1, 1, 0, 0,
		_, _, _, 1, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(mulu/word, 'MULU',
		1, 1, 0, 0,
		_, _, _, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(muls/mulu/long, 'MULL',
		0, 1, 0, 0,
		1, 1, 0, 0, 0, 0,
		M2, M1, M0, R2, R1, R0) :-
	ea_data(M2, M1, M0, R2, R1, R0).
opcode(nbcd, 'NBCD',
		0, 1, 0, 0,
		1, 0, 0, 0, 0, 0,
		M2, M1, M0, R2, R1, R0) :-
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(neg, ' NEG',
		0, 1, 0, 0,
		0, 1, 0, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(negx, 'NEGX',
		0, 1, 0, 0,
		0, 0, 0, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(nop, ' NOP',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 0, 0, 1).
opcode(not, ' NOT',
		0, 1, 0, 0,
		0, 1, 1, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(or, '  OR',
		1, 0, 0, 0,
		_, _, _, OM, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	(OM = 0, ea_data(M2, M1, M0, R2, R1, R0)
	;
	 OM = 1, ea_mem_alt(M2, M1, M0, R2, R1, R0)).
opcode(ori, ' ORI',
		0, 0, 0, 0,
		0, 0, 0, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(ori_to_ccr, 'OICR',
		0, 0, 0, 0,
		0, 0, 0, 0, 0, 0,
		1, 1, 1, 1, 0, 0).
opcode(ori_to_sr, 'OISR',
		0, 0, 0, 0,
		0, 0, 0, 0, 0, 1,
		1, 1, 1, 1, 0, 0).
opcode(pack, 'PACK',
		1, 0, 0, 0,
		_, _, _, 1, 0, 1,
		0, 0, _, _, _, _).
opcode(pea, ' PEA',
		0, 1, 0, 0,
		1, 0, 0, 0, 0, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_control2_alt(M2, M1, M0, R2, R1, R0).
opcode(reset, 'RSET',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 0, 0, 0).
opcode(rol/reg, 'ROLR',
		1, 1, 1, 0,
		_, _, _, 1, S1, S0,
		_, 1, 1, _, _, _) :-
	size(S1, S0).
opcode(ror/reg, 'RORR',
		1, 1, 1, 0,
		_, _, _, 0, S1, S0,
		_, 1, 1, _, _, _) :-
	size(S1, S0).
opcode(roxl/reg, 'RXLR',
		1, 1, 1, 0,
		_, _, _, 1, S1, S0,
		_, 1, 0, _, _, _) :-
	size(S1, S0).
opcode(roxr/reg, 'RXRR',
		1, 1, 1, 0,
		_, _, _, 0, S1, S0,
		_, 1, 0, _, _, _) :-
	size(S1, S0).
opcode(rol/mem, 'ROLM',
		1, 1, 1, 0,
		0, 1, 1, 1, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(ror/mem, 'RORM',
		1, 1, 1, 0,
		0, 1, 1, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(roxl/mem, 'RXLM',
		1, 1, 1, 0,
		0, 1, 0, 1, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(roxr/mem, 'RXRM',
		1, 1, 1, 0,
		0, 1, 0, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_mem_alt(M2, M1, M0, R2, R1, R0).
opcode(rtd, ' RTD',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 1, 0, 0).
opcode(rte, ' RTE',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 0, 1, 1).
opcode(rtm, ' RTM',
		0, 0, 0, 0,
		0, 1, 1, 0, 1, 1,
		0, 0, _, _, _, _).
opcode(rtr, ' RTR',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 1, 1, 1).
opcode(rts, ' RTS',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 1, 0, 1).
opcode(sbcd, 'SBCD',
		1, 0, 0, 0,
		_, _, _, 1, 0, 0,
		0, 0, _, _, _, _).
opcode(scc, ' SCC',
		0, 1, 0, 1,
		_, _, _, _, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(stop, 'STOP',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 0, 1, 0).
opcode(sub, ' SUB',
		1, 0, 0, 1,
		_, _, _, OM, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	(OM = 0, ea_all(M2, M1, M0, R2, R1, R0)
	;
	 OM = 1, ea_mem_alt(M2, M1, M0, R2, R1, R0)).
opcode(suba, 'SUBA',
		1, 0, 0, 1,
		_, _, _, _, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_all(M2, M1, M0, R2, R1, R0).
opcode(subi, 'SUBI',
		0, 0, 0, 0,
		0, 1, 0, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(subq, 'SUBQ',
		0, 1, 0, 1,
		_, _, _, 1, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	ea_alt(S1, S0, M2, M1, M0, R2, R1, R0).
opcode(subx, 'SUBX',
		1, 0, 0, 1,
		_, _, _, 1, S1, S0,
		0, 0, _, _, _, _) :-
	size(S1, S0).
opcode(swap, 'SWAP',
		0, 1, 0, 0,
		1, 0, 0, 0, 0, 1,
		0, 0, 0, _, _, _).
opcode(tas, ' TAS',
		0, 1, 0, 0,
		1, 0, 1, 0, 1, 1,
		M2, M1, M0, R2, R1, R0) :-
	ea_data_alt(M2, M1, M0, R2, R1, R0).
opcode(trap, 'TRAP',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		0, 0, _, _, _, _).
opcode(trapcc, 'TPCC',
		0, 1, 0, 1,
		_, _, _, _, 1, 1,
		1, 1, 1, OM2, OM1, OM0) :-
	op_mode1(OM2, OM1, OM0).
opcode(trapv, 'TRPV',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		1, 1, 0, 1, 1, 0).
opcode(tst, ' TST',
		0, 1, 0, 0,
		1, 0, 1, 0, S1, S0,
		M2, M1, M0, R2, R1, R0) :-
	size(S1, S0),
	(zero(S1, S0), ea_data2(M2, M1, M0, R2, R1, R0)
	;
	 not_zero(S1, S0), ea_all(M2, M1, M0, R2, R1, R0)).
opcode(unlk, 'UNLK',
		0, 1, 0, 0,
		1, 1, 1, 0, 0, 1,
		0, 1, 1, _, _, _).
opcode(unpack, 'UNPK',
		1, 0, 0, 0,
		_, _, _, 1, 1, 0,
		0, 0, _, _, _, _).


size(0, 0).
size(0, 1).
size(1, 0).

size2(0, 1).
size2(1, 0).
size2(1, 1).

branch_cond(0, 0, 0, 0).	% includes 'bra'
branch_cond(0, 0, 1, _).
branch_cond(0, 1, _, _).
branch_cond(1, _, _, _).

zero(0, 0).

not_zero(0, 1).
not_zero(1, 0).
not_zero(1, 1).

zero(0, 0, 0).

not_zero(0, 0, 1).
not_zero(0, 1, 0).
not_zero(0, 1, 1).
not_zero(1, 0, 0).
not_zero(1, 0, 1).
not_zero(1, 1, 0).
not_zero(1, 1, 1).

op_mode1(0, 1, 0).
op_mode1(0, 1, 1).
op_mode1(1, 0, 0).

op_mode2(0, 1, 0).
op_mode2(0, 1, 1).
op_mode2(1, 0, 1).

op_mode3(0, 1, 0).
op_mode3(0, 1, 1).
op_mode3(1, 1, 1).

ea_all(0, _, _, _, _, _).
ea_all(1, 0, _, _, _, _).
ea_all(1, 1, 0, _, _, _).
ea_all(1, 1, 1, 0, _, _).
ea_all(1, 1, 1, 1, 0, 0).

ea_data(0, 0, 0, _, _, _).
ea_data(0, 1, _, _, _, _).
ea_data(1, 0, _, _, _, _).
ea_data(1, 1, 0, _, _, _).
ea_data(1, 1, 1, 0, _, _).
ea_data(1, 1, 1, 1, 0, 0).

ea_data2(0, 0, 0, _, _, _).
ea_data2(0, 1, _, _, _, _).
ea_data2(1, 0, _, _, _, _).
ea_data2(1, 1, 0, _, _, _).
ea_data2(1, 1, 1, 0, _, _).

ea_alt(_, _, 0, 0, 0, _, _, _).
ea_alt(0, 1, 0, 0, 1, _, _, _).
ea_alt(1, 0, 0, 0, 1, _, _, _).
ea_alt(_, _, 0, 1, _, _, _, _).
ea_alt(_, _, 1, 0, _, _, _, _).
ea_alt(_, _, 1, 1, 0, _, _, _).
ea_alt(_, _, 1, 1, 1, 0, 0, _).

ea_data_alt(0, 0, 0, _, _, _).
ea_data_alt(0, 1, _, _, _, _).
ea_data_alt(1, 0, _, _, _, _).
ea_data_alt(1, 1, 0, _, _, _).
ea_data_alt(1, 1, 1, 0, 0, _).

ea_mem_alt(0, 1, _, _, _, _).
ea_mem_alt(1, 0, _, _, _, _).
ea_mem_alt(1, 1, 0, _, _, _).
ea_mem_alt(1, 1, 1, 0, 0, _).

ea_control1_alt(0, _, 0, _, _, _).
ea_control1_alt(1, 0, 1, _, _, _).
ea_control1_alt(1, 1, 0, _, _, _).
ea_control1_alt(1, 1, 1, 0, 0, _).

ea_control2_alt(0, 1, 0, _, _, _).
ea_control2_alt(1, 0, 1, _, _, _).
ea_control2_alt(1, 1, 0, _, _, _).
ea_control2_alt(1, 1, 1, 0, _, _).

ea_control3_alt(0, 1, _, _, _, _).
ea_control3_alt(1, 0, 1, _, _, _).
ea_control3_alt(1, 1, 0, _, _, _).
ea_control3_alt(1, 1, 1, 0, _, _).

ea_control4_alt(0, 1, 0, _, _, _).
ea_control4_alt(1, 0, _, _, _, _).
ea_control4_alt(1, 1, 0, _, _, _).
ea_control4_alt(1, 1, 1, 0, 0, _).

ea_control5_alt(0, _, 0, _, _, _).
ea_control5_alt(1, 0, 1, _, _, _).
ea_control5_alt(1, 1, 0, _, _, _).
ea_control5_alt(1, 1, 1, 0, _, _).
