acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).
pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_ea_to_i1_operand,        2, [state,dcg]).
pred_info( b_ea_to_i1_register,       2, [state,dcg]).
pred_info( b_immediate_to_i1_operand, 2, [state,dcg]).
pred_info( i1_operand_to_b_aea,       2, [state,dcg]).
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
not(ti, Source, Destination) -->>
	Mask is -1 << 4,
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
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), integer(Source2), !,
	[li(DestinationRegister, val(tatm, Source1, Source2)),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source1), !,
	Intermediate is Source1 << 8,
	b_aea_to_i1_register(Source2, Source2Register),
	[addu(DestinationRegister, Source2Register, Intermediate),
	 maybe_free_temporary(Source2Register),
	 maybe_allocate_temporary(DestinationRegister),
	 sll(DestinationRegister, 4),
	 addu(DestinationRegister, tatm)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	integer(Source2), !,
	b_aea_to_i1_register(Source1, Source1Register),
	[sll(DestinationRegister, Source1Register, 8),
	 maybe_free_temporary(Source1Register),
	 maybe_allocate_temporary(DestinationRegister),
	 addu(DestinationRegister, Source2),
	 sll(DestinationRegister, 4),
	 addu(DestinationRegister, tatm)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
val(tatm, Source1, Source2, Destination) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	[sll(Temporary, Source1Register, 8),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Source2, Source2Register),
	[addu(DestinationRegister, Temporary, Source2Register),
	 maybe_free_temporary(Source2Register),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister),
	 sll(DestinationRegister, 4),
	 addu(DestinationRegister, tatm)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
ord_register(integer, SourceRegister, DestinationRegister) -->> !,
	[sra(DestinationRegister, SourceRegister, 4)].
ord_register(atom, SourceRegister, DestinationRegister) -->> !,
	Specifier is 8+4,
	[srl(DestinationRegister, SourceRegister, Specifier)].
ord_register(arity, SourceRegister, DestinationRegister) -->>
	[and(DestinationRegister, SourceRegister, 4080),
	 srl(DestinationRegister, 4)].
val_register(tint, SourceRegister, DestinationRegister) -->>
	[sll(DestinationRegister, SourceRegister, 4),
	 addu(DestinationRegister, tint)].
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
