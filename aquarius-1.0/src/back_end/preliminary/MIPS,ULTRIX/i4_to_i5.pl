i4_to_i5(I4_items, I5_items) :-
	arithmetics(I4_items, I5_items0, []),
	branches(no, I5_items0, I5_items).
arithmetics([]) -->
	{true}.
arithmetics([addu(X, Y, 0)|Items]) --> !,
	[move(X, Y)],
	arithmetics(Items).
arithmetics([addu(X, Y, immediate(0, 0))|Items]) --> !,
	[move(X, Y)],
	arithmetics(Items).
arithmetics([subu(X, Y, 0)|Items]) --> !,
	[move(X, Y)],
	arithmetics(Items).
arithmetics([subu(X, Y, immediate(0, 0))|Items]) --> !,
	[move(X, Y)],
	arithmetics(Items).
arithmetics([sll(X, Y, 0)|Items]) --> !,
	[move(X, Y)],
	arithmetics(Items).
arithmetics([sra(X, Y, 0)|Items]) --> !,
	[move(X, Y)],
	arithmetics(Items).
arithmetics([srl(X, Y, 0)|Items]) --> !,
	[move(X, Y)],
	arithmetics(Items).
arithmetics([addu(_, 0)|Items]) --> !,
	arithmetics(Items).
arithmetics([addu(_, immediate(0, 0))|Items]) --> !,
	arithmetics(Items).
arithmetics([subu(_, 0)|Items]) --> !,
	arithmetics(Items).
arithmetics([subu(_, immediate(0, 0))|Items]) --> !,
	arithmetics(Items).
arithmetics([sll(_, 0)|Items]) --> !,
	arithmetics(Items).
arithmetics([sra(_, 0)|Items]) --> !,
	arithmetics(Items).
arithmetics([srl(_, 0)|Items]) --> !,
	arithmetics(Items).
arithmetics([Item|Items]) -->
	[Item],
	arithmetics(Items).
branches(yes, Items, Items) :- !.
branches(_, Items0, Items) :-
	tabulate_addresses(Items0, 0, AT),
	branches(Items0, 0, AT, [unknown|1]+no+_+IsFixed, Items1, []),
	branches(IsFixed, Items1, Items).
tabulate_addresses([], _, _).
tabulate_addresses([procedure(Procedure)|Items], Offset, AT) :- !,
	tabulate_address(Procedure, Offset, AT),
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([simple_procedure(Procedure)|Items], Offset, AT) :- !,
	tabulate_address(Procedure, Offset, AT),
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([label(Label)|Items], Offset, AT) :- !,
	tabulate_address(Label, Offset, AT),
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([lcomm(_, _)|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([data|Items], Offset, AT) :- !,
	skip_to_text(Items, Items1),
	tabulate_addresses(Items1, Offset, AT).
tabulate_addresses([text|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([reorder|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([noreorder|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([at|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([noat|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([verbose(_)|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([invalid(_,_)|Items], Offset, AT) :- !,
	tabulate_addresses(Items, Offset, AT).
tabulate_addresses([_|Items], Offset, AT) :-
	Offset1 is Offset+1,
	tabulate_addresses(Items, Offset1, AT).
skip_to_text([], []).
skip_to_text([text|Items], Items) :- !.
skip_to_text([_|Items1], Items) :-
	skip_to_text(Items1, Items).
tabulate_address(NumericLabel, _, _) :-
	positive(NumericLabel), !.
tabulate_address(Address, Offset, AT) :-
	address_table(Address, Offset, AT).
branches([], _, _, _) -->
	{true}.
branches([beq(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[beq(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bne(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bne(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([blt(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[blt(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bge(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bge(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bgt(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bgt(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([ble(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[ble(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bltu(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bltu(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bgeu(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bgeu(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bgtu(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bgtu(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bleu(Source1, Source2, Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bleu(Source1, Source2, Address1)],
	branches(Items, Offset1, AT, State1).
branches([bc1t(Address)|Items], Offset, AT, State) --> !,
	{maybe_hop(Address, Offset, AT, Address1, State, State1),
	 Offset1 is Offset+1},
	[bc1t(Address1)],
	branches(Items, Offset1, AT, State1).
branches([j(AddressOrRegister)|Items], Offset, AT, State) --> !,
	{Offset1 is Offset+1},
	[j(AddressOrRegister)],
	( {in_noreorder_sequence(State), !,
	   Offset2 = Offset1,
	   State1 = State}
	; insert_hops(Offset1, Offset2, State, State1)
	),
	branches(Items, Offset2, AT, State1).
branches([procedure(Procedure)|Items], Offset, AT, State) --> !,
	{reinitialize_label_data(Procedure, State, State1)},
	[procedure(Procedure)],
	branches(Items, Offset, AT, State1).
branches([simple_procedure(Procedure)|Items], Offset, AT, State) --> !,
	{reinitialize_label_data(Procedure, State, State1)},
	[simple_procedure(Procedure)],
	branches(Items, Offset, AT, State1).
branches([label(Label)|Items], Offset, AT, State) --> !,
	[label(Label)],
	branches(Items, Offset, AT, State).
branches([lcomm(Atom, Words)|Items], Offset, AT, State) --> !,
	[lcomm(Atom, Words)],
	branches(Items, Offset, AT, State).
branches([data|Items], Offset, AT, State) --> !,
	[data],
	branches(Items, Offset, AT, State).
branches([text|Items], Offset, AT, State) --> !,
	[text],
	branches(Items, Offset, AT, State).
branches([reorder|Items], Offset, AT, State) --> !,
	{end_noreorder_sequence(State, State1)},
	[reorder],
	branches(Items, Offset, AT, State1).
branches([noreorder|Items], Offset, AT, State) --> !,
	{begin_noreorder_sequence(State, State1)},
	[noreorder],
	branches(Items, Offset, AT, State1).
branches([at|Items], Offset, AT, State) --> !,
	[at],
	branches(Items, Offset, AT, State).
branches([noat|Items], Offset, AT, State) --> !,
	[noat],
	branches(Items, Offset, AT, State).
branches([verbose(Item)|Items], Offset, AT, State) --> !,
	[verbose(Item)],
	branches(Items, Offset, AT, State).
branches([invalid(P,Item)|Items], Offset, AT, State) --> !,
	[invalid(P,Item)],
	branches(Items, Offset, AT, State).
branches([Item|Items], Offset, AT, State) -->
	{Offset1 is Offset+1},
	[Item],
	branches(Items, Offset1, AT, State).
maybe_hop(NumericLabel/b, _, _, NumericLabel/b, State, State) :- !.
maybe_hop(NumericLabel/f, _, _, NumericLabel/f, State, State) :- !.
maybe_hop(e(Procedure), Offset, AT, e(Procedure), State, State) :-
	address_table(Procedure, Offset1, AT),
	nonvar(Offset1),
	(  Offset1 < Offset ->
	     Offset-Offset1 < 4095
	;  % Offset1 >= Offset ->
	     Offset1-Offset < 4095
	), !.
maybe_hop(e(Procedure), _, _, HopLabel, State0, State) :- !,
	declare_hop(e(Procedure), HopLabel, State0, State).
maybe_hop(Address, Offset, AT, Address, State, State) :-
	address_table(Address, Offset1, AT),
	nonvar(Offset1),
	(  Offset1 < Offset ->
	     Offset-Offset1 < 4095
	;  % Offset1 >= Offset ->
	     Offset1-Offset < 4095
	), !.
maybe_hop(Address, _, _, HopLabel, State0, State) :-
	declare_hop(Address, HopLabel, State0, State).
address_table(Address, Entry, AT) :-
	hash_term(Address, 1023, 0, I),
	Hi is (I >> 5)+1,
	Lo is (I /\ 31)+1,
	functor(AT, tree_32, 32),
	arg(Hi, AT, SubTable),
	functor(SubTable, tree_32, 32),
	arg(Lo, SubTable, Bucket),
	address_table_1(Bucket, Address, Entry).
address_table_1([Address-Entry|_], Address, Entry) :- !.
address_table_1([Address-_|_], Address, _) :- !, fail.
address_table_1([_|Rest], Address, Entry) :-
	address_table_1(Rest, Address, Entry).
hash_term(Number, N, I0, I) :-
	number(Number), !,
	I is (I0+integer(Number)) /\ N.
hash_term(Atom, N, I0, I) :-
	atom(Atom), !,
	atom_chars(Atom, Chars),
	hash_name(Chars, N, I0, I).
hash_term(Term, N, I0, I) :-
	functor(Term, Symbol, Arity),
	atom_chars(Symbol, Chars),
	hash_name(Chars, N, I0, I1),
	hash_args(Arity, Term, N, I1, I).
hash_args(0, _, _, I, I) :- !.
hash_args(J, Term, N, I0, I) :-
	arg(J, Term, Arg),
	hash_term(Arg, N, I0, I1),
	J1 is J-1,
	hash_args(J1, Term, N, I1, I).
declare_hop(Address, HopLabel,
	    LabelData+InNoreorderSequence+Hops+_,
	    LabelData+InNoreorderSequence+Hops+no) :-
	member(Address-HopLabel, Hops).
insert_hops(Offset0, Offset,
	    [Procedure|I0]+InNoreorderSequence+Hops+IsFixed,
	    [Procedure|I]+InNoreorderSequence+_+IsFixed) -->
	insert_hops(Hops, Procedure, I0, I, Offset0, Offset).
insert_hops([], _, I, I, Offset, Offset) --> !.
insert_hops([Address-HopLabel|Hops], Procedure, I0, I, Offset0, Offset) -->
	{HopLabel = s(Procedure, I0),
	 I1 is I0+1,
	 Offset1 is Offset0+1},
	[label(HopLabel),
	 j(Address)],
	insert_hops(Hops, Procedure, I1, I, Offset1, Offset).
begin_noreorder_sequence(Procedure+_+Hops+IsFixed,
			 Procedure+_+Hops+IsFixed).
end_noreorder_sequence(Procedure+_+Hops+IsFixed,
		       Procedure+no+Hops+IsFixed).
in_noreorder_sequence(_+yes+_+_).
reinitialize_label_data(Procedure,
			_+InNoreorderSequence+Hops+IsFixed,
			[Procedure|1]+InNoreorderSequence+Hops+IsFixed).
