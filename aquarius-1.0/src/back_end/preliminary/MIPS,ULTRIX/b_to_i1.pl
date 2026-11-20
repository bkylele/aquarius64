 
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
pred_info( b_ea_to_i1_operand,                       2, [state,dcg]).
pred_info( b_ea_to_i1_register,                      2, [state,dcg]).
pred_info( b_immediate_to_i1_operand,                2, [state,dcg]).
pred_info( b_aea_to_i1_register,                     2, [state,dcg]).
pred_info( b_register_to_i1_register,                2, [state,dcg]).
pred_info( b_indirect_to_i1_register,                2, [state,dcg]).
pred_info( i1_operand_to_b_aea,                      2, [state,dcg]).
pred_info( i1_operand_to_b_register,                 2, [state,dcg]).
pred_info( i1_register_to_b_indirect,                2, [state,dcg]).
pred_info( add,              4, [state,dcg]).
pred_info( adda,             3, [state,dcg]).
pred_info( allocate,         1, [state,dcg]).
pred_info( and,              4, [state,dcg]).
pred_info( call,             1, [state,dcg]).
pred_info( choice,           3, [state,dcg]).
pred_info( cut,              1, [state,dcg]).
pred_info( deallocate,       1, [state,dcg]).
pred_info( deref,            2, [state,dcg]).
pred_info( div,              4, [state,dcg]).
pred_info( entry,            2, [state,dcg]).
pred_info( equal,            5, [state,dcg]).
pred_info( f2i,              2, [state,dcg]).
pred_info( fail,             0, [state,dcg]).
pred_info( hash,             3, [state,dcg]).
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
pred_info( queue_sda,        2, [state,dcg]).
pred_info( return,           0, [state,dcg]).
pred_info( simple_call,      1, [state,dcg]).
pred_info( simple_procedure, 1, [state,dcg]).
pred_info( simple_return,    0, [state,dcg]).
pred_info( sll,              4, [state,dcg]).
pred_info( sra,              4, [state,dcg]).
pred_info( step,             0, [state,dcg]).
pred_info( sub,              4, [state,dcg]).
pred_info( switch,           5, [state,dcg]).
pred_info( test,             4, [state,dcg]).
pred_info( trail,            1, [state,dcg]).
pred_info( trail_bda,        1, [state,dcg]).
pred_info( unify,            5, [state,dcg]).
pred_info( unify_atomic,     3, [state,dcg]).
pred_info( val,              3, [state,dcg]).
pred_info( val,              4, [state,dcg]).
pred_info( xor,              4, [state,dcg]).
b_to_i1(B_items, I1_items) :-
	b_to_i1(B_items, []+[0|0], I1_items, []).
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
	Log2Size is Log2Size0 + 2 + 1.
next_power_of_two(I, J) :-
	I1 is I-1,
	next_power_of_two(I1, 0, J).
next_power_of_two(0, J, J) :- !.
next_power_of_two(I, J, K) :-
	I1 is I >> 1,
	J1 is J + 1,
	next_power_of_two(I1, J1, K).
b_to_i1(Inst, Insts, Insts) -->> {var(Inst)}, !,
	fatal('variable instruction').
b_to_i1(deref(Source, Destination), Insts, Insts) -->> !,
	deref(Source, Destination).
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
b_to_i1(hash(Type, Source, Pairs), Insts, Insts) -->> !,
	hash(Type, Source, Pairs).
b_to_i1(switch(Tag, Source, VarAddress, TagAddress, OtherAddress),
	    Insts, Insts) -->> !,
	switch(Tag, Source, VarAddress, TagAddress, OtherAddress).
b_to_i1(test(Condition, Tag, Source, Address), Insts, Insts) -->> !,
	test(Condition, Tag, Source, Address).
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
	procedure(Procedure).
b_to_i1(entry(Procedure, ActiveRegs), Insts, Insts) -->> !,
	entry(Procedure, ActiveRegs).
b_to_i1(simple_procedure(Procedure), Insts, Insts) -->> !,
	simple_procedure(Procedure).
b_to_i1(label(Label), Insts, Insts) -->> !,
	label(Label).
b_to_i1(pragma(Pragma), Insts, Insts) -->> !,
	pragma(Pragma).
b_to_i1(trail_bda(Source), Insts, Insts) -->> !,
	trail_bda(Source).
b_to_i1(queue_sda(Source1, Source2), Insts, Insts) -->> !,
	queue_sda(Source1, Source2).
b_to_i1(step, Insts, Insts) -->> !,
	step.
b_to_i1(jump_ind(Source), Insts, Insts) -->> !,
	jump_ind(Source).
b_to_i1(ord(Specifier, Source, Destination), Insts, Insts) -->> !,
	ord(Specifier, Source, Destination).
b_to_i1(val(Tag, Source, Destination), Insts, Insts) -->> !,
	val(Tag, Source, Destination).
b_to_i1(val(Tag, Source1, Source2, Destination), Insts, Insts) -->> !,
	val(Tag, Source1, Source2, Destination).
get_denumerable_tag(SourceRegister, Temporary) -->
	[and(Temporary, SourceRegister, 15)].
get_float_tag(SourceRegister, Temporary) -->
	[and(Temporary, SourceRegister, 7)].
get_pointer_tag(SourceRegister, Temporary) -->
	[and(Temporary, SourceRegister, 3)].
remove_pointer_tag(SourceRegister, Temporary) -->
	[srl(Temporary, SourceRegister, 2),
	 sll(Temporary, 2)].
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
b_ea_to_i1_register(B_Operand, I1_Register) -->>
	b_ea_to_i1_operand(B_Operand, I1_Operand),
	( i1_immediate(I1_Operand), !,
	    [maybe_allocate_temporary(I1_Register),
	     li(I1_Register, I1_Operand)]
	;
	    I1_Register = I1_Operand
	).
b_ea_to_i1_operand(tint^0, tag(tint)) -->> !.
b_ea_to_i1_operand(tatm^[], tag(tatm)) -->> !.
b_ea_to_i1_operand(0, tag(tvar)) -->> !.
b_ea_to_i1_operand(B_Operand, I1_Operand) -->>
	b_immediate_to_i1_operand(B_Operand, I1_Operand), !.
b_ea_to_i1_operand(B_Operand, I1_Operand) -->>
	b_aea_to_i1_register(B_Operand, I1_Operand).
b_immediate_to_i1_operand(tint^B_Immediate, tint^B_Immediate) -->>
	!.
b_immediate_to_i1_operand(tint^B_Immediate-tint, tint^B_Immediate-tint) -->>
	!.
b_immediate_to_i1_operand(tatm^[], tatm^[]) -->> !.
b_immediate_to_i1_operand(B_Immediate, B_Immediate) -->>
	integer(B_Immediate),
	!.
b_immediate_to_i1_operand(B_Immediate, I1_Register) -->>
	b_immediate_to_i1_immediate(B_Immediate, I1_Immediate), !,
	[li(I1_Register, I1_Immediate),
	 maybe_allocate_temporary(I1_Register)].
i1_immediate(Int) :- integer(Int), !.
i1_immediate(Operand) :- nonvar(Operand), Operand = tint^_, !.
i1_immediate(Operand) :- nonvar(Operand), Operand = tatm^_, !.
b_immediate_to_i1_immediate(Integer, Integer) :-
	integer(Integer), !.
b_immediate_to_i1_immediate(tflt^Float, tflt^Float) :-
	float(Float), !.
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
	I =< 7, !.
b_register_to_i1_register(r(I), I1_register) -->>
	nonnegative(I),
	I =< 7, !,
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
b_indirect_to_i1_register([B_register+Offset], I1_register) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset < 8192, !,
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
	  ( Offset < 8192, !,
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
	  ( Offset =< 8192, !,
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
	  ( Offset =< 8192, !,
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
i1_operand_to_b_aea(I1_operand, B_register) -->>
	b_register(B_register), !,
	i1_operand_to_b_register(I1_operand, B_register).
i1_operand_to_b_aea(I1_operand, B_indirect) -->>
	( i1_immediate(I1_operand) ->
	    [allocate_temporary(Temporary),
	    li(Temporary, I1_operand)],
	    i1_register_to_b_indirect(Temporary, B_indirect),
	    [free_temporary(Temporary)]
	;
	    i1_register_to_b_indirect(I1_operand, B_indirect)
	).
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
	I =< 7, !.
i1_operand_to_b_register(I1_operand, r(I)) -->>
	nonnegative(I),
	I =< 7, !,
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
i1_register_to_b_indirect(I1_register, [B_register+Offset]) -->> !,
	b_register_to_i1_register(B_register, I1_register1),
	( tag_available(B_register, Tag), !,
	  ( Offset < 8192, !,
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
	  ( Offset < 8192, !,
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
	  ( Offset =< 8192, !,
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
	  ( Offset =< 8192, !,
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
declare_tag(Register, Tag, Tags0+PushTermData, Tags+PushTermData) :-
	insert_element(Tags0, Register-Tag, Tags).
tag_available( r(h), 0, Tags, Tags) :- !.
tag_available(Register, Tag, Tags+PushTermData, Tags+PushTermData) :-
	search_element(Tags, Register-Tag).
clear_tags(_+PushTermData, []+PushTermData).
store_push_term_data(HOffset, Size, Tags+_, Tags+[HOffset|Size]).
fetch_push_term_data(HOffset, Size, Tags+[HOffset|Size], Tags+[HOffset|Size]).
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
float_tag(tflt).
