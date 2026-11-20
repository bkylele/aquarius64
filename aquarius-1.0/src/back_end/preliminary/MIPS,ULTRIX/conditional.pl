acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).
pred_info( get_denumerable_tag, 2, [dcg]).
pred_info( get_float_tag,       2, [dcg]).
pred_info( get_pointer_tag,     2, [dcg]).
pred_info( ord_register,        3, [dcg]).
pred_info( simple_call,         1, [state,dcg]).
pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_ea_to_i1_operand,        2, [state,dcg]).
pred_info( b_ea_to_i1_register,       2, [state,dcg]).
pred_info( b_immediate_to_i1_operand, 2, [state,dcg]).
pred_info( b_register_to_i1_register, 2, [state,dcg]).
pred_info( i1_operand_to_b_register,  2, [state,dcg]).
pred_info( hash,              3, [state,dcg]).
pred_info( switch,            5, [state,dcg]).
pred_info( test,              4, [state,dcg]).
pred_info( jump,              5, [state,dcg]).
pred_info( choice,            3, [state,dcg]).
pred_info( cut,               1, [state,dcg]).
pred_info( fail,              0, [state,dcg]).
pred_info( probe_hash_table,  2, [dcg]).
pred_info( save_arguments,    2, [dcg]).
pred_info( save_arguments,    3, [dcg]).
pred_info( restore_arguments, 1, [dcg]).
pred_info( restore_arguments, 3, [dcg]).
hash(denumerable, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+2,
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
hash(float, Source, Pairs) -->>
	hash_table_size(NumberOfPairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+2,
	b_ea_to_i1_register(Source, SourceRegister),
	[sra(Temporary2, SourceRegister, 3),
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
hash(structure, Source, Pairs) -->>
	hash_table_size(Pairs, Log2Size),
	Mask is ( 1 << (Log2Size - 2) ) - 1,
	Specifier is 1+2,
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
switch(Tag, Source, VarAddress, TagAddress, OtherAddress) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	get_pointer_tag(SourceRegister, Temporary),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary),
	 beq(Temporary, tag(Tag), TagAddress),
	 beq(Temporary, tag(tvar), VarAddress),
	 free_temporary(Temporary),
	 j(OtherAddress)].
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
cut(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	i1_operand_to_b_register(SourceRegister, r(b)),
	[maybe_free_temporary(SourceRegister),
	 lw(hb, b-word(6))].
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
	                       8 ) - 1 ,
	[
	 sw(sda_queue_next, b+(word(ChoicePointSize)-
	                       word(7))),
	 sw(h, b+(word(ChoicePointSize)-word(6))),
	 sw(tr, b+(word(ChoicePointSize)-word(5))),
	 sw(e, b+(word(ChoicePointSize)-word(4))),
	 sw(cp, b+(word(ChoicePointSize)-word(3))),
	 sw(Temporary1, b+(word(ChoicePointSize)-word(2))),
	 free_temporary(Temporary1),
	 la(Temporary2, Address),
	 allocate_temporary(Temporary2),
	 sw(Temporary2, b+(word(ChoicePointSize)-
	                   word(1))),
	 free_temporary(Temporary2),
	 addu(b, word(ChoicePointSize)),
	 move(hb, h)].
choice(I/N, Arguments, Address) -->>
	I < N, !,
	restore_arguments(Arguments),
	[la(Temporary, Address),
	 allocate_temporary(Temporary),
	 sw(Temporary, b-word(1)),
	 free_temporary(Temporary)].
choice(N/N, Arguments, fail) -->>
	restore_arguments(Arguments),
	[lw(b, b-word(2)),
	 lw(hb, b-word(6))].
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
restore_arguments(Arguments) -->>
	length(Arguments, NumberOfArguments),
	FirstArgOffset is 8 +
	                   NumberOfArguments - 1 ,
	restore_arguments(Arguments, FirstArgOffset, 0).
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
fail -->>
	[j(fail)].
arithmetic_condition(eq).
arithmetic_condition(ne).
arithmetic_condition(lts).
arithmetic_condition(ges).
arithmetic_condition(gts).
arithmetic_condition(les).
equality_condition(eq).
equality_condition(ne).
