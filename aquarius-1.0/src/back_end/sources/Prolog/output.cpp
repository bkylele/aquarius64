/*
 * back_end/sources/Prolog/back_end.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"

% intermediate 6 to assembly (.s) output

#if MODULAR && (MODES | SOURCE)
:- ENTRY(output_assembly(A),true,true,nonvar(A),n).
#endif

#if MC68020 | SPARC | PARISC
output_assembly(I5_items) :-
	o(Stream),
	set_output(Stream),
	output_assembly_1(I5_items).
#endif

#if MIPS
output_assembly(I5_items) :-
	o(Stream),
	set_output(Stream),
	output_assembly(I5_items, unknown).
#endif


#if MC68020 | SPARC | PARISC
output_assembly_1([]).
output_assembly_1([Item|Items]) :-
	( output_assembly_2(Item), !,
	  output_assembly_1(Items)
	; error('invalid assembly item', Item),
	  output_assembly_1([invalid(assembly,Item)|Items])
	).
#endif

#if MIPS
output_assembly([], State) :-
	end_procedure(State).
output_assembly([Item|Items], State) :-
	( output_assembly(Item, State, State1), !,
	  output_assembly(Items, State1)
	; error('invalid assembly item', Item),
	  output_assembly([invalid(assembly,Item)|Items], State)
	).
#endif


#if MC68020
# if HPUX
output_assembly_2(procedure(Procedure)) :- !,
	output_split,
	format("\tglobal\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	format(":\n", []).
# endif
# if SUNOS
output_assembly_2(procedure(Procedure)) :- !,
	output_split,
	format("\t.globl\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	format(":\n", []).
# endif
#endif

#if SPARC
output_assembly_2(procedure(Procedure)) :- !,
	output_split,
	format("\t.global\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	format(":\n", []).
#endif

#if MIPS
output_assembly(procedure(Procedure), State0, State) :- !,
	( dbx ->
	    procedure_data(Procedure0, Procedure, State0, State),
	    ( Procedure0 \== unknown ->
		format("\t.end\t", []),
		output_procedure(Procedure0),
		nl
	    ; true
	    )
	; State = State0
	),
	output_split,
	format("\t.globl\t", []),
	output_procedure(Procedure),
	nl,
	( dbx ->
	    format("\t.ent\t", []),
	    output_procedure(Procedure),
	    nl
	; true
	),
	output_procedure(Procedure),
	format(":\n", []).
#endif

#if PARISC
output_assembly_2(procedure(Procedure)) :- !,
	output_split,
	format("\t.global\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	nl.
#endif

#if MC68020
# if HPUX
output_assembly_2(simple_procedure(Procedure)) :- !,
	output_split,
	format("\tglobal\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	format(":\n", []).
# endif
# if SUNOS
output_assembly_2(simple_procedure(Procedure)) :- !,
	output_split,
	format("\t.globl\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	format(":\n", []).
# endif
#endif

#if SPARC
output_assembly_2(simple_procedure(Procedure)) :- !,
	output_split,
	format("\t.global\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	format(":\n", []).
#endif

#if MIPS
output_assembly(simple_procedure(Procedure), State0, State) :- !,
	( dbx ->
	    procedure_data(Procedure0, Procedure, State0, State),
	    ( Procedure0 \== unknown ->
		format("\t.end\t", []),
		output_procedure(Procedure0),
		nl
	    ; true
	    )
	; State = State0
	),
	output_split,
	format("\t.globl\t", []),
	output_procedure(Procedure),
	nl,
	( dbx ->
	    format("\t.ent\t", []),
	    output_procedure(Procedure),
	    nl
	; true
	),
	output_procedure(Procedure),
	format(":\n", []).
#endif

#if PARISC
output_assembly_2(simple_procedure(Procedure)) :- !,
	output_split,
	format("\t.global\t", []),
	output_procedure(Procedure),
	nl,
	output_procedure(Procedure),
	nl.
#endif

#if MC68020
# if HPUX
output_assembly_2(label(Label)) :-
	procedure(Label), !,
	output_procedure(Label),
	format(":\n", []).
output_assembly_2(label(Label)) :- !,
	output_local_label(Label),
	format(":\n", []).
# endif
# if SUNOS
output_assembly_2(label(Label)) :-
	procedure(Label), !,
	output_procedure(Label),
	format(":\n", []).
output_assembly_2(label(Label)) :-
	output_local_label(Label), !,
	format(":\n", []).
output_assembly_2(label(Label)) :- !,
	output_numeric_label(Label),
	format(":\n", []).
# endif
#endif

#if SPARC
output_assembly_2(label(Label)) :-
	procedure(Label), !,
	output_procedure(Label),
	format(":\n", []).
output_assembly_2(label(Label)) :-
	output_local_label(Label), !,
	format(":\n", []).
output_assembly_2(label(Label)) :- !,
	output_numeric_label(Label),
	format(":\n", []).
#endif

#if MIPS
output_assembly(label(Label), State, State) :-
	procedure(Label), !,
	output_procedure(Label),
	format(":\n", []).
output_assembly(label(Label), State, State) :-
	output_local_label(Label), !,
	format(":\n", []).
output_assembly(label(Label), State, State) :- !,
	output_numeric_label(Label),
	format(":\n", []).
#endif

#if PARISC
output_assembly_2(label(Label)) :-
	procedure(Label), !,
	output_procedure(Label),
	nl.
output_assembly_2(label(Label)) :-
	output_local_label(Label), !,
	nl.
%output_assembly_2(label(Label)) :- !,
%	output_numeric_label(Label),
%	nl.
#endif

#if MC68020
# if HPUX
output_assembly_2(lcomm(Atom, Words)) :- !,
	atom_chars(Atom, Chars),
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\tlcomm\t", []),
	output_chars(Chars),
	format(",~d,4\n", Bytes).
# endif
# if SUNOS
output_assembly_2(lcomm(Atom, Words)) :- !,
	atom_chars(Atom, Chars),
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.lcomm\t", []),
	output_chars(Chars),
	format(",~d\n", Bytes).
# endif
#endif

#if SPARC
% Note: this assumes the next line will be text, data, or lcomm
output_assembly_2(lcomm(Atom, Words)) :- !,
	atom_chars(Atom, Chars),
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.seg\t""bss""\n", []),
	output_chars(Chars),
	format(":\t.skip\t~d\n", Bytes).
#endif

#if MIPS
output_assembly(lcomm(Atom, Words), State, State) :- !,
	atom_chars(Atom, Chars),
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.lcomm\t", []),
	output_chars(Chars),
	format(",~d\n", Bytes).
#endif

#if PARISC
% Note: this assumes the next line will be text, data, or lcomm
output_assembly_2(lcomm(Atom, Words)) :- !,
	atom_chars(Atom, Chars),
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.bss\n", []),
	output_chars(Chars),
	format("\t.block\t~d\n", Bytes).
#endif

#if MC68020 | SPARC | PARISC
output_assembly_2(verbose(Item)) :- !,
	format(" # ~q\n", Item).
#endif

#if MIPS
output_assembly(verbose(Item), State, State) :- !,
	format(" # ~q\n", Item).
#endif

#if MC68020 | SPARC | PARISC
output_assembly_2(invalid(Place,Item)) :- !,
	format(" # ERROR: invalid ~q item: ~q\n", [Place,Item]).
#endif

#if MIPS
output_assembly(invalid(Place,Item), State, State) :- !,
	format(" # ERROR: invalid ~q item: ~q\n", [Place,Item]).
#endif

#if MC68020 & SUNOS
/*
 * Note: The following is a kludge, caused by a bug in the Sun-3 assembler.
 * Apparently, the assembler cannot figure out whether to make a floating
 * point conditional branch long or short.  In fact, it changes its mind
 * between assembly passes, given a weird error message.  To get around
 * this, we generate a real short branch, followed by a jump.
 */

output_assembly_2( fjlt(Label) ) :- !,
	format("\tfbge\t1f\n\tjmp\t", []),
	output_label_expression(Label),
	format("\n1:\n", []).
output_assembly_2( fjge(Label) ) :- !,
	format("\tfblt\t1f\n\tjmp\t", []),
	output_label_expression(Label),
	format("\n1:\n", []).
output_assembly_2( fjgt(Label) ) :- !,
	format("\tfble\t1f\n\tjmp\t", []),
	output_label_expression(Label),
	format("\n1:\n", []).
output_assembly_2( fjle(Label) ) :- !,
	format("\tfbgt\t1f\n\tjmp\t", []),
	output_label_expression(Label),
	format("\n1:\n", []).
#endif

#if MC68020
# if HPUX
output_assembly_2(Item) :-
	functor(Item, Functor, Arity),
	output_functor(Functor, Arity, IsDirective, IsCompare),
	( IsCompare = no ->
	    ( Arity > 0 ->
		output_args(1, Arity, Item, IsDirective)
	    ; true
	    )
	; output_compare_args(Item)
	),
	nl.
# endif
# if SUNOS
output_assembly_2(Item) :-
	functor(Item, Functor, Arity),
	output_functor(Functor, Arity, IsDirective),
	( Arity > 0 ->
	    output_args(1, Arity, Item, IsDirective)
	; true
	),
	nl.
# endif
#endif

#if SPARC
output_assembly_2(Item) :-
	functor(Item, Functor, Arity),
	output_functor(Functor, Arity),
	( Arity > 0 ->
	    output_args(1, Arity, Item)
	; true
	),
	nl.
#endif

#if MIPS
output_assembly(Item, State, State) :-
	functor(Item, Functor, Arity),
	output_functor(Functor, Arity),
	( Arity > 0 ->
	    output_args(1, Arity, Item)
	; true
	),
	nl.


end_procedure(State) :-
	( dbx ->
	    procedure_data(Procedure, _, State, _),
	    ( Procedure \== unknown ->
		format("\t.end\t", []),
		output_procedure(Procedure),
		nl
	    ; true
	    )
	; true
	).
#endif

#if PARISC
output_assembly_2(Item) :-
	functor(Item, Functor, Arity),
	output_functor(Functor, Arity),
	( Arity > 0 ->
	    output_args(1, Arity, Item)
	; true
	),
	nl.
#endif


#if MC68020
# if HPUX
output_functor(cmpl, _, _, yes) :- !,
	format("\tcmp.l\t", []).
output_functor(cmpb, _, _, yes) :- !,
	format("\tcmp.b\t", []).
output_functor(fcmps, _, _, yes) :- !,
	format("\tfcmp.s\t", []).
output_functor(jeq, _, _, _) :- !,
	format("\tbeq\t", []).
output_functor(jne, _, _, _) :- !,
	format("\tbne\t", []).
output_functor(jlt, _, _, _) :- !,
	format("\tblt\t", []).
output_functor(jge, _, _, _) :- !,
	format("\tbge\t", []).
output_functor(jgt, _, _, _) :- !,
	format("\tbgt\t", []).
output_functor(jle, _, _, _) :- !,
	format("\tble\t", []).
output_functor(jmi, _, _, _) :- !,
	format("\tbmi\t", []).
output_functor(jpl, _, _, _) :- !,
	format("\tbpl\t", []).
output_functor(jhi, _, _, _) :- !,
	format("\tbhi\t", []).
output_functor(jls, _, _, _) :- !,
	format("\tbls\t", []).
output_functor(fjlt, _, _, _) :- !,
	format("\tfblt\t", []).
output_functor(fjge, _, _, _) :- !,
	format("\tfbge\t", []).
output_functor(fjgt, _, _, _) :- !,
	format("\tfbgt\t", []).
output_functor(fjle, _, _, _) :- !,
	format("\tfble\t", []).
output_functor(movl, _, _, _) :- !,
	format("\tmov.l\t", []).
output_functor(movb, _, _, _) :- !,
	format("\tmov.b\t", []).
output_functor(fmoves, _, _, _) :- !,
	format("\tfmov.s\t", []).
output_functor(fmovel, _, _, _) :- !,
	format("\tfmov.l\t", []).
output_functor(negl, _, _, _) :- !,
	format("\tneg.l\t", []).
output_functor(addl, _, _, _) :- !,
	format("\tadd.l\t", []).
output_functor(addql, _, _, _) :- !,
	format("\taddq.l\t", []).
output_functor(subl, _, _, _) :- !,
	format("\tsub.l\t", []).
output_functor(subql, _, _, _) :- !,
	format("\tsubq.l\t", []).
output_functor(mulsl, _, _, _) :- !,
	format("\tmuls.l\t", []).
output_functor(divsl, _, _, _) :- !,
	format("\tdivs.l\t", []).
output_functor(divsll, _, _, _) :- !,
	format("\tdivsl.l\t", []).
output_functor(lsll, _, _, _) :- !,
	format("\tlsl.l\t", []).
output_functor(asrl, _, _, _) :- !,
	format("\tasr.l\t", []).
output_functor(lsrl, _, _, _) :- !,
	format("\tlsr.l\t", []).
output_functor(andl, _, _, _) :- !,
	format("\tand.l\t", []).
output_functor(orl, _, _, _) :- !,
	format("\tor.l\t", []).
output_functor(eorl, _, _, _) :- !,
	format("\teor.l\t", []).
output_functor(fadds, _, _, _) :- !,
	format("\tfadd.s\t", []).
output_functor(fsubs, _, _, _) :- !,
	format("\tfsub.s\t", []).
output_functor(fmuls, _, _, _) :- !,
	format("\tfmul.s\t", []).
output_functor(fdivs, _, _, _) :- !,
	format("\tfdiv.s\t", []).
output_functor(fintrzs, _, _, _) :- !,
	format("\tfintrz.s\t", []).
output_functor(data, _, yes, _) :- !,
	format("\tdata", []).
output_functor(text, _, yes, _) :- !,
	format("\ttext", []).
#  if CONST_TERMS
output_functor(align, _, yes, _) :- !,
	format("\tlalign\t", []).
#  endif
output_functor(word, _, yes, _) :- !,
	format("\tlong\t", []).
output_functor(Functor, 0, _, _) :- !,
	format("\t~a", Functor).
output_functor(Functor, _, _, _) :-
	format("\t~a\t", Functor).
# endif
# if SUNOS
output_functor(fjlt, _, _) :- !,
	format("\tfbltl\t", []).
output_functor(fjge, _, _) :- !,
	format("\tfbgel\t", []).
output_functor(fjgt, _, _) :- !,
	format("\tfbgtl\t", []).
output_functor(fjle, _, _) :- !,
	format("\tfblel\t", []).
output_functor(data, _, yes) :- !,
	format("\t.data", []).
output_functor(text, _, yes) :- !,
	format("\t.text", []).
#  if CONST_TERMS
output_functor(align, _, yes) :- !,
	format("\t.align\t", []).
#  endif
output_functor(word, _, yes) :- !,
	format("\t.long\t", []).
output_functor(global, _, yes) :- !,
	format("\t.globl\t", []).
output_functor(Functor, 0, _) :- !,
	format("\t~a", Functor).
output_functor(Functor, _, _) :-
	format("\t~a\t", Functor).
# endif
#endif

#if SPARC
# if CONST_TERMS
output_functor(align, _) :- !,
	format("\t.align\t", []).
# endif
output_functor(word, _) :- !,
	format("\t.word\t", []).
output_functor(data, _) :- !,
	format("\t.seg\t""data""", []).
output_functor(text, _) :- !,
	format("\t.seg\t""text""", []).
output_functor(bss, _) :- !,
	format("\t.seg\t""bss""", []).
output_functor(Functor, 0) :- !,
	format("\t~a", Functor).
output_functor(Functor, _) :-
	format("\t~a\t", Functor).
#endif

#if MIPS
# if CONST_TERMS
output_functor(align, _) :- !,
	format("\t.align\t", []).
# endif
output_functor(word, _) :- !,
	format("\t.word\t", []).
output_functor(data, _) :- !,
	format("\t.data", []).
output_functor(text, _) :- !,
	format("\t.text", []).
output_functor(reorder, _) :- !,
	format("\t.set\treorder", []).
output_functor(noreorder, _) :- !,
	format("\t.set\tnoreorder", []).
output_functor(at, _) :- !,
	format("\t.set\tat", []).
output_functor(noat, _) :- !,
	format("\t.set\tnoat", []).
output_functor(Functor, 0) :- !,
	format("\t~a", Functor).
output_functor(Functor, _) :-
	format("\t~a\t", Functor).
#endif

#if PARISC
# if CONST_TERMS
output_functor(align, _) :- !,
	format("\t.align\t", []).
# endif
output_functor(word, _) :- !,
	format("\t.word\t", []).
output_functor(data, _) :- !,
	format("\t.data", []).
output_functor(text, _) :- !,
	format("\t.code", []).
output_functor(bss, _) :- !,
	format("\t.bss", []).
output_functor(Functor, 0) :- !,
	format("\t~a", Functor).
output_functor(Functor, _) :-
	format("\t~a\t", Functor).
#endif

#if MC68020
output_args(Current, Arity, Item, IsDirective) :-
	Current =:= Arity, !,
	arg(Current, Item, Arg),
	output_arg(Arg, IsDirective).
output_args(Current, Arity, Item, IsDirective) :-
	Current =\= Arity,
	arg(Current, Item, Arg),
	output_arg(Arg, IsDirective),
	format(",", []),
	Next is Current+1,
	output_args(Next, Arity, Item, IsDirective).

# if HPUX
output_compare_args(Item) :-
	arg(2, Item, Arg2),
	output_arg(Arg2, _),
	format(",", []),
	arg(1, Item, Arg1),
	output_arg(Arg1, _).
# endif
#endif

#if SPARC
output_args(Current, Arity, Item) :-
	arg(Current, Item, Arg),
	output_arg(Arg),
	( Current =:= Arity, !
	;
	  format(", ", []),
	  Next is Current+1,
	  output_args(Next, Arity, Item) ).
#endif

#if MIPS
output_args(Current, Arity, Item) :-
	Current =:= Arity, !,
	arg(Current, Item, Arg),
	output_arg(Arg).
output_args(Current, Arity, Item) :-
	Current =\= Arity,
	arg(Current, Item, Arg),
	output_arg(Arg),
	format(",", []),
	Next is Current+1,
	output_args(Next, Arity, Item).
#endif

#if PARISC
output_args(Current, Arity, Item) :-
	arg(Current, Item, Arg),
	output_arg(Arg),
	( Current =:= Arity, !
	;
	  format(", ", []),
	  Next is Current+1,
	  output_args(Next, Arity, Item) ).
#endif


#if MC68020
# if HPUX
output_arg(Float, no) :-
	float(Float), !,
	format("&0f~e", Float).
output_arg(Float, _) :-
	float(Float), !,
	format("0f~e", Float).
output_arg(Integer, no) :-
	integer(Integer), !,
	format("&~d", Integer).
output_arg(Integer, _) :-
	integer(Integer), !,
	format("~d", Integer).
output_arg(immediate(Hi, Lo), no) :- !,
	( Hi > 0 ->
	    format("&0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("&0x~16r", Lo)
	).
output_arg(immediate(Hi, Lo), _) :- !,
	( Hi > 0 ->
	    format("0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("0x~16r", Lo)
	).
output_arg([Register+Integer], _) :-
	normalize_address_register(Register, NormalRegister), !,
	format("(~d,~a)", [Integer, NormalRegister]).
output_arg([Register+Integer], _) :- !,
	normalize_data_register(Register, NormalRegister),
	format("(~d,~a.l)", [Integer, NormalRegister]).
output_arg([Register-Integer], _) :-
	normalize_address_register(Register, NormalRegister), !,
	( Integer > 0 ->
	    format("(-~d,~a)", [Integer, NormalRegister])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("(~d,~a)", [Integer1, NormalRegister])
	).
output_arg([Register-Integer], _) :- !,
	normalize_data_register(Register, NormalRegister),
	( Integer > 0 ->
	    format("(-~d,~a.l)", [Integer, NormalRegister])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("(~d,~a.l)", [Integer1, NormalRegister])
	).
output_arg([post_increment(Register)], _) :- !,
	normalize_address_register(Register, NormalRegister),
	format("(~a)+", NormalRegister).
output_arg([pre_decrement(Register)], _) :- !,
	normalize_address_register(Register, NormalRegister),
	format("-(~a)", NormalRegister).
output_arg([Register], _) :- !,
	normalize_address_register(Register, NormalRegister),
	format("(~a)", NormalRegister).
output_arg(Register1/Register2, _) :-
	normalize_data_register(Register1, NormalRegister1),
	normalize_data_register(Register2, NormalRegister2), !,
	format("~a:~a", [NormalRegister1, NormalRegister2]).
output_arg(Register, _) :-
	normalize_data_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Register, _) :-
	normalize_address_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Register, _) :-
	normalize_float_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Address, _) :-
	output_label_expression(Address).
# endif
# if SUNOS
output_arg(Float, no) :-
	float(Float), !,
	format("#0r~e", Float).
output_arg(Float, _) :-
	float(Float), !,
	format("0r~e", Float).
output_arg(Integer, no) :-
	integer(Integer), !,
	format("#~d", Integer).
output_arg(Integer, _) :-
	integer(Integer), !,
	format("~d", Integer).
output_arg(immediate(Hi, Lo), no) :- !,
	( Hi > 0 ->
	    format("#0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("#0x~16r", Lo)
	).
output_arg(immediate(Hi, Lo), _) :- !,
	( Hi > 0 ->
	    format("0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("0x~16r", Lo)
	).
output_arg([Register+Integer], _) :-
	normalize_address_register(Register, NormalRegister), !,
	format("~a@(~d)", [NormalRegister, Integer]).
output_arg([Register+Integer], _) :- !,
	normalize_data_register(Register, NormalRegister),
	format("@(~d,~a:l)", [Integer, NormalRegister]).
output_arg([Register-Integer], _) :-
	normalize_address_register(Register, NormalRegister), !,
	( Integer > 0 ->
	    format("~a@(-~d)", [NormalRegister, Integer])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("~a@(~d)", [NormalRegister, Integer1])
	).
output_arg([Register-Integer], _) :- !,
	normalize_data_register(Register, NormalRegister),
	( Integer > 0 ->
	    format("@(-~d,~a:l)", [Integer, NormalRegister])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("@(~d,~a:l)", [Integer1, NormalRegister])
	).
output_arg([post_increment(Register)], _) :- !,
	normalize_address_register(Register, NormalRegister),
	format("~a@+", NormalRegister).
output_arg([pre_decrement(Register)], _) :- !,
	normalize_address_register(Register, NormalRegister),
	format("~a@-", NormalRegister).
output_arg([Register], _) :- !,
	normalize_address_register(Register, NormalRegister),
	format("~a@", NormalRegister).
output_arg(Register1/Register2, _) :-
	normalize_data_register(Register1, NormalRegister1),
	normalize_data_register(Register2, NormalRegister2), !,
	format("~a:~a", [NormalRegister1, NormalRegister2]).
output_arg(Register, _) :-
	normalize_data_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Register, _) :-
	normalize_address_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Register, _) :-
	normalize_float_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Address, _) :-
	output_label_expression(Address).
# endif
#endif

#if SPARC
output_arg(Integer) :-
	integer(Integer), !,
	format("~d", Integer).
output_arg(immediate(Hi, Lo)) :- !,
	( Hi > 0 ->
	    format("0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("0x~16r", Lo)
	).
output_arg([Register+lo(Arg)]) :-
	normalize_register(Register, NormalRegister), !,
	format("[~a+%lo(", NormalRegister),
	output_arg(Arg),
	format(")]", []).
output_arg([Register+Integer]) :- !,
	normalize_register(Register, NormalRegister),
	format("[~a+~d]", [NormalRegister, Integer]).
output_arg([Register-Integer]) :- !,
	normalize_register(Register, NormalRegister),
	( Integer > 0 ->
	    format("[~a-~d]", [NormalRegister, Integer])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("[~a+~d]", [NormalRegister, Integer1])
	).
output_arg([Register]) :- !,
	normalize_register(Register, NormalRegister),
	format("[~a]", NormalRegister).
output_arg(Register) :-
	normalize_register(Register, NormalRegister), !,
        format("~a", NormalRegister).
output_arg(Register+lo(Arg)) :-
	normalize_register(Register, NormalRegister), !,
	format("~a+%lo(", NormalRegister),
	output_arg(Arg),
	format(")", []).
output_arg(Register+Integer) :-
        normalize_register(Register, NormalRegister), !,
        format("~a+~d", [NormalRegister, Integer]).
output_arg(lo(Arg)) :-
	format("%lo(", []),
	output_arg(Arg),
	format(")", []).
output_arg(hi(Arg)) :-
	format("%hi(", []),
	output_arg(Arg),
	format(")", []).
output_arg(Address) :-
        output_label_expression(Address).
# if CONST_TERMS
output_arg(Arg1+Arg2) :-
	output_arg(Arg1),
	format("+", []),
	output_arg(Arg2).
# endif
#endif

#if MIPS
output_arg(Float) :-
	float(Float), !,
	format("~e", Float).
output_arg(Integer) :-
	integer(Integer), !,
	format("~d", Integer).
output_arg(immediate(Hi, Lo)) :- !,
	( Hi > 0 ->
	    format("0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("0x~16r", Lo)
	).
output_arg(Register+Integer) :- !,
	normalize_register(Register, NormalRegister),
	format("~d(~a)", [Integer, NormalRegister]).
output_arg(Register-Integer) :- !,
	normalize_register(Register, NormalRegister),
	( Integer > 0 ->
	    format("-~d(~a)", [Integer, NormalRegister])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("~d(~a)", [Integer1, NormalRegister])
	).
output_arg(Register) :-
	normalize_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Address) :-
	output_label_expression(Address).
#endif

#if PARISC
output_arg(Integer) :-
	integer(Integer), !,
	format("~d", Integer).
output_arg(immediate(Hi, Lo)) :- !,
	( Hi > 0 ->
	    format("0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("0x~16r", Lo)
	).
%output_arg([Register+right(Arg)]) :-
%	write('r%'),
%	output_arg(Arg),
%	normalize_register(Register, NormalRegister), !,
%	format("(~a)", NormalRegister).
output_arg([Register+Integer]) :- !,
	integer(Integer),
	normalize_register(Register, NormalRegister),
	format("~d(~a)", [Integer, NormalRegister]).
output_arg([Register-Integer]) :- !,
	normalize_register(Register, NormalRegister),
	( Integer > 0 ->
	    format("-~d(~a)", [Integer, NormalRegister])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("~d(~a)", [Integer1, NormalRegister])
	).
output_arg([Register]) :- !,
	normalize_register(Register, NormalRegister),
	format("(~a)", NormalRegister).
output_arg(Register) :-
	normalize_register(Register, NormalRegister), !,
        format("~a", NormalRegister).
output_arg(Register+right(Arg)) :-
	write('r%'),
	output_arg(Arg),
	normalize_register(Register, NormalRegister), !,
	format("(~a)", NormalRegister).
%output_arg(Register+Integer) :-
%        normalize_register(Register, NormalRegister), !,
%        format("~a+~d", [NormalRegister, Integer]).
%output_arg(lo(Arg)) :-
%	format("%lo(", []),
%	output_arg(Arg),
%	format(")", []).
output_arg(left(Arg)) :-
	write('l%'),
	output_arg(Arg).
output_arg(Address) :-
	output_label_expression(Address).
#endif


#if MC68020
normalize_data_register(r(0),		R0_REGISTER).
normalize_data_register(r(1),		R1_REGISTER).
normalize_data_register(r(2),		R2_REGISTER).
normalize_data_register(hb,		HB_REGISTER).
# if GC
normalize_data_register(overflow, OVERFLOW_REGISTER).
# endif
normalize_data_register(dt(0),	       DT0_REGISTER).
normalize_data_register(dt(1),	       DT1_REGISTER).
normalize_data_register(dt(2),	       DT2_REGISTER).

normalize_address_register(h,					H_REGISTER).
normalize_address_register(b,					B_REGISTER).
normalize_address_register(tr,				       TR_REGISTER).
normalize_address_register(e,					E_REGISTER).
normalize_address_register(cp,				       CP_REGISTER).
normalize_address_register(tcp,				      TCP_REGISTER).
normalize_address_register(offboard_registers, OFFBOARD_REGISTERS_REGISTER).
normalize_address_register(at(0),			      AT0_REGISTER).
normalize_address_register(sp,				       SP_REGISTER).

normalize_float_register(f(0), F0_REGISTER).
normalize_float_register(f(1), F1_REGISTER).
normalize_float_register(f(2), F2_REGISTER).
normalize_float_register(f(3), F3_REGISTER).
normalize_float_register(f(4), F4_REGISTER).
normalize_float_register(f(5), F5_REGISTER).
normalize_float_register(f(6), F6_REGISTER).
normalize_float_register(f(7), F7_REGISTER).
#endif

#if SPARC
normalize_register(zero,                             ZERO_REGISTER).
normalize_register(y,                                   Y_REGISTER).
normalize_register(h,					H_REGISTER).
normalize_register(b,					B_REGISTER).
normalize_register(r(0),			       R0_REGISTER).
normalize_register(r(1),			       R1_REGISTER).
normalize_register(r(2),			       R2_REGISTER).
normalize_register(r(3),			       R3_REGISTER).
normalize_register(r(4),			       R4_REGISTER).
normalize_register(r(5),			       R5_REGISTER).
normalize_register(r(6),			       R6_REGISTER).
normalize_register(r(7),			       R7_REGISTER).
normalize_register(r(8),			       R8_REGISTER).
normalize_register(r(9),			       R9_REGISTER).
normalize_register(r(10),			      R10_REGISTER).
normalize_register(r(11),			      R11_REGISTER).
normalize_register(hb,				       HB_REGISTER).
# if SDA
normalize_register(sda_queue_next,	   SDA_QUEUE_NEXT_REGISTER).
# endif
normalize_register(tr,				       TR_REGISTER).
normalize_register(e,					E_REGISTER).
normalize_register(cp,				       CP_REGISTER).
normalize_register(tcp,				      TCP_REGISTER).
# if GC
normalize_register(overflow,			 OVERFLOW_REGISTER).
# endif
normalize_register(offboard_registers, OFFBOARD_REGISTERS_REGISTER).
normalize_register(t(0),			       T0_REGISTER).
normalize_register(t(1),			       T1_REGISTER).
normalize_register(t(2),			       T2_REGISTER).
normalize_register(t(3),			       T3_REGISTER).
normalize_register(t(4),			       T4_REGISTER).
normalize_register(t(5),			       T5_REGISTER).
normalize_register(sp,				       SP_REGISTER).
normalize_register(f(0),			       F0_REGISTER).
normalize_register(f(1),			       F1_REGISTER).
normalize_register(f(2),			       F2_REGISTER).
normalize_register(f(3),			       F3_REGISTER).
normalize_register(f(4),			       F4_REGISTER).
normalize_register(f(5),			       F5_REGISTER).
normalize_register(f(6),			       F6_REGISTER).
normalize_register(f(7),			       F7_REGISTER).
normalize_register(f(8),			       F8_REGISTER).
normalize_register(f(9),			       F9_REGISTER).
normalize_register(f(10),			      F10_REGISTER).
normalize_register(f(11),			      F11_REGISTER).
normalize_register(f(12),			      F12_REGISTER).
normalize_register(f(13),			      F13_REGISTER).
normalize_register(f(14),			      F14_REGISTER).
normalize_register(f(15),			      F15_REGISTER).
#endif

#if MIPS
normalize_register(h,					H_REGISTER).
normalize_register(b,					B_REGISTER).
normalize_register(r(0),			       R0_REGISTER).
normalize_register(r(1),			       R1_REGISTER).
normalize_register(r(2),			       R2_REGISTER).
normalize_register(r(3),			       R3_REGISTER).
normalize_register(r(4),			       R4_REGISTER).
normalize_register(r(5),			       R5_REGISTER).
normalize_register(r(6),			       R6_REGISTER).
normalize_register(r(7),			       R7_REGISTER).
normalize_register(hb,				       HB_REGISTER).
# if SDA
normalize_register(sda_queue_next,	   SDA_QUEUE_NEXT_REGISTER).
# endif
normalize_register(tr,				       TR_REGISTER).
normalize_register(e,					E_REGISTER).
normalize_register(cp,				       CP_REGISTER).
normalize_register(tcp,				      TCP_REGISTER).
# if GC
normalize_register(overflow,			 OVERFLOW_REGISTER).
# endif
normalize_register(offboard_registers, OFFBOARD_REGISTERS_REGISTER).
normalize_register(tag(tvar),   		     TVAR_REGISTER).
normalize_register(tag(tlst),   		     TLST_REGISTER).
normalize_register(tag(tstr),   		     TSTR_REGISTER).
normalize_register(tag(tflt),   		     TFLT_REGISTER).
normalize_register(tag(tint),   		     TINT_REGISTER).
normalize_register(tag(tatm),   		     TATM_REGISTER).
normalize_register(t(0),			       T0_REGISTER).
normalize_register(t(1),			       T1_REGISTER).
normalize_register(t(2),			       T2_REGISTER).
normalize_register(at,				       AT_REGISTER).
normalize_register(sp,				       SP_REGISTER).
normalize_register(f(0),			       F0_REGISTER).
normalize_register(f(1),			       F1_REGISTER).
normalize_register(f(2),			       F2_REGISTER).
normalize_register(f(3),			       F3_REGISTER).
normalize_register(f(4),			       F4_REGISTER).
normalize_register(f(5),			       F5_REGISTER).
normalize_register(f(6),			       F6_REGISTER).
normalize_register(f(7),			       F7_REGISTER).
normalize_register(f(8),			       F8_REGISTER).
normalize_register(f(9),			       F9_REGISTER).
normalize_register(f(10),			      F10_REGISTER).
normalize_register(f(11),			      F11_REGISTER).
normalize_register(f(12),			      F12_REGISTER).
normalize_register(f(13),			      F13_REGISTER).
normalize_register(f(14),			      F14_REGISTER).
normalize_register(f(15),			      F15_REGISTER).
#endif

#if PARISC
normalize_register(zero,                             ZERO_REGISTER).
normalize_register(immediate,                   IMMEDIATE_REGISTER).
normalize_register(h,					H_REGISTER).
normalize_register(b,					B_REGISTER).
normalize_register(r(0),			       R0_REGISTER).
normalize_register(r(1),			       R1_REGISTER).
normalize_register(r(2),			       R2_REGISTER).
normalize_register(r(3),			       R3_REGISTER).
normalize_register(r(4),			       R4_REGISTER).
normalize_register(r(5),			       R5_REGISTER).
normalize_register(r(6),			       R6_REGISTER).
normalize_register(r(7),			       R7_REGISTER).
normalize_register(r(8),			       R8_REGISTER).
normalize_register(r(9),			       R9_REGISTER).
normalize_register(r(10),			      R10_REGISTER).
normalize_register(r(11),			      R11_REGISTER).
normalize_register(hb,				       HB_REGISTER).
# if SDA
normalize_register(sda_queue_next,	   SDA_QUEUE_NEXT_REGISTER).
# endif
normalize_register(tr,				       TR_REGISTER).
normalize_register(e,					E_REGISTER).
normalize_register(cp,				       CP_REGISTER).
normalize_register(tcp,				      TCP_REGISTER).
# if GC
normalize_register(overflow,			 OVERFLOW_REGISTER).
# endif
normalize_register(offboard_registers, OFFBOARD_REGISTERS_REGISTER).
normalize_register(t(0),			       T0_REGISTER).
normalize_register(t(1),			       T1_REGISTER).
normalize_register(t(2),			       T2_REGISTER).
normalize_register(t(3),			       T3_REGISTER).
normalize_register(t(4),			       T4_REGISTER).
normalize_register(t(5),			       T5_REGISTER).
normalize_register(sp,				       SP_REGISTER).
normalize_register(f(0),			       F0_REGISTER).
normalize_register(f(1),			       F1_REGISTER).
normalize_register(f(2),			       F2_REGISTER).
normalize_register(f(3),			       F3_REGISTER).
normalize_register(f(4),			       F4_REGISTER).
normalize_register(f(5),			       F5_REGISTER).
normalize_register(f(6),			       F6_REGISTER).
normalize_register(f(7),			       F7_REGISTER).
normalize_register(f(8),			       F8_REGISTER).
normalize_register(f(9),			       F9_REGISTER).
normalize_register(f(10),			      F10_REGISTER).
normalize_register(f(11),			      F11_REGISTER).
normalize_register(f(12),			      F12_REGISTER).
normalize_register(f(13),			      F13_REGISTER).
normalize_register(f(14),			      F14_REGISTER).
normalize_register(f(15),			      F15_REGISTER).
#endif

#if HPUX
%output_label_expression(e(Procedure)) :- !,
%	output_procedure(Procedure).
output_label_expression(Procedure) :-
	procedure(Procedure), !,
	output_procedure(Procedure).
output_label_expression(LocalLabel) :-
	output_local_label(LocalLabel).
#endif
#if SUNOS | MIPS
%output_label_expression(e(Procedure)) :- !,
%	output_procedure(Procedure).
output_label_expression(Procedure) :-
	procedure(Procedure), !,
	output_procedure(Procedure).
output_label_expression(LocalLabel) :-
	output_local_label(LocalLabel), !.
output_label_expression(NumericLabel/f) :- !,
	output_numeric_label(NumericLabel),
	format("f", []).
output_label_expression(NumericLabel/b) :-
	output_numeric_label(NumericLabel),
	format("b", []).
#endif
#if SPARC
output_label_expression(Label+Offset) :- !,
	output_label_expression(Label),
	format("+~d", Offset).
#endif

procedure(Atom/Arity) :-
	atom(Atom),
	nonnegative(Arity), !.
procedure(Atom) :-
	atom(Atom).

output_procedure(Atom/Arity) :- !,
	atom_chars(Atom, Chars),
	output_chars(Chars),
	format("_~d", Arity).
output_procedure(Atom) :-
	atom_chars(Atom, Chars),
	output_chars(Chars).

#if HPUX
output_local_label(l(Procedure, I)) :-
	write('Ll_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(i(Procedure, I)) :-
	write('Li_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(s(Procedure, I)) :-
	write('Ls_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(n(Procedure, I)) :-
	write('Ln_'),
	output_procedure(Procedure),
	format("_~d", I).
#endif
#if SUNOS
output_local_label(l(Procedure, I)) :-
	write('Ll_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(i(Procedure, I)) :-
	write('Li_'),
	output_procedure(Procedure),
	format("_~d", I).
#endif
#if MIPS
output_local_label(l(Procedure, I)) :-
	write('Ll_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(i(Procedure, I)) :-
	write('Li_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(s(Procedure, I)) :-
	write('Ls_'),
	output_procedure(Procedure),
	format("_~d", I).
#endif

#if SUNOS | MIPS
output_numeric_label(I) :-
	format("~d", I).
#endif

output_chars([]).
output_chars([0'Z|Cs]) :- !,	% 0'Z is an escape character.
        put(0'Z), put(0'Z),
        output_chars(Cs).
output_chars([0'X|Cs]) :- !,	% 0'X is an escape character.
        put(0'X), put(0'X),
        output_chars(Cs).
output_chars([C|Cs]) :-
        C >= 0'0, C =< 0'9, !,
        put(C),
        output_chars(Cs).
output_chars([C|Cs]) :-
        C >= 0'A, C =< 0'W, !,
        put(C),
        output_chars(Cs).
output_chars([0'Y|Cs]) :- !,
        put(0'Y),
        output_chars(Cs).
output_chars([C|Cs]) :-
        C >= 0'a, C =< 0'z, !,
        put(C),
        output_chars(Cs).
output_chars([0'_|Cs]) :- !,
        put(0'_),
        output_chars(Cs).
output_chars([0'#|Cs]) :- !,
        put(0'Z), put(0'B),
        output_chars(Cs).
output_chars([0'$|Cs]) :- !,
#if SPARC
        put(0'$),
#else
        put(0'Z), put(0'C),
#endif
        output_chars(Cs).
output_chars([0'&|Cs]) :- !,
        put(0'Z), put(0'D),
        output_chars(Cs).
output_chars([0'*|Cs]) :- !,
        put(0'Z), put(0'F),
        output_chars(Cs).
output_chars([0'+|Cs]) :- !,
        put(0'Z), put(0'G),
        output_chars(Cs).
output_chars([0'-|Cs]) :- !,
        put(0'Z), put(0'H),
        output_chars(Cs).
output_chars([0'.|Cs]) :- !,
#if SPARC
        put(0'.),
#else
        put(0'Z), put(0'J),
#endif
        output_chars(Cs).
output_chars([0'/|Cs]) :- !,
        put(0'Z), put(0'K),
        output_chars(Cs).
output_chars([0':|Cs]) :- !,
        put(0'Z), put(0'L),
        output_chars(Cs).
output_chars([0'<|Cs]) :- !,
        put(0'Z), put(0'M),
        output_chars(Cs).
output_chars([0'=|Cs]) :- !,
        put(0'Z), put(0'N),
        output_chars(Cs).
output_chars([0'>|Cs]) :- !,
        put(0'Z), put(0'P),
        output_chars(Cs).
output_chars([0'?|Cs]) :- !,
        put(0'Z), put(0'Q),
        output_chars(Cs).
output_chars([0'@|Cs]) :- !,
        put(0'Z), put(0'R),
        output_chars(Cs).
output_chars([0'\\|Cs]) :- !,
        put(0'Z), put(0'S),
        output_chars(Cs).
output_chars([0'^|Cs]) :- !,
        put(0'Z), put(0'T),
        output_chars(Cs).
output_chars([0'`|Cs]) :- !,
        put(0'Z), put(0'V),
        output_chars(Cs).
output_chars([0'~|Cs]) :- !,
        put(0'Z), put(0'W),
        output_chars(Cs).
output_chars([0'(|Cs]) :- !,
        put(0'X), put(0'B),
        output_chars(Cs).
output_chars([0')|Cs]) :- !,
        put(0'X), put(0'C),
        output_chars(Cs).
output_chars([0',|Cs]) :- !,
        put(0'X), put(0'D),
        output_chars(Cs).
output_chars([0'[|Cs]) :- !,
        put(0'X), put(0'F),
        output_chars(Cs).
output_chars([0']|Cs]) :- !,
        put(0'X), put(0'G),
        output_chars(Cs).
output_chars([0'{|Cs]) :- !,
        put(0'X), put(0'H),
        output_chars(Cs).
output_chars([0'||Cs]) :- !,
        put(0'X), put(0'J),
        output_chars(Cs).
output_chars([0'}|Cs]) :- !,
        put(0'X), put(0'K),
        output_chars(Cs).
output_chars([0'"|Cs]) :- !,
        put(0'X), put(0'L),
        output_chars(Cs).
output_chars([0''|Cs]) :- !,
        put(0'X), put(0'M),
        output_chars(Cs).
output_chars([0';|Cs]) :- !,
        put(0'X), put(0'N),
        output_chars(Cs).
output_chars([0'!|Cs]) :- !,
        put(0'X), put(0'P),
        output_chars(Cs).
output_chars([_|Cs]) :-
        put(0'X), put(0'Q),
        output_chars(Cs).


#if MIPS
procedure_data(Procedure0, Procedure, Procedure0, Procedure).
#endif


% chain to assembly (.s) output

encode_chain(AC+ST+IL, FirstProcedure) :-
	o(Stream),
	set_output(Stream),
	output_initialize(IL, FirstProcedure),
	encode_name_hash_table(ST, Buckets),
	encode_initial_atom_table(AC),
	encode_initial_system_heap(Buckets, Names),
	encode_initial_firm_heap(Names),
	encode_offboard_registers.


#if MC68020
# if HPUX
output_initialize(IL, FirstProcedure) :-
	normalize_data_register(dt(0), DT0),
	normalize_address_register(b, B),
	normalize_address_register(e, E),
	normalize_address_register(cp, CP),
	output_split,
	format("\tglobal\tinitialize\n", []),	  % procedure(initialize).
	format("initialize:\n", []),		  % "
	format("\tmov.l\t~a,~a\n", [E, DT0]),	  % allocate(0).
	format("\tcmp.l\t~a,~a\n", [B, E]),	  % "
	format("\tbls\tinitialize_N1\n", []),	  % "
	format("\tmov.l\t~a,~a\n", [B, E]),	  % "
	format("initialize_N1:\n", []),		  % "
	format("\tmov.l\t~a,(~a)+\n", [DT0, E]),  % "
	format("\tmov.l\t~a,(~a)+\n", [CP, E]),	  % "
	output_initializer_calls(IL, 2, CP),
	format("\tmov.l\t(-4,~a),~a\n", [E, CP]), % deallocate(0).
	format("\tmov.l\t(-8,~a),~a\n", [E, E]),  % "
	format("\tjmp\t", []),			  % jump(FirstProcedure).
	output_procedure(FirstProcedure),	  % "
	nl.					  % "
# endif
# if SUNOS
output_initialize(IL, FirstProcedure) :-
	normalize_data_register(dt(0), DT0),
	normalize_address_register(b, B),
	normalize_address_register(e, E),
	normalize_address_register(cp, CP),
	output_split,
	format("\t.globl\tinitialize\n", []),	 % procedure(initialize).
	format("initialize:\n", []),		 % "
	format("\tmovl\t~a,~a\n", [E, DT0]),	 % allocate(0).
	format("\tcmpl\t~a,~a\n", [E, B]),	 % "
	format("\tjls\t1f\n", []),		 % "
	format("\tmovl\t~a,~a\n", [B, E]),	 % "
	format("1:\n", []),			 % "
	format("\tmovl\t~a,~a@+\n", [DT0, E]),	 % "
	format("\tmovl\t~a,~a@+\n", [CP, E]),	 % "
	output_initializer_calls(IL, CP),
	format("\tmovl\t~a@(-4),~a\n", [E, CP]), % deallocate(0).
	format("\tmovl\t~a@(-8),~a\n", [E, E]),	 % "
	format("\tjmp\t", []),			 % jump(FirstProcedure).
	output_procedure(FirstProcedure),	 % "
	nl.					 % "
# endif
#endif

#if SPARC
output_initialize(IL, FirstProcedure) :-
	normalize_register(t(0), T0),
	normalize_register(b, B),
	normalize_register(e, E),
	normalize_register(cp, CP),
	output_split,
	format("\t.global\tinitialize\n", []),	% procedure(initialize).
	format("initialize:\n", []),		% "
	format("\tcmp\t~a, ~a\n", [B, E]),	% " allocate(0).
	format("\tbleu\t1f\n", []),		% "
	format("\tmov\t~a, ~a\n", [E, T0]),	% "
	format("\tmov\t~a, ~a\n", [B, E]),	% "
	format("1:\n", []),			% "
	format("\tadd\t~a, 8, ~a\n", [E, E]),	% "
	format("\tst\t~a, [~a-8]\n", [T0, E]),	% "
	format("\tst\t~a, [~a-4]\n", [CP, E]),	% "
	output_initializer_calls(IL),
	format("\tld\t[~a-4], ~a\n", [E, CP]),	% deallocate(0).
	format("\tba\t", []),			% jump(FirstProcedure).
	output_procedure(FirstProcedure),	% "
	nl,					% "
	format("\tld\t[~a-8], ~a\n", [E, E]).	% "
#endif

#if MIPS
output_initialize(IL, FirstProcedure) :-
	normalize_register(t(0), T0),
	normalize_register(b, B),
	normalize_register(e, E),
	normalize_register(cp, CP),
	output_split,
	format("\t.globl\tinitialize\n", []),	% procedure(initialize).
	( dbx ->				% "
	    format("\t.ent\tinitialize\n", [])	% "
	; true					% "
	),					% "
	format("initialize:\n", []),		% "
	format("\t.set\tnoreorder\n", []),	% allocate(0).
	format("\tbltu\t~a,~a,1f\n", [B, E]),	% "
	format("\tmove\t~a,~a\n", [T0, E]),	% "
	format("\t.set\treorder\n", []),	% "
	format("\tmove\t~a,~a\n", [E, B]),	% "
	format("1:\n", []),			% "
	format("\tsw\t~a,0(~a)\n", [T0, E]),	% "
	format("\tsw\t~a,4(~a)\n", [CP, E]),	% "
	format("\taddu\t~a,8\n", E),		% "
	output_initializer_calls(IL),
	format("\tlw\t~a,-4(~a)\n", [CP, E]),	% deallocate(0).
	format("\tlw\t~a,-8(~a)\n", [E, E]),	% "
	format("\tj\t", []),			% jump(FirstProcedure).
	output_procedure(FirstProcedure),	% "
	nl,					% "
	( dbx ->
	    format("\t.end\tinitialize\n", [])
	; true
	).
#endif

#if PARISC
output_initialize(IL, FirstProcedure) :-
	normalize_register(t(0), T0),
	normalize_register(b, B),
	normalize_register(e, E),
	normalize_register(cp, CP),
	normalize_register(zero, ZERO),
	output_split,
% following import(s) are a kludge
# if GC
	format("\t.import\thandle_overflows\n", []),
# endif
	format("\t.import\tfail\n", []),
	format("\t.global\tinitialize\n", []),	% procedure(initialize).
	format("initialize\n", []),		% "
	format("\tcopy\t~a, ~a\n", [E, T0]),	% " allocate(0).
	format("\tcomclr,>>=\t~a, ~a, ~a\n", [E, B, ZERO]),	% "
	format("\tcopy\t~a, ~a\n", [B, E]),	% "
	format("\tstwm\t~a, 4(~a)\n", [T0, E]),	% "
	format("\tstwm\t~a, 4(~a)\n", [CP, E]),	% "
	output_initializer_calls(IL),
	format("\tldw\t-4(~a), ~a\n", [E, CP]),	% deallocate(0).
	format("\tb\t", []),			% jump(FirstProcedure).
	output_procedure(FirstProcedure),	% "
	nl,					% "
	format("\tldw\t-8(~a), ~a\n", [E, E]).	% "
#endif

#if MC68020
# if HPUX
output_initializer_calls([], _, _) :- !.
output_initializer_calls([Procedure|IL], I, CP) :-
	format("\tlea\tinitialize_N~d,~a\n", [I, CP]), % call(Procedure).
	format("\tjmp\t", []),			       % "
	output_procedure(Procedure),		       % "
	nl,					       % "
	format("initialize_N~d:\n", I),		       % "
	I1 is I+1,
	output_initializer_calls(IL, I1, CP).
# endif
# if SUNOS
output_initializer_calls([], _) :- !.
output_initializer_calls([Procedure|IL], CP) :-
	format("\tlea\t1f,~a\n", CP),		% call(Procedure).
	format("\tjmp\t", []),			% "
	output_procedure(Procedure),		% "
	nl,					% "
	format("1:\n", []),			% "
	output_initializer_calls(IL, CP).
# endif
#endif

#if SPARC
output_initializer_calls([]) :- !.
output_initializer_calls([Procedure|IL]) :-
	format("\tcall\t", []),			% call(Procedure).
	output_procedure(Procedure),		% "
	format("\n\tnop\n", []),		% "
	output_initializer_calls(IL).
#endif

#if MIPS
output_initializer_calls([]) :- !.
output_initializer_calls([Procedure|IL]) :-
	format("\tjal\t", []),			% call(Procedure).
	output_procedure(Procedure),		% "
	nl,					% "
	output_initializer_calls(IL).
#endif

#if PARISC
output_initializer_calls([]) :- !.
output_initializer_calls([Procedure|IL]) :-
	normalize_register(cp, CP),
	format("\tbl\t", []),			% call(Procedure).
	output_procedure(Procedure),		% "
	format(", ~a\n\tnop\n", [CP]),		% "
	output_initializer_calls(IL).
#endif


encode_name_hash_table(ST, Buckets) :-
	output_table_header('NameHashTable'),
	functor(ST, tree_32, 32),
	encode_name_hash_table(0, ST, Buckets, []).

encode_name_hash_table(32, _) --> !.
encode_name_hash_table(I0, ST) -->
	{I is I0+1,
	 arg(I, ST, SubTable),
	 functor(SubTable, tree_32, 32)},
	encode_name_hash_table_1(0, SubTable),
	encode_name_hash_table(I, ST).

encode_name_hash_table_1(32, _) --> !.
encode_name_hash_table_1(I0, SubTable) -->
	{I is I0+1,
	 arg(I, SubTable, Bucket)},
	encode_bucket(Bucket),
	encode_name_hash_table_1(I, SubTable).

encode_bucket(Bucket) -->
	{var(Bucket), !,
	 output_word_integer(0)},
	[0].
encode_bucket(Bucket) -->
	{Bucket = [_-[(AtomOrdinal,_)|_]|_],
	 output_word_atom_block_label(AtomOrdinal)},
	[Bucket].

encode_initial_atom_table(AC) :-
	output_table_header('InitialAtomTable'),
	encode_initial_atom_table(0, AC),
	output_table_trailer('InitialAtomTableNext').

encode_initial_atom_table(AC, AC) :- !.
encode_initial_atom_table(AtomOrdinal, AC) :-
	output_word_atom_block_label(AtomOrdinal),
	AtomOrdinal1 is AtomOrdinal+1,
	encode_initial_atom_table(AtomOrdinal1, AC).


encode_initial_system_heap(Buckets, Names) :-
	output_table_header('InitialSystemHeap'),
	encode_initial_system_heap(Buckets, Names, []),
	output_table_trailer('InitialSystemHeapNext').

encode_initial_system_heap([]) -->
	{true}.
encode_initial_system_heap([0|Buckets]) --> !,
	encode_initial_system_heap(Buckets).
encode_initial_system_heap([Bucket|Buckets]) -->
	encode_bucket(Bucket, _),
	encode_initial_system_heap(Buckets).

encode_bucket([Atom-[(AtomOrdinal,ProcedureType)]], AtomOrdinal) --> !,
	[AtomOrdinal-Atom],
	{encode_atom(AtomOrdinal, Atom, ProcedureType, _, _)}.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)|Functors]], AtomOrdinal) -->
!,	[AtomOrdinal-Atom],
	{encode_functors(Functors, Atom, _, FirstFunctorArity),
	 encode_atom(AtomOrdinal, Atom, ProcedureType, _, FirstFunctorArity)}.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)]|Bucket], AtomOrdinal) --> !,
	[AtomOrdinal-Atom],
	encode_bucket(Bucket, NextAtomOrdinal),
	{encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal, _)}.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)|Functors]|Bucket],
	      AtomOrdinal) -->
	[AtomOrdinal-Atom],
	encode_bucket(Bucket, NextAtomOrdinal),
	{encode_functors(Functors, Atom, _, FirstFunctorArity),
	 encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal,
		     FirstFunctorArity)}.

encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),0,0), Atom,
		NextFunctorArity, Arity) :- !,
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       NextFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),0,Right), Atom,
		NextFunctorArity, Arity) :- !,
	encode_functors(Right, Atom, NextFunctorArity, RightFirstFunctorArity),
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       RightFirstFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),Left,0), Atom,
		NextFunctorArity, LeftFirstFunctorArity) :- !,
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       NextFunctorArity),
	encode_functors(Left, Atom, Arity, LeftFirstFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),Left,Right), Atom,
		NextFunctorArity, LeftFirstFunctorArity) :-
	encode_functors(Right, Atom, NextFunctorArity, RightFirstFunctorArity),
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       RightFirstFunctorArity),
	encode_functors(Left, Atom, Arity, LeftFirstFunctorArity).

encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal,
	    FirstFunctorArity) :-
	output_atom_block_label(AtomOrdinal),
	output_word_atom(AtomOrdinal),
	( Atom \== '' ->
	    output_word_name_label(AtomOrdinal)
	; output_word_atom(0)
	),
	( nonvar(ProcedureType) ->
	    output_word_databases_block_label(AtomOrdinal, 0)
	; output_word_integer(0)
	),
	output_word_integer(0),
	( nonvar(NextAtomOrdinal) ->
	    output_word_atom_block_label(NextAtomOrdinal)
	; output_word_integer(0)
	),
	( nonvar(FirstFunctorArity) ->
	    output_word_functor_block_label(AtomOrdinal, FirstFunctorArity)
	; output_word_integer(0)
	),
	( nonvar(ProcedureType) ->
	    output_databases_block_label(AtomOrdinal, 0),
	    ( ProcedureType = compiled ->
		output_word_integer(CODE_STATUS_COMPILED),
		output_word_procedure(Atom/0),
		output_word_integer(0)
	    ; ProcedureType = (foreign, Routine) ->
		output_word_integer(CODE_STATUS_FOREIGN),
		output_word_procedure(Routine),
		output_word_integer(0)
	    )
	; true
	).

encode_functor(AtomOrdinal, Arity, ProcedureType, Atom, NextFunctorArity) :-
	output_functor_block_label(AtomOrdinal, Arity),
	output_word_integer(Arity),
	( nonvar(ProcedureType) ->
	    output_word_databases_block_label(AtomOrdinal, Arity)
	; output_word_integer(0)
	),
	( nonvar(NextFunctorArity) ->
	    output_word_functor_block_label(AtomOrdinal, NextFunctorArity)
	; output_word_integer(0)
	),
	( nonvar(ProcedureType) ->
	    output_databases_block_label(AtomOrdinal, Arity),
	    ( ProcedureType = compiled ->
		output_word_integer(CODE_STATUS_COMPILED),
		output_word_procedure(Atom/Arity),
		output_word_integer(0)
	    ; ProcedureType = (foreign, Routine) ->
		output_word_integer(CODE_STATUS_FOREIGN),
		output_word_procedure(Routine),
		output_word_integer(0)
	    )
	; true
	).


encode_initial_firm_heap(Names) :-
	output_table_header('InitialFirmHeap'),
	encode_initial_firm_heap_1(Names),
	output_table_trailer('InitialFirmHeapNext').

#if C_STRINGS

encode_initial_firm_heap_1([]).
encode_initial_firm_heap_1([_-''|Names]) :- !,
	encode_initial_firm_heap_1(Names).
encode_initial_firm_heap_1([AtomOrdinal-Atom|Names]) :-
	atom_chars(Atom, Name),
	output_name_label(AtomOrdinal),
# if HPUX
#  if MC68020
	format("\tasciz\t\"", []),
#  endif
#  if PARISC
	format("\t.stringz\t\"", []),
#  endif
# endif
# if SUNOS
	format("\t.ascii\t\"", []),
# endif
# if MIPS
	format("\t.ascii\t\"", []),
# endif
	encode_name(Name),
# if MIPS
	format("\\X00\"\n", []),
# else
	format("\\000\"\n", []),
# endif
	encode_initial_firm_heap_1(Names).

encode_name([]) :- !.
encode_name([C|Cs]) :-
	encode_name_char(C),
	encode_name(Cs).

encode_name_char(0'") :- !,
	put(0'\\), put(0'").
encode_name_char(0'\\) :- !,
	put(0'\\), put(0'\\).
# if MIPS
encode_name_char(C) :- C < 16, !,
	format("\\X0~16r", [C]).
encode_name_char(C) :- C < 32, !,
	format("\\X~16r", [C]).
# else
encode_name_char(C) :- C < 8, !,
	format("\\00~8r", [C]).
encode_name_char(C) :- C < 32, !,
	format("\\0~8r", [C]).
# endif
encode_name_char(C) :-
	put(C).

#else

# if HPUX
encode_initial_firm_heap_1([]).
encode_initial_firm_heap_1([_-''|Names]) :- !,
	encode_initial_firm_heap_1(Names).
encode_initial_firm_heap_1([AtomOrdinal-Atom|Names]) :-
	atom_chars(Atom, Name),
	output_name_label(AtomOrdinal),
	encode_name(Name, AtomOrdinal, 1),
	encode_initial_firm_heap_1(Names).

encode_name([C], _, _) :- !,
	output_word_integer(C),
	output_word_atom(0).
encode_name([C|Cs], AtomOrdinal, I) :-
	output_word_integer(C),
	output_word_tail_label(AtomOrdinal, I),
	output_tail_label(AtomOrdinal, I),
	I1 is I+1,
	encode_name(Cs, AtomOrdinal, I1).
# endif
# if SUNOS | MIPS
encode_initial_firm_heap_1([]).
encode_initial_firm_heap_1([_-''|Names]) :- !,
	encode_initial_firm_heap_1(Names).
encode_initial_firm_heap_1([AtomOrdinal-Atom|Names]) :-
	atom_chars(Atom, Name),
	output_name_label(AtomOrdinal),
	encode_name(Name),
	encode_initial_firm_heap_1(Names).

encode_name([C]) :- !,
	output_word_integer(C),
	output_word_atom(0).
encode_name([C|Cs]) :-
	output_word_integer(C),
	output_word_tail_label,
	output_tail_label,
	encode_name(Cs).
# endif
#endif


encode_offboard_registers :-
	output_table_header('OffboardRegisters'),
	output_word_integer(0), % Name hash table
	output_word_integer(0), % Atom table
	output_word_integer(0), % Atom count
	output_word_integer(0), % System heap next
	output_word_integer(0), % Firm heap next
	output_word_integer(0), % Ref ID hash table
	output_word_integer(0), % Integer key tree
	output_word_integer(0), % Stream list
	output_word_integer(0), % Terminal list
	output_word_integer(0), % Current input stream
	output_word_integer(0), % Current output stream
	output_word_integer(0), % Clock
	output_word_integer(0), % Call block free
	output_word_integer(0), % Ref ID hash block free
	output_word_integer(0), % Clause block free
	output_word_integer(0), % Record block free
	output_word_integer(0), % Stream block free
	output_word_integer(0), % State block free
	output_word_integer(0), % Terminal block free
	output_word_integer(0), % Top level B
	output_skip(300).


#if MC68020
# if HPUX
output_word_integer(Ordinal) :-
	Hi is (Ordinal >> (16-BITS_PER_DENUMERABLE_TAG)) /\ 65535,
	Lo is ((Ordinal /\ ((1 << (16-BITS_PER_DENUMERABLE_TAG))-1)) <<
	       BITS_PER_DENUMERABLE_TAG)+TINT,
	format("\tlong\t", []),
	output_arg(immediate(Hi, Lo), yes),
	nl.
# endif
# if SUNOS
output_word_integer(Ordinal) :-
	Hi is (Ordinal >> (16-BITS_PER_DENUMERABLE_TAG)) /\ 65535,
	Lo is ((Ordinal /\ ((1 << (16-BITS_PER_DENUMERABLE_TAG))-1)) <<
	       BITS_PER_DENUMERABLE_TAG)+TINT,
	format("\t.long\t", []),
	output_arg(immediate(Hi, Lo), yes),
	nl.
# endif
#endif

#if MIPS | SPARC | PARISC
output_word_integer(Ordinal) :-
	Hi is (Ordinal >> (16-BITS_PER_DENUMERABLE_TAG)) /\ 65535,
	Lo is ((Ordinal /\ ((1 << (16-BITS_PER_DENUMERABLE_TAG))-1)) <<
	       BITS_PER_DENUMERABLE_TAG)+TINT,
	format("\t.word\t", []),
	output_arg(immediate(Hi, Lo)),
	nl.
#endif

#if MC68020
# if HPUX
output_word_atom(AtomOrdinal) :-
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	Hi is AtomOrdinal >> (16-Specifier),
	Lo is ((AtomOrdinal /\ ((1 << (16-Specifier))-1)) << Specifier)+TATM,
	format("\tlong\t", []),
	output_arg(immediate(Hi, Lo), yes),
	nl.
# endif
# if SUNOS
output_word_atom(AtomOrdinal) :-
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	Hi is AtomOrdinal >> (16-Specifier),
	Lo is ((AtomOrdinal /\ ((1 << (16-Specifier))-1)) << Specifier)+TATM,
	format("\t.long\t", []),
	output_arg(immediate(Hi, Lo), yes),
	nl.
# endif
#endif

#if MIPS | SPARC | PARISC
output_word_atom(AtomOrdinal) :-
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	Hi is AtomOrdinal >> (16-Specifier),
	Lo is ((AtomOrdinal /\ ((1 << (16-Specifier))-1)) << Specifier)+TATM,
	format("\t.word\t", []),
	output_arg(immediate(Hi, Lo)),
	nl.
#endif

output_atom_block_label(AtomOrdinal) :-
	output_global_label(atomBlock, AtomOrdinal).

#if MC68020
# if HPUX
output_global_label(Prefix, Number) :-
	format("\tglobal\t~a~16r\n", [Prefix, Number]),
	format("~a~16r:\n", [Prefix, Number]).
# endif
# if SUNOS
output_global_label(Prefix, Number) :-
	format("\t.globl\t~a~16r\n", [Prefix, Number]),
	format("~a~16r:\n", [Prefix, Number]).
# endif
#endif

#if SPARC
output_global_label(Prefix, Number) :-
	format("\t.global\t~a~16r\n", [Prefix, Number]),
	format("~a~16r:\n", [Prefix, Number]).
#endif

#if MIPS
output_global_label(Prefix, Number) :-
	format("\t.globl\t~a~16r\n", [Prefix, Number]),
	format("~a~16r:\n", [Prefix, Number]).
#endif

#if PARISC
output_global_label(Prefix, Number) :-
	format("\t.global\t~a~16r\n", [Prefix, Number]),
	format("~a~16r\n", [Prefix, Number]).
#endif

output_word_atom_block_label(AtomOrdinal) :-
	output_word_label(atomBlock, AtomOrdinal).

#if MC68020
# if HPUX
output_word_label(Prefix, Number) :-
	format("\tlong\t~a~16r\n", [Prefix, Number]).
# endif
# if SUNOS
output_word_label(Prefix, Number) :-
	format("\t.long\t~a~16r\n", [Prefix, Number]).
# endif
#endif

#if SPARC | MIPS | PARISC
output_word_label(Prefix, Number) :-
	format("\t.word\t~a~16r\n", [Prefix, Number]).
#endif

#if MC68020
# if HPUX
output_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\tglobal\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r0~16r:\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\tglobal\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r~16r:\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\tglobal\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r_~16r_:\n", [AtomOrdinal, Arity])
	).
# endif
# if SUNOS
output_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.globl\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r0~16r:\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.globl\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r~16r:\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.globl\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r_~16r_:\n", [AtomOrdinal, Arity])
	).
# endif
#endif

#if SPARC
output_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.global\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r0~16r:\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.global\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r~16r:\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.global\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r_~16r_:\n", [AtomOrdinal, Arity])
	).
#endif

#if MIPS
output_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.globl\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r0~16r:\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.globl\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r~16r:\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.globl\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r_~16r_:\n", [AtomOrdinal, Arity])
	).
#endif

#if PARISC
output_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.global\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.global\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.global\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
#endif

#if MC68020
# if HPUX
output_word_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\tlong\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\tlong\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\tlong\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
# endif
# if SUNOS
output_word_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.long\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.long\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.long\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
# endif
#endif

#if SPARC | MIPS | PARISC
output_word_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.word\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.word\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.word\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
#endif

#if MC68020 | SPARC | MIPS
output_databases_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("databasesBlock~16r0~16r:\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("databasesBlock~16r~16r:\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("databasesBlock~16r_~16r_:\n", [AtomOrdinal, Arity])
	).
#endif

#if PARISC
output_databases_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("databasesBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("databasesBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("databasesBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
#endif


#if MC68020
# if HPUX
output_word_databases_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\tlong\tdatabasesBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\tlong\tdatabasesBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\tlong\tdatabasesBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
# endif
# if SUNOS
output_word_databases_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.long\tdatabasesBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.long\tdatabasesBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.long\tdatabasesBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
# endif
#endif

#if SPARC | MIPS | PARISC
output_word_databases_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.word\tdatabasesBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.word\tdatabasesBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.word\tdatabasesBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
#endif

#if MC68020
# if HPUX
output_word_procedure(Procedure) :-
	format("\tlong\t", []),
	output_procedure(Procedure),
	nl.
# endif
# if SUNOS
output_word_procedure(Procedure) :-
	format("\t.long\t", []),
	output_procedure(Procedure),
	nl.
# endif
#endif

#if MIPS | SPARC | PARISC
output_word_procedure(Procedure) :-
	format("\t.word\t", []),
	output_procedure(Procedure),
	nl.
#endif

#if MC68020
# if HPUX
output_name_label(AtomOrdinal) :-
#  if C_STRINGS
	format("\tlalign\t4\n", []),
#  endif
	format("\tglobal\tname~16r\n", AtomOrdinal),
	format("name~16r:\n", AtomOrdinal).
# endif
# if SUNOS
output_name_label(AtomOrdinal) :-
#  if C_STRINGS
	format("\t.align\t4\n", []),
#  endif
	format("\t.globl\tname~16r\n", AtomOrdinal),
	format("name~16r:\n", AtomOrdinal).
# endif
#endif

#if SPARC
output_name_label(AtomOrdinal) :-
# if C_STRINGS
	format("\t.align\t4\n", []),
# endif
	format("\t.global\tname~16r\n", AtomOrdinal),
	format("name~16r:\n", AtomOrdinal).
#endif

#if MIPS
output_name_label(AtomOrdinal) :-
# if C_STRINGS
	format("\t.align\t4\n", []),
# endif
	format("\t.globl\tname~16r\n", AtomOrdinal),
	format("name~16r:\n", AtomOrdinal).
#endif

#if PARISC
output_name_label(AtomOrdinal) :-
# if C_STRINGS
	format("\t.align\t4\n", []),
# endif
	format("\t.global\tname~16r\n", AtomOrdinal),
	format("name~16r\n", AtomOrdinal).
#endif

#if MC68020
# if HPUX
output_word_name_label(AtomOrdinal) :-
#  if C_STRINGS
	format("\tlong\tname~16r\n", [AtomOrdinal]).
#  else
	format("\tlong\tname~16r+~d\n", [AtomOrdinal, TLST]).
#  endif
# endif
# if SUNOS
output_word_name_label(AtomOrdinal) :-
#  if C_STRINGS
	format("\t.long\tname~16r\n", [AtomOrdinal]).
#  else
	format("\t.long\tname~16r+~d\n", [AtomOrdinal, TLST]).
#  endif
# endif
#endif

#if MIPS | SPARC | PARISC
output_word_name_label(AtomOrdinal) :-
# if C_STRINGS
	format("\t.word\tname~16r\n", [AtomOrdinal]).
# else
	format("\t.word\tname~16r+~d\n", [AtomOrdinal, TLST]).
# endif
#endif

#if !C_STRINGS
# if HPUX
output_tail_label(AtomOrdinal, I) :-
	format("name~16r_N~d:~n", [AtomOrdinal, I]).
# endif
# if SUNOS | MIPS
output_tail_label :-
	format("1:~n", []).
# endif

# if MC68020
#  if HPUX
output_word_tail_label(AtomOrdinal, I) :-
	format("\tlong\tname~16r_N~d+~d~n", [AtomOrdinal, I, TLST]).
#  endif
#  if SUNOS
output_word_tail_label :-
	format("\t.long\t1f+~d\n", TLST).
#  endif
# endif

# if MIPS | SPARC | PARISC
output_word_tail_label :-
	format("\t.word\t1f+~d\n", TLST).
# endif
#endif

#if MC68020
# if HPUX
output_skip(Words) :-
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\tspace\t~d\n", Bytes).
# endif
# if SUNOS
output_skip(Words) :-
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.skip\t~d\n", Bytes).
# endif
#endif

#if SPARC
output_skip(Words) :-
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.skip\t~d\n", Bytes).
#endif

#if MIPS
output_skip(Words) :-
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.space\t~d\n", Bytes).
#endif

#if PARISC
output_skip(Words) :-
	Bytes is Words << LOG_2_BYTES_PER_WORD,
	format("\t.block\t~d\n", Bytes).
#endif

#if MC68020
# if HPUX

output_table_header(Name) :-
	output_split,
	format("\tdata\n", []),
	format("\tlalign\t4\n", []),
	output_C_global(Name).

output_table_trailer(Name) :-
	output_C_global(Name),
	format("\tspace\t0\n", []).

output_C_global(Name) :-
	format("\tglobal\t_~a\n", [Name]),
	format("_~a:\n", [Name]).

# endif
# if SUNOS

output_table_header(Name) :-
	output_split,
	format("\t.data\n", []),
	format("\t.align\t4\n", []),
	output_C_global(Name).

output_table_trailer(Name) :-
	output_C_global(Name).

output_C_global(Name) :-
	format("\t.globl\t_~a\n", [Name]),
	format("_~a:\n", [Name]).

# endif
#endif

#if SPARC

output_table_header(Name) :-
	output_split,
	format("\t.data\n", []),
	format("\t.align\t4\n", []),
	output_C_global(Name).

output_table_trailer(Name) :-
	output_C_global(Name).

output_C_global(Name) :-
	format("\t.global\t_~a\n", [Name]),
	format("_~a:\n", [Name]).

#endif

#if MIPS

output_table_header(Name) :-
	output_split,
	format("\t.data\n", []),
	format("\t.align\t2\n", []),
	output_C_global(Name).

output_table_trailer(Name) :-
	output_C_global(Name).

output_C_global(Name) :-
	format("\t.globl\t~a\n", [Name]),
	format("~a:\n", [Name]).

#endif

output_split :-
#if MIPS
	format(" # split\n\t.set\tnobopt\n", []).
#else
	write('# split'), nl.
#endif

#if PARISC

output_table_header(Name) :-
	output_split,
	format("\t.data\n", []),
	format("\t.align\t4\n", []),
	output_C_global(Name).

output_table_trailer(Name) :-
	output_C_global(Name).

output_C_global(Name) :-
	format("\t.global\t_~a\n", [Name]),
	format("_~a\n", [Name]).

#endif


% intermediate 3 (.i) output

output_intermediate(I3_items) :-
	o(Stream),
	set_output(Stream),
	output_intermediate_1(I3_items).

output_intermediate_1([]).
output_intermediate_1([procedure(Procedure)|Items]) :- !,
	format("procedure(~q).\n", Procedure),
	output_intermediate_1(Items).
output_intermediate_1([simple_procedure(Procedure)|Items]) :- !,
	format("simple_procedure(~q).\n", Procedure),
	output_intermediate_1(Items).
output_intermediate_1([label(Label)|Items]) :- !,
	format("label(~q).\n", Label),
	output_intermediate_1(Items).
output_intermediate_1([verbose(Item)|Items]) :- !,
	format("% ~q\n", Item),
	output_intermediate_1(Items).
output_intermediate_1([invalid(Place,Item)|Items]) :- !,
	format("% ERROR: invalid ~q item: ~q\n", [Place,Item]),
	output_intermediate_1(Items).
output_intermediate_1([Item|Items]) :-
	format("\t~q.\n", Item),
	output_intermediate_1(Items).
