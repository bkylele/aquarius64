/*
 * back_end/sources/Prolog/conditional.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"

acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).

pred_info( get_denumerable_tag, 2, [dcg]).
#if FLOAT
pred_info( get_float_tag,       2, [dcg]).
#endif
pred_info( get_pointer_tag,     2, [dcg]).

pred_info( ord_register,        3, [dcg]).
pred_info( simple_call,         1, [state,dcg]).

#if MC68020
pred_info( b_aea_to_i1_prefer_address_register, 2, [state,dcg]).
#endif
pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_ea_to_i1_operand,        2, [state,dcg]).
pred_info( b_ea_to_i1_register,       2, [state,dcg]).
pred_info( b_immediate_to_i1_operand, 2, [state,dcg]).
pred_info( b_register_to_i1_register, 2, [state,dcg]).
pred_info( i1_operand_to_b_register,  2, [state,dcg]).

#if BAM_MODS
pred_info( hash,              2, [state,dcg]).
pred_info( switch,            4, [state,dcg]).
#else
pred_info( hash,              3, [state,dcg]).
pred_info( switch,            5, [state,dcg]).
pred_info( test,              4, [state,dcg]).
#endif
pred_info( jump,              5, [state,dcg]).
pred_info( choice,            3, [state,dcg]).
pred_info( cut,               1, [state,dcg]).
pred_info( fail,              0, [state,dcg]).

pred_info( probe_hash_table,  2, [dcg]).

#if MC68020 | PARISC
pred_info( save_arguments,    1, [dcg]).
#endif
#if SPARC | MIPS
pred_info( save_arguments,    2, [dcg]).
pred_info( save_arguments,    3, [dcg]).
#endif
pred_info( restore_arguments, 1, [dcg]).
pred_info( restore_arguments, 3, [dcg]).
#if BAM_MODS
pred_info( switch_on_tags,    3, [dcg]).
#endif


% pass 1: BAM (.b) to intermediate 1
% conditional control flow instructions


% Note: we shouldn't handle floats if FLOAT is not defined

#if MC68020
# if BAM_MODS
hash(Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_aea_to_i1_prefer_address_register(Source, SourceRegister),
	[allocate_data_temporary(dt(0)),
	 allocate_data_temporary(dt(1))],
	get_pointer_tag(SourceRegister, dt(1)),
	[cmpb(NOT_POINTER_TAG, dt(1)),
	 jeq(Label0),
	 cmpb(tstr, dt(1)),
	 jne(EndLabel),
	 movl([SourceRegister-tstr], dt(0))],
	ord_register(atom, dt(0), dt(1)),
	[jmp(ProbeLabel),
	 label(Label0),
	 movl(SourceRegister, dt(0))],
	get_denumerable_tag(dt(0), dt(1)),
	[cmpb(tint, dt(1)),
	 jne(Label1)],
	ord_register(integer, dt(0), dt(1)),
	[jmp(ProbeLabel),
	 label(Label1),
	 cmpb(tatm, dt(1)),
	 jne(Label2)],
	ord_register(atom, dt(0), dt(1)),
	[jmp(ProbeLabel),
	 label(Label2),
	 movl(dt(0), dt(1)),
	 asrl(BITS_PER_FLOAT_TAG, dt(1)),
	 label(ProbeLabel),
	 andl(Mask, dt(1)),
	 lsll(Specifier, dt(1))],
	simple_call(probe_hash_table),
	[free_data_temporary(dt(1)),
	 free_data_temporary(dt(0)),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# else
hash(denumerable, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary2),
	[allocate_data_temporary(Temporary2),
	 cmpb(tatm, Temporary2),
	 jeq(Label1)],
	ord_register(integer, SourceRegister, Temporary2),
	[jmp(Label2),
	 label(Label1)],
	ord_register(atom, SourceRegister, Temporary2),
	[label(Label2),
	 andl(Mask, Temporary2),
	 lsll(Specifier, Temporary2)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_data_temporary(Temporary2),
	 maybe_free_data_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
   	 label(EndLabel)].
#  if FLOAT
hash(float, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[movl(SourceRegister, Temporary2),
	 allocate_data_temporary(Temporary2),
	 asrl(BITS_PER_FLOAT_TAG, Temporary2),
	 andl(Mask, Temporary2),
	 lsll(Specifier, Temporary2)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_data_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
#  endif
hash(structure, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_aea_to_i1_prefer_address_register(Source, SourceRegister),
	[movl([SourceRegister-tstr], Temporary1),
	 maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary1)],
	ord_register(atom, Temporary1, Temporary3),
	[allocate_data_temporary(Temporary3),
	 andl(Mask, Temporary3),
	 lsll(Specifier, Temporary3)],
	probe_hash_table(Temporary1, Temporary3),
	[free_data_temporary(Temporary3),
	 free_data_temporary(Temporary1),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# endif
#endif

#if SPARC
# if BAM_MODS
hash(Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[allocate_temporary(t(0)),
	 allocate_temporary(t(1))],
	get_pointer_tag(SourceRegister, t(1)),
	[cmp(t(1), NOT_POINTER_TAG),
	 beq(Label0),
	 cmp(t(1), tstr),
	 bne(EndLabel),
	 nop,
	 ld([SourceRegister-tstr], t(0))],
	ord_register(atom, t(0), t(1)),
	[ba(ProbeLabel),
	 nop,
	 label(Label0),
	 mov(SourceRegister, t(0))],
	get_denumerable_tag(t(0), t(1)),
	[cmp(t(1), tint),
	 bne(Label1),
	 nop],
	ord_register(integer, t(0), t(1)),
	[ba(ProbeLabel),
	 nop,
	 label(Label1),
	 cmp(t(1), tatm),
	 bne(Label2),
	 nop],
	ord_register(atom, t(0), t(1)),
	[ba(ProbeLabel),
	 nop,
	 label(Label2),
	 srl(t(0), BITS_PER_FLOAT_TAG, t(1)),
	 label(ProbeLabel),
	 and(t(1), Mask, t(1)),
	 sll(t(1), Specifier, t(1))],
	simple_call(probe_hash_table),
	[free_temporary(t(1)),
	 free_temporary(t(0)),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# else
hash(denumerable, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary2),
	[allocate_temporary(Temporary2),
	 cmp(Temporary2, tatm),
	 beq(Label1),nop],
	ord_register(integer, SourceRegister, Temporary2),
	[ba(Label2),nop,
	 label(Label1)],
	ord_register(atom, SourceRegister, Temporary2),
	[label(Label2),
	 and(Temporary2, Mask, Temporary2),
	 sll(Temporary2, Specifier, Temporary2)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
#  if FLOAT
hash(float, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[srl(SourceRegister, BITS_PER_FLOAT_TAG, Temporary2),
	 allocate_temporary(Temporary2),
	 and(Temporary2, Mask, Temporary2),
	 sll(Temporary2, Specifier, Temporary2)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
#  endif
hash(structure, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[ld([SourceRegister-tstr], Temporary1),
	 maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1)],
	ord_register(atom, Temporary1, Temporary3),
	[allocate_temporary(Temporary3),
	 and(Temporary3, Mask, Temporary3),
	 sll(Temporary3, Specifier, Temporary3)],
	probe_hash_table(Temporary1, Temporary3),
	[free_temporary(Temporary3),
	 free_temporary(Temporary1),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# endif
#endif

#if MIPS
# if BAM_MODS
hash(Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[allocate_temporary(t(0)),
	 allocate_temporary(t(1))],
	get_pointer_tag(SourceRegister, t(1)),
	AtomShift is BITS_PER_SYMBOL_ARITY + BITS_PER_DENUMERABLE_TAG,
	[noreorder,
	 bnel(t(1), tag(tstr), Label0),
	 move(t(0), SourceRegister),
	 j(ProbeLabel),
	 srl(t(1), t(0), AtomShift),
	 label(Label0),
	 beq(t(1), tag(tlst), EndLabel)],
	get_denumerable_tag(SourceRegister, t(1)),
	[beql(t(1), tag(tint), ProbeLabel),
	 srl(t(1), t(0), BITS_PER_DENUMERABLE_TAG),
	 beql(t(1), tag(tatm), ProbeLabel),
	 srl(t(1), t(0), AtomShift),
	 reorder,
	 srl(t(1), t(0), BITS_PER_FLOAT_TAG),
	 label(ProbeLabel),
	 and(t(1), Mask),
	 sll(t(1), Specifier)],
	simple_call(probe_hash_table),
	[free_temporary(t(1)),
	 free_temporary(t(0)),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# else
hash(denumerable, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary2),
	[allocate_temporary(Temporary2),
	 beq(Temporary2, tag(tatm), Label1),
	 noreorder,
	 j(Label2)],
	ord_register(integer, SourceRegister, Temporary2),
	[reorder,
	 label(Label1)],
	ord_register(atom, SourceRegister, Temporary2),
	[label(Label2),
	 and(Temporary2, Mask),
	 sll(Temporary2, Specifier)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
#  if FLOAT
hash(float, Source, Pairs) -->>
	hash_table_size(NumberOfPairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[sra(Temporary2, SourceRegister, BITS_PER_FLOAT_TAG),
	 allocate_temporary(Temporary2),
	 and(Temporary2, Mask),
	 sll(Temporary2, Specifier)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
#  endif
hash(structure, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[lw(Temporary1, SourceRegister-tstr),
	 maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1)],
	ord_register(atom, Temporary1, Temporary3),
	[allocate_temporary(Temporary3),
	 and(Temporary3, Mask),
	 sll(Temporary3, Specifier)],
	probe_hash_table(Temporary1, Temporary3),
	[free_temporary(Temporary3),
	 free_temporary(Temporary1),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# endif
#endif

#if PARISC
# if BAM_MODS
# else
hash(denumerable, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Log2Size2 is Log2Size - 2,
	Specifier is 30-LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary2),
	[allocate_temporary(Temporary2),
	 'comib,='(tatm, Temporary2, Label1),
	 nop],
	ord_register(integer, SourceRegister, Temporary2),
	[b(Label2),nop,
	 label(Label1)],
	ord_register(atom, SourceRegister, Temporary2),
	[label(Label2),
	 zdep(Temporary2, Specifier, Log2Size2, Temporary2)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
#  if FLOAT
hash(float, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Log2Size2 is Log2Size - 2,
	Specifier is 30-LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	Position is 31 - BITS_PER_FLOAT_TAG,
	[extru(SourceRegister, Position, Log2Size2, Temporary2),
	 allocate_temporary(Temporary2),
	 zdep(Temporary2, Specifier, Log2Size2, Temporary2)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs,
	 label(EndLabel)].
#  endif
hash(structure, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Log2Size2 is Log2Size - 2,
	Specifier is 30-LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[ldw([SourceRegister-tstr], Temporary1),
	 maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1)],
	ord_register(atom, Temporary1, Temporary3),
	[allocate_temporary(Temporary3),
	 zdep(Temporary3, Specifier, Log2Size2, Temporary3)],
	probe_hash_table(Temporary1, Temporary3),
	[free_temporary(Temporary3),
	 free_temporary(Temporary1),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# endif
#endif

#if VLSI_BAM
# if BAM_MODS
hash(Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[allocate_temporary(t(0)),
	 allocate_temporary(t(1)),
	 btgeq(tatm, SourceRegister, AtomLabel),
	 cmp(int, SourceRegister, SourceRegister),
	 bt(IntLabel),
	 btgne(tstr, SourceRegister, EndLabel),
	 ld(SourceRegister, t(0)),
	 jmp(ProbeLabel),
	 label(IntLabel),
	 mov(SourceRegister, t(0)),
	 jmp(ProbeLabel),
	 label(AtomLabel),
	 mov(SourceRegister, t(0)),
	 label(ProbeLabel),
	 andi(t(0), Mask, t(1)),
	 slli(t(1), Specifier, t(1))],
	simple_call(probe_hash_table),
	[free_temporary(t(1)),
	 free_temporary(t(0)),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# else
hash(denumerable, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[andi(SourceRegister, Mask, Temporary2),
	 allocate_temporary(Temporary2),
	 slli(Temporary2, Specifier, Temporary2)],
	probe_hash_table(SourceRegister, Temporary2),
	[free_temporary(Temporary2),
	 maybe_free_temporary(SourceRegister),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
hash(structure, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+LOG_2_BYTES_PER_WORD,
	b_ea_to_i1_register(Source, SourceRegister),
	[ld(SourceRegister, Temporary1),
	 maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1),
	 andi(Temporary1, Mask, Temporary3),
	 allocate_temporary(Temporary3),
	 slli(Temporary3, Specifier, Temporary3)],
	probe_hash_table(Temporary1, Temporary3),
	[free_temporary(Temporary3),
	 free_temporary(Temporary1),
	 word(EndLabel)],
	Size is 1 << Log2Size,
	[hash_table(word(Size), Pairs),
	 label(EndLabel)].
# endif
#endif

#if !BAM_MODS
# if MC68020
probe_hash_table(dt(0), dt(1)) --> !,
	[lea(Label, tcp),
	 jmp(probe_hash_table),
	 label(Label)].
probe_hash_table(dt(0), BucketRegister) --> !,
	[movl(BucketRegister, dt(1)),
	 allocate_data_temporary(dt(1)),
	 lea(Label, tcp),
	 jmp(probe_hash_table),
	 free_data_temporary(dt(1)),
	 label(Label)].
probe_hash_table(KeyRegister, dt(1)) --> !,
	[movl(KeyRegister, dt(0)),
	 allocate_data_temporary(dt(0)),
	 lea(Label, tcp),
	 jmp(probe_hash_table),
	 free_data_temporary(dt(0)),
	 label(Label)].
probe_hash_table(KeyRegister, BucketRegister) -->
	[movl(KeyRegister, dt(0)),
	 allocate_data_temporary(dt(0)),
	 movl(BucketRegister, dt(1)),
	 allocate_data_temporary(dt(1)),
	 lea(Label, tcp),
	 jmp(probe_hash_table),
	 free_data_temporary(dt(1)),
	 free_data_temporary(dt(0)),
	 label(Label)].
# endif

# if SPARC
probe_hash_table(t(0), t(1)) --> !,
	[sethi(hi(probe_hash_table), tcp),
	 jmpl(tcp+lo(probe_hash_table), tcp),
	 nop].
probe_hash_table(t(0), BucketRegister) --> !,
	[sethi(hi(probe_hash_table), tcp),
	 jmpl(tcp+lo(probe_hash_table), tcp),
	 mov(BucketRegister, t(1)),
	 allocate_temporary(t(1)),
	 free_temporary(t(1))].
probe_hash_table(KeyRegister, t(1)) --> !,
	[sethi(hi(probe_hash_table), tcp),
	 jmpl(tcp+lo(probe_hash_table), tcp),
	 mov(KeyRegister, t(0)),
	 allocate_temporary(t(0)),
	 free_temporary(t(0))].
probe_hash_table(KeyRegister, BucketRegister) -->
	[mov(KeyRegister, t(0)),
	 allocate_temporary(t(0)),
	 sethi(hi(probe_hash_table), tcp),
	 jmpl(tcp+lo(probe_hash_table), tcp),
	 mov(BucketRegister, t(1)),
	 allocate_temporary(t(1)),
	 free_temporary(t(1)),
	 free_temporary(t(0))].
# endif

# if MIPS
probe_hash_table(t(0), t(1)) --> !,
	[la(tcp, Label),
	 j(probe_hash_table),
	 label(Label)].
probe_hash_table(t(0), BucketRegister) --> !,
	[move(t(1), BucketRegister),
	 allocate_temporary(t(1)),
	 la(tcp, Label),
	 j(probe_hash_table),
	 free_temporary(t(1)),
	 label(Label)].
probe_hash_table(KeyRegister, t(1)) --> !,
	[move(t(0), KeyRegister),
	 allocate_temporary(t(0)),
	 la(tcp, Label),
	 j(probe_hash_table),
	 free_temporary(t(0)),
	 label(Label)].
probe_hash_table(KeyRegister, BucketRegister) -->
	[move(t(0), KeyRegister),
	 allocate_temporary(t(0)),
	 move(t(1), BucketRegister),
	 allocate_temporary(t(1)),
	 la(tcp, Label),
	 j(probe_hash_table),
	 free_temporary(t(1)),
	 free_temporary(t(0)),
	 label(Label)].
# endif

# if PARISC
probe_hash_table(t(0), t(1)) --> !,
	[bl(probe_hash_table, tcp),
	 nop].
probe_hash_table(t(0), BucketRegister) --> !,
	[bl(probe_hash_table, tcp),
	 copy(BucketRegister, t(1)),
	 allocate_temporary(t(1)),
	 free_temporary(t(1))].
probe_hash_table(KeyRegister, t(1)) --> !,
	[bl(probe_hash_table, tcp),
	 copy(KeyRegister, t(0)),
	 allocate_temporary(t(0)),
	 free_temporary(t(0))].
probe_hash_table(KeyRegister, BucketRegister) -->
	[copy(KeyRegister, t(0)),
	 allocate_temporary(t(0)),
	 bl(probe_hash_table, tcp),
	 copy(BucketRegister, t(1)),
	 allocate_temporary(t(1)),
	 free_temporary(t(1)),
	 free_temporary(t(0))].
# endif

# if VLSI_BAM
probe_hash_table(t(0), t(1)) --> !,
	[rd(pc, tcp),
	 jmp(probe_hash_table)].
probe_hash_table(t(0), BucketRegister) --> !,
	[mov(BucketRegister, t(1)),
	 allocate_temporary(t(1)),
	 rd(pc, tcp),
	 jmp(probe_hash_table),
	 free_temporary(t(1))].
probe_hash_table(KeyRegister, t(1)) --> !,
	[mov(KeyRegister, t(0)),
	 allocate_temporary(t(0)),
	 rd(pc, tcp),
	 jmp(probe_hash_table),
	 free_temporary(t(0))].
probe_hash_table(KeyRegister, BucketRegister) -->
	[mov(KeyRegister, t(0)),
	 allocate_temporary(t(0)),
	 mov(BucketRegister, t(1)),
	 allocate_temporary(t(1)),
	 rd(pc, tcp),
	 jmp(probe_hash_table),
	 free_temporary(t(1)),
	 free_temporary(t(0))].
# endif
#endif


#if MC68020
# if BAM_MODS
switch(Source, TagList, OtherAddress, Insts) -->>
	optimize_switch(Insts, TagList, TagList1, OtherAddress, Last, Branch),
	b_ea_to_i1_register(Source, SourceRegister),
	switch_on_tags(TagList1, Last, SourceRegister),
	( nonvar(Branch), !,
	  [jmp(OtherAddress),
	   nop]
	; true
	),
	[maybe_free_temporary(SourceRegister)].

switch_on_tags([], _, _) -->>
	[].
switch_on_tags([Tag-_Address], Last, SourceRegister) -->> nonvar(Last), !,
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 cmpb(Tag, Temporary),
	 free_temporary(Temporary),
	 jne(Last)].
switch_on_tags([Tag-Address|TagList], Last, SourceRegister) -->>
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 cmpb(Tag, Temporary),
	 free_temporary(Temporary),
	 jeq(Address)],
	switch_on_tags(TagList, Last, SourceRegister).
# else
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary1),
	[allocate_data_temporary(Temporary1),
	 cmpb(Tag, Temporary1),
	 free_data_temporary(Temporary1),
	 jeq(TagAddress)],
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary2),
#  if TVAR != 0
	 cmpb(tvar, Temporary2),
#  endif
	 free_data_temporary(Temporary2),
	 jeq(VarAddress),
	 jmp(OtherAddress)].
#  if FLOAT
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary1),
	[allocate_data_temporary(Temporary1),
	 cmpb(Tag, Temporary1),
	 free_data_temporary(Temporary1),
	 jeq(TagAddress)],
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary2),
#   if TVAR != 0
	 cmpb(tvar, Temporary2),
#   endif
	 free_data_temporary(Temporary2),
	 jeq(VarAddress),
	 jmp(OtherAddress)].
#  endif
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary),
	 cmpb(Tag, Temporary),
	 jeq(TagAddress),
	 cmpb(tvar, Temporary),
	 free_data_temporary(Temporary),
	 jeq(VarAddress),
	 jmp(OtherAddress)].
# endif
#endif

#if SPARC
# if BAM_MODS
switch(Source, TagList, OtherAddress, Insts) -->>
	optimize_switch(Insts, TagList, TagList1, OtherAddress, Last, Branch),
	b_ea_to_i1_register(Source, SourceRegister),
	switch_on_tags(TagList1, Last, SourceRegister),
	( nonvar(Branch), !,
	  [ba(OtherAddress),
	   nop]
	; true
	),
	[maybe_free_temporary(SourceRegister)].

switch_on_tags([], _, _) -->>
	[nop].
switch_on_tags([Tag-_Address], Last, SourceRegister) -->> nonvar(Last), !,
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 cmp(Temporary, Tag),
	 free_temporary(Temporary),
	 bne(Last),
	 nop].
switch_on_tags([Tag-Address|TagList], Last, SourceRegister) -->>
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 cmp(Temporary, Tag),
	 free_temporary(Temporary),
	 beq(Address)],
	switch_on_tags(TagList, Last, SourceRegister).
# else
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary1),
	[allocate_temporary(Temporary1),
	 cmp(Temporary1, Tag),
	 free_temporary(Temporary1),
	 beq(TagAddress),
	 nop],
#  if TVAR != 0
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary2),
	 cmp(Temporary2, tvar),
	 free_temporary(Temporary2)],
#  else
	get_pointer_tag(SourceRegister, zero),
#  endif
	[beq(VarAddress),
	 nop,
	 ba(OtherAddress),nop].
#  if FLOAT
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary1),
	[allocate_temporary(Temporary1),
	 cmp(Temporary1, Tag),
	 free_temporary(Temporary1),
	 beq(TagAddress),
	 nop],
#   if TVAR != 0
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary2),
	 cmp(Temporary2, tvar),
	 free_temporary(Temporary2),
#   else
	get_pointer_tag(SourceRegister, zero),
#   endif
	[beq(VarAddress),
	 nop,
	 ba(OtherAddress),nop].
#  endif
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary1),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1),
	 % If we test for 'var' first, we can eliminate the compare
	 cmp(Temporary1, Tag),
	 beq(TagAddress),
	 cmp(Temporary1, tvar),
	 free_temporary(Temporary1),
	 beq(VarAddress),
	 nop,
	 ba(OtherAddress),nop].
# endif
#endif

#if MIPS
# if BAM_MODS
switch(Source, TagList, OtherAddress, Insts) -->>
	optimize_switch(Insts, TagList, TagList1, OtherAddress, Last, Branch),
	b_ea_to_i1_register(Source, SourceRegister),
	switch_on_tags(TagList1, Last, SourceRegister),
	( nonvar(Branch), !,
	  [j(OtherAddress),
	   nop]
	; true
	),
	[maybe_free_temporary(SourceRegister)].

switch_on_tags([], _, _) -->>
	[].
switch_on_tags([Tag-Address], Last, SourceRegister) -->> nonvar(Last), !,
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(Tag), Address),
	 free_temporary(Temporary)].
switch_on_tags([Tag-Address|TagList], Last, SourceRegister) -->>
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 beq(Temporary, tag(Tag), Address),
	 free_temporary(Temporary)],
	switch_on_tags(TagList, Last, SourceRegister).
# else
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary1),
	[allocate_temporary(Temporary1),
	 noreorder,
	 beq(Temporary1, tag(Tag), TagAddress),
	 free_temporary(Temporary1)],
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary2),
	 reorder,
	 beq(Temporary2, tag(tvar), VarAddress),
	 free_temporary(Temporary2),
	 j(OtherAddress)].
#  if FLOAT
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary1),
	[allocate_temporary(Temporary1),
	 noreorder,
	 beq(Temporary1, tag(Tag), TagAddress),
	 free_temporary(Temporary1)],
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary2),
	 reorder,
	 beq(Temporary2, tag(tvar), VarAddress),
	 free_temporary(Temporary2),
	 j(OtherAddress)].
#  endif
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary),
	 beq(Temporary, tag(Tag), TagAddress),
	 beq(Temporary, tag(tvar), VarAddress),
	 free_temporary(Temporary),
	 j(OtherAddress)].
# endif
#endif

#if PARISC
# if BAM_MODS
switch(Source, TagList, OtherAddress, Insts) -->>
	optimize_switch(Insts, TagList, TagList1, OtherAddress, Last, Branch),
	b_ea_to_i1_register(Source, SourceRegister),
	switch_on_tags(TagList1, SourceRegister),
	( nonvar(Branch), !,
	  [b(OtherAddress),
	   nop]
	; true
	),
	[maybe_free_temporary(SourceRegister)].

switch_on_tags([], _, _) -->>
	[nop].
switch_on_tags([Tag-Address], Last, SourceRegister) -->> nonvar(Last), !,
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 'comib,<>'(Tag, Temporary, Address),
	 free_temporary(Temporary)].
switch_on_tags([Tag-Address|TagList], Last, SourceRegister) -->>
	( denumerable_tag(Tag),
	  get_denumerable_tag(SourceRegister, Temporary)
#  if FLOAT
	; float_tag(Tag),
	  get_float_tag(SourceRegister, Temporary)
#  endif
	; get_pointer_tag(SourceRegister, Temporary)
	), !,
	[allocate_temporary(Temporary),
	 'comib,='(Tag, Temporary, Address),
	 free_temporary(Temporary)],
	switch_on_tags(TagList, Last, SourceRegister).
# else
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary1),
	[allocate_temporary(Temporary1),
	 'comib,='(Tag, Temporary1, TagAddress),
	 free_temporary(Temporary1)],
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary2),
	 'comib,='(tvar, Temporary2, VarAddress),
	 free_temporary(Temporary2),
	 nop,
	 b(OtherAddress),
	 nop].
#  if FLOAT
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary1),
	[allocate_temporary(Temporary1),
	 'comib,='(Tag, Temporary1, TagAddress),
	 free_temporary(Temporary1)],
	get_pointer_tag(SourceRegister, Temporary2),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary2),
	 'comib,='(tvar, Temporary2, VarAddress),
	 free_temporary(Temporary2),
	 nop,
	 b(OtherAddress),
	 nop].
#  endif
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary),
	 'comib,='(Tag, Temporary, TagAddress),
	 nop,
	 'comib,='(tvar, Temporary, VarAddress),
	 free_temporary(Temporary),
	 nop,
	 b(OtherAddress),
	 nop].
# endif
#endif

#if VLSI_BAM
# if BAM_MODS
switch(Source, TagList, OtherAddress, Insts) -->>
	optimize_switch(Insts, TagList, TagList1, OtherAddress, Last, Branch),
	b_ea_to_i1_register(Source, SourceRegister),
	switch_on_tags(TagList1, Last, SourceRegister),
	( nonvar(Branch), !,
	  [jmp(OtherAddress)]
	; true
	),
	[maybe_free_temporary(SourceRegister)].

switch_on_tags([], _, _) -->>
	[].
switch_on_tags([Tag-_Address], Last, SourceRegister) -->> nonvar(Last), !,
	[btgne(Tag, SourceRegister, Last)].
switch_on_tags([Tag-Address|TagList], Last, SourceRegister) -->>
	[btgeq(Tag, SourceRegister, Address)],
	switch_on_tags(TagList, Last, SourceRegister).
# else
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[swt(SourceRegister, Tag=TagAddress, tvar=VarAddress),
	 jmp(OtherAddress)].
# endif
#endif

#if BAM_MODS
optimize_switch([label(Next)|_], TL, TL, Next, _, DontBranch) :- !.
optimize_switch([label(Next)|_], TL1, TL2, OL, OL, DontBranch) :-
	find_label_in_switch(TL1, Next, TL2), !.
optimize_switch(_, TL, TL, _, _, branch).

find_label_in_switch([T-Next|TL1], Next, TL3) :-
	( find_label_in_switch(TL1, Next, TL2), !,
	  TL3 = [T-Next|TL2]
	; append( TL1, [T-Next], TL3 )
	), !.
find_label_in_switch([T-L|TL1], Next, [T-L|TL2]) :-
	find_label_in_switch(TL1, Next, TL2).
#endif


#if !BAM_MODS
# if MC68020
test(Condition, Tag, Source, Address) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary),
	 cmpb(Tag, Temporary),
	 free_data_temporary(Temporary)],
	( Condition == eq, !,
	  [jeq(Address)]
	; % Condition == ne,
	  [jne(Address)]
	).
#  if FLOAT
test(Condition, Tag, Source, Address) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary),
	 cmpb(Tag, Temporary),
	 free_data_temporary(Temporary)],
	( Condition == eq, !,
	  [jeq(Address)]
	; % Condition == ne,
	  [jne(Address)]
	).
#  endif
#  if TVAR == 0
test(Condition, tvar, Source, Address) -->> !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary),
	 free_data_temporary(Temporary)],
	( Condition == eq, !,
	  [jeq(Address)]
	; % Condition == ne,
	  [jne(Address)]
	).
#  endif
test(Condition, Tag, Source, Address) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_data_temporary(Temporary),
	 cmpb(Tag, Temporary),
	 free_data_temporary(Temporary)],
	( Condition == eq, !,
	  [jeq(Address)]
	; % Condition == ne,
	  [jne(Address)]
	).
# endif

# if SPARC
test(Condition, Tag, Source, Address) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary),
	 cmp(Temporary, Tag),
	 free_temporary(Temporary)],
	( Condition == eq, !,
	  [beq(Address)]
	; % Condition == ne,
	  [bne(Address)]
	),
	[nop].
#  if FLOAT
test(Condition, Tag, Source, Address) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary),
	 cmp(Temporary, Tag),
	 free_temporary(Temporary)],
	( Condition == eq, !,
	  [beq(Address)]
	; % Condition == ne,
	  [bne(Address)]
	),
	[nop].
#  endif
#  if TVAR == 0
test(Condition, tvar, Source, Address) -->> !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, zero),
	[maybe_free_temporary(SourceRegister)],
	( Condition == eq, !,
	  [beq(Address)]
	; % Condition == ne,
	  [bne(Address)]
	),
	[nop].
#  endif
test(Condition, Tag, Source, Address) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary),
	 cmp(Temporary, Tag),
	 free_temporary(Temporary)],
	( Condition == eq, !,
	  [beq(Address)]
	; % Condition == ne,
	  [bne(Address)]
	),
	[nop].
# endif

# if MIPS
test(Condition, Tag, Source, Address) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary)],
	( Condition == eq, !,
	  [beq(Temporary, tag(Tag), Address)]
	; % Condition == ne,
	  [bne(Temporary, tag(Tag), Address)]
	),
	[free_temporary(Temporary)].
#  if FLOAT
test(Condition, Tag, Source, Address) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary)],
	( Condition == eq, !,
	  [beq(Temporary, tag(Tag), Address)]
	; % Condition == ne,
	  [bne(Temporary, tag(Tag), Address)]
	),
	[free_temporary(Temporary)].
#  endif
test(Condition, Tag, Source, Address) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary)],
	( Condition == eq, !,
	  [beq(Temporary, tag(Tag), Address)]
	; % Condition == ne,
	  [bne(Temporary, tag(Tag), Address)]
	),
	[free_temporary(Temporary)].
# endif

# if PARISC
test(Condition, Tag, Source, Address) -->>
	denumerable_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_denumerable_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary)],
	( Condition == eq, !,
	  ['comib,='(Tag, Temporary, Address)]
	; % Condition == ne,
	  ['comib,<>'(Tag, Temporary, Address)]
	),
	[free_temporary(Temporary),
	 nop].
#  if FLOAT
test(Condition, Tag, Source, Address) -->>
	float_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	get_float_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary)],
	( Condition == eq, !,
	  ['comib,='(Tag, Temporary, Address)]
	; % Condition == ne,
	  ['comib,<>'(Tag, Temporary, Address)]
	),
	[free_temporary(Temporary),
	 nop].
#  endif
test(Condition, Tag, Source, Address) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary)],
	( Condition == eq, !,
	  ['comib,='(Tag, Temporary, Address)]
	; % Condition == ne,
	  ['comib,<>'(Tag, Temporary, Address)]
	),
	[free_temporary(Temporary),
	 nop].
# endif

# if VLSI_BAM
test(Condition, tint, Source, Address) -->> !,
	b_aea_to_i1_register(Source, SourceRegister),
	( Condition == eq, !,
	  [cmp(int, SourceRegister, SourceRegister)]
	; % Condition == ne,
	  [cmp(nint, SourceRegister, SourceRegister)]
	),
	[maybe_free_temporary(SourceRegister),
	 bt(Address)].
test(Condition, Tag, Source, Address) -->> !,
	b_aea_to_i1_register(Source, SourceRegister),
	( Condition == eq, !,
	  [btgeq(Tag, SourceRegister, Address)]
	; % Condition == ne,
	  [btgne(Tag, SourceRegister, Address)]
	),
	[maybe_free_temporary(SourceRegister)].
# endif
#endif


#if MC68020
jump(Type, Condition, Source1, Source2, Address) -->>
	equality_condition(Condition), !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[movl(Source2Operand, Source2Register),
		 allocate_temporary(Source2Register),
		 cmpl(Source1Operand, Source2Register),
		 free_temporary(Source2Register)]
	    ;
		[cmpl(Source1Operand,Source2Operand)]
	    )
	;
	    [cmpl(Source2Operand,Source1Operand)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)],
	( Condition == eq, [jeq(Address)]
	; Condition == ne, [jne(Address)]
	), !.
# if FLOAT
jump(tf, Condition, Source1, Source2, Address) -->>
	Source1 = tflt^Float1, !,
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 subl(tflt, Temporary),
	 fmoves(Temporary, f(0)),
	 free_data_temporary(Temporary),
	 fcmps(Float1, f(0))],
	( Condition == lts, !,
	  [fjgt(Address)]
	; Condition == ges, !,
	  [fjle(Address)]
	; Condition == gts, !,
	  [fjlt(Address)]
	; Condition == les, !,
	  [fjge(Address)]
	).
jump(tf, Condition, Source1, Source2, Address) -->>
	Source2 = tflt^Float2, !,
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_data_temporary(Temporary),
	 subl(tflt, Temporary),
	 fmoves(Temporary, f(0)),
	 free_data_temporary(Temporary),
	 fcmps(Float2, f(0))],
	( Condition == lts, !,
	  [fjlt(Address)]
	; Condition == ges, !,
	  [fjge(Address)]
	; Condition == gts, !,
	  [fjgt(Address)]
	; Condition == les, !,
	  [fjle(Address)]
	).
jump(tf, Condition, Source1, Source2, Address) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_data_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_data_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary2),
	 subl(tflt, Temporary2),
	 fcmps(Temporary2, f(0)),
	 free_data_temporary(Temporary2)],
	( Condition == lts, !,
	  [fjlt(Address)]
	; Condition == ges, !,
	  [fjge(Address)]
	; Condition == gts, !,
	  [fjgt(Address)]
	; Condition == les, !,
	  [fjle(Address)]
	).
# endif
jump(Type, Condition, Source1, Source2, Address) -->> !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[movl(Source1Operand, Source1Register),
		 allocate_temporary(Source1Register),
		 cmpl(Source2Operand, Source1Register),
		 free_temporary(Source1Register)],
		CmpCondition = Condition
	    ; % \+ i1_immediate(Source2Operand) ->
		[cmpl(Source1Operand,Source2Operand)],
		flip_condition(Condition, CmpCondition)
	    )
	; % \+ i1_immediate(Source1Operand) ->
	    [cmpl(Source2Operand,Source1Operand)],
	    CmpCondition = Condition
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)],
	( CmpCondition == eq , [jeq(Address)]
	; CmpCondition == ne , [jne(Address)]
	; CmpCondition == lts, [jlt(Address)]
	; CmpCondition == ges, [jge(Address)]
	; CmpCondition == gts, [jgt(Address)]
	; CmpCondition == les, [jle(Address)]
	; CmpCondition == ltu, [jmi(Address)]
	; CmpCondition == geu, [jpl(Address)]
	; CmpCondition == gtu, [jhi(Address)]
	; CmpCondition == leu, [jls(Address)]
	), !.
#endif

#if SPARC
jump(tf, Condition, Source1, Source2, Address) -->>
	equality_condition(Condition), !,
	b_ea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_register(Source2, Source2Register),
	[cmp(Source1Register, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register)],
	( Condition == eq, [beq(Address)]
	; Condition == ne, [bne(Address)]
	),
	[nop].
jump(tf, Condition, Source1, Source2, Address) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	[sub(Source1Register, tflt, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 st(Temporary1, [h]),
	 free_temporary(Temporary1),
	 ld([h], f(0))],
	b_ea_to_i1_register(Source2, Source2Register),
	[sub(Source2Register, tflt, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 st(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 ld([h+word(1)], f(1)),
	 fcmps(f(0), f(1)),
	 nop],
	( Condition == lts, [ fbl(Address)]
	; Condition == ges, [fbge(Address)]
	; Condition == gts, [ fbg(Address)]
	; Condition == les, [fble(Address)]
	), !,
	[nop].
jump(Type, Condition, Source1, Source2, Address) -->> !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[set(Source1Operand, Source1Register),
		 allocate_temporary(Source1Register),
		 cmp(Source1Register, Source2Operand),
		 free_temporary(Source1Register)],
		CmpCondition = Condition
	    ;
		[cmp(Source2Operand,Source1Operand)],
		flip_condition(Condition, CmpCondition)
	    )
	;
	    [cmp(Source1Operand,Source2Operand)],
	    CmpCondition = Condition
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)],
	( CmpCondition == eq , [ beq(Address)]
	; CmpCondition == ne , [ bne(Address)]
	; CmpCondition == lts, [  bl(Address)]
	; CmpCondition == ges, [ bge(Address)]
	; CmpCondition == gts, [  bg(Address)]
	; CmpCondition == les, [ ble(Address)]
	; CmpCondition == ltu, [ blu(Address)]
	; CmpCondition == geu, [bgeu(Address)]
	; CmpCondition == gtu, [ bgu(Address)]
	; CmpCondition == leu, [bleu(Address)]
	), !,
	[nop].
#endif

#if MIPS
jump(Type, Condition, Source1, Source2, Address) -->>
	equality_condition(Condition), !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[li(Source1Register, Source1Operand),
		 allocate_temporary(Source1Register)],
		( Condition == eq,
		  [beq(Source1Register, Source2Operand, Address)]
		; Condition == ne,
		  [bne(Source1Register, Source2Operand, Address)]
		),
		[free_temporary(Source1Register)]
	    ;
		( Condition == eq,
		  [beq(Source2Operand, Source1Operand, Address)]
		; Condition == ne,
		  [bne(Source2Operand, Source1Operand, Address)]
		)
	    )
	;
	    ( Condition == eq,
	      [beq(Source1Operand, Source2Operand, Address)]
	    ; Condition == ne,
	      [bne(Source1Operand, Source2Operand, Address)]
	    )
	), !,
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)].
# if FLOAT
jump(tf, Condition, Source1, Source2, Address) -->>
	Source1 = tflt^Float1, !,
	b_aea_to_i1_register(Source2, Source2Register),
	[subu(Temporary, Source2Register, tflt),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary),
	 mtc1(Temporary, f(0)),
	 free_temporary(Temporary),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float1)],
	( Condition == lts, !,
	  ['c.lt.d'(f(1), f(0))]
	; Condition == ges, !,
	  ['c.le.d'(f(0), f(1))]
	; Condition == gts, !,
	  ['c.lt.d'(f(0), f(1))]
	; Condition == les, !,
	  ['c.le.d'(f(1), f(0))]
	),
	[bc1t(Address)].
jump(tf, Condition, Source1, Source2, Address) -->>
	Source2 = tflt^Float2, !,
	b_aea_to_i1_register(Source1, Source1Register),
	[subu(Temporary, Source1Register, tflt),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary),
	 mtc1(Temporary, f(0)),
	 free_temporary(Temporary),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float2)],
	( Condition == lts, !,
	  ['c.lt.d'(f(0), f(1))]
	; Condition == ges, !,
	  ['c.le.d'(f(1), f(0))]
	; Condition == gts, !,
	  ['c.lt.d'(f(1), f(0))]
	; Condition == les, !,
	  ['c.le.d'(f(0), f(1))]
	),
	[bc1t(Address)].
jump(tf, Condition, Source1, Source2, Address) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[subu(Temporary1, Source1Register, tflt),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0))],
	b_aea_to_i1_register(Source2, Source2Register),
	[subu(Temporary2, Source2Register, tflt),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 mtc1(Temporary2, f(1)),
	 free_temporary(Temporary2),
	 'cvt.d.s'(f(1), f(1))],
	( Condition == lts, !,
	  ['c.lt.d'(f(0), f(1))]
	; Condition == ges, !,
	  ['c.le.d'(f(1), f(0))]
	; Condition == gts, !,
	  ['c.lt.d'(f(1), f(0))]
	; Condition == les, !,
	  ['c.le.d'(f(0), f(1))]
	),
	[bc1t(Address)].
# endif
jump(Type, Condition, Source1, Source2, Address) -->> !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[li(Source1Register, Source1Operand),
		 allocate_temporary(Source1Register),
		 Compare,
		 free_temporary(Source1Register)],
		CmpCondition = Condition,
		Op1 = Source1Register,
		Op2 = Source2Operand
	    ;
		[Compare],
		flip_condition(Condition, CmpCondition),
		Op1 = Source2Operand,
		Op2 = Source1Operand
	    )
	;
	    [Compare],
	    CmpCondition = Condition,
	    Op1 = Source1Operand,
	    Op2 = Source2Operand
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)],
	( CmpCondition == eq , Compare =  beq(Op1, Op2, Address)
	; CmpCondition == ne , Compare =  bne(Op1, Op2, Address)
	; CmpCondition == lts, Compare =  blt(Op1, Op2, Address)
	; CmpCondition == ges, Compare =  bge(Op1, Op2, Address)
	; CmpCondition == gts, Compare =  bgt(Op1, Op2, Address)
	; CmpCondition == les, Compare =  ble(Op1, Op2, Address)
	; CmpCondition == ltu, Compare = bltu(Op1, Op2, Address)
	; CmpCondition == geu, Compare = bgeu(Op1, Op2, Address)
	; CmpCondition == gtu, Compare = bgtu(Op1, Op2, Address)
	; CmpCondition == leu, Compare = bleu(Op1, Op2, Address)
	), !.
#endif

#if PARISC
This is Old BAM format.  It needs to be updated to follow the format of SPARC
or MIPS.
jump(Condition, Source1, Source2, Address) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	( Condition == eq, !,
	  ['comib,='(tint^Source1, Source2Register, Address)]
	; Condition == ne, !,
	  ['comib,<>'(tint^Source1, Source2Register, Address)]
	; Condition == lts, !,
	  ['comib,<'(tint^Source1, Source2Register, Address)]
	; Condition == ges, !,
	  ['comib,>='(tint^Source1, Source2Register, Address)]
	; Condition == gts, !,
	  ['comib,>'(tint^Source1, Source2Register, Address)]
	; Condition == les, !,
	  ['comib,<='(tint^Source1, Source2Register, Address)]
	),
	[maybe_free_temporary(Source2Register),
	 nop].
jump(Condition, Source1, Source2, Address) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	( Condition == eq, !,
	  ['comib,='(tint^Source2, Source1Register, Address)]
	; Condition == ne, !,
	  ['comib,<>'(tint^Source2, Source1Register, Address)]
	; Condition == lts, !,
	  ['comib,>'(tint^Source2, Source1Register, Address)]
	; Condition == ges, !,
	  ['comib,<='(tint^Source2, Source1Register, Address)]
	; Condition == gts, !,
	  ['comib,<'(tint^Source2, Source1Register, Address)]
	; Condition == les, !,
	  ['comib,>='(tint^Source2, Source1Register, Address)]
	),
	[maybe_free_temporary(Source1Register),
	 nop].
# if FLOAT
jump(Condition, Source1, Source2, Address) -->>
	float(Source1),
	 float_equality_condition(Condition), !,
	b_aea_to_i1_register(Source2, Source2Register),
	( Condition == feq, !,
	  ['comib,='(tflt^Source1, Source2Register, Address)]
	; Condition == fne, !,
	  ['comib,<>'(tflt^Source1, Source2Register, Address)]
	),
	[maybe_free_temporary(Source2Register),
	 nop].
jump(Condition, Source1, Source2, Address) -->>
	float(Source2),
	 float_equality_condition(Condition), !,
	b_aea_to_i1_register(Source1, Source1Register),
	( Condition == feq, !,
	  ['comib,='(tflt^Source2, Source1Register, Address)]
	; Condition == fne, !,
	  ['comib,<>'(tflt^Source2, Source1Register, Address)]
	),
	[maybe_free_temporary(Source1Register),
	 nop].
jump(Condition, Source1, Source2, Address) -->>
	float(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[set(Source1, Temporary1),
	 allocate_temporary(Temporary1),
	 stw(Temporary1, [h]),
	 free_temporary(Temporary1),
	 copy(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 addi(-tflt, Temporary2, Temporary2),
	 stw(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1))],
	( Condition == lts, !,
	  ['fcmp,<'(f(0), f(1))]
	; Condition == ges, !,
	  ['fcmp,>='(f(0), f(1))]
	; Condition == gts, !,
	  ['fcmp,>'(f(0), f(1))]
	; Condition == les, !,
	  ['fcmp,<='(f(0), f(1))]
	),
	[ftest,
	 b(Address),
	 nop].
jump(Condition, Source1, Source2, Address) -->>
	float(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[copy(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 addi(-tflt, Temporary1, Temporary1),
	 stw(Temporary1, [h]),
	 free_temporary(Temporary1),
	 set(Source2, Temporary2),
	 allocate_temporary(Temporary2),
	 stw(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1))],
	( Condition == lts, !,
	  ['fcmp,<'(f(0), f(1))]
	; Condition == ges, !,
	  ['fcmp,>='(f(0), f(1))]
	; Condition == gts, !,
	  ['fcmp,>'(f(0), f(1))]
	; Condition == les, !,
	  ['fcmp,<='(f(0), f(1))]
	),
	[ftest,
	 b(Address),
	 nop].
# endif
jump(Condition, Source1, Source2, Address) -->>
	arithmetic_condition(Condition), !,
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	( Condition == eq, !,
	  ['comb,='(Source1Register, Source2Register, Address)]
	; Condition == ne, !,
	  ['comb,<>'(Source1Register, Source2Register, Address)]
	; Condition == lts, !,
	  ['comb,<'(Source1Register, Source2Register, Address)]
	; Condition == ges, !,
	  ['comb,>='(Source1Register, Source2Register, Address)]
	; Condition == gts, !,
	  ['comb,>'(Source1Register, Source2Register, Address)]
	; Condition == les, !,
	  ['comb,<='(Source1Register, Source2Register, Address)]
	),
	[maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 nop].
# if FLOAT
jump(Condition, Source1, Source2, Address) -->>
	float_equality_condition(Condition), !,
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	( Condition == feq, !,
	  ['comb,='(Source1Register, Source2Register, Address)]
	; Condition == fne, !,
	  ['comb,<>'(Source1Register, Source2Register, Address)]
	),
	[maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 nop].
jump(Condition, Source1, Source2, Address) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[copy(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 addi(-tflt, Temporary1, Temporary1),
	 stw(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[copy(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 addi(-tflt, Temporary2, Temporary2),
	 stw(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1))],
	( Condition == lts, !,
	  ['fcmp,<'(f(0), f(1))]
	; Condition == ges, !,
	  ['fcmp,>='(f(0), f(1))]
	; Condition == gts, !,
	  ['fcmp,>'(f(0), f(1))]
	; Condition == les, !,
	  ['fcmp,<='(f(0), f(1))]
	),
	[ftest,
	 b(Address),
	 nop].
# endif
#endif

flip_condition( eq , eq  ).
flip_condition( ne , ne  ).
flip_condition( lts, gts ).
flip_condition( ges, les ).
flip_condition( gts, lts ).
flip_condition( les, ges ).
flip_condition( ltu, gtu ).
flip_condition( geu, leu ).
flip_condition( gtu, ltu ).
flip_condition( leu, geu ).


#if MC68020
cut(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	i1_operand_to_b_register(SourceRegister, r(b)),
	[maybe_free_temporary(SourceRegister),
	 movl([b-word(CHOICE_POINT_H_OFFSET)], hb)].
#endif

#if SPARC
cut(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	i1_operand_to_b_register(SourceRegister, r(b)),
	[maybe_free_temporary(SourceRegister),
	 ld([b-word(CHOICE_POINT_H_OFFSET)], hb)].
#endif

#if MIPS
cut(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	i1_operand_to_b_register(SourceRegister, r(b)),
	[maybe_free_temporary(SourceRegister),
	 lw(hb, b-word(CHOICE_POINT_H_OFFSET))].
#endif

#if PARISC
cut(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	i1_operand_to_b_register(SourceRegister, r(b)),
	[maybe_free_temporary(SourceRegister),
	 ldw([b-word(CHOICE_POINT_H_OFFSET)], hb)].
#endif


% Choice point creation and access.  A choice point is added to the stack
% at the maximum of r(e) and r(b).  It has the following format:
%
%      Arg(0)
%      Arg(1)
%      ...
%      Arg(n-1)
%      h
%      sda_queue_next
%      tr
%      original e
%      cp
%      original b
%      address of next choice

#if MC68020
choice(1/_, Arguments, Address) -->> !,
	[movl(b, Temporary1),
	 allocate_temporary(Temporary1),
	 cmpl(b, e),
	 jls(Label),
	 movl(e, b),
	 label(Label)],
	save_arguments(Arguments),
	[
# if SDA
	 movl([&(sda_queue_next)], [post_increment(b)]),
# endif
	 movl(h, [post_increment(b)]),
	 movl(tr, [post_increment(b)]),
	 movl(e, [post_increment(b)]),
	 movl(cp, [post_increment(b)]),
	 movl(Temporary1, [post_increment(b)]),
	 free_temporary(Temporary1),
	 lea(Address, Temporary2),
	 allocate_address_temporary(Temporary2),
	 movl(Temporary2, [post_increment(b)]),
	 free_address_temporary(Temporary2),
	 movl(h, hb)].
choice(I/N, Arguments, Address) -->>
	I < N, !,
	restore_arguments(Arguments),
	[lea(Address, Temporary),
	 allocate_address_temporary(Temporary),
	 movl(Temporary, [b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)]),
	 free_address_temporary(Temporary)].
choice(N/N, Arguments, fail) -->>
	restore_arguments(Arguments),
	[movl([b-word(CHOICE_POINT_B_OFFSET)], b),
	 movl([b-word(CHOICE_POINT_H_OFFSET)], hb)].
#endif

#if SPARC
choice(1/_, Arguments, Address) -->> !,
	[cmp(e, b),
	 bleu(Label),
	 mov(b, Temporary1),
	 allocate_temporary(Temporary1),
	 mov(e, b),
	 label(Label)],
	save_arguments(Arguments, NumberOfArguments),
	 ChoicePointSize is ( NumberOfArguments +
	                       CHOICE_POINT_LAST_ARGUMENT_OFFSET ) /\ -2 ,
	[add(b,word(ChoicePointSize),b),
# if SDA
	 ld([&(sda_queue_next)], Temporary2),
	 allocate_temporary(Temporary2),
	 st(Temporary2, [b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)]),
	 free_temporary(Temporary2),
# endif
	 % Following code has been reordered by hand.  If auto-reorder	
	 % is fast enough or efficiency gain small enough don't do it,
	 % since it makes the code harder to follow.
	 std(h, [b-word(CHOICE_POINT_H_OFFSET)]), % Stores h and tr
%	 st(tr, [b-word(CHOICE_POINT_TR_OFFSET)]),
	 sethi(hi(Address), Temporary3),
	 allocate_temporary(Temporary3),
	 st(e, [b-word(CHOICE_POINT_E_OFFSET)]),
	 or(Temporary3, lo(Address), Temporary3),
	 st(cp, [b-word(CHOICE_POINT_CP_OFFSET)]),
	 mov(h, hb),
	 st(Temporary1, [b-word(CHOICE_POINT_B_OFFSET)]),
	 free_temporary(Temporary1),
	 st(Temporary3, [b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)]),
	 free_temporary(Temporary3)].
choice(I/N, Arguments, Address) -->>
	I < N, !,
	restore_arguments(Arguments),
	[set(Address, Temporary),
	 allocate_temporary(Temporary),
	 st(Temporary, [b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)]),
	 free_temporary(Temporary)].
choice(N/N, Arguments, fail) -->>
	restore_arguments(Arguments),
	[ld([b-word(CHOICE_POINT_B_OFFSET)], b),
	 ld([b-word(CHOICE_POINT_H_OFFSET)], hb)].
#endif

#if MIPS
choice(1/_, Arguments, Address) -->> !,
	[noreorder,
	 bltu(e, b, Label),
	 move(Temporary1, b),
	 allocate_temporary(Temporary1),
	 reorder,
	 move(b, e),
	 label(Label)],
	save_arguments(Arguments, NumberOfArguments),
	 ChoicePointSize is ( NumberOfArguments +
	                       CHOICE_POINT_LAST_ARGUMENT_OFFSET ) - 1 ,
	[
# if SDA
	 sw(sda_queue_next, b+(word(ChoicePointSize)-
	                       word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET))),
# endif
	 sw(h, b+(word(ChoicePointSize)-word(CHOICE_POINT_H_OFFSET))),
	 sw(tr, b+(word(ChoicePointSize)-word(CHOICE_POINT_TR_OFFSET))),
	 sw(e, b+(word(ChoicePointSize)-word(CHOICE_POINT_E_OFFSET))),
	 sw(cp, b+(word(ChoicePointSize)-word(CHOICE_POINT_CP_OFFSET))),
	 sw(Temporary1, b+(word(ChoicePointSize)-word(CHOICE_POINT_B_OFFSET))),
	 free_temporary(Temporary1),
	 la(Temporary2, Address),
	 allocate_temporary(Temporary2),
	 sw(Temporary2, b+(word(ChoicePointSize)-
	                   word(CHOICE_POINT_RETRY_ADDRESS_OFFSET))),
	 free_temporary(Temporary2),
	 addu(b, word(ChoicePointSize)),
	 move(hb, h)].
choice(I/N, Arguments, Address) -->>
	I < N, !,
	restore_arguments(Arguments),
	[la(Temporary, Address),
	 allocate_temporary(Temporary),
	 sw(Temporary, b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)),
	 free_temporary(Temporary)].
choice(N/N, Arguments, fail) -->>
	restore_arguments(Arguments),
	[lw(b, b-word(CHOICE_POINT_B_OFFSET)),
	 lw(hb, b-word(CHOICE_POINT_H_OFFSET))].
#endif

#if PARISC
choice(1/_, Arguments, Address) -->> !,
	[copy(b, Temporary1),
	 allocate_temporary(Temporary1),
	 'comclr,>>='(e, b, zero),
	 copy(b, e)],
	save_arguments(Arguments),
	[
# if SDA
	 ldw([&(sda_queue_next)], Temporary3),
	 allocate_temporary(Temporary3),
	 stwm(Temporary3, [b+word(1)]),
	 free_temporary(Temporary3),
# endif
	 stwm(h, [b+word(1)]),
	 stwm(tr, [b+word(1)]),
	 stwm(e, [b+word(1)]),
	 stwm(cp, [b+word(1)]),
	 stwm(Temporary1, [b+word(1)]),
	 free_temporary(Temporary1),
	 ldil(left(Address), Temporary2),
	 ldo(Temporary2+right(Address), Temporary2),
	 allocate_temporary(Temporary2),
	 stwm(Temporary2, [b+word(1)]),
	 free_temporary(Temporary2),
	 copy(h, hb)].
choice(I/N, Arguments, Address) -->>
	I < N, !,
	restore_arguments(Arguments),
	[ldil(left(Address), Temporary),
	 ldo(Temporary+right(Address), Temporary),
	 allocate_temporary(Temporary),
	 stw(Temporary, [b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)]),
	 free_temporary(Temporary)].
choice(N/N, Arguments, fail) -->>
	restore_arguments(Arguments),
	[ldw([b-word(CHOICE_POINT_B_OFFSET)], b),
	 ldw([b-word(CHOICE_POINT_H_OFFSET)], hb)].
#endif

#if MC68020
save_arguments([]) -->>
	true.
save_arguments([I|Arguments]) -->>
	b_register_to_i1_register(r(I), Register),
	[movl(Register, [post_increment(b)]),
	 maybe_free_temporary(Register)],
	save_arguments(Arguments).
#endif

#if SPARC
save_arguments(Arguments, NumberOfArguments) -->>
	save_arguments(Arguments, 0, NumberOfArguments).

save_arguments([], NumberOfArguments, NumberOfArguments) -->>
	true.
save_arguments([I|Arguments], Number0, NumberOfArguments) -->>
	b_register_to_i1_register(r(I), Register),
	[st(Register, [b+word(Number0)]),
	 maybe_free_temporary(Register)],
	Number1 is Number0+1,
	save_arguments(Arguments, Number1, NumberOfArguments).
#endif

#if MIPS
save_arguments(Arguments, NumberOfArguments) -->>
	save_arguments(Arguments, 0, NumberOfArguments).

save_arguments([], NumberOfArguments, NumberOfArguments) -->>
	true.
save_arguments([I|Arguments], Number0, NumberOfArguments) -->>
	b_register_to_i1_register(r(I), Register),
	[sw(Register, b+word(Number0)),
	 maybe_free_temporary(Register)],
	Number1 is Number0+1,
	save_arguments(Arguments, Number1, NumberOfArguments).
#endif

#if PARISC
save_arguments([]) -->>
	true.
save_arguments([I|Arguments]) -->>
	b_register_to_i1_register(r(I), Register),
	[stwm(Register, [b+word(1)]),
	 maybe_free_temporary(Register)],
	save_arguments(Arguments).
#endif

restore_arguments(Arguments) -->>
	length(Arguments, NumberOfArguments),
#if SPARC
	FirstArgOffset is (CHOICE_POINT_LAST_ARGUMENT_OFFSET +
	                    NumberOfArguments ) /\ -2 ,
#else
	FirstArgOffset is CHOICE_POINT_LAST_ARGUMENT_OFFSET +
	                   NumberOfArguments - 1 ,
#endif
	restore_arguments(Arguments, FirstArgOffset, 0).

#if MC68020
restore_arguments([], _, _) -->>
	true.
restore_arguments([no|Arguments], FirstArgOffset, Number) -->> !,
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
restore_arguments([I|Arguments], FirstArgOffset, Number) -->>
	[movl([b-(word(FirstArgOffset)-word(Number))], Register),
	 maybe_allocate_temporary(Register)],
	i1_operand_to_b_register(Register, r(I)),
	[maybe_free_temporary(Register)],
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
#endif

#if SPARC
restore_arguments([], _, _) -->>
	true.
restore_arguments([no|Arguments], FirstArgOffset, Number) -->> !,
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
restore_arguments([I|Arguments], FirstArgOffset, Number) -->>
	[ld([b-(word(FirstArgOffset)-word(Number))], Register),
	 maybe_allocate_temporary(Register)],
	i1_operand_to_b_register(Register, r(I)),
	[maybe_free_temporary(Register)],
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
#endif

#if MIPS
restore_arguments([], _, _) -->>
	true.
restore_arguments([no|Arguments], FirstArgOffset, Number) -->> !,
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
restore_arguments([I|Arguments], FirstArgOffset, Number) -->>
	[lw(Register, b-(word(FirstArgOffset)-word(Number))),
	 maybe_allocate_temporary(Register)],
	i1_operand_to_b_register(Register, r(I)),
	[maybe_free_temporary(Register)],
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
#endif

#if PARISC
restore_arguments([], _, _) -->>
	true.
restore_arguments([no|Arguments], FirstArgOffset, Number) -->> !,
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
restore_arguments([I|Arguments], FirstArgOffset, Number) -->>
	[ldw([b-(word(FirstArgOffset)-word(Number))], Register),
	 maybe_allocate_temporary(Register)],
	i1_operand_to_b_register(Register, r(I)),
	[maybe_free_temporary(Register)],
	Number1 is Number+1,
	restore_arguments(Arguments, FirstArgOffset, Number1).
#endif


#if MC68020
fail -->>
	[jmp(fail)].
#endif

#if SPARC
fail -->>
	[ba(fail),nop].
#endif

#if MIPS
fail -->>
	[j(fail)].
#endif

#if PARISC
fail -->>
	[b(fail),
	 nop].
#endif


arithmetic_condition(eq).
arithmetic_condition(ne).
arithmetic_condition(lts).
arithmetic_condition(ges).
arithmetic_condition(gts).
arithmetic_condition(les).

equality_condition(eq).
equality_condition(ne).
