/*
 * back_end/sources/Prolog/b_to_i1.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"
#include "back_end.h"

acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).

pred_info( b_to_i1_0,            2, [state,dcg]).
pred_info( b_to_i1,              3, [state,dcg]).
pred_info( maybe_verbose,        1, [dcg]).
pred_info( collect_pairs,        3, [dcg]).

pred_info( clear_tags,           0, [state]).
pred_info( declare_tag,          2, [state]).
pred_info( tag_available,        2, [state]).
pred_info( fetch_push_term_data, 2, [state]).
pred_info( store_push_term_data, 2, [state]).

pred_info( remove_pointer_tag,  2, [dcg]).

% High-level utilities to read BAM operands

#if MC68020
pred_info( b_aea_to_i1_prefer_address_register,      2, [state,dcg]).
pred_info( b_aea_to_i1_data_register,                2, [state,dcg]).
pred_info( b_aea_to_i1_address_register,             2, [state,dcg]).
#endif
pred_info( b_ea_to_i1_operand,                       2, [state,dcg]).
pred_info( b_ea_to_i1_register,                      2, [state,dcg]).
pred_info( b_immediate_to_i1_operand,                2, [state,dcg]).
pred_info( b_aea_to_i1_register,                     2, [state,dcg]).

% Low-level utilities to read BAM operands

pred_info( b_register_to_i1_register,                2, [state,dcg]).
#if MC68020
pred_info( b_register_to_i1_prefer_address_register, 2, [state,dcg]).
pred_info( b_register_to_i1_data_register,           2, [state,dcg]).
pred_info( b_register_to_i1_address_register,        2, [state,dcg]).
#endif

pred_info( b_indirect_to_i1_register,                2, [state,dcg]).
#if MC68020
pred_info( b_indirect_to_i1_prefer_address_register, 2, [state,dcg]).
pred_info( b_indirect_to_i1_data_register,           2, [state,dcg]).
pred_info( b_indirect_to_i1_address_register,        2, [state,dcg]).
#endif

% High-level utilities to write BAM operands

#if MC68020
pred_info( i1_data_register_to_b_aea,                2, [state,dcg]).
#endif
pred_info( i1_operand_to_b_aea,                      2, [state,dcg]).

% Low-level utilities to write BAM operands

#if MC68020
pred_info( i1_data_register_to_b_register,           2, [state,dcg]).
pred_info( i1_register_to_b_register,                2, [state,dcg]).
#endif
pred_info( i1_operand_to_b_register,                 2, [state,dcg]).
pred_info( i1_register_to_b_indirect,                2, [state,dcg]).

% Instruction translation predicates

pred_info( add,              4, [state,dcg]).
pred_info( adda,             3, [state,dcg]).
pred_info( allocate,         1, [state,dcg]).
pred_info( and,              4, [state,dcg]).
pred_info( call,             1, [state,dcg]).
pred_info( choice,           3, [state,dcg]).
pred_info( cut,              1, [state,dcg]).
#if CONST_TERMS
pred_info( data_label,       1, [state,dcg]).
#endif
pred_info( deallocate,       1, [state,dcg]).
#if DEREF_WITH_MODE
pred_info( deref,            3, [state,dcg]).
#else
pred_info( deref,            2, [state,dcg]).
#endif
pred_info( div,              4, [state,dcg]).
pred_info( entry,            2, [state,dcg]).
pred_info( equal,            5, [state,dcg]).
pred_info( f2i,              2, [state,dcg]).
pred_info( fail,             0, [state,dcg]).
#if BAM_MODS
pred_info( hash,             2, [state,dcg]).
#else
pred_info( hash,             3, [state,dcg]).
#endif
pred_info( i2f,              2, [state,dcg]).
pred_info( jump,             1, [state,dcg]).
pred_info( jump,             5, [state,dcg]).
pred_info( jump_ind,         1, [state,dcg]).
pred_info( label,            1, [state,dcg]).
pred_info( mod,              4, [state,dcg]).
pred_info( move,             2, [state,dcg]).
pred_info( mul,              4, [state,dcg]).
pred_info( not,              3, [state,dcg]).
pred_info( or,               4, [state,dcg]).
pred_info( ord,              3, [state,dcg]).
pred_info( pad,              1, [state,dcg]).
pred_info( pragma,           1, [state,dcg]).
pred_info( procedure,        1, [state,dcg]).
pred_info( push,             3, [state,dcg]).
#if SDA
pred_info( queue_sda,        2, [state,dcg]).
#endif
pred_info( return,           0, [state,dcg]).
pred_info( simple_call,      1, [state,dcg]).
pred_info( simple_procedure, 1, [state,dcg]).
pred_info( simple_return,    0, [state,dcg]).
pred_info( sll,              4, [state,dcg]).
pred_info( sra,              4, [state,dcg]).
#if SDA
pred_info( step,             0, [state,dcg]).
#endif
pred_info( sub,              4, [state,dcg]).
#if BAM_MODS
pred_info( switch,           4, [state,dcg]).
#else
pred_info( switch,           5, [state,dcg]).
pred_info( test,             4, [state,dcg]).
#endif
pred_info( trail,            1, [state,dcg]).
#if BDA
pred_info( trail_bda,        1, [state,dcg]).
#endif
pred_info( unify,            5, [state,dcg]).
pred_info( unify_atomic,     3, [state,dcg]).
pred_info( val,              3, [state,dcg]).
pred_info( val,              4, [state,dcg]).
#if CONST_TERMS
pred_info( word,             1, [state,dcg]).
#endif
pred_info( xor,              4, [state,dcg]).

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% pass 1: BAM (.b) to intermediate 1
% This is the top-level, which passes over the BAM code, generating i1 code

#if MC68020 | PARISC
b_to_i1(B_items, I1_items) :-
	b_to_i1(B_items, [], I1_items, []).
#endif

#if MIPS | SPARC | VLSI_BAM
b_to_i1(B_items, I1_items) :-
	b_to_i1(B_items, []+[0|0], I1_items, []).
#endif


b_to_i1([], _) --> !.
b_to_i1([Item|_], _) --> {var(Item)}, !,
	{fatal('variable instruction')}.
b_to_i1([(:- verbose)|Items], State) --> !,
	( {verbose, !}
	; {assert(verbose)}
	),
	b_to_i1(Items, State).
b_to_i1([(:- noverbose)|Items], State) --> !,
	{retractall(verbose)},
	b_to_i1(Items, State).
b_to_i1(Items, State) -->
	b_to_i1_0(Items, Items1, State, State1),
	b_to_i1(Items1, State1).

maybe_verbose(Item) -->>
	verbose, !,
	[verbose(Item)].
maybe_verbose(_) -->>
	true.


b_to_i1_0([Item|_], _) -->> var(Item), !,
	fatal('variable instruction').
b_to_i1_0([pragma(tag(Register, Tag))|Items], Items) -->> !,
	maybe_verbose(pragma(tag(Register, Tag))),
	declare_tag(Register, Tag).
b_to_i1_0([pragma(align(Reg,Align))|Items], Items) -->> !,
	maybe_verbose(pragma(align(Reg,Align))).
b_to_i1_0([Item|Items], Items1) -->>
	( maybe_verbose(Item),
	  b_to_i1(Item, Items, Items1), !
	; error('invalid b item', Item),
	  [invalid(b,Item)]
	),
	clear_tags.


hash_table_size(Pairs, Log2Size) :-
	length(Pairs, NumberOfPairs),
	next_power_of_two(NumberOfPairs, Log2Size0),
#ifdef LOG_2_HASH_TABLE_EXPANSION_FACTOR
	Log2Size is Log2Size0 + 2 + LOG_2_HASH_TABLE_EXPANSION_FACTOR.
#else
	Log2Size is Log2Size0 + 2.
#endif

next_power_of_two(I, J) :-
	I1 is I-1,
	next_power_of_two(I1, 0, J).

next_power_of_two(0, J, J) :- !.
next_power_of_two(I, J, K) :-
	I1 is I >> 1,
	J1 is J + 1,
	next_power_of_two(I1, J1, K).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Case on the instruction

b_to_i1(Inst, Insts, Insts) -->> {var(Inst)}, !,
	fatal('variable instruction').
#if DEREF_WITH_MODE
b_to_i1(deref(Source, Destination, Mode), Insts, Insts) -->> !,
	deref(Source, Destination, Mode).
#else
b_to_i1(deref(Source, Destination), Insts, Insts) -->> !,
	deref(Source, Destination).
#endif
b_to_i1(equal(Source1, Source2, Address), Insts, Insts1) -->> !,
	equal(Source1, Source2, Address, Insts, Insts1).
b_to_i1(unify_atomic(Source1, Source2, Address), Insts, Insts) -->> !,
	unify_atomic(Source1, Source2, Address).
b_to_i1(unify(Source1, Source2, Mode1, Mode2, Address), Insts, Insts) -->> !,
	unify(Source1, Source2, Mode1, Mode2, Address).
b_to_i1(trail(Source), Insts, Insts) -->> !,
	trail(Source).
b_to_i1(move(Source, Destination), Insts, Insts) -->> !,
	move(Source, Destination).
b_to_i1(pad(Increment), Insts, Insts) -->> !,
	pad(Increment).
b_to_i1(push(Source, Pointer, Increment), Insts, Insts) -->> !,
	push(Source, Pointer, Increment).
b_to_i1(adda(Base, Displacement, Destination), Insts, Insts) -->> !,
	adda(Base, Displacement, Destination).
b_to_i1(fail, Insts, Insts) -->> !,
	fail.
#if BAM_MODS
b_to_i1(hash(Source, Pairs), Insts, Insts) -->> !,
	hash(Source, Pairs).
b_to_i1(switch(Source, Pairs, OtherAddress), Insts, Insts) -->> !,
	switch(Source, Pairs, OtherAddress, Insts).
#else
b_to_i1(hash(Type, Source, Pairs), Insts, Insts) -->> !,
	hash(Type, Source, Pairs).
b_to_i1(switch(Tag, Source, VarAddress, TagAddress, OtherAddress),
	    Insts, Insts) -->> !,
	switch(Tag, Source, VarAddress, TagAddress, OtherAddress).
b_to_i1(test(Condition, Tag, Source, Address), Insts, Insts) -->> !,
	test(Condition, Tag, Source, Address).
#endif
b_to_i1(jump(Type, Condition, Source1, Source2, Address), Insts, Insts) -->> !,
	jump(Type, Condition, Source1, Source2, Address).
b_to_i1(choice(Specifier, Arguments, Address), Insts, Insts) -->> !,
	choice(Specifier, Arguments, Address).
b_to_i1(cut(Source), Insts, Insts) -->> !,
	cut(Source).
b_to_i1(allocate(NumberOfPermanents), Insts, Insts) -->> !,
	allocate(NumberOfPermanents).
b_to_i1(deallocate(NumberOfPermanents), Insts, Insts) -->> !,
	deallocate(NumberOfPermanents).
b_to_i1(call(Procedure), Insts, Insts) -->> !,
	call(Procedure).
b_to_i1(return, Insts, Insts) -->> !,
	return.
b_to_i1(simple_call(Procedure), Insts, Insts) -->> !,
	simple_call(Procedure).
b_to_i1(simple_return, Insts, Insts) -->> !,
	simple_return.
b_to_i1(jump(Address), Insts, Insts) -->> !,
	jump(Address).
b_to_i1(add(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	add(Type, Source1, Source2, Destination).
b_to_i1(sub(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	sub(Type, Source1, Source2, Destination).
b_to_i1(mul(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	mul(Type, Source1, Source2, Destination).
b_to_i1(div(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	div(Type, Source1, Source2, Destination).
b_to_i1(mod(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	mod(Type, Source1, Source2, Destination).
b_to_i1(sll(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	sll(Type, Source1, Source2, Destination).
b_to_i1(sra(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	sra(Type, Source1, Source2, Destination).
b_to_i1(and(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	and(Type, Source1, Source2, Destination).
b_to_i1(or(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	or(Type, Source1, Source2, Destination).
b_to_i1(xor(Type, Source1, Source2, Destination), Insts, Insts) -->> !,
	xor(Type, Source1, Source2, Destination).
b_to_i1(not(Type, Source, Destination), Insts, Insts) -->> !,
	not(Type, Source, Destination).
b_to_i1(i2f(Source, Destination), Insts, Insts) -->> !,
	i2f(Source, Destination).
b_to_i1(f2i(Source, Destination), Insts, Insts) -->> !,
	f2i(Source, Destination).
b_to_i1(procedure(Procedure), Insts, Insts) -->> !,
% Following line is for debugging temporary register allocation
%	State/state, format('At procedure ~q, state = ~q~n',[Procedure,State]),
	procedure(Procedure).
b_to_i1(entry(Procedure, ActiveRegs), Insts, Insts) -->> !,
	entry(Procedure, ActiveRegs).
b_to_i1(simple_procedure(Procedure), Insts, Insts) -->> !,
	simple_procedure(Procedure).
b_to_i1(label(Label), Insts, Insts) -->> !,
	label(Label).
#if CONST_TERMS
b_to_i1(data_label(Label), Insts, Insts) -->> !,
	data_label(Label).
#endif
b_to_i1(pragma(Pragma), Insts, Insts) -->> !,
	pragma(Pragma).
#if BDA
b_to_i1(trail_bda(Source), Insts, Insts) -->> !,
	trail_bda(Source).
#endif
#if SDA
b_to_i1(queue_sda(Source1, Source2), Insts, Insts) -->> !,
	queue_sda(Source1, Source2).
b_to_i1(step, Insts, Insts) -->> !,
	step.
#endif
b_to_i1(jump_ind(Source), Insts, Insts) -->> !,
	jump_ind(Source).
b_to_i1(ord(Specifier, Source, Destination), Insts, Insts) -->> !,
	ord(Specifier, Source, Destination).
b_to_i1(val(Tag, Source, Destination), Insts, Insts) -->> !,
	val(Tag, Source, Destination).
b_to_i1(val(Tag, Source1, Source2, Destination), Insts, Insts) -->> !,
	val(Tag, Source1, Source2, Destination).

#if CONST_TERMS
b_to_i1(word(Source1), Insts, Insts) -->> !,
	word(Source1).
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Tag utilities

#if MC68020
get_denumerable_tag(SourceRegister, Temporary) -->
	[movl(SourceRegister, Temporary),
	 andl(DENUMERABLE_TAG_MASK, Temporary)].
#endif

#if SPARC
get_denumerable_tag(SourceRegister, Temporary) -->
	[and(SourceRegister, DENUMERABLE_TAG_MASK, Temporary)].
#endif

#if MIPS
get_denumerable_tag(SourceRegister, Temporary) -->
	[and(Temporary, SourceRegister, DENUMERABLE_TAG_MASK)].
#endif

#if PARISC
get_denumerable_tag(SourceRegister, Temporary) -->
	[extru(SourceRegister, 31, BITS_PER_DENUMERABLE_TAG, Temporary)].
#endif


#if FLOAT
# if MC68020
get_float_tag(SourceRegister, Temporary) -->
	[movl(SourceRegister, Temporary),
	 andl(FLOAT_TAG_MASK, Temporary)].
# endif

# if SPARC
get_float_tag(SourceRegister, Temporary) -->
	[and(SourceRegister, FLOAT_TAG_MASK, Temporary)].
# endif

# if MIPS
get_float_tag(SourceRegister, Temporary) -->
	[and(Temporary, SourceRegister, FLOAT_TAG_MASK)].
# endif

# if PARISC
get_float_tag(SourceRegister, Temporary) -->
	[extru(SourceRegister, 31, BITS_PER_FLOAT_TAG, Temporary)].
# endif
#endif


#if MC68020
% Note: this must clear the Z flag if the pointer tag = 0
get_pointer_tag(SourceRegister, Temporary) -->
	[movl(SourceRegister, Temporary),
	 andl(POINTER_TAG_MASK, Temporary)].
#endif

#if SPARC
% Note: this must clear the Z flag if the pointer tag = 0
get_pointer_tag(SourceRegister, Temporary) -->
	[andcc(SourceRegister, POINTER_TAG_MASK, Temporary)].
#endif

#if MIPS
get_pointer_tag(SourceRegister, Temporary) -->
	[and(Temporary, SourceRegister, POINTER_TAG_MASK)].
#endif

#if PARISC
get_pointer_tag(SourceRegister, Temporary) -->
	[extru(SourceRegister, 31, BITS_PER_POINTER_TAG, Temporary)].
#endif


#if MC68020
remove_pointer_tag(SourceRegister, Temporary) -->
	[movl(SourceRegister, Temporary),
	 lsrl(BITS_PER_POINTER_TAG, Temporary),
	 lsll(BITS_PER_POINTER_TAG, Temporary)].
#endif

#if SPARC
remove_pointer_tag(SourceRegister, Temporary) -->
	[and(SourceRegister, NOT_POINTER_TAG_MASK, Temporary)].
#endif

#if MIPS
remove_pointer_tag(SourceRegister, Temporary) -->
	[srl(Temporary, SourceRegister, BITS_PER_POINTER_TAG),
	 sll(Temporary, BITS_PER_POINTER_TAG)].
#endif

#if PARISC
remove_pointer_tag(SourceRegister, Temporary) -->
	[copy(SourceRegister, Temporary),
	 dep(zero, 31, BITS_PER_POINTER_TAG, Temporary)].
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% BAM Register definitions.
% If new system registers are added, they must be defined here

b_register(r(h)) :- !.
b_register(r(b)) :- !.
b_register(r(I)) :-
	nonnegative(I), !.
b_register(p(I)) :- !,
	nonnegative(I).
b_register(r(SystemRegisterName)) :-
	b_system_register_name(SystemRegisterName).

b_system_register_name(name_hash_table       ).
b_system_register_name(atom_table	     ).
b_system_register_name(atom_count	     ).
b_system_register_name(system_heap_next      ).
b_system_register_name(firm_heap_next	     ).
b_system_register_name(ref_id_hash_table     ).
b_system_register_name(integer_key_tree      ).
b_system_register_name(stream_list	     ).
b_system_register_name(terminal_list	     ).
b_system_register_name(current_input_stream  ).
b_system_register_name(current_output_stream ).
b_system_register_name(clock		     ).
b_system_register_name(call_block_free       ).
b_system_register_name(ref_id_hash_block_free).
b_system_register_name(clause_block_free     ).
b_system_register_name(record_block_free     ).
b_system_register_name(stream_block_free     ).
b_system_register_name(state_block_free      ).
b_system_register_name(terminal_block_free   ).
b_system_register_name(top_level_b	     ).
b_system_register_name(u0		     ).
b_system_register_name(u1		     ).
b_system_register_name(u2		     ).
b_system_register_name(u3		     ).


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Operand reading/writing utilities

% Convert a BAM-level effective address into a target register specification.
% Note: This may imply loading the register with the value, if it's in memory.

b_ea_to_i1_register(B_Operand, I1_Register) -->>
	b_ea_to_i1_operand(B_Operand, I1_Operand),
	( i1_immediate(I1_Operand), !,
	    [maybe_allocate_temporary(I1_Register),
#if SPARC
	     set(I1_Operand, I1_Register)]
#endif
#if MC68020
	     movl(I1_Operand, I1_Register)]
#endif
#if MIPS
	     li(I1_Register, I1_Operand)]
#endif
	;
	    I1_Register = I1_Operand
	).


% Convert a BAM-level effective address into a target instruction operand
% specification; this may be a register specification or an immediate value.
% Note: This may imply loading a register with the value if it's in memory
% or won't fit in the target's immediate field.

#if MIPS
b_ea_to_i1_operand(tint^0, tag(tint)) -->> !.
b_ea_to_i1_operand(tatm^[], tag(tatm)) -->> !.
% This is bogus (but it works)!  Define a register, like the SPARC does!
b_ea_to_i1_operand(0, tag(tvar)) -->> !.
#endif
#if SPARC
b_ea_to_i1_operand(0, zero) -->> !.
#endif
b_ea_to_i1_operand(B_Operand, I1_Operand) -->>
	b_immediate_to_i1_operand(B_Operand, I1_Operand), !.
b_ea_to_i1_operand(B_Operand, I1_Operand) -->>
	b_aea_to_i1_register(B_Operand, I1_Operand).

b_immediate_to_i1_operand(tint^B_Immediate, tint^B_Immediate) -->>
#if SPARC
	B_Immediate < MAXIMUM_IMM_TINT, B_Immediate >= -MAXIMUM_IMM_TINT, !.
#endif
#if MC68020 | MIPS
	!.
#endif
b_immediate_to_i1_operand(tint^B_Immediate-tint, tint^B_Immediate-tint) -->>
#if SPARC
	B_Immediate < MAXIMUM_IMM_TINT, B_Immediate >= -MAXIMUM_IMM_TINT, !.
#endif
#if MC68020 | MIPS
	!.
#endif
b_immediate_to_i1_operand(tatm^[], tatm^[]) -->> !.
b_immediate_to_i1_operand(B_Immediate, B_Immediate) -->>
	integer(B_Immediate),
#if SPARC
	B_Immediate < MAXIMUM_IMMEDIATE,
	B_Immediate >= -MAXIMUM_IMMEDIATE, !.
#endif
#if MC68020 | MIPS
	!.
#endif
b_immediate_to_i1_operand(B_Immediate, I1_Register) -->>
	b_immediate_to_i1_immediate(B_Immediate, I1_Immediate), !,
#if SPARC
	[set(I1_Immediate, I1_Register),
#endif
#if MC68020
	[movl(I1_Immediate, I1_Register),
#endif
#if MIPS
	[li(I1_Register, I1_Immediate),
#endif
	 maybe_allocate_temporary(I1_Register)].

i1_immediate(Int) :- integer(Int), !.
i1_immediate(Operand) :- nonvar(Operand), Operand = tint^_, !.
i1_immediate(Operand) :- nonvar(Operand), Operand = tatm^_, !.


b_immediate_to_i1_immediate(Integer, Integer) :-
	integer(Integer), !.
#if FLOAT
b_immediate_to_i1_immediate(tflt^Float, tflt^Float) :-
	float(Float), !.
#endif
b_immediate_to_i1_immediate(tint^Integer, tint^Integer) :-
	integer(Integer), !.
b_immediate_to_i1_immediate(tint^Integer-tint, tint^Integer-tint) :-
	integer(Integer), !.
b_immediate_to_i1_immediate(Symbol, Symbol) :-
	symbol(Symbol).


b_aea_to_i1_register(B_register, I1_register) -->>
	b_register(B_register), !,
	b_register_to_i1_register(B_register, I1_register).
b_aea_to_i1_register(B_indirect, I1_register) -->>
	b_indirect_to_i1_register(B_indirect, I1_register).


#if MC68020
b_aea_to_i1_prefer_address_register(B_register, I1_register) -->>
	b_register(B_register), !,
	b_register_to_i1_prefer_address_register(B_register, I1_register).
b_aea_to_i1_prefer_address_register(B_indirect, I1_register) -->>
	b_indirect_to_i1_prefer_address_register(B_indirect, I1_register).

b_aea_to_i1_data_register(B_register, I1_register) -->>
	b_register(B_register), !,
	b_register_to_i1_data_register(B_register, I1_register).
b_aea_to_i1_data_register(B_indirect, I1_register) -->>
	b_indirect_to_i1_data_register(B_indirect, I1_register).

b_aea_to_i1_address_register(B_register, I1_register) -->>
	b_register(B_register), !,
	b_register_to_i1_address_register(B_register, I1_register).
b_aea_to_i1_address_register(B_indirect, I1_register) -->>
	b_indirect_to_i1_address_register(B_indirect, I1_register).

b_register_to_i1_register(r(h), h) -->> !.
b_register_to_i1_register(r(h), I1_register) -->> !,
	[movl(h, I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(b), b) -->> !.
b_register_to_i1_register(r(b), I1_register) -->> !,
	[movl(b, I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[movl(r(I), I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I), !,
	[movl([&(r(I))], I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(p(I), I1_register) -->> !,
	[movl([&(p(I))], I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(SystemRegisterName), I1_register) -->>
	[movl([&(SystemRegisterName)], I1_register),
	 maybe_allocate_temporary(I1_register)].

b_register_to_i1_prefer_address_register(r(h), h) -->> !.
b_register_to_i1_prefer_address_register(r(h), I1_register) -->> !,
	[movl(h, I1_register),
	 maybe_allocate_prefer_address_temporary(I1_register)].
b_register_to_i1_prefer_address_register(r(b), b) -->> !.
b_register_to_i1_prefer_address_register(r(b), I1_register) -->> !,
	[movl(b, I1_register),
	 maybe_allocate_prefer_address_temporary(I1_register)].
b_register_to_i1_prefer_address_register(r(I), I1_register) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[movl(r(I), I1_register),
	 maybe_allocate_prefer_address_temporary(I1_register)].
b_register_to_i1_prefer_address_register(r(I), I1_register) -->>
	nonnegative(I), !,
	[movl([&(r(I))], I1_register),
	 maybe_allocate_prefer_address_temporary(I1_register)].
b_register_to_i1_prefer_address_register(p(I), I1_register) -->> !,
	[movl([&(p(I))], I1_register),
	 maybe_allocate_prefer_address_temporary(I1_register)].
b_register_to_i1_prefer_address_register(r(SystemRegisterName),
					 I1_register) -->>
	[movl([&(SystemRegisterName)], I1_register),
	 maybe_allocate_prefer_address_temporary(I1_register)].

b_register_to_i1_data_register(r(h), I1_register) -->> !,
	[movl(h, I1_register),
	 maybe_allocate_data_temporary(I1_register)].
b_register_to_i1_data_register(r(b), I1_register) -->> !,
	[movl(b, I1_register),
	 maybe_allocate_data_temporary(I1_register)].
b_register_to_i1_data_register(r(I), r(I)) -->>
	nonnegative(I),
	 I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
b_register_to_i1_data_register(r(I), I1_register) -->>
	nonnegative(I),
	 I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[movl(r(I), I1_register),
	 maybe_allocate_data_temporary(I1_register)].
b_register_to_i1_data_register(r(I), I1_register) -->>
	nonnegative(I), !,
	[movl([&(r(I))], I1_register),
	 maybe_allocate_data_temporary(I1_register)].
b_register_to_i1_data_register(p(I), I1_register) -->> !,
	[movl([&(p(I))], I1_register),
	 maybe_allocate_data_temporary(I1_register)].
b_register_to_i1_data_register(r(SystemRegisterName), I1_register) -->>
	[movl([&(SystemRegisterName)], I1_register),
	 maybe_allocate_data_temporary(I1_register)].

b_register_to_i1_address_register(r(h), h) -->> !.
b_register_to_i1_address_register(r(h), I1_register) -->> !,
	[movl(h, I1_register),
	 maybe_allocate_address_temporary(I1_register)].
b_register_to_i1_address_register(r(b), b) -->> !.
b_register_to_i1_address_register(r(b), I1_register) -->> !,
	[movl(b, I1_register),
	 maybe_allocate_address_temporary(I1_register)].
b_register_to_i1_address_register(r(I), I1_register) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[movl(r(I), I1_register),
	 maybe_allocate_address_temporary(I1_register)].
b_register_to_i1_address_register(r(I), I1_register) -->>
	nonnegative(I), !,
	[movl([&(r(I))], I1_register),
	 maybe_allocate_address_temporary(I1_register)].
b_register_to_i1_address_register(p(I), I1_register) -->> !,
	[movl([&(p(I))], I1_register),
	 maybe_allocate_address_temporary(I1_register)].
b_register_to_i1_address_register(r(SystemRegisterName), I1_register) -->>
	[movl([&(SystemRegisterName)], I1_register),
	 maybe_allocate_address_temporary(I1_register)].
#endif

#if SPARC
b_register_to_i1_register(r(h), I1_register) -->> !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  ( I1_register == h, !,
	     store_push_term_data(0, 0),
	    [add(h, word(HOffset), h)]
	  ; [add(h, word(HOffset), I1_register),
	     maybe_allocate_temporary(I1_register)]
	  )
	; ( I1_register = h, !
	  ; [mov(h, I1_register)]
	  )
	).
b_register_to_i1_register(r(b), b) -->> !.
b_register_to_i1_register(r(b), I1_register) -->> !,
	[mov(b, I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[mov(r(I), I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I), !,
	[ld([&(r(I))], I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(p(I), I1_register) -->> !,
	[ld([&(p(I))], I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(SystemRegisterName), I1_register) -->>
	[ld([&(SystemRegisterName)], I1_register),
	 maybe_allocate_temporary(I1_register)].
#endif

#if MIPS
b_register_to_i1_register(r(h), I1_register) -->> !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  ( I1_register == h, !,
	    store_push_term_data(0, 0),
	    [addu(h, word(HOffset))]
	  ; [addu(I1_register, h, word(HOffset)),
	     maybe_allocate_temporary(I1_register)]
	  )
	; ( I1_register = h, !
	  ; [move(I1_register, h)]
	  )
	).
b_register_to_i1_register(r(b), b) -->> !.
b_register_to_i1_register(r(b), I1_register) -->> !,
	[move(I1_register, b),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[move(I1_register, r(I)),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I), !,
	[lw(I1_register, &(r(I))),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(p(I), I1_register) -->> !,
	[lw(I1_register, &(p(I))),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(SystemRegisterName), I1_register) -->>
	[lw(I1_register, &(SystemRegisterName)),
	 maybe_allocate_temporary(I1_register)].
#endif

#if PARISC
b_register_to_i1_register(r(h), h) -->> !.
b_register_to_i1_register(r(h), I1_register) -->> !,
	[copy(h, I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(b), b) -->> !.
b_register_to_i1_register(r(b), I1_register) -->> !,
	[copy(b, I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), r(I)) -->>
	nonnegative(I),
	 I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I),
	 I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[copy(r(I), I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I), !,
	[ldw([&(r(I))], I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(p(I), I1_register) -->> !,
	[ldw([&(p(I))], I1_register),
	 maybe_allocate_temporary(I1_register)].
b_register_to_i1_register(r(SystemRegisterName), I1_register) -->>
	[ldw([&(SystemRegisterName)], I1_register),
	 maybe_allocate_temporary(I1_register)].
#endif


#if MC68020
b_indirect_to_i1_register([B_register+Offset], I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1+(word(Offset)-Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary+(word(Offset)-0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register-Offset], I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-(word(Offset)+Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-(word(Offset)+0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register], I1_register) -->>
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-Tag], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-0], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].

b_indirect_to_i1_prefer_address_register([B_register+Offset],
					 I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1+(word(Offset)-Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary+(word(Offset)-0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_prefer_address_temporary(I1_register)].
b_indirect_to_i1_prefer_address_register([B_register-Offset],
					 I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-(word(Offset)+Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-(word(Offset)+0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_prefer_address_temporary(I1_register)].
b_indirect_to_i1_prefer_address_register([B_register], I1_register) -->>
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-Tag], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-0], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_prefer_address_temporary(I1_register)].

b_indirect_to_i1_data_register([B_register+Offset], I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1+(word(Offset)-Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary+(word(Offset)-0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_data_temporary(I1_register)].
b_indirect_to_i1_data_register([B_register-Offset], I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-(word(Offset)+Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-(word(Offset)+0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_data_temporary(I1_register)].
b_indirect_to_i1_data_register([B_register], I1_register) -->>
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-Tag], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-0], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_data_temporary(I1_register)].

b_indirect_to_i1_address_register([B_register+Offset], I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1+(word(Offset)-Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary+(word(Offset)-0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_address_temporary(I1_register)].
b_indirect_to_i1_address_register([B_register-Offset], I1_register) -->> !,
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-(word(Offset)+Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-(word(Offset)+0)], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_address_temporary(I1_register)].
b_indirect_to_i1_address_register([B_register], I1_register) -->>
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl([I1_register1-Tag], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl([Temporary-0], I1_register),
	   free_data_temporary(Temporary)]
	),
	[maybe_allocate_address_temporary(I1_register)].
#endif

#if SPARC
b_indirect_to_i1_register([B_register+Offset], I1_register) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset < MAXIMUM_OFFSET, !,
	    [ld([I1_register1+(word(Offset)-Tag)], I1_register),
	     maybe_free_temporary(I1_register1)]
	  ; [add(I1_register1, word(Offset), Temporary),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     ld([Temporary-Tag], I1_register),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset < MAXIMUM_OFFSET, !,
	    [ld([Temporary1+(word(Offset)-0)], I1_register),
	     free_temporary(Temporary1)]
	  ; [add(Temporary1, word(Offset), Temporary2),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     ld([Temporary2-0], I1_register),
	     free_temporary(Temporary2)]
	  )
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register-Offset], I1_register) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [ld([I1_register1-(word(Offset)+Tag)], I1_register),
	     maybe_free_temporary(I1_register1)]
	  ; [sub(I1_register1, word(Offset), Temporary),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     ld([Temporary-Tag], I1_register),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [ld([Temporary1-(word(Offset)+0)], I1_register),
	     free_temporary(Temporary1)]
	  ; [sub(Temporary1, word(Offset), Temporary2),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     ld([Temporary2-0], I1_register),
	     free_temporary(Temporary2)]
	  )
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register], I1_register) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [ld([I1_register1-Tag], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   ld([Temporary-0], I1_register),
	   free_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].
#endif

#if MIPS
b_indirect_to_i1_register([B_register+Offset], I1_register) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset < MAXIMUM_OFFSET, !,
	    [lw(I1_register, I1_register1+(word(Offset)-Tag)),
	     maybe_free_temporary(I1_register1)]
	  ; [addu(Temporary, I1_register1, word(Offset)),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     lw(I1_register, Temporary-Tag),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset < MAXIMUM_OFFSET, !,
	    [lw(I1_register, Temporary1+(word(Offset)-0)),
	     free_temporary(Temporary1)]
	  ; [addu(Temporary2, Temporary1, word(Offset)),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     lw(I1_register, Temporary2-0),
	     free_temporary(Temporary2)]
	  )
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register-Offset], I1_register) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [lw(I1_register, I1_register1-(word(Offset)+Tag)),
	     maybe_free_temporary(I1_register1)]
	  ; [subu(Temporary, I1_register1, word(Offset)),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     lw(I1_register, Temporary-Tag),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [lw(I1_register, Temporary1-(word(Offset)+0)),
	     free_temporary(Temporary1)]
	  ; [subu(Temporary2, Temporary1, word(Offset)),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     lw(I1_register, Temporary2-0),
	     free_temporary(Temporary2)]
	  )
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register], I1_register) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [lw(I1_register, I1_register1-Tag),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   lw(I1_register, Temporary-0),
	   free_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].
#endif

#if PARISC
b_indirect_to_i1_register([B_register+Offset], I1_register) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [ldw([I1_register1+(word(Offset)-Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   ldw([Temporary+(word(Offset)-0)], I1_register),
	   free_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register-Offset], I1_register) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [ldw([I1_register1-(word(Offset)+Tag)], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   ldw([Temporary-(word(Offset)+0)], I1_register),
	   free_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].
b_indirect_to_i1_register([B_register], I1_register) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [ldw([I1_register1-Tag], I1_register),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   ldw([Temporary-0], I1_register),
	   free_temporary(Temporary)]
	),
	[maybe_allocate_temporary(I1_register)].
#endif


i1_operand_to_b_aea(I1_operand, B_register) -->>
	b_register(B_register), !,
	i1_operand_to_b_register(I1_operand, B_register).
i1_operand_to_b_aea(I1_operand, B_indirect) -->>
	( i1_immediate(I1_operand) ->
	    [allocate_temporary(Temporary),
#if SPARC
	     mov(I1_operand, Temporary)],
#endif
#if MC68020
	    movl(I1_operand, Temporary)],
#endif
#if MIPS
	    li(Temporary, I1_operand)],
#endif
	    i1_register_to_b_indirect(Temporary, B_indirect),
	    [free_temporary(Temporary)]
	;
	    i1_register_to_b_indirect(I1_operand, B_indirect)
	).

#if MC68020
i1_data_register_to_b_aea(I1_register, B_register) -->>
	b_register(B_register), !,
	i1_data_register_to_b_register(I1_register, B_register).
i1_data_register_to_b_aea(I1_register, B_indirect) -->>
	i1_register_to_b_indirect(I1_register, B_indirect).

i1_operand_to_b_register(h, r(h)) -->> !.
i1_operand_to_b_register(I1_operand, r(h)) -->> !,
	[movl(I1_operand, h)].
i1_operand_to_b_register(b, r(b)) -->> !.
i1_operand_to_b_register(I1_operand, r(b)) -->> !,
	[movl(I1_operand, b)].
i1_operand_to_b_register(r(I), r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
i1_operand_to_b_register(I1_operand, r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[movl(I1_operand, r(I))].
i1_operand_to_b_register(I1_operand, r(I)) -->>
	nonnegative(I), !,
	[movl(I1_operand, [&(r(I))])].
i1_operand_to_b_register(I1_operand, p(I)) -->> !,
	[movl(I1_operand, [&(p(I))])].
i1_operand_to_b_register(I1_operand, r(SystemRegisterName)) -->>
	[movl(I1_operand, [&(SystemRegisterName)])].

i1_data_register_to_b_register(I1_register, r(h)) -->> !,
	[movl(I1_register, h)].
i1_data_register_to_b_register(I1_register, r(b)) -->> !,
	[movl(I1_register, b)].
i1_data_register_to_b_register(r(I), r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
i1_data_register_to_b_register(I1_register, r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[movl(I1_register, r(I))].
i1_data_register_to_b_register(I1_register, r(I)) -->>
	nonnegative(I), !,
	[movl(I1_register, [&(r(I))])].
i1_data_register_to_b_register(I1_register, p(I)) -->> !,
	[movl(I1_register, [&(p(I))])].
i1_data_register_to_b_register(I1_register, r(SystemRegisterName)) -->>
	[movl(I1_register, [&(SystemRegisterName)])].
#endif

#if SPARC
i1_operand_to_b_register(h, r(h)) -->> !,
	store_push_term_data(0, 0).
i1_operand_to_b_register(I1_operand, r(h)) -->> !,
	store_push_term_data(0, 0),
	[mov(I1_operand, h)].
i1_operand_to_b_register(b, r(b)) -->> !.
i1_operand_to_b_register(I1_operand, r(b)) -->> !,
	[mov(I1_operand, b)].
i1_operand_to_b_register(r(I), r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
i1_operand_to_b_register(I1_operand, r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[mov(I1_operand, r(I))].
i1_operand_to_b_register(I1_operand, r(I)) -->>
	nonnegative(I), !,
	( i1_immediate(I1_operand) ->
	    [allocate_temporary(Temporary),
	     mov(I1_operand, Temporary),
	     st(Temporary, [&(r(I))]),
	     free_temporary(Temporary)]
	;
	    [st(I1_operand, [&(r(I))])]
	).
i1_operand_to_b_register(I1_operand, p(I)) -->> !,
	( i1_immediate(I1_operand) ->
	    [allocate_temporary(Temporary),
	     mov(I1_operand, Temporary),
	     st(Temporary, [&(p(I))]),
	     free_temporary(Temporary)]
	;
	    [st(I1_operand, [&(p(I))])]
	).
i1_operand_to_b_register(I1_operand, r(SystemRegisterName)) -->>
	( i1_immediate(I1_operand) ->
	    [allocate_temporary(Temporary),
	     mov(I1_operand, Temporary),
	     st(Temporary, [&(SystemRegisterName)]),
	     free_temporary(Temporary)]
	;
	    [st(I1_operand, [&(SystemRegisterName)])]
	).
#endif

#if MIPS
i1_operand_to_b_register(h, r(h)) -->> !,
	store_push_term_data(0, 0).
i1_operand_to_b_register(I1_operand, r(h)) -->> !,
	store_push_term_data(0, 0),
	( i1_immediate(I1_operand) ->
	    [li(h, I1_operand)]
	;
	    [move(h, I1_operand)]
	).
i1_operand_to_b_register(b, r(b)) -->> !.
i1_operand_to_b_register(I1_operand, r(b)) -->> !,
	( i1_immediate(I1_operand) ->
	    [li(b, I1_operand)]
	;
	    [move(b, I1_operand)]
	).
i1_operand_to_b_register(r(I), r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
i1_operand_to_b_register(I1_operand, r(I)) -->>
	nonnegative(I),
	I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	( i1_immediate(I1_operand) ->
	    [li(r(h), I1_operand)]
	;
	    [move(r(I), I1_operand)]
	).
i1_operand_to_b_register(I1_operand, r(I)) -->>
	nonnegative(I), !,
	( i1_immediate(I1_operand) ->
	    [li(Temporary, I1_operand),
	     allocate_temporary(Temporary),
	     sw(Temporary, &(r(I))),
	     free_temporary(Temporary)]
	;
	    [sw(I1_operand, &(r(I)))]
	).
i1_operand_to_b_register(I1_operand, p(I)) -->> !,
	( i1_immediate(I1_operand) ->
	    [li(Temporary, I1_operand),
	     allocate_temporary(Temporary),
	     sw(Temporary, &(p(I))),
	     free_temporary(Temporary)]
	;
	    [sw(I1_operand, &(p(I)))]
	).
i1_operand_to_b_register(I1_operand, r(SystemRegisterName)) -->>
	( i1_immediate(I1_operand) ->
	    [li(Temporary, I1_operand),
	     allocate_temporary(Temporary),
	     sw(Temporary, &(SystemRegisterName)),
	     free_temporary(Temporary)]
	;
	    [sw(I1_operand, &(SystemRegisterName))]
	).
#endif

#if PARISC
This may need the same changes as above, depending on when PA-RISC allows
immediate values.
i1_operand_to_b_register(h, r(h)) -->> !.
i1_operand_to_b_register(I1_register, r(h)) -->> !,
	[copy(I1_register, h)].
i1_operand_to_b_register(b, r(b)) -->> !.
i1_operand_to_b_register(I1_register, r(b)) -->> !,
	[copy(I1_register, b)].
i1_operand_to_b_register(r(I), r(I)) -->>
	nonnegative(I),
	 I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !.
i1_operand_to_b_register(I1_register, r(I)) -->>
	nonnegative(I),
	 I =< MAXIMUM_ONBOARD_ARGUMENT_REGISTER, !,
	[copy(I1_register, r(I))].
i1_operand_to_b_register(I1_register, r(I)) -->>
	nonnegative(I), !,
	[stw(I1_register, [&(r(I))])].
i1_operand_to_b_register(I1_register, p(I)) -->> !,
	[stw(I1_register, [&(p(I))])].
i1_operand_to_b_register(I1_register, r(SystemRegisterName)) -->>
	[stw(I1_register, [&(SystemRegisterName)])].
#endif


#if MC68020
i1_register_to_b_indirect(I1_register, [B_register+Offset]) -->>
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl(I1_register, [I1_register1+(word(Offset)-Tag)]),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl(I1_register, [Temporary+(word(Offset)-0)]),
	   free_data_temporary(Temporary)]
	).
i1_register_to_b_indirect(I1_register, [B_register-Offset]) -->>
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl(I1_register, [I1_register1-(word(Offset)+Tag)]),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl(I1_register, [Temporary-(word(Offset)+0)]),
	   free_data_temporary(Temporary)]
	).
i1_register_to_b_indirect(I1_register, [B_register]) -->>
	b_register_to_i1_prefer_address_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [movl(I1_register, [I1_register1-Tag]),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_data_temporary(Temporary),
	   movl(I1_register, [Temporary-0]),
	   free_data_temporary(Temporary)]
	).
#endif

#if SPARC
i1_register_to_b_indirect(I1_register, [B_register+Offset]) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset < MAXIMUM_OFFSET, !,
	    [st(I1_register, [I1_register1+(word(Offset)-Tag)]),
	     maybe_free_temporary(I1_register1)]
	  ; [add(I1_register1, word(Offset), Temporary),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     st(I1_register, [Temporary-Tag]),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset < MAXIMUM_OFFSET, !,
	    [st(I1_register, [Temporary1+(word(Offset)-0)]),
	     free_temporary(Temporary1)]
	  ; [add(Temporary1, word(Offset), Temporary2),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     st(I1_register, [Temporary2-0]),
	     free_temporary(Temporary2)]
	  )
	).
i1_register_to_b_indirect(I1_register, [B_register-Offset]) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [st(I1_register, [I1_register1-(word(Offset)+Tag)]),
	     maybe_free_temporary(I1_register1)]
	  ; [sub(I1_register1, word(Offset), Temporary),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     st(I1_register, [Temporary-Tag]),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [st(I1_register, [Temporary1-(word(Offset)+0)]),
	     free_temporary(Temporary1)]
	  ; [sub(Temporary1, word(Offset), Temporary2),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     st(I1_register, [Temporary2-0]),
	     free_temporary(Temporary2)]
	  )
	).
i1_register_to_b_indirect(I1_register, [B_register]) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [st(I1_register, [I1_register1-Tag]),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   st(I1_register, [Temporary-0]),
	   free_temporary(Temporary)]
	).
#endif

#if MIPS
i1_register_to_b_indirect(I1_register, [B_register+Offset]) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset < MAXIMUM_OFFSET, !,
	    [sw(I1_register, I1_register1+(word(Offset)-Tag)),
	     maybe_free_temporary(I1_register1)]
	  ; [addu(Temporary, I1_register1, word(Offset)),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     sw(I1_register, Temporary-Tag),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset < MAXIMUM_OFFSET, !,
	    [sw(I1_register, Temporary1+(word(Offset)-0)),
	     free_temporary(Temporary1)]
	  ; [addu(Temporary2, Temporary1, word(Offset)),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     sw(I1_register, Temporary2-0),
	     free_temporary(Temporary2)]
	  )
	).
i1_register_to_b_indirect(I1_register, [B_register-Offset]) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [sw(I1_register, I1_register1-(word(Offset)+Tag)),
	     maybe_free_temporary(I1_register1)]
	  ; [subu(Temporary, I1_register1, word(Offset)),
	     maybe_free_temporary(I1_register1),
	     allocate_temporary(Temporary),
	     sw(I1_register, Temporary-Tag),
	     free_temporary(Temporary)]
	  )
	; remove_pointer_tag(I1_register1, Temporary1),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary1)],
	  ( Offset =< MAXIMUM_OFFSET, !,
	    [sw(I1_register, Temporary1-(word(Offset)+0)),
	     free_temporary(Temporary1)]
	  ; [subu(Temporary2, Temporary1, word(Offset)),
	     free_temporary(Temporary1),
	     allocate_temporary(Temporary2),
	     sw(I1_register, Temporary2-0),
	     free_temporary(Temporary2)]
	  )
	).
i1_register_to_b_indirect(I1_register, [B_register]) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [sw(I1_register, I1_register1-Tag),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   sw(I1_register, Temporary-0),
	   free_temporary(Temporary)]
	).
#endif

#if PARISC
i1_register_to_b_indirect(I1_register, [B_register+Offset]) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [stw(I1_register, [I1_register1+(word(Offset)-Tag)]),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   stw(I1_register, [Temporary+(word(Offset)-0)]),
	   free_temporary(Temporary)]
	).
i1_register_to_b_indirect(I1_register, [B_register-Offset]) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [stw(I1_register, [I1_register1-(word(Offset)+Tag)]),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   stw(I1_register, [Temporary-(word(Offset)+0)]),
	   free_temporary(Temporary)]
	).
i1_register_to_b_indirect(I1_register, [B_register]) -->>
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  [stw(I1_register, [I1_register1-Tag]),
	   maybe_free_temporary(I1_register1)]
	; remove_pointer_tag(I1_register1, Temporary),
	  [maybe_free_temporary(I1_register1),
	   allocate_temporary(Temporary),
	   stw(I1_register, [Temporary-0]),
	   free_temporary(Temporary)]
	).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% State update/access utilities
%
% The state information maintains the tags of registers, when known, and
% The number of words of information being pushed on the heap.

#if MC68020 | PARISC
declare_tag(Register, Tag, Tags0, Tags) :-
	insert_element(Tags0, Register-Tag, Tags).
#endif

#if MIPS | SPARC
declare_tag(Register, Tag, Tags0+PushTermData, Tags+PushTermData) :-
	insert_element(Tags0, Register-Tag, Tags).
#endif


tag_available( r(h), 0, Tags, Tags) :- !.

#if MC68020 | PARISC
tag_available(Register, Tag, Tags, Tags) :-
	search_element(Tags, Register-Tag).
#endif

#if MIPS | SPARC
tag_available(Register, Tag, Tags+PushTermData, Tags+PushTermData) :-
	search_element(Tags, Register-Tag).
#endif

#if MC68020 | PARISC
clear_tags(_, []).
#endif

#if MIPS | SPARC
clear_tags(_+PushTermData, []+PushTermData).


store_push_term_data(HOffset, Size, Tags+_, Tags+[HOffset|Size]).

fetch_push_term_data(HOffset, Size, Tags+[HOffset|Size], Tags+[HOffset|Size]).
#endif


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utility predicates


symbol(tatm^(Atom/Arity)) :-
	atom(Atom),
	positive(Arity), !.
symbol(tatm^Atom) :-
	atom(Atom).

symbol(tatm^(Atom/Arity), Arity) :-
	atom(Atom),
	positive(Arity), !.
symbol(tatm^Atom, 0) :-
	atom(Atom).


pointer_tag(tvar).
pointer_tag(tlst).
pointer_tag(tstr).

denumerable_tag(tatm).
denumerable_tag(tint).

#if FLOAT
float_tag(tflt).
#endif
