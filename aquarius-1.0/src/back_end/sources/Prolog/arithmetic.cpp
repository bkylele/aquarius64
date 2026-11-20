/*
 * back_end/sources/Prolog/arithmetic.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"

acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).

#if MC68020
pred_info( b_aea_to_i1_data_register, 2, [state,dcg]).
#endif
pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_ea_to_i1_operand,        2, [state,dcg]).
pred_info( b_ea_to_i1_register,       2, [state,dcg]).
pred_info( b_immediate_to_i1_operand, 2, [state,dcg]).
pred_info( i1_operand_to_b_aea,       2, [state,dcg]).
#if MC68020
pred_info( i1_data_register_to_b_aea, 2, [state,dcg]).
#endif

pred_info( add,              4, [state,dcg]).
pred_info( and,              4, [state,dcg]).
pred_info( div,              4, [state,dcg]).
pred_info( f2i,              2, [state,dcg]).
pred_info( i2f,              2, [state,dcg]).
pred_info( mod,              4, [state,dcg]).
pred_info( mul,              4, [state,dcg]).
pred_info( not,              3, [state,dcg]).
pred_info( or,               4, [state,dcg]).
pred_info( ord,              3, [state,dcg]).
pred_info( sll,              4, [state,dcg]).
pred_info( sra,              4, [state,dcg]).
pred_info( sub,              4, [state,dcg]).
pred_info( val,              3, [state,dcg]).
pred_info( val,              4, [state,dcg]).
pred_info( xor,              4, [state,dcg]).

pred_info( ord_register,     3, [dcg]).
pred_info( val_register,     3, [dcg]).
pred_info( single_to_29,     1, [dcg]).


% pass 1: BAM (.b) to intermediate 1
% arithmetic instructions


#if MC68020
add(ti, Source1, Source2, Destination) -->>
	Source1 = tint^_, !,
	b_ea_to_i1_register(Source2, Source2Register),
	( var(Source2Register) ->
	    DestinationRegister = Source2Register
	;
	    [movl(Source2Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	[addl(Source1-tint, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_ea_to_i1_register(Source1, Source1Register),
	( var(Source1Register) ->
	    DestinationRegister = Source1Register
	;
	    [movl(Source1Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	[maybe_allocate_temporary(DestinationRegister),
	 addl(Source2-tint, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(ti, Source1, Source2, Source2) -->>
	b_aea_to_i1_register(Source2, Source2Register),
	[subl(tint, Source2Register)],
	b_aea_to_i1_register(Source1, Source1Register),
	[addl(Source1Register, Source2Register),
	 maybe_free_temporary(Source1Register)],
	( Source1Register == Source2Register ->
	    [addl(tint, Source2Register)]
	;
	    true
	),
	i1_operand_to_b_aea(Source2Register, Source2),
	[maybe_free_temporary(Source2Register)].
add(ti, Source1, Source2, Source1) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[subl(tint, Source1Register)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addl(Source2Register, Source1Register),
	 maybe_free_temporary(Source2Register)],
	i1_operand_to_b_aea(Source1Register, Source1),
	[maybe_free_temporary(Source1Register)].
add(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source2, Source2Register),
	( var(Source2Register) ->
	    DestinationRegister = Source2Register
	;
	    [movl(Source2Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	[subl(tint, DestinationRegister)],
	b_aea_to_i1_register(Source1, Source1Register),
	[addl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
add(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary1),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fadds(Float1, f(0)),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fadds(Float2, f(0)),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(tf, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 subl(tflt, Temporary2),
	 fadds(Temporary2, f(0)),
	 free_temporary(Temporary2),
	 fmoves(f(0), Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addl(tflt, Temporary3),
	 movl(Temporary3, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
add(nt, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_register(Source2, Source2Register),
	b_ea_to_i1_operand(Source1, Source1Operand),
	[addl(Source1Operand, Source2Register),
	 maybe_free_temporary(Source1Operand)],
	i1_operand_to_b_aea(Source2Register, Source2),
	[maybe_free_temporary(Source2Register)].
add(nt, Source1, Source2, Source1) -->> !,
	b_aea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[addl(Source2Operand, Source1Register),
	 maybe_free_temporary(Source1Operand)],
	i1_operand_to_b_aea(Source1Register, Source1),
	[maybe_free_temporary(Source1Register)].
add(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	( var(Source1Register) ->
	    DestinationRegister = Source1Register
	;
	    [movl(Source1Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[addl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if SPARC
add(ti, Source1, Source2, Destination) -->>
	Source1 = tint^_, !,
	b_ea_to_i1_register(Source2, Source2Register),
	b_ea_to_i1_operand(Source1-tint, Source1Operand),
	[add(Source2Register, Source1Operand, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_ea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_operand(Source2-tint, Source2Operand),
	[add(Source1Register, Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source2, Source2Register),
	[xor(Source2Register, tint, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	[add(Temporary, Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
add(tf, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	[sub(Source1Register, tflt, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 st(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[sub(Source2Register, tflt, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 st(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 ld([h], f(0)),
	 ld([h+word(1)], f(1)),
	 fadds(f(0), f(1), f(2)),
	 st(f(2), [h+word(2)]),
	 ld([h+word(2)], Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[add(Temporary3, tflt, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
add(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source1Operand, Source1Register),
		 allocate_temporary(Source1Register),
		 add(Source1Register, Source2Register, DestinationRegister),
		 free_temporary(Source1Register)]
	    ;
		[add(Source2Operand, Source1Operand, DestinationRegister)]
	    )
	;
	    [add(Source1Operand, Source2Operand, DestinationRegister)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
add(ti, Source1, Source2, Destination) -->>
	Source1 = tint^_, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[addu(DestinationRegister, Source2Register, Source1-tint),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addu(DestinationRegister, Source1Register, Source2-tint),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source2, Source2Register),
	[subu(Temporary, Source2Register, tint),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	[addu(DestinationRegister, Temporary, Source1Register),
	 maybe_free_temporary(Source1Register),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
add(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[subu(Temporary1, Source2Register, tflt),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float1),
	 'add.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_aea_to_i1_register(Source1, Source1Register),
	[subu(Temporary1, Source1Register, tflt),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float2),
	 'add.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(tf, Source1, Source2, Destination) -->>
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
	 'cvt.d.s'(f(1), f(1)),
	 'add.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary3, f(2)),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addu(DestinationRegister, Temporary3, tflt),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
add(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[li(Source1Register, Source1Operand),
		 allocate_temporary(Source1Register),
		 addu(DestinationRegister, Source1Register, Source2Operand),
		 free_temporary(Source1Register)]
	    ;
		[addu(DestinationRegister, Source2Operand, Source1Operand)]
	    )
	;
	    [addu(DestinationRegister, Source1Operand, Source2Operand)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It should look more like the above.
add(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(tint^Source1-tint, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(tint^Source2-tint, Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tint, Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	[add(Temporary, Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
sub(ti, Source1, Source2, Source2) -->>
	Source1 = tint^_, !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	b_ea_to_i1_operand(Source1, Source1Operand),
	[subl(Source1Operand, Source2Register),
	 maybe_free_temporary(Source1Operand),
	 negl(Source2Register),
	 addl(tint, Source2Register)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sub(ti, Source1, Source2, Destination) -->>
	Source1 = tint^_, !,
	[movl(Source1, DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	b_ea_to_i1_operand(Source2, Source2Operand),
	[subl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand),
	 addl(tint, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(ti, Source1, Source2, Source1) -->>
	Source2 = tint^_, !,
	b_aea_to_i1_register(Source1, Source1Register),
	[subl(Source2-tint, Source1Register)],
	i1_operand_to_b_aea(Source1Register, Source1),
	[maybe_free_temporary(Source1Register)].
sub(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_ea_to_i1_register(Source1, Source1Register),
	( var(Source1Register) ->
	    DestinationRegister = Source1Register
	;
	    [movl(Source1Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	[subl(Source2-tint, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(ti, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	b_ea_to_i1_operand(Source1, Source1Operand),
	[subl(Source1Operand, Source2Register),
	 maybe_free_temporary(Source1Operand),
	 negl(Source2Register),
	 addl(tint, Source2Register)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sub(ti, Source1, Source2, Source1) -->> !,
	b_aea_to_i1_data_register(Source1, Source1Register),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[subl(Source2Operand, Source1Register),
	 maybe_free_temporary(Source2Operand),
	 addl(tint, Source1Register)],
	i1_data_register_to_b_aea(Source1Register, Source1),
	[maybe_free_data_temporary(Source1Register)].
sub(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	( var(Source1Register) ->
	    DestinationRegister = Source1Register
	;
	    [movl(Source1Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	b_aea_to_i1_register(Source2, Source2Register),
	[subl(Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 addl(tint, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
sub(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	[fmoves(Float1, f(0))],
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary1),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fsubs(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fsubs(Float2, f(0)),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(tf, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 subl(tflt, Temporary2),
	 fsubs(Temporary2, f(0)),
	 free_temporary(Temporary2),
	 fmoves(f(0), Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addl(tflt, Temporary3),
	 movl(Temporary3, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
sub(nt, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_register(Source2, Source2Register),
	b_ea_to_i1_operand(Source1, Source1Operand),
	[subl(Source1Operand, Source2Register),
	 negl(Source2Register),
	 maybe_free_temporary(Source1Operand)],
	i1_operand_to_b_aea(Source2Register, Source2),
	[maybe_free_temporary(Source2Register)].
sub(nt, Source1, Source2, Source1) -->> !,
	b_aea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[subl(Source2Operand, Source1Register),
	 maybe_free_temporary(Source2Operand)],
	i1_operand_to_b_aea(Source1Register, Source1),
	[maybe_free_temporary(Source1Register)].
sub(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	( var(Source1Register) ->
	    DestinationRegister = Source1Register
	;
	    [movl(Source1Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[subl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if SPARC
sub(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_ea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_operand(Source2-tint, Source2Operand),
	[sub(Source1Register, Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[sub(Source1Register, Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister),
	 or(DestinationRegister, tint, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
sub(tf, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	[sub(Source1Register, tflt, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 st(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[sub(Source2Register, tflt, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 st(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 ld([h], f(0)),
	 ld([h+word(1)], f(1)),
	 fsubs(f(0), f(1), f(2)),
	 st(f(2), [h+word(2)]),
	 ld([h+word(2)], Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[add(Temporary3, tflt, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
sub(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[sub(Source1Register, Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
sub(ti, Source1, Source2, Destination) -->>
	Source1 = tint^_, !,
	[li(Temporary, Source1),
	 allocate_temporary(Temporary)],
	b_ea_to_i1_operand(Source2, Source2Operand),
	[subu(DestinationRegister, Temporary, Source2Operand),
	 maybe_free_temporary(Source2Operand),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister),
	 addu(DestinationRegister, tint)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_aea_to_i1_register(Source1, Source1Register),
	[subu(DestinationRegister, Source1Register, Source2-tint),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[subu(DestinationRegister, Source1Register, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addu(DestinationRegister, tint)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
sub(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[subu(Temporary1, Source2Register, tflt),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float1),
	 'sub.d'(f(2), f(1), f(0)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_aea_to_i1_register(Source1, Source1Register),
	[subu(Temporary1, Source1Register, tflt),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float2),
	 'sub.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(tf, Source1, Source2, Destination) -->>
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
	 'cvt.d.s'(f(1), f(1)),
	 'sub.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary3, f(2)),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addu(DestinationRegister, Temporary3, tflt),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
sub(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	[subu(DestinationRegister, Source1Register, Source2),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_register(Source2, Source2Register),
	[subu(DestinationRegister, Source1Register, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is the OLD BAM style.  It needs to look more like the above.
sub(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[subi(tint^Source1, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addi(tint, DestinationRegister, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(tint-tint^Source2, Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
	[sub(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addi(tint, DestinationRegister, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
mul(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	b_ea_to_i1_operand(Source2, Source2Operand),
	ord_register(integer, Source2Operand, DestinationRegister),
	[maybe_free_temporary(Source2Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 mulsl(Integer1, DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
mul(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, DestinationRegister),
	[maybe_free_temporary(Source1Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 mulsl(Integer2, DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
mul(ti, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[allocate_data_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Source2Register),
	[maybe_free_temporary(Source1Register),
	 mulsl(Temporary, Source2Register),
	 free_data_temporary(Temporary)],
	val_register(tint, Source2Register, Source2Register),
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
mul(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 mulsl(Temporary, DestinationRegister),
	 free_data_temporary(Temporary)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
# if FLOAT
mul(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary1),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fmuls(Float1, f(0)),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fmuls(Float2, f(0)),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(tf, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 subl(tflt, Temporary2),
	 fmuls(Temporary2, f(0)),
	 free_temporary(Temporary2),
	 fmoves(f(0), Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addl(tflt, Temporary3),
	 movl(Temporary3, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
mul(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_ea_to_i1_operand(Source2, Source2Operand),
	[movl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 mulsl(Source1, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
mul(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	[movl(Source1Operand, DestinationRegister),
	 maybe_free_temporary(Source1Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 mulsl(Source2, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
mul(nt, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
	[mulsl(Source1Register, Source2Register),
	 maybe_free_temporary(Source1Register)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_temporary(Source2Register)].
mul(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	[mulsl(Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
mul(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, t(0)),
	[maybe_free_temporary(Source1Operand),
	 allocate_temporary(t(0))],
	b_ea_to_i1_operand(Source2, Source2Operand),
	ord_register(integer, Source2Operand, t(1)),
	[maybe_free_temporary(Source2Operand),
	 allocate_temporary(t(1)),
	 sethi(hi('# mul'),tcp),
	 jmpl(tcp+lo('# mul'), tcp),
	 nop,
	 free_temporary(t(1))],
	val_register(tint, t(0), DestinationRegister),
	[free_temporary(t(0)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
mul(tf, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	[sub(Source1Register, tflt, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 st(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[sub(Source2Register, tflt, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 st(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 ld([h], f(0)),
	 ld([h+word(1)], f(1)),
	 fmuls(f(0), f(1), f(2)),
	 st(f(2), [h+word(2)]),
	 ld([h+word(2)], Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[add(Temporary3, tflt, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
mul(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, t(0)),
	[allocate_temporary(t(0))],
	b_ea_to_i1_register(Source2, t(1)),
	[allocate_temporary(t(1)),
	 sethi(hi('# mul'),tcp),
	 jmpl(tcp+lo('# mul'), tcp),
	 nop,
	 free_temporary(t(1))],
	val_register(tint, t(0), DestinationRegister),
	i1_operand_to_b_aea(t(0), Destination),
	[free_temporary(t(0))].
#endif

#if MIPS
mul(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, DestinationRegister),
	[maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 mul(DestinationRegister, Integer1)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 mul(DestinationRegister, Integer2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Temporary1),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 mul(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
mul(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[subu(Temporary1, Source2Register, tflt),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float1),
	 'mul.d'(f(2), f(1), f(0)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[subu(Temporary1, Source1Register, tflt),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float2),
	 'mul.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(tf, Source1, Source2, Destination) -->>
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
	 'cvt.d.s'(f(1), f(1)),
	 'mul.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary3, f(2)),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addu(DestinationRegister, Temporary3, tflt),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
mul(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_ea_to_i1_register(Source2, Source2Register),
	[move(DestinationRegister, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 mul(DestinationRegister, Source1)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	[move(DestinationRegister, Source1Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 mul(DestinationRegister, Source2)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[mul(DestinationRegister, Source1Register, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
mul(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, t(1)),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(t(1)),
	 set(Source1,t(0)),
	 allocate_temporary(t(0)),
	 bl('$$mulI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, t(0)),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(t(0)),
	 set(Source2,t(1)),
	 allocate_temporary(t(1)),
	 bl('$$mulI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mul(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, t(0)),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(t(0))],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, t(1)),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(t(1)),
	 bl('$$mulI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
div(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	b_ea_to_i1_operand(Source2, Source2Operand),
	ord_register(integer, Source2Operand, DestinationRegister),
	[maybe_free_temporary(Source2Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 divsl(Integer1, DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
div(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, DestinationRegister),
	[maybe_free_temporary(Source1Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 divsl(Integer2, DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
div(ti, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[allocate_data_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Source2Register),
	[maybe_free_temporary(Source1Register),
	 divsl(Temporary, Source2Register),
	 free_data_temporary(Temporary)],
	val_register(tint, Source2Register, Source2Register),
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
div(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 divsl(Temporary, DestinationRegister),
	 free_data_temporary(Temporary)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
# if FLOAT
div(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary1),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fdivs(Float1, f(0)),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 fdivs(Float2, f(0)),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(tf, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 subl(tflt, Temporary1),
	 fmoves(Temporary1, f(0)),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 subl(tflt, Temporary2),
	 fdivs(Temporary2, f(0)),
	 free_temporary(Temporary2),
	 fmoves(f(0), Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addl(tflt, Temporary3),
	 movl(Temporary3, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
div(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_ea_to_i1_operand(Source2, Source2Operand),
	[movl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 divsl(Source1, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
div(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	[movl(Source1Operand, DestinationRegister),
	 maybe_free_temporary(Source1Operand),
	 maybe_allocate_data_temporary(DestinationRegister),
	 divsl(Source2, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
div(nt, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
	[divsl(Source1Register, Source2Register),
	 maybe_free_temporary(Source1Register)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_temporary(Source2Register)].
div(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	[divsl(Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
% Use shifts if divisor is a power of two (same for mul and mod)
div(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, t(0)),
	[maybe_free_temporary(Source1Operand),
	 allocate_temporary(t(0))],
	b_ea_to_i1_operand(Source2, Source2Operand),
	ord_register(integer, Source2Operand, t(1)),
	[maybe_free_temporary(Source2Operand),
	 allocate_temporary(t(1)),
	 sethi(hi('# div'),tcp),
	 jmpl(tcp+lo('# div'), tcp),
	 nop,
	 free_temporary(t(1))],
	val_register(tint, t(0), DestinationRegister),
	[free_temporary(t(0)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
div(tf, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	[sub(Source1Register, tflt, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 st(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[sub(Source2Register, tflt, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 st(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 ld([h], f(0)),
	 ld([h+word(1)], f(1)),
	 fdivs(f(0), f(1), f(2)),
	 st(f(2), [h+word(2)]),
	 ld([h+word(2)], Temporary3),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[add(Temporary3, tflt, DestinationRegister),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
div(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, t(0)),
	[allocate_temporary(t(0))],
	b_ea_to_i1_register(Source2, t(1)),
	[allocate_temporary(t(1)),
	 sethi(hi('# div'),tcp),
	 jmpl(tcp+lo('# div'), tcp),
	 nop,
	 free_temporary(t(1))],
	val_register(tint, t(0), DestinationRegister),
	i1_operand_to_b_aea(t(0), Destination),
	[free_temporary(t(0))].
#endif

#if MIPS
div(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, DestinationRegister),
	[maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 div(DestinationRegister, Integer1)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 div(DestinationRegister, Integer2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Temporary1),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 div(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if FLOAT
div(tf, Source1, Source2, Destination) -->>
	Source1 = tflt^Float1, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[subu(Temporary1, Source2Register, tflt),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float1),
	 'div.d'(f(2), f(1), f(0)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(tf, Source1, Source2, Destination) -->>
	Source2 = tflt^Float2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[subu(Temporary1, Source1Register, tflt),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.d.s'(f(0), f(0)),
	 'li.d'(f(1), Float2),
	 'div.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary2, f(2)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(tf, Source1, Source2, Destination) -->>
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
	 'cvt.d.s'(f(1), f(1)),
	 'div.d'(f(2), f(0), f(1)),
	 'cvt.s.d'(f(2), f(2)),
	 mfc1(Temporary3, f(2)),
	 allocate_temporary(Temporary3)],
	single_to_29(Temporary3),
	[addu(DestinationRegister, Temporary3, tflt),
	 free_temporary(Temporary3),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
div(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_ea_to_i1_register(Source2, Source2Register),
	[move(DestinationRegister, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 div(DestinationRegister, Source1)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	[move(DestinationRegister, Source1Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 div(DestinationRegister, Source2)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[div(DestinationRegister, Source1Register, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
div(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, t(1)),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(t(1)),
	 set(Source1,t(0)),
	 allocate_temporary(t(0)),
	 bl('$$divI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, t(0)),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(t(0)),
	 set(Source2,t(1)),
	 allocate_temporary(t(1)),
	 bl('$$divI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
div(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, t(0)),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(t(0))],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, t(1)),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(t(1)),
	 bl('$$divI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
mod(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	[movl(Integer1, Temporary1),
	 allocate_data_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary2),
	 divsll(Temporary2, DestinationRegister/Temporary1),
	 free_data_temporary(Temporary2),
	 maybe_allocate_data_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister),
	 free_data_temporary(Temporary1)]. % This placement assures Temporary1
					   % and DestinationRegister differ.
mod(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Temporary),
	[maybe_free_temporary(Source1Register),
	 allocate_data_temporary(Temporary),
	 divsll(Integer2, DestinationRegister/Temporary),
	 maybe_allocate_data_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister),
	 free_data_temporary(Temporary)]. % This placement assures Temporary
					  % and DestinationRegister differ.
mod(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Temporary1),
	[maybe_free_temporary(Source1Register),
	 allocate_data_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary2),
	 divsll(Temporary2, DestinationRegister/Temporary1),
	 free_data_temporary(Temporary2),
	 maybe_allocate_data_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister),
	 free_data_temporary(Temporary1)]. % This placement assures Temporary1
					   % and DestinationRegister differ.
mod(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	[movl(Source1, Temporary1),
	 allocate_data_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[divsll(Source2Register, DestinationRegister/Temporary1),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister),
	 free_data_temporary(Temporary1)]. % This placement assures Temporary1
					   % and DestinationRegister differ.
mod(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	[divsll(Source2, DestinationRegister/Source1Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
					  % This placement assures Temporary
					  % and DestinationRegister differ.
mod(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[divsll(Source2Register, DestinationRegister/Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister),
	 maybe_free_data_temporary(Source1Register)].
					   % This placement assures Temporary1
					   % and DestinationRegister differ.
#endif

#if SPARC
mod(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, t(0)),
	[maybe_free_temporary(Source1Operand),
	 allocate_temporary(t(0))],
	b_ea_to_i1_operand(Source2, Source2Operand),
	ord_register(integer, Source2Operand, t(1)),
	[maybe_free_temporary(Source2Operand),
	 allocate_temporary(t(1)),
	 sethi(hi('# mod'),tcp),
	 jmpl(tcp+lo('# mod'), tcp),
	 nop,
	 free_temporary(t(1))],
	val_register(tint, t(0), DestinationRegister),
	[free_temporary(t(0)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mod(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, t(0)),
	[allocate_temporary(t(0))],
	b_ea_to_i1_register(Source2, t(1)),
	[allocate_temporary(t(1)),
	 sethi(hi('# mod'),tcp),
	 jmpl(tcp+lo('# mod'), tcp),
	 nop,
	 free_temporary(t(1))],
	i1_operand_to_b_aea(t(0), Destination),
	[free_temporary(t(0))].
#endif

#if MIPS
mod(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	[li(Temporary1, Integer1),
	 allocate_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 rem(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mod(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 rem(DestinationRegister, Integer2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mod(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Temporary1),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 rem(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mod(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	b_ea_to_i1_register(Source2, Source2Register),
	[rem(DestinationRegister, Source1Register, Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
mod(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, t(1)),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(t(1)),
	 set(Source1,t(0)),
	 allocate_temporary(t(0)),
	 bl('$$remI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mod(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, t(0)),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(t(0)),
	 set(Source2,t(1)),
	 allocate_temporary(t(1)),
	 bl('$$remI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
mod(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, t(0)),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(t(0))],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, t(1)),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(t(1)),
	 bl('$$remI', tcp),
	 allocate_temporary(t(2)),
	 free_temporary(t(0)),
	 free_temporary(t(1)),
	 nop],
	val_register(tint, t(2), DestinationRegister),
	[free_temporary(t(2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
sll(ti, Source1, Source2, Source2) -->>
	Source1 = tint^Integer1, !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[allocate_data_temporary(Temporary),
	 movl(Integer1, Source2Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, Source2Register, Source2Register),
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sll(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	[movl(Integer1, DestinationRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sll(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	( Integer2 >= 0, !,
	  [lsll(Integer2, DestinationRegister)]
	; Specifier is -Integer2,
	  [lsrl(Specifier, DestinationRegister)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sll(ti, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[allocate_data_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Source2Register),
	[maybe_free_temporary(Source1Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, Source2Register, Source2Register),
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sll(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Source2) -->>
	integer(Source1), !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 allocate_data_temporary(Temporary),
	 movl(Source1, Source2Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sll(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	[movl(Source1, DestinationRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	( Source2 >= 0, !,
	  [lsll(Source2, DestinationRegister)]
	; Specifier is -Source2,
	  [lsrl(Specifier, DestinationRegister)]
	),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 allocate_data_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Source2Register),
	 maybe_free_temporary(Source1Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sll(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 lsll(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsrl(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
sll(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Source2Integer, !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, DestinationRegister),
	[maybe_free_temporary(Source1Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	( Source2Integer >= 0, !,
	  [sll(DestinationRegister, Source2Integer, DestinationRegister)]
	; Specifier is -Source2Integer,
	  [srl(DestinationRegister, Specifier, DestinationRegister)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, Temporary1),
	[maybe_free_temporary(Source1Operand),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 cmp(Temporary2, 0),
	 'bge,a'(Label),
	 sll(Temporary1, Temporary2, DestinationRegister),
	 sub(zero, Temporary2, Temporary2),
	 srl(Temporary1, Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	( Source2 >= 0, !,
	  [sll(Source1Register, Source2, DestinationRegister)]
	; Specifier is -Source2,
	  [srl(Source1Register, Specifier, DestinationRegister)]
	),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[cmp(Source2Register, 0),
	 'bge,a'(Label),
	 sll(Source1Register, Source2Register, DestinationRegister),
	 sub(zero, Source2Register, Source2Register),
	 srl(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
sll(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	[li(Temporary1, Integer1),
	 allocate_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 srl(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	( Integer2 >= 0, !,
	  [sll(DestinationRegister, Integer2)]
	; Specifier is -Integer2,
	  [srl(DestinationRegister, Specifier)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Temporary1),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 srl(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	[li(Temporary1, Source1),
	 allocate_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 srl(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	[move(DestinationRegister, Source1Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	( Source2 >= 0, !,
	  [sll(DestinationRegister, Source2)]
	; Specifier is -Source2,
	  [srl(DestinationRegister, Specifier)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[move(Temporary1, Source1Register),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[move(Temporary2, Source2Register),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 srl(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
sll(Source1, Source2, Destination) -->>
	integer(Source1), !,
	[set(Source1, Temporary1),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 'subi,<<'(31, Temporary2, Temporary2),
	 mtsar(Temporary2),
	 'comiclr,<<'(31, Temporary2, DestinationRegister),
	 zvdep(Temporary1, 32, DestinationRegister),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	( Source2 >= 0, !,
	  Specifier is 31 - Source2,
	  [zdep(DestinationRegister, Specifier, 32, DestinationRegister)]
	; Specifier is 31 + Source2,
	  [extru(DestinationRegister, Specifier, 32, DestinationRegister)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sll(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 'subi,<<'(31, Temporary2, Temporary2),
	 mtsar(Temporary2),
	 'comiclr,<<'(31, Temporary2, DestinationRegister),
	 zvdep(Source1Register, 32, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
sra(ti, Source1, Source2, Source2) -->>
	Source1 = tint^Integer1, !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[allocate_data_temporary(Temporary),
	 movl(Integer1, Source2Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, Source2Register, Source2Register),
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sra(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	[movl(Integer1, DestinationRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sra(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_ea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	( Integer2 >= 0, !,
	  [asrl(Integer2, DestinationRegister)]
	; Specifier is -Integer2,
	  [lsll(Specifier, DestinationRegister)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sra(ti, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[allocate_data_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Source2Register),
	[maybe_free_temporary(Source1Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, Source2Register, Source2Register),
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sra(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary),
	[maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Source2) -->>
	integer(Source1), !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 allocate_data_temporary(Temporary),
	 movl(Source1, Source2Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sra(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	[movl(Source1, DestinationRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	( Source2 >= 0, !,
	  [asrl(Source2, DestinationRegister)]
	; Specifier is -Source2,
	  [lsll(Specifier, DestinationRegister)]
	),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 allocate_data_temporary(Temporary)],
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Source2Register),
	 maybe_free_temporary(Source1Register),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, Source2Register),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
sra(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_data_temporary(Temporary),
	 cmpl(0, Temporary),
	 jlt(Label1),
	 asrl(Temporary, DestinationRegister),
	 jmp(Label2),
	 label(Label1),
	 negl(Temporary),
	 lsll(Temporary, DestinationRegister),
	 free_data_temporary(Temporary),
	 label(Label2)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
sra(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Source2Integer, !,
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, DestinationRegister),
	[maybe_free_temporary(Source1Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	( Source2Integer >= 0, !,
	  [sra(DestinationRegister, Source2Integer, DestinationRegister)]
	; Specifier is -Source2Integer,
	  [sll(DestinationRegister, Specifier, DestinationRegister)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	ord_register(integer, Source1Operand, Temporary1),
	[maybe_free_temporary(Source1Operand),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 cmp(Temporary2, 0),
	 'bge,a'(Label),
	 sra(Temporary1, Temporary2, DestinationRegister),
	 sub(zero, Temporary2, Temporary2),
	 sll(Temporary1, Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	( Source2 >= 0, !,
	  [sra(Source1Register, Source2, DestinationRegister)]
	; Specifier is -Source2,
	  [sll(Source1Register, Specifier, DestinationRegister)]
	),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[cmp(Source2Register, 0),
	 'bge,a'(Label),
	 sra(Source1Register, Source2Register, DestinationRegister),
	 sub(zero, Source2Register, Source2Register),
	 sll(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
sra(ti, Source1, Source2, Destination) -->>
	Source1 = tint^Integer1, !,
	[li(Temporary1, Integer1),
	 allocate_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sra(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(ti, Source1, Source2, Destination) -->>
	Source2 = tint^Integer2, !,
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	( Integer2 >= 0, !,
	  [sra(DestinationRegister, Integer2)]
	; Specifier is -Integer2,
	  [sll(DestinationRegister, Specifier)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, Temporary1),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sra(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Destination) -->>
	integer(Source1), !,
	[li(Temporary1, Source1),
	 allocate_temporary(Temporary1)],
	b_ea_to_i1_register(Source2, Source2Register),
	[move(Temporary2, Source2Register),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sra(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_register(Source1, Source1Register),
	[move(DestinationRegister, Source1Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	( Source2 >= 0, !,
	  [sra(DestinationRegister, Source2)]
	; Specifier is -Source2,
	  [sll(DestinationRegister, Specifier)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(nt, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[move(Temporary1, Source1Register),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[move(Temporary2, Source2Register),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 blt(Temporary2, 0, Label1),
	 noreorder,
	 j(Label2),
	 sra(DestinationRegister, Temporary1, Temporary2),
	 reorder,
	 label(Label1),
	 neg(Temporary2),
	 sll(DestinationRegister, Temporary1, Temporary2),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister),
	 label(Label2)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
sra(Source1, Source2, Destination) -->>
	integer(Source1), !,
	[set(Source1, Temporary1),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 'subi,<<'(31, Temporary2, Temporary2),
	 copy(zero, Temporary2),
	 mtsar(Temporary2),
	 vextrs(Temporary1, 32, DestinationRegister),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	ord_register(integer, Source1Register, DestinationRegister),
	[maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	( Source2 >= 0, !,
	  Specifier is 31 - Source2,
	  [extrs(DestinationRegister, Specifier, 32, DestinationRegister)]
	; Specifier is 31 + Source2,
	  [zdep(DestinationRegister, Specifier, 32, DestinationRegister)]
	),
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sra(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	ord_register(integer, Source2Register, Temporary2),
	[maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 'subi,<<'(31, Temporary2, Temporary2),
	 copy(zero, Temporary2),
	 mtsar(Temporary2),
	 vextrs(Source1Register, 32, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
and(Type, Source1, Source2, Source1) -->>
	b_ea_to_i1_operand(Source2, Source2Operand),
	b_aea_to_i1_register(Source1, Source1Register),
	[andl(Source2Operand, Source1Register),
	 maybe_free_temporary(Source2Operand)],
	i1_operand_to_b_aea(Source1Register, Source1),
	[maybe_free_temporary(Source1Register)].
and(Type, Source1, Source2, Source2) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_aea_to_i1_register(Source2, Source2Register),
	[andl(Source1Operand, Source2Register),
	 maybe_free_temporary(Source1Operand)],
	i1_operand_to_b_aea(Source2Register, Source2),
	[maybe_free_temporary(Source2Register)].
and(Type, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	( var(Source1Register) ->
	    DestinationRegister = Source1Register
	;
	    [movl(Source1Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[andl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if SPARC
and(ti, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source2Operand, Source2Register),
		 allocateTemporary(Source2Register),
		 and(Source1Register, Source2Operand, DestinationRegister),
		 free_temporary(Source2Register)]
	    ;
		[and(Source2Operand, Source1Operand, DestinationRegister)]
	    )
	;
	    [and(Source1Operand, Source2Operand, DestinationRegister)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
and(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source1Operand, Source1Register),
		 allocate_temporary(Source1Register),
		 and(Source1Register, Source2Register, DestinationRegister),
		 free_temporary(Source1Register)]
	    ;
		[and(Source2Operand, Source1Operand, DestinationRegister)]
	    )
	;
	    [and(Source1Operand, Source2Operand, DestinationRegister)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
and(Type, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[move(Source2Register, Source2Operand),
		 allocateTemporary(Source2Register),
		 and(DestinationRegister, Source1Register, Source2Operand),
		 free_temporary(Source2Register)]
	    ;
		[and(DestinationRegister, Source2Operand, Source1Operand)]
	    )
	;
	    [and(DestinationRegister, Source1Operand, Source2Operand)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
and(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[set(tint^Source1, Temporary1),
	 allocate_temporary(Temporary1),
	 and(Temporary1, Source2Register, DestinationRegister),
	 free_temporary(Temporary1),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
and(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[set(tint^Source2, Temporary2),
	 allocate_temporary(Temporary2),
	 and(Source1Register, Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
and(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[and(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
or(Type, Source1, Source2, Source1) -->>
	b_ea_to_i1_operand(Source2, Source2Operand),
	b_aea_to_i1_register(Source1, Source1Register),
	[orl(Source2Operand, Source1Register),
	 maybe_free_temporary(Source2Operand)],
	i1_operand_to_b_aea(Source1Register, Source1),
	[maybe_free_temporary(Source1Register)].
or(Type, Source1, Source2, Source2) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_aea_to_i1_register(Source2, Source2Register),
	[orl(Source1Operand, Source2Register),
	 maybe_free_temporary(Source1Operand)],
	i1_operand_to_b_aea(Source2Register, Source2),
	[maybe_free_temporary(Source2Register)].
or(Type, Source1, Source2, Destination) -->>
	b_ea_to_i1_register(Source1, Source1Register),
	( var(Source1Register) ->
	    DestinationRegister = Source1Register
	;
	    [movl(Source1Register, DestinationRegister),
	     maybe_allocate_temporary(DestinationRegister)]
	),
	b_ea_to_i1_operand(Source2, Source2Operand),
	[orl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if SPARC
or(Type, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source2Operand, Source2Register),
		 allocateTemporary(Source2Register),
		 or(Source1Register, Source2Operand, DestinationRegister),
		 free_temporary(Source2Register)]
	    ;
		[or(Source2Operand, Source1Operand, DestinationRegister)]
	    )
	;
	    [or(Source1Operand, Source2Operand, DestinationRegister)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
or(Type, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[move(Source2Register, Source2Operand),
		 allocateTemporary(Source2Register),
		 or(DestinationRegister, Source1Register, Source2Operand),
		 free_temporary(Source2Register)]
	    ;
		[or(DestinationRegister, Source2Operand, Source1Operand)]
	    )
	;
	    [or(DestinationRegister, Source1Operand, Source2Operand)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
or(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[set(tint^Source1, Temporary1),
	 allocate_temporary(Temporary1),
	 or(Temporary1, Source2Register, DestinationRegister),
	 free_temporary(Temporary1),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
or(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[set(tint^Source2, Temporary2),
	 allocate_temporary(Temporary2),
	 or(Source1Register, Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
or(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[or(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
xor(ti, Source1, Source2, Destination) -->>
	Source1 = tint^_, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[movl(Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_data_temporary(DestinationRegister),
	 eorl(Source1-tint, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
xor(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister),
	 eorl(Source2-tint, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
xor(ti, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	b_aea_to_i1_data_register(Source1, Source1Register),
	[eorl(Source1Register, Source2Register),
	 maybe_free_data_temporary(Source1Register),
	 addl(tint, Source2Register)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
xor(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_data_register(Source2, Source2Register),
	[eorl(Source2Register, DestinationRegister),
	 maybe_free_data_temporary(Source2Register),
	 addl(tint, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
xor(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source2, Source2Operand),
	[movl(Source2Operand, DestinationRegister),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	b_ea_to_i1_operand(Source1, Source1Operand),
	[eorl(Source1Operand, DestinationRegister),
	 maybe_free_temporary(Source1Operand)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if SPARC
xor(ti, Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_ea_to_i1_operand(Source1-tint, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source2Operand, Source2Register),
		 allocateTemporary(Source2Register),
		 xor(Source1Register, Source2Operand, DestinationRegister),
		 free_temporary(Source2Register)]
	    ;
		[xor(Source2Operand, Source1Operand, DestinationRegister)]
	    )
	;
	    [xor(Source1Operand, Source2Operand, DestinationRegister)]
	),

	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(ti, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_ea_to_i1_operand(Source2-tint, Source2Operand),
	b_ea_to_i1_operand(Source1, Source1Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source2Operand, Source2Register),
		 allocateTemporary(Source2Register),
		 xor(Source1Register, Source2Operand, DestinationRegister),
		 free_temporary(Source2Register)]
	    ;
		[xor(Source2Operand, Source1Operand, DestinationRegister)]
	    )
	;
	    [xor(Source1Operand, Source2Operand, DestinationRegister)]
	),

	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[xor(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 or(DestinationRegister, tint, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source1Operand, Source1Register),
		 allocate_temporary(Source1Register),
		 xor(Source1Register, Source2Register, DestinationRegister),
		 free_temporary(Source1Register)]
	    ;
		[xor(Source2Operand, Source1Operand, DestinationRegister)]
	    )
	;
	    [xor(Source1Operand, Source2Operand, DestinationRegister)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
xor(ti, Source1, Source2, Destination) -->>
	Source1 = tint^_, !,
	b_ea_to_i1_register(Source2, Source2Register),
	[xor(DestinationRegister, Source2Register, Source1-tint),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(ti, Source1, Source2, Destination) -->>
	Source2 = tint^_, !,
	b_ea_to_i1_register(Source1, Source1Register),
	[xor(DestinationRegister, Source1Register, Source2-tint),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(ti, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[xor(DestinationRegister, Source1Register, Source2Register),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addu(DestinationRegister, tint)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(nt, Source1, Source2, Destination) -->>
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[move(Source2Register, Source2Operand),
		 allocateTemporary(Source2Register),
		 xor(DestinationRegister, Source1Register, Source2Operand),
		 free_temporary(Source2Register)]
	    ;
		[xor(DestinationRegister, Source2Operand, Source1Operand)]
	    )
	;
	    [xor(DestinationRegister, Source1Operand, Source2Operand)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It need to look more like the above.
xor(Source1, Source2, Destination) -->>
	integer(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[set(tint^Source1-tint, Temporary1),
	 allocate_temporary(Temporary1),
	 xor(Temporary1, Source2Register, DestinationRegister),
	 free_temporary(Temporary1),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[set(tint^Source2-tint, Temporary2),
	 allocate_temporary(Temporary2),
	 xor(Source1Register, Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[xor(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addi(tint, DestinationRegister, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
not(ti, Source, Destination) -->>
	Mask is -1 << BITS_PER_DENUMERABLE_TAG,
	b_ea_to_i1_register(Source, SourceRegister),
	[movl(SourceRegister, DestinationRegister),
	 maybe_free_temporary(SourceRegister),
	 maybe_allocate_data_temporary(DestinationRegister),
	 eorl(Mask, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
not(nt, Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	[movl(SourceRegister, DestinationRegister),
	 maybe_free_temporary(SourceRegister),
	 maybe_allocate_data_temporary(DestinationRegister),
	 eorl(-1, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
not(ti, Source, Destination) -->>
	Mask is -1 << BITS_PER_DENUMERABLE_TAG,
	b_ea_to_i1_register(Source, SourceRegister),
	[xor(SourceRegister, Mask, DestinationRegister),
	 maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
not(nt, Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	[xor(SourceRegister, -1, DestinationRegister),
	 maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
not(ti, Source, Destination) -->>
	Mask is -1 << BITS_PER_DENUMERABLE_TAG,
	b_ea_to_i1_register(Source, SourceRegister),
	[xor(DestinationRegister, SourceRegister, Mask),
	 maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
not(nt, Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	[xor(DestinationRegister, SourceRegister, -1),
	 maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
This is old BAM style.  It needs to look more like the above.
not(Source, Destination) -->>
	Mask is -1 << BITS_PER_DENUMERABLE_TAG,
	b_aea_to_i1_register(Source, SourceRegister),
	[set(Mask, Temporary),
	 allocate_temporary(Temporary),
	 xor(SourceRegister, Temporary, DestinationRegister),
	 free_temporary(Temporary),
	 maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if FLOAT

# if PARISC

This is old BAM style.  It should be moved up to previous code and made to
look more like the other ports.  Also, it needs to be modified to round
the results, instead of truncating them.

fadd(Source1, Source2, Destination) -->>
	float(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source1, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fadd(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fadd(Source1, Source2, Destination) -->>
	float(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source2, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fadd(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fadd(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 stw(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 stw(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fadd(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].

fsub(Source1, Source2, Destination) -->>
	float(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source1, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fsub(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fsub(Source1, Source2, Destination) -->>
	float(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source2, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fsub(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fsub(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 stw(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 stw(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fsub(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].

fmul(Source1, Source2, Destination) -->>
	float(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source1, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fmpy(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fmul(Source1, Source2, Destination) -->>
	float(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source2, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fmpy(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fmul(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 stw(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 stw(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fmpy(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].

fdiv(Source1, Source2, Destination) -->>
	float(Source1), !,
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source1, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fdiv(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fdiv(Source1, Source2, Destination) -->>
	float(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 set(Source2, Temporary),
	 stw(Temporary, [h+word(1)]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fdiv(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
fdiv(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(-tflt, Source1Register, Temporary1),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary1),
	 stw(Temporary1, [h]),
	 free_temporary(Temporary1)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(-tflt, Source2Register, Temporary2),
	 maybe_free_temporary(Source2Register),
	 allocate_temporary(Temporary2),
	 stw(Temporary2, [h+word(1)]),
	 free_temporary(Temporary2),
	 fldws([h], f(0)),
	 fldws([h+word(1)], f(1)),
	 fdiv(f(0), f(1), f(2)),
	 fstws(f(2), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif


# if MC68020
i2f(Source, Destination) -->>
	b_ea_to_i1_operand(Source, SourceOperand),
	ord_register(integer, SourceOperand, Temporary1),
	[maybe_free_temporary(SourceOperand),
	 allocate_data_temporary(Temporary1),
	 fmovel(Temporary1, f(0)),
	 free_data_temporary(Temporary1),
	 fmoves(f(0), Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addl(tflt, Temporary2),
	 movl(Temporary2, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif

# if SPARC
i2f(Source, Destination) -->>
	b_ea_to_i1_operand(Source, SourceOperand),
	ord_register(integer, SourceOperand, Temporary1),
	[maybe_free_temporary(SourceOperand),
	 allocate_temporary(Temporary1),
	 st(Temporary1, [h]),
	 free_temporary(Temporary1),
	 ld([h], f(0)),
	 fitos(f(0), f(0)),
	 st(f(0), [h+word(1)]),
	 ld([h+word(1)], Temporary2),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[add(Temporary2, tflt, DestinationRegister),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif

# if MIPS
i2f(Source, Destination) -->>
	b_ea_to_i1_operand(Source, SourceOperand),
	ord_register(integer, SourceOperand, Temporary1),
	[maybe_free_temporary(SourceOperand),
	 allocate_temporary(Temporary1),
	 mtc1(Temporary1, f(0)),
	 free_temporary(Temporary1),
	 'cvt.s.w'(f(1), f(0)),
	 mfc1(Temporary2, f(1)),
	 allocate_temporary(Temporary2)],
	single_to_29(Temporary2),
	[addu(DestinationRegister, Temporary2, tflt),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif

# if PARISC
Result should be rounded, not truncated as at present.
i2f(Source, Destination) -->>
	b_ea_to_i1_operand(Source, SourceOperand),
	ord_register(integer, SourceOperand, Temporary),
	[maybe_free_temporary(SourceOperand),
	 allocate_temporary(Temporary),
	 stw(Temporary, [h]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fcnvxf(f(0), f(0)),
	 fstws(f(0), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 depi(tflt, 31, BITS_PER_FLOAT_TAG, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif


# if MC68020
f2i(Source, Destination) -->>
	( Source = tflt^_ ->
	    b_ea_to_i1_register(Source-tflt, Temporary)
	;
	    b_aea_to_i1_register(Source, SourceRegister),
	    [movl(SourceRegister, Temporary),
	     maybe_free_temporary(SourceRegister),
	     allocate_temporary(Temporary),
	     subl(tflt, Temporary)]
	),
	[fintrzs(Temporary, f(0)),
	 maybe_free_temporary(Temporary),
	 fmovel(f(0), DestinationRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
# endif

# if SPARC
f2i(Source, Destination) -->>
	( Source = tflt^_ ->
	    b_ea_to_i1_register(Source-tflt, Temporary)
	;
	    b_aea_to_i1_register(Source, SourceRegister),
	    [xor(SourceRegister, tflt, Temporary),
	     maybe_free_temporary(SourceRegister),
	     allocate_temporary(Temporary)]
	),
	[st(Temporary, [h]),
	 maybe_free_temporary(Temporary),
	 ld([h], f(0)),
	 fstoi(f(0), f(0)),
	 st(f(0), [h]),
	 ld([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif

# if MIPS
f2i(Source, Destination) -->>
	( Source = tflt^_ ->
	    b_ea_to_i1_register(Source-tflt, Temporary)
	;
	    b_aea_to_i1_register(Source, SourceRegister),
	    [xor(Temporary, SourceRegister, tflt),
	     maybe_free_temporary(SourceRegister),
	     allocate_temporary(Temporary)]
	),
	[mtc1(Temporary, f(0)),
	 'trunc.w.s'(f(1), f(0), Temporary),
	 maybe_free_temporary(Temporary),
	 mfc1(DestinationRegister, f(1)),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif

# if PARISC
f2i(Source, Destination) -->>
	( Source = tflt^_ ->
	    b_ea_to_i1_register(Source-tflt, Temporary)
	;
	    b_aea_to_i1_register(Source, SourceRegister),
	    [addi(-tflt, SourceRegister, Temporary),
	     maybe_free_temporary(SourceRegister),
	     allocate_temporary(Temporary)]
	),
	[stw(Temporary, [h]),
	 free_temporary(Temporary),
	 fldws([h], f(0)),
	 fcnvfx(f(0), f(0)),
	 fstws(f(0), [h]),
	 ldw([h], DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	val_register(tint, DestinationRegister, DestinationRegister),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif
#endif


#if PARISC
These are old BAM style.  They need to be combined with the tagged versions
and made to look like the other ports.

add_nt(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[addi(Source2, Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
add_nt(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[add(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].

sub_nt(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	MSource2 is -Source2,
	[addi(MSource2, Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
sub_nt(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[sub(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].

and_nt(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[set(Source2, Temporary2),
	 allocate_temporary(Temporary2),
	 and(Source1Register, Temporary2, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
and_nt(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[and(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].

or_nt(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[set(Source2, Temporary2),
	 allocate_temporary(Temporary2),
	 or(Source1Register, Temporary2, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
or_nt(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[or(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].

xor_nt(Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[set(Source2, Temporary2),
	 allocate_temporary(Temporary2),
	 xor(Source1Register, Temporary2, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 free_temporary(Temporary2),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
xor_nt(Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	[xor(Source1Register, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
ord(integer, Source, Destination) -->>
	Source = tint^Integer, !,
	b_immediate_to_i1_operand(Integer, SourceOperand),
	i1_operand_to_b_aea(SourceOperand, Destination),
	[maybe_free_temporary(SourceOperand)].
ord(atom, Source, Destination) -->>
	symbol(Source), !,
	[movl(ord(atom, Source), DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
ord(arity, Source, Destination) -->>
	symbol(Source, Arity), !,
	i1_operand_to_b_aea(Arity, Destination).
ord(Mode, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	ord_register(Mode, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
ord(integer, Source, Destination) -->>
	Source = tint^Integer, !,
	b_immediate_to_i1_operand(Integer, SourceOperand),
	i1_operand_to_b_aea(SourceOperand, Destination),
	[maybe_free_temporary(SourceOperand)].
ord(atom, Source, Destination) -->>
	symbol(Source), !,
	[set(ord(atom, Source), DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
ord(arity, Source, Destination) -->>
	symbol(Source, Arity), !,
	i1_operand_to_b_aea(Arity, Destination).
ord(Mode, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	ord_register(Mode, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
ord(integer, Source, Destination) -->>
	Source = tint^Integer, !,
	[li(DestinationRegister, Integer),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
ord(atom, Source, Destination) -->>
	symbol(Source), !,
	[li(DestinationRegister, ord(atom, Source)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
ord(arity, Source, Destination) -->>
	symbol(Source, Arity), !,
	i1_operand_to_b_aea(Arity, Destination).
ord(Mode, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	ord_register(Mode, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
ord(integer, Source, Destination) -->>
	Source = tint^Integer, !,
	b_immediate_to_i1_operand(Integer, SourceOperand),
	i1_operand_to_b_aea(SourceOperand, Destination),
	[maybe_free_temporary(SourceOperand)].
ord(atom, Source, Destination) -->>
	symbol(Source), !,
	[set(ord(atom, Source), DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
ord(arity, Source, Destination) -->>
	symbol(Source, Arity), !,
	i1_operand_to_b_aea(Arity, Destination).
ord(Mode, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	ord_register(Mode, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
val(tint, Source, Destination) -->>
	integer(Source), !,
	b_ea_to_i1_operand(tint^Source, SourceOperand),
	i1_operand_to_b_aea(SourceOperand, Destination).
val(tint, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	val_register(tint, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
val(tint, Source, Destination) -->>
	integer(Source), !,
	b_immediate_to_i1_operand(tint^Source, SourceOperand),
	i1_operand_to_b_aea(SourceOperand, Destination),
	[maybe_free_temporary(ourceOperand)].
val(tint, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	val_register(tint, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
val(tint, Source, Destination) -->>
	integer(Source), !,
	b_ea_to_i1_operand(tint^Source, SourceOperand),
	i1_operand_to_b_aea(SourceOperand, Destination).
val(tint, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	val_register(tint, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
val(tint, Source, Destination) -->>
	integer(Source), !,
	b_ea_to_i1_operand(tint^Source, SourceOperand),
	i1_operand_to_b_aea(SourceOperand, Destination).
val(tint, Source, Destination) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	val_register(tint, SourceRegister, DestinationRegister),
	[maybe_free_temporary(SourceRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), integer(Source2), !,
	[movl(val(tatm, Source1, Source2), DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Source2) -->>
	integer(Source1), !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	Intermediate is Source1 << BITS_PER_SYMBOL_ARITY,
	[addl(Intermediate, Source2Register),
	 lsll(BITS_PER_DENUMERABLE_TAG, Source2Register),
	 addl(tatm, Source2Register)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), !,
	Intermediate is Source1 << BITS_PER_SYMBOL_ARITY,
	[movl(Intermediate, DestinationRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addl(Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 lsll(BITS_PER_DENUMERABLE_TAG, DestinationRegister),
	 addl(tatm, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister),
	 lsll(BITS_PER_SYMBOL_ARITY, DestinationRegister),
	 addl(Source2, DestinationRegister),
	 lsll(BITS_PER_DENUMERABLE_TAG, DestinationRegister),
	 addl(tatm, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Source2) -->> !,
	b_aea_to_i1_data_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_data_temporary(Temporary),
	 lsll(BITS_PER_SYMBOL_ARITY, Temporary),
	 addl(Temporary, Source2Register),
	 free_data_temporary(Temporary),
	 lsll(BITS_PER_DENUMERABLE_TAG, Source2Register),
	 addl(tatm, Source2Register)],
	i1_data_register_to_b_aea(Source2Register, Source2),
	[maybe_free_data_temporary(Source2Register)].
val(tatm, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_data_temporary(DestinationRegister),
	 lsll(BITS_PER_SYMBOL_ARITY, DestinationRegister)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addl(Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 lsll(BITS_PER_DENUMERABLE_TAG, DestinationRegister),
	 addl(tatm, DestinationRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), integer(Source2), !,
	[set(val(tatm, Source1, Source2), DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), !,
	Intermediate is Source1 << BITS_PER_SYMBOL_ARITY,
	b_aea_to_i1_register(Source2, Source2Register),
	[add(Source2Register, Intermediate, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 sll(DestinationRegister, BITS_PER_DENUMERABLE_TAG,
	     DestinationRegister),
	 or(DestinationRegister, tatm, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[sll(Source1Register, BITS_PER_SYMBOL_ARITY, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 add(DestinationRegister, Source2, DestinationRegister),
	 sll(DestinationRegister, BITS_PER_DENUMERABLE_TAG,
             DestinationRegister),
	 or(DestinationRegister, tatm, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[sll(Source1Register, BITS_PER_SYMBOL_ARITY, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Source2, Source2Register),
	[add(Temporary, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister),
	 sll(DestinationRegister, BITS_PER_DENUMERABLE_TAG,
             DestinationRegister),
	 or(DestinationRegister, tatm, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MIPS
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), integer(Source2), !,
	[li(DestinationRegister, val(tatm, Source1, Source2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), !,
	Intermediate is Source1 << BITS_PER_SYMBOL_ARITY,
	b_aea_to_i1_register(Source2, Source2Register),
	[addu(DestinationRegister, Source2Register, Intermediate),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 sll(DestinationRegister, BITS_PER_DENUMERABLE_TAG),
	 addu(DestinationRegister, tatm)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[sll(DestinationRegister, Source1Register, BITS_PER_SYMBOL_ARITY),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addu(DestinationRegister, Source2),
	 sll(DestinationRegister, BITS_PER_DENUMERABLE_TAG),
	 addu(DestinationRegister, tatm)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[sll(Temporary, Source1Register, BITS_PER_SYMBOL_ARITY),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addu(DestinationRegister, Temporary, Source2Register),
	 maybe_free_temporary(Source2Register),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister),
	 sll(DestinationRegister, BITS_PER_DENUMERABLE_TAG),
	 addu(DestinationRegister, tatm)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), integer(Source2), !,
	[set(val(tatm, Source1, Source2), DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), !,
	Intermediate is Source1 << BITS_PER_SYMBOL_ARITY,
	Specifier is 31 - BITS_PER_DENUMERABLE_TAG,
	b_aea_to_i1_register(Source2, Source2Register),
	[addi(Intermediate, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 zdep(DestinationRegister, Specifier, Specifier, DestinationRegister),
	 addi(tatm, DestinationRegister, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source2), !,
	Specifier is 31 - BITS_PER_SYMBOL_ARITY,
	Specifier2 is 31 - BITS_PER_DENUMERABLE_TAG,
	b_aea_to_i1_register(Source1, Source1Register),
	[zdep(Source1Register, Specifier, Specifier, DestinationRegister),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addi(Source2, DestinationRegister, DestinationRegister),
	 zdep(DestinationRegister, Specifier2, Specifier2,
		DestinationRegister),
	 addi(tatm, DestinationRegister, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	Specifier is 31 - BITS_PER_SYMBOL_ARITY,
	Specifier2 is 31 - BITS_PER_DENUMERABLE_TAG,
	b_aea_to_i1_register(Source1, Source1Register),
	[zdep(Source1Register, Specifier, Specifier, Temporary),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Source2, Source2Register),
	[add(Temporary, Source2Register, DestinationRegister),
	 maybe_free_temporary(Source2Register),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister),
	 zdep(DestinationRegister, Specifier2, Specifier2,
             DestinationRegister),
	 addi(tatm, DestinationRegister, DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020
ord_register(integer, SourceRegister, DestinationRegister) -->> !,
	[movl(SourceRegister, DestinationRegister),
	 asrl(BITS_PER_DENUMERABLE_TAG, DestinationRegister)].
ord_register(atom, SourceRegister, DestinationRegister) -->> !,
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	[movl(SourceRegister, DestinationRegister),
	 lsrl(Specifier, DestinationRegister)].
ord_register(arity, SourceRegister, DestinationRegister) -->>
	[movl(SourceRegister, DestinationRegister),
	 andl(SYMBOL_ARITY_MASK, DestinationRegister),
	 lsrl(BITS_PER_DENUMERABLE_TAG, DestinationRegister)].
#endif

#if SPARC
ord_register(integer, SourceRegister, DestinationRegister) -->>
	nonvar(SourceRegister), SourceRegister = tint^Integer, !,
	[set(Integer, DestinationRegister)].
ord_register(integer, SourceRegister, DestinationRegister) -->> !,
	[sra(SourceRegister, BITS_PER_DENUMERABLE_TAG, DestinationRegister)].
ord_register(atom, SourceRegister, DestinationRegister) -->> !,
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	[srl(SourceRegister, Specifier, DestinationRegister)].
ord_register(arity, SourceRegister, DestinationRegister) -->>
	[and(SourceRegister, SYMBOL_ARITY_MASK, DestinationRegister),
	 srl(DestinationRegister, BITS_PER_DENUMERABLE_TAG,
             DestinationRegister)].
#endif

#if MIPS
ord_register(integer, SourceRegister, DestinationRegister) -->> !,
	[sra(DestinationRegister, SourceRegister, BITS_PER_DENUMERABLE_TAG)].
ord_register(atom, SourceRegister, DestinationRegister) -->> !,
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	[srl(DestinationRegister, SourceRegister, Specifier)].
ord_register(arity, SourceRegister, DestinationRegister) -->>
	[and(DestinationRegister, SourceRegister, SYMBOL_ARITY_MASK),
	 srl(DestinationRegister, BITS_PER_DENUMERABLE_TAG)].
#endif

#if PARISC
ord_register(integer, SourceRegister, DestinationRegister) -->> !,
	Specifier is 31 - BITS_PER_DENUMERABLE_TAG,
	[extrs(SourceRegister, Specifier, Specifier, DestinationRegister)].
ord_register(atom, SourceRegister, DestinationRegister) -->> !,
	Specifier is 31 - BITS_PER_SYMBOL_ARITY - BITS_PER_DENUMERABLE_TAG,
	[extru(SourceRegister, Specifier, Specifier, DestinationRegister)].
ord_register(arity, SourceRegister, DestinationRegister) -->>
	Specifier is 31 - BITS_PER_DENUMERABLE_TAG,
	[extru(SourceRegister, Specifier, BITS_PER_SYMBOL_ARITY,
             DestinationRegister)].
#endif

#if MC68020
val_register(tint, SourceRegister, DestinationRegister) -->>
	[movl(SourceRegister, DestinationRegister),
	 lsll(BITS_PER_DENUMERABLE_TAG, DestinationRegister),
	 addl(tint, DestinationRegister)].
#endif

#if SPARC
val_register(tint, SourceRegister, DestinationRegister) -->>
	[sll(SourceRegister, BITS_PER_DENUMERABLE_TAG, DestinationRegister),
	 or(DestinationRegister, tint, DestinationRegister)].
#endif

#if MIPS
val_register(tint, SourceRegister, DestinationRegister) -->>
	[sll(DestinationRegister, SourceRegister, BITS_PER_DENUMERABLE_TAG),
	 addu(DestinationRegister, tint)].
#endif

#if PARISC
val_register(tint, SourceRegister, DestinationRegister) -->>
	Specifier is 31 - BITS_PER_DENUMERABLE_TAG,
	[zdep(SourceRegister, Specifier, Specifier, DestinationRegister),
	 addi(tint, DestinationRegister, DestinationRegister)].
#endif


#if FLOAT
# if MC68020
single_to_29(dt(0)) -->> !,
	[lea(Label, tcp),
	 jmp(single_to_29),
	 label(Label)].
single_to_29(SourceRegister) -->>
	[movl(SourceRegister, dt(0)),
	 allocate_data_temporary(dt(0)),
	 lea(Label, tcp),
	 jmp(single_to_29),
	 label(Label),
	 movl(dt(0), SourceRegister),
	 free_data_temporary(dt(0))].
# endif

# if SPARC
single_to_29(t(0)) -->> !,
	[sethi(hi(single_to_29), tcp),
	 jmpl(tcp+lo(single_to_29), tcp),
	 nop].
single_to_29(SourceRegister) -->>
	[sethi(hi(single_to_29), tcp),
	 jmpl(tcp+lo(single_to_29), tcp),
	 mov(SourceRegister, t(0)),
	 allocate_temporary(t(0)),
	 mov(t(0),SourceRegister),
	 free_temporary(t(0))].
# endif

# if MIPS
single_to_29(t(0)) -->> !,
	[la(tcp, Label),
	 j(single_to_29),
	 label(Label)].
single_to_29(SourceRegister) -->>
	[move(t(0), SourceRegister),
	 allocate_temporary(t(0)),
	 la(tcp, Label),
	 j(single_to_29),
	 label(Label),
	 move(SourceRegister, t(0)),
	 free_temporary(t(0))].
# endif

# if PARISC
This needs to be filled in
# endif
#endif
