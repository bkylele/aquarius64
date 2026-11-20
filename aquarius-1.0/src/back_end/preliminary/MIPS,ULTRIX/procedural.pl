acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).
pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_register_to_i1_register, 2, [state,dcg]).
pred_info( fetch_push_term_data, 2, [state]).
pred_info( store_push_term_data, 2, [state]).
pred_info( procedure,        1, [state,dcg]).
pred_info( entry,            2, [state,dcg]).
pred_info( allocate,         1, [state,dcg]).
pred_info( deallocate,       1, [state,dcg]).
pred_info( call,             1, [state,dcg]).
pred_info( return,           0, [state,dcg]).
pred_info( label,            1, [state,dcg]).
pred_info( jump,             1, [state,dcg]).
pred_info( simple_procedure, 1, [state,dcg]).
pred_info( simple_call,      1, [state,dcg]).
pred_info( simple_return,    0, [state,dcg]).
pred_info( jump_ind,         1, [state,dcg]).
	
procedure(Procedure) -->>
	[procedure(Procedure)].
	
entry(_Procedure, ActiveRegs) -->> !,
	[beq(overflow, 0, Label),
	 li(t(0), ActiveRegs),
	 allocate_temporary(t(0)),
	 la(tcp, Label),
	 j(handle_overflows),
	 free_temporary(t(0)),
	 label(Label)],
	( etrace, !,
	    [li(t(0), tatm^(Name/Arity)),
	     allocate_temporary(t(0)),
	     la(tcp, Label2),
	     j(trace_procedure),
	     free_temporary(t(0)),
	     label(Label2)]
	; [] ).
allocate(NumberOfPermanents) -->>
	[noreorder,
	 bltu(b, e, Label),
	 move(Temporary, e),
	 allocate_temporary(Temporary),
	 reorder,
	 move(e, b),
	 label(Label),
	 sw(Temporary, e+(word(NumberOfPermanents)+word(0))),
	 free_temporary(Temporary),
	 sw(cp, e+(word(NumberOfPermanents)+word(1))),
	 addu(e, word(NumberOfPermanents)+word(2))].
deallocate(_) -->>
	[lw(cp, e-word(1)),
	 lw(e, e-word(2))].
call(Procedure) -->>
	[jal(Procedure)].
return -->>
	[j(cp)].
label(Label) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [addu(h, word(HOffset))]
	; []
	),
	[label(Label)].
jump(Address) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [addu(h, word(HOffset))]
	; []
	),
	[j(Address)].
jump_ind(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[j(SourceRegister),
	 maybe_free_temporary(SourceRegister)].
simple_procedure(Procedure) -->>
	[simple_procedure(Procedure)].
simple_call(Procedure) -->>
	[la(tcp, Label),
	 j(Procedure),
	 label(Label)].
simple_return -->>
	[j(tcp)].
