i1_to_i2(I1_items, I2_items) :-
	i1_to_i2(I1_items, [0,1,2]+[unknown|1], I2_items, []).
i1_to_i2([], _) -->
	{true}.
i1_to_i2([label(i(Procedure, I)), label(i(Procedure, I))|Items], State) --> !,
	i1_to_i2([label(i(Procedure, I))|Items], State).
i1_to_i2([j(Address), label(i(Procedure, I)), j(i(Procedure, I))|Items], State)
--> !,	[j(Address)],
	i1_to_i2(Items, State).
i1_to_i2([Item|Items], State) -->
	i1_to_i2(Item, State, State1),
	i1_to_i2(Items, State1).
i1_to_i2(allocate_temporary(Temporary), State0, State) --> !,
	{allocate_temporary(Temporary, State0, State)}.
i1_to_i2(free_temporary(Temporary), State0, State) --> !,
	{free_temporary(Temporary, State0, State)}.
i1_to_i2(maybe_allocate_temporary(Register), State0, State) --> !,
	{maybe_allocate_temporary(Register, State0, State)}.
i1_to_i2(maybe_free_temporary(Register), State0, State) --> !,
	{maybe_free_temporary(Register, State0, State)}.
i1_to_i2(label(i(Procedure, I)), State0, State) --> !,
	{fetch_label_data(State0, Procedure, I),
	 I1 is I+1,
	 store_label_data(Procedure, I1, State0, State)},
	[label(i(Procedure, I))].
i1_to_i2(procedure(Procedure), State0, State) --> !,
	{store_label_data(Procedure, 1, State0, State)},
	[procedure(Procedure)].
i1_to_i2(simple_procedure(Procedure), State0, State) --> !,
	{store_label_data(Procedure, 1, State0, State)},
	[simple_procedure(Procedure)].
i1_to_i2(Item, State, State) -->
	[Item].
allocate_temporary(t(X),
		   Temporaries0+LabelData,
		   Temporaries+LabelData) :-
	( remove_element(Temporaries0, X, Temporaries) ->
	    true
	; nonvar(X) ->
	    Temporaries = Temporaries0
	; fatal('cannot allocate temporary')
	).
free_temporary(t(I),
	       Temporaries0+LabelData,
	       Temporaries+LabelData) :-
	insert_element(Temporaries0, I, Temporaries).
maybe_allocate_temporary(t(X),
			 Temporaries0+LabelData,
			 Temporaries+LabelData) :- !,
	( remove_element(Temporaries0, X, Temporaries) ->
	    true
	; nonvar(X) ->
	    Temporaries = Temporaries0
	; fatal('cannot allocate temporary')
	).
maybe_allocate_temporary(_,
			 State,
			 State).
maybe_free_temporary(t(I),
		     Temporaries0+LabelData,
		     Temporaries+LabelData) :- !,
	insert_element(Temporaries0, I, Temporaries).
maybe_free_temporary(_,
		     State,
		     State).
store_label_data(Procedure, I,
		 Temporaries+_,
		 Temporaries+[Procedure|I]).
fetch_label_data(_+[Procedure|I], Procedure, I).
