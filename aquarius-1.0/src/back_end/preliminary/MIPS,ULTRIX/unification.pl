acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).
pred_info( get_denumerable_tag, 2, [dcg]).
pred_info( get_float_tag,       2, [dcg]).
pred_info( get_pointer_tag,     2, [dcg]).
pred_info( remove_pointer_tag,  2, [dcg]).
pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_ea_to_i1_operand,        2, [state,dcg]).
pred_info( b_ea_to_i1_register,       2, [state,dcg]).
pred_info( b_immediate_to_i1_operand, 2, [state,dcg]).
pred_info( i1_operand_to_b_aea,       2, [state,dcg]).
pred_info( b_register_to_i1_register, 2, [state,dcg]).
pred_info( i1_operand_to_b_register,  2, [state,dcg]).
pred_info( tag_available,        2, [state]).
pred_info( fetch_push_term_data, 2, [state]).
pred_info( store_push_term_data, 2, [state]).
pred_info( pragma,             1, [state,dcg]).
pred_info( deref,              2, [state,dcg]).
pred_info( unify,              5, [state,dcg]).
pred_info( trail,              1, [state,dcg]).
pred_info( trail_register,     1, [state,dcg]).
pred_info( unify_atomic,       3, [state,dcg]).
pred_info( equal,              5, [state,dcg]).
pred_info( move,               2, [state,dcg]).
pred_info( push,               3, [state,dcg]).
pred_info( adda,               3, [state,dcg]).
pred_info( pad,                1, [state,dcg]).
pred_info( trail_bda,          1, [state,dcg]).
pred_info( queue_sda,          2, [state,dcg]).
pred_info( step,               0, [state,dcg]).
pred_info( unify,              4, [state,dcg]).
pred_info( general_unify,      2, [state,dcg]).
pred_info( push_1,             3, [state,dcg]).
pred_info( scale_displacement, 2, [dcg]).
deref(Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	( Destination == Source, !,
	   WorkRegister = SourceRegister
	; var(SourceRegister), !,
	   WorkRegister = SourceRegister
	; [move(WorkRegister, SourceRegister),
	   maybe_allocate_temporary(WorkRegister)]
	),
	[label(Label1)],
	get_pointer_tag(WorkRegister, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label2),
	 lw(Temporary, WorkRegister-tvar),
	 noreorder,
	 bne(Temporary, WorkRegister, Label1),
	 move(WorkRegister, Temporary),
	 free_temporary(Temporary),
	 reorder,
	 label(Label2)],
	i1_operand_to_b_aea(WorkRegister, Destination),
	[maybe_free_temporary(WorkRegister)].
equal(Source1, Source2, Address, Insts1, Insts2) -->>
	Insts2 = Insts1,
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[li(Source2Register, Source2Operand),
		 allocate_temporary(Source2Register)],
		[bne(Source2Register, Source1Operand, Address)],
		[free_temporary(Source2Register)]
	    ; % \+ i1_immediate(Source2Operand) ->
		[bne(Source2Operand, Source1Operand, Address)]
	    )
	; % \+ i1_immediate(Source1Operand) ->
	    [bne(Source1Operand, Source2Operand, Address)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)].
unify(Source1, Source2, Mode1, Mode2, fail) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	( Mode1 == nonvar, !,
	  ( Mode2 == nonvar, !,
	    unify(nonvar, nonvar, Source1Register, Source2Register)
	  ; Mode2 == var, !,
	    unify(nonvar, var, Source1Register, Source2Register)
	  ; % Mode2 == any,
	    unify(nonvar, any, Source1Register, Source2Register)
	  )
	; Mode1 == var, !,
	  ( Mode2 == nonvar, !,
	    unify(nonvar, var, Source2Register, Source1Register)
	  ; Mode2 == var, !,
	    unify(var, var, Source1Register, Source2Register)
	  ; % Mode2 == any,
	    unify(var, any, Source1Register, Source2Register)
	  )
	; % Mode1 == any,
	  ( Mode2 == nonvar, !,
	    unify(nonvar, any, Source2Register, Source1Register)
	  ; Mode2 == var, !,
	    unify(var, any, Source2Register, Source1Register)
	  ; % Mode2 == any,
	    unify(any, any, Source1Register, Source2Register)
	  )
	),
	[maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register)].
unify(nonvar, nonvar, Source1Register, Source2Register) -->> !,
	general_unify(Source1Register, Source2Register).
unify(nonvar, var, Source1Register, Source2Register) -->> !,
	[sw(Source1Register, Source2Register-tvar)],
	trail_register(Source2Register),
	[move(Source2Register, Source1Register)]. % TG 1/12/93
unify(nonvar, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 free_temporary(Temporary)],
	unify(nonvar, var, Source1Register, Source2Register),
	[j(Label2),
	 label(Label1)],
	unify(nonvar, nonvar, Source1Register, Source2Register),
	[label(Label2)].
unify(var, var, Source1Register, Source2Register) -->> !,
	[bgeu(Source1Register, Source2Register, Label1),
	 sw(Source1Register, Source2Register-tvar)],
	trail_register(Source2Register),
	[j(Label2),
	 label(Label1),
	 sw(Source2Register, Source1Register-tvar)],
	trail_register(Source1Register),
	[label(Label2)].
unify(var, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 free_temporary(Temporary)],
	unify(var, var, Source1Register, Source2Register),
	[j(Label2),
	 label(Label1)],
	unify(nonvar, var, Source2Register, Source1Register),
	[label(Label2)].
unify(any, any, Source1Register, Source2Register) -->>
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 free_temporary(Temporary)],
	unify(var, any, Source2Register, Source1Register),
	[j(Label2),
	 label(Label1)],
	unify(nonvar, any, Source2Register, Source1Register),
	[label(Label2)].
general_unify(t(0), t(1)) -->> !,
	[la(tcp, Label),
	 j(general_unify),
	 label(Label)].
general_unify(t(0), Source2Register) -->> !,
	[move(t(1), Source2Register),
	 allocate_temporary(t(1)),
	 la(tcp, Label),
	 j(general_unify),
	 free_temporary(t(1)),
	 label(Label)].
general_unify(Source1Register, t(1)) -->> !,
	[move(t(0), Source1Register),
	 allocate_temporary(t(0)),
	 la(tcp, Label),
	 j(general_unify),
	 free_temporary(t(0)),
	 label(Label)].
general_unify(Source1Register, Source2Register) -->>
	[move(t(0), Source1Register),
	 allocate_temporary(t(0)),
	 move(t(1), Source2Register),
	 allocate_temporary(t(1)),
	 la(tcp, Label),
	 j(general_unify),
	 free_temporary(t(1)),
	 free_temporary(t(0)),
	 label(Label)].
trail(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	trail_register(SourceRegister),
	[maybe_free_temporary(SourceRegister)].
trail_register(SourceRegister) -->>
	[bgeu(SourceRegister, hb, Label),
	 sw(SourceRegister, tr+word(0)),
	 sw(SourceRegister, tr+word(1)),
	 addu(tr, word(2)),
	 label(Label)].
unify_atomic(Source1, Source2, Address) -->>
	b_ea_to_i1_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
	get_pointer_tag(Source1Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 sw(Source2Register, Source1Register-tvar),
	 free_temporary(Temporary),
	 j(Label2),
	 label(Label1),
	 bne(Source1Register, Source2Register, Address),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 label(Label2)].
move(Tag^(r(h)+Offset), Destination) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(DestinationRegister, h, word(HOffset)+word(Offset)+Tag)]
	; [addu(DestinationRegister, h, word(Offset)+Tag)]
	),
	[maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^(Source+Offset), Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(DestinationRegister, SourceRegister, word(Offset)+Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addu(DestinationRegister, DestinationRegister, word(Offset)+Tag)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^r(h), Destination) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(DestinationRegister, h, word(HOffset)+Tag)]
	; [addu(DestinationRegister, h, Tag)]
	),
	[maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^Source, Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(DestinationRegister, SourceRegister, Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addu(DestinationRegister, DestinationRegister, Tag)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister), !,
	i1_operand_to_b_aea(SourceRegister, Destination),
	[maybe_free_temporary(SourceRegister)].
push(Tag^(r(h)+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(Temporary, h, word(HOffset)+word(Offset)+Tag)]
	; [addu(Temporary, h, word(Offset)+Tag)]
	),
	[allocate_temporary(Temporary)],
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^(Source+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(Temporary, SourceRegister, word(Offset)+Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addu(Temporary, Temporary, word(Offset)+Tag)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^r(h), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(Temporary, h, word(HOffset)+Tag)]
	; [addu(Temporary, h, Tag)]
	),
	[allocate_temporary(Temporary)],
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^Source, Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(Temporary, SourceRegister, Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addu(Temporary, Temporary, Tag)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Source, Pointer, Increment) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	push_1(SourceRegister, Pointer, Increment),
	[maybe_free_temporary(SourceRegister)].
push_1(SourceRegister, r(h), Increment) -->> !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  ( HOffset < 8192, !,
	    [sw(SourceRegister, h+word(HOffset))],
	    HOffset1 is HOffset+Increment,
	    ( HOffset1 < Size, !,
	       store_push_term_data(HOffset1, Size)
	    ; store_push_term_data(0, 0),
	      [addu(h, word(Size))]
	    )
	  ; [addu(h, word(HOffset)),
	     sw(SourceRegister, h+word(0))],
	    Size1 is Size-HOffset,
	    ( Increment < Size1, !,
	      store_push_term_data(Increment, Size1)
	    ; store_push_term_data(0, 0),
	      [addu(h, word(Size1))]
	    )
	  )
	; [sw(SourceRegister, h+word(0))],
	  [addu(h, word(Increment))]
	).
push_1(SourceRegister, Pointer, Increment) -->>
	b_register_to_i1_register(Pointer, PointerRegister),
	( tag_available(Pointer, PointerTag), !,
	  [sw(SourceRegister, PointerRegister-PointerTag)]
	; remove_pointer_tag(PointerRegister, Temporary),
	  [allocate_temporary(Temporary),
	   sw(SourceRegister, Temporary-0),
	   free_temporary(Temporary)]
	),
	[addu(PointerRegister, word(Increment))],
	i1_operand_to_b_register(PointerRegister, Pointer),
	[maybe_free_temporary(PointerRegister)].
adda(r(h), Displacement, r(h)) -->>
	integer(Displacement), !,
        ( fetch_push_term_data(HOffset, Size), Size > 0, !,
           HOffset1 is HOffset+Displacement,
          ( HOffset1 < Size, !,
             store_push_term_data(HOffset1, Size)
          ; store_push_term_data(0, 0),
            [addu(h, word(Size))]
          )
        ; [addu(h, word(Displacement))]
        ).
adda(Base, Displacement, Destination) -->>
	integer(Displacement), !,
	b_aea_to_i1_register(Base, BaseRegister),
	[addu(DestinationRegister, BaseRegister, word(Displacement)),
	 maybe_free_temporary(BaseRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
adda(Base, Displacement, Destination) -->>
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, Temporary),
	[maybe_free_temporary(DisplacementRegister),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Base, BaseRegister),
	[addu(DestinationRegister, Temporary, BaseRegister),
	 maybe_free_temporary(BaseRegister),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
pad(Increment) -->>
        ( fetch_push_term_data(HOffset, Size), Size > 0, !,
           HOffset1 is HOffset+Increment,
          ( HOffset1 < Size, !,
             store_push_term_data(HOffset1, Size)
          ; store_push_term_data(0, 0),
            [addu(h, word(Size))]
          )
        ; [addu(h, word(Increment))]
        ).
pragma(push(term(Size))) -->> !,
	store_push_term_data(0, Size).
pragma(push(_)) -->>
	true.
trail_bda(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[noreorder,
	 bgeu(SourceRegister, hb, Label)],
	( tag_available(SourceRegister, Tag), !,
	  [subu(Temporary1, SourceRegister, Tag)]
	; remove_pointer_tag(SourceRegister, Temporary1)
	),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1),
	 reorder,
	 lw(Temporary2, Temporary1-0),
	 allocate_temporary(Temporary2),
	 sw(Temporary1, tr+word(0)),
	 sw(Temporary2, tr+word(1)),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 addu(tr, word(2)),
	 label(Label)].
queue_sda(Source1, Source2) -->>
	b_ea_to_i1_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
        ( tag_available(Source1Register, Tag), !,
	  [subu(Temporary, Source1Register, Tag)]
	; remove_pointer_tag(Source1Register, Temporary)
	),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary),
	 sw(Temporary, sda_queue_next+word(0)),
	 free_temporary(Temporary),
	 sw(Source2Register, sda_queue_next+word(1)),
	 maybe_free_temporary(Source2Register),
	 addu(sda_queue_next, word(2))].
step -->>
	[lw(Temporary1, &(sda_queue)),
	 allocate_temporary(Temporary1),
	 beq(Temporary1, sda_queue_next, Label3),
	 label(Label1),
	 lw(Temporary2, Temporary1+word(0)),
	 allocate_temporary(Temporary2),
	 bgeu(Temporary2, hb, Label2),
	 sw(Temporary2, tr+word(0)),
	 lw(Temporary3, Temporary2-0),
	 allocate_temporary(Temporary3),
	 sw(Temporary3, tr+word(1)),
	 addu(tr, word(2)),
	 label(Label2),
	 lw(Temporary3, Temporary1+word(1)),
	 addu(Temporary1, word(2)),
	 sw(Temporary3, Temporary2-0),
	 free_temporary(Temporary3),
	 free_temporary(Temporary2),
	 bne(Temporary1, sda_queue_next, Label1),
	 free_temporary(Temporary1),
	 lw(sda_queue_next, &(sda_queue)),
	 label(Label3)].
scale_displacement(SourceRegister, Temporary) -->>
	[sll(Temporary, SourceRegister, 2)].
