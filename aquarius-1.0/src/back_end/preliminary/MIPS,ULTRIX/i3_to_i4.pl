acc_info(chain, X, Out, In, Out=In).
acc_info(  dcg, X, Out, In, Out=[X|In]).
pass_info(first_proc).
pred_info( i3_to_i4_0, 1, [chain,first_proc,dcg]).
pred_info( i3_to_i4,   1, [chain,first_proc,dcg]).
pred_info( normalize_immediate, 2, [chain]).
pred_info( normalize_symbol,    2, [chain]).
pred_info( symbol_to_ordinals,  3, [chain]).
pred_info( declare_initializer, 1, [chain]).
pred_info( declare_compiled,    1, [chain]).
pred_info( declare_foreign,     2, [chain]).
pred_info( make_hash_table,     2, [chain,dcg]).
pred_info( make_hash_table_0,   2, [dcg]).
pred_info( make_pair,           1, [dcg]).
pred_info( make_template,       3, [chain]).
pred_info( hash_pair,           4, [chain]).
i3_to_i4(I3_items, I4_items, Chain0, Chain, FirstProcedure) :-
	i3_to_i4_0(I3_items, Chain0, Chain, FirstProcedure, I4_items, []),
	( var(FirstProcedure) ->
	    FirstProcedure = unknown
	; true
	).
i3_to_i4_0([]) -->> !.
i3_to_i4_0([(:- intermediate_input)|Items]) -->> !,
	i3_to_i4_0(Items).
i3_to_i4_0([(:- macro((Head :- Body)))|Items]) -->> !,
	retractall(macro(Head, _)),
	assert(macro(Head, Body)),
	i3_to_i4_0(Items).
i3_to_i4_0([(:- noexpand)|Items]) -->> !,
	( noexpand, !
	; assert(noexpand)
	),
	i3_to_i4_0(Items).
i3_to_i4_0([(:- expand)|Items]) -->> !,
	retractall(noexpand),
	i3_to_i4_0(Items).
i3_to_i4_0([Item|Items]) -->>
	\+ noexpand,
	macro(Item, Expansion), !,
	insert_conjunction(Expansion, Items, Items1),
	i3_to_i4_0(Items1).
i3_to_i4_0([Item|Items]) -->>
	( i3_to_i4(Item), !
	; error('invalid i3 item', Item),
	  [invalid(i3,Item)]
	),
	i3_to_i4_0(Items).
insert_conjunction((X, Xs), Ys, Ys1) :- !,
	insert_conjunction(X, Ys2, Ys1),
	insert_conjunction(Xs, Ys, Ys2).
insert_conjunction(X, Ys, [X|Ys]).
i3_to_i4(beq(Source1, Source2, Address)) -->>
	normalize_immediate(Source2, NormalSource2), !,
	[beq(Source1, NormalSource2, Address)].
i3_to_i4(bne(Source1, Source2, Address)) -->>
	normalize_immediate(Source2, NormalSource2), !,
	[bne(Source1, NormalSource2, Address)].
i3_to_i4(blt(Source1, Source2, Address)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[blt(Source1, NormalSource2, Address)].
i3_to_i4(bge(Source1, Source2, Address)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[bge(Source1, NormalSource2, Address)].
i3_to_i4(bgt(Source1, Source2, Address)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[bgt(Source1, NormalSource2, Address)].
i3_to_i4(ble(Source1, Source2, Address)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[ble(Source1, NormalSource2, Address)].
i3_to_i4(li(Destination, val(tatm, Source1, Source2))) -->> !,
	Specifier is 8+4,
	Hi is Source1 >> (16-Specifier),
	Lo is ((Source1 /\ ((1 << (16-Specifier))-1)) << Specifier)+
	      (Source2 << 4)+15,
	[li(Destination, immediate(Hi, Lo))].
i3_to_i4(li(Destination, ord(atom, Source))) -->> !,
	symbol_to_ordinals(Source, AtomOrdinal, _),
	[li(Destination, AtomOrdinal)].
i3_to_i4(li(Destination, Source)) -->>
	normalize_immediate(Source, NormalSource), !,
	[li(Destination, NormalSource)].
i3_to_i4(li(Destination, Source)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[li(Destination, NormalSource)].
i3_to_i4(lw(Destination, SourceAddress)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[lw(Destination, NormalSourceAddress)].
i3_to_i4(lb(Destination, SourceAddress)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[lb(Destination, NormalSourceAddress)].
i3_to_i4(sw(Source, DestinationAddress)) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[sw(Source, NormalDestinationAddress)].
i3_to_i4(sb(Source, DestinationAddress)) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[sb(Source, NormalDestinationAddress)].
i3_to_i4(addu(Destination, Source1, tatm)) -->> !,
	[addu(Destination, Source1, immediate(0, 15))].
i3_to_i4(addu(Destination, Source1, tint)) -->> !,
	[addu(Destination, Source1, immediate(0, 7))].
i3_to_i4(addu(Destination, Source1, tflt)) -->> !,
	[addu(Destination, Source1, immediate(0, 3))].
i3_to_i4(addu(Destination, Source1, Source2)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[addu(Destination, Source1, NormalSource2)].
i3_to_i4(addu(Destination, Source1, Source2)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[addu(Destination, Source1, NormalSource2)].
i3_to_i4(addu(Destination, tatm)) -->> !,
	[addu(Destination, immediate(0, 15))].
i3_to_i4(addu(Destination, tint)) -->> !,
	[addu(Destination, immediate(0, 7))].
i3_to_i4(addu(Destination, tflt)) -->> !,
	[addu(Destination, immediate(0, 3))].
i3_to_i4(addu(Destination, Source)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[addu(Destination, NormalSource)].
i3_to_i4(addu(Destination, Source)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[addu(Destination, NormalSource)].
i3_to_i4(subu(Destination, Source1, tint)) -->> !,
	[subu(Destination, Source1, immediate(0, 7))].
i3_to_i4(subu(Destination, Source1, tflt)) -->> !,
	[subu(Destination, Source1, immediate(0, 3))].
i3_to_i4(subu(Destination, Source1, Source2)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[subu(Destination, Source1, NormalSource2)].
i3_to_i4(subu(Destination, Source1, Source2)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[subu(Destination, Source1, NormalSource2)].
i3_to_i4(subu(Destination, tint)) -->> !,
	[subu(Destination, immediate(0, 7))].
i3_to_i4(subu(Destination, tflt)) -->> !,
	[subu(Destination, immediate(0, 3))].
i3_to_i4(subu(Destination, Source)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[subu(Destination, NormalSource)].
i3_to_i4(subu(Destination, Source)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[subu(Destination, NormalSource)].
i3_to_i4(and(Destination, Source1, Source2)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[and(Destination, Source1, NormalSource2)].
i3_to_i4(and(Destination, Source)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[and(Destination, NormalSource)].
i3_to_i4(or(Destination, Source1, Source2)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[or(Destination, Source1, NormalSource2)].
i3_to_i4(or(Destination, Source)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[or(Destination, NormalSource)].
i3_to_i4(xor(Destination, Source, Tag)) -->>
        normalize_tag(Tag, NormalizedTag), !,
        [xor(Destination, Source, NormalizedTag)].
i3_to_i4(xor(Destination, Source1, Source2)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[xor(Destination, Source1, NormalSource2)].
i3_to_i4(xor(Destination, Tag)) -->>
        normalize_tag(Tag, NormalizedTag), !,
        [xor(Destination, NormalizedTag)].
i3_to_i4(xor(Destination, Source)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[xor(Destination, NormalSource)].
i3_to_i4(procedure(Procedure)) -->> !,
	FirstProcedure/first_proc,
	( var(FirstProcedure), !,
	   FirstProcedure = Procedure
	; true
	),
	( is_initializer(Procedure), !,
	   declare_initializer(Procedure)
	; true
	),
	declare_compiled(Procedure),
	[procedure(Procedure)].
i3_to_i4(simple_procedure(Procedure)) -->> !,
	FirstProcedure/first_proc,
	( var(FirstProcedure), !,
	   FirstProcedure = Procedure
	; true
	),
	( is_initializer(Procedure), !,
	   declare_initializer(Procedure)
	; true
	),
	declare_compiled(Procedure),
	[simple_procedure(Procedure)].
i3_to_i4((:- declare_foreign(Procedure, Routine))) -->> !,
	declare_foreign(Procedure, Routine).
i3_to_i4(hash_table(word(Size), Pairs)) -->> !,
	make_hash_table(Size, Pairs).
i3_to_i4(Item) -->>
	[Item].
normalize_immediate(Integer, immediate(0,Integer)) -->>
	integer(Integer), !.
normalize_immediate(Tag, Immediate) -->>
	normalize_tag(Tag, Immediate), !.
normalize_immediate(TaggedFloatExpression, Immediate) -->>
	normalize_tagged_float(TaggedFloatExpression, Immediate), !.
normalize_immediate(TaggedIntegerExpression, Immediate) -->>
	normalize_tagged_integer_expression(TaggedIntegerExpression,
					    Immediate), !.
normalize_immediate(Symbol, Immediate) -->>
	normalize_symbol(Symbol, Immediate).
normalize_tag(tvar, immediate(0, 0)).
normalize_tag(tlst, immediate(0, 1)).
normalize_tag(tstr, immediate(0, 2)).
normalize_tag(tflt, immediate(0, 3)).
normalize_tag(tint, immediate(0, 7)).
normalize_tag(tatm, immediate(0, 15)).
normalize_tagged_float(tflt^Float, immediate(Hi, Lo)) :-
	float_mantissa_exponent(Float, Mantissa, Exponent),
	mantissa_constant(K),
	( Mantissa =:= 0.0 ->
	    IEEE_sign = 0,
	    IEEE_exponent = 0,
	    IEEE_mantissa = 0
	; Mantissa > 0.0 ->
	    IEEE_sign = 0,
	    IEEE_exponent is Exponent+127,
	    IEEE_mantissa is integer((Mantissa-1)*K)
	; % Mantissa < 0.0 ->
	    IEEE_sign = 1,
	    IEEE_exponent is Exponent+127,
	    IEEE_mantissa is integer(((-Mantissa)-1)*K)
	),
	Hi is (IEEE_sign << 15)+(IEEE_exponent << 7)+(IEEE_mantissa >> 13),
	Lo is ((IEEE_mantissa /\ 8191) << 3)+3.
normalize_float(Float, immediate(Hi, Lo)) :-
	float_mantissa_exponent(Float, Mantissa, Exponent),
	mantissa_constant(K),
	( Mantissa =:= 0.0 ->
	    IEEE_sign = 0,
	    IEEE_exponent = 0,
	    IEEE_mantissa = 0
	; Mantissa > 0.0 ->
	    IEEE_sign = 0,
	    IEEE_exponent is Exponent+127,
	    IEEE_mantissa is integer((Mantissa-1)*K)
	; % Mantissa < 0.0 ->
	    IEEE_sign = 1,
	    IEEE_exponent is Exponent+127,
	    IEEE_mantissa is integer(((-Mantissa)-1)*K)
	),
	Hi is (IEEE_sign << 15)+(IEEE_exponent << 7)+(IEEE_mantissa >> 13),
	Lo is ((IEEE_mantissa /\ 8191) << 3).
mantissa_constant(1048576).
float_mantissa_exponent(0.0, 0.0, 0) :- !.
float_mantissa_exponent(Float, Mantissa, Exponent) :-
	Float > 0.0, !,
	float_mantissa_exponent_1(Float, Mantissa, Exponent).
float_mantissa_exponent(Float, Mantissa, Exponent) :-
	Float1 is -Float,
	float_mantissa_exponent_1(Float1, Mantissa0, Exponent),
	Mantissa is -Mantissa0.
float_mantissa_exponent_1(Float, Mantissa, Exponent) :-
	Float < 1.0, !,
	lt_1_mantissa_exponent(Float, Mantissa, 0, Exponent).
float_mantissa_exponent_1(Float, Mantissa, Exponent) :-
	Float >= 2.0, !,
	ge_2_mantissa_exponent(Float, Mantissa, 0, Exponent).
float_mantissa_exponent_1(Float, Float, 0).
lt_1_mantissa_exponent(Float, Float, Exponent, Exponent) :-
	Float >= 1.0, !.
lt_1_mantissa_exponent(Float, Mantissa, Exponent0, Exponent) :-
	Float1 is Float*2.0,
	Exponent1 is Exponent0-1,
	lt_1_mantissa_exponent(Float1, Mantissa, Exponent1, Exponent).
ge_2_mantissa_exponent(Float, Float, Exponent, Exponent) :-
	Float < 2.0, !.
ge_2_mantissa_exponent(Float, Mantissa, Exponent0, Exponent) :-
	Float1 is Float/2.0,
	Exponent1 is Exponent0+1,
	ge_2_mantissa_exponent(Float1, Mantissa, Exponent1, Exponent).
normalize_tagged_integer_expression(tint^Ordinal-tint, immediate(Hi, Lo)) :- !,
	Hi is (Ordinal >> (16-4)) /\ 65535,
	Lo is (Ordinal /\ ((1 << (16-4))-1)) <<
	      4.
normalize_tagged_integer_expression(tint-tint^Ordinal, immediate(Hi, Lo)) :- !,
	MOrdinal is -Ordinal,
	Hi is (MOrdinal >> (16-4)) /\ 65535,
	Lo is (MOrdinal /\ ((1 << (16-4))-1)) <<
	      4.
normalize_tagged_integer_expression(tint^Ordinal, immediate(Hi, Lo)) :-
	Hi is (Ordinal >> (16-4)) /\ 65535,
	Lo is ((Ordinal /\ ((1 << (16-4))-1)) <<
	       4)+7.
normalize_symbol(Symbol, immediate(Hi, Lo)) -->>
	symbol_to_ordinals(Symbol, AtomOrdinal, Arity),
	Specifier is 8+4,
	Hi is AtomOrdinal >> (16-Specifier),
	Lo is ((AtomOrdinal /\ ((1 << (16-Specifier))-1)) << Specifier)+
	      (Arity << 4)+15.
symbol_to_ordinals(tatm^(Atom/Arity), AtomOrdinal, Arity, AC0+ST+IL, AC+ST+IL)
:- !,	symbol_table(Atom, Arity, (AtomOrdinal, _), ST),
	( var(AtomOrdinal) ->
	    symbol_table(Atom, 0, (AtomOrdinal, _), ST),
	    ( var(AtomOrdinal) ->
		AtomOrdinal = AC0,
		AC is AC0+1
	    ; AC = AC0
	    )
	; AC = AC0
	).
symbol_to_ordinals(tatm^Atom, AtomOrdinal, 0, AC0+ST+IL, AC+ST+IL) :-
	symbol_table(Atom, 0, (AtomOrdinal, _), ST),
	( var(AtomOrdinal) ->
	    AtomOrdinal = AC0,
	    AC is AC0+1
	; AC = AC0
	).
normalize_displacement_expression(Integer, Integer) :-
	integer(Integer), !.
normalize_displacement_expression(DisplacementExpression1+
				  DisplacementExpression2, Integer) :- !,
	normalize_displacement_expression(DisplacementExpression1, Integer1),
	normalize_displacement_expression(DisplacementExpression2, Integer2),
	Integer is Integer1+Integer2.
normalize_displacement_expression(DisplacementExpression1-
				  DisplacementExpression2, Integer) :- !,
	normalize_displacement_expression(DisplacementExpression1, Integer1),
	normalize_displacement_expression(DisplacementExpression2, Integer2),
	Integer is Integer1-Integer2.
normalize_displacement_expression(word(Displacement), Integer) :- !,
	Integer is Displacement << 2.
normalize_displacement_expression(Tag, Integer) :-
	normalize_pointer_tag(Tag, Integer).
normalize_pointer_tag(tvar, 0).
normalize_pointer_tag(tlst, 1).
normalize_pointer_tag(tstr, 2).
normalize_address(&(OffboardRegister), Address) :- !,
	offboard_register_address(OffboardRegister, Address).
normalize_address(Register+DisplacementExpression, Register+Integer) :- !,
	normalize_displacement_expression(DisplacementExpression, Integer).
normalize_address(Register-DisplacementExpression, Register-Integer) :- !,
	normalize_displacement_expression(DisplacementExpression, Integer).
normalize_address(Address, Address).
offboard_register_address(r(I), offboard_registers+Integer) :- !,
	Integer is (64+I) << 2.
offboard_register_address(p(I), e-Integer) :- !,
	Integer is (3+I) << 2.
offboard_register_address(SystemRegister, offboard_registers+Integer) :-
	system_register_offset(SystemRegister, Offset),
	Integer is Offset << 2.
system_register_offset(name_hash_table,		      0).
system_register_offset(atom_table,			   1).
system_register_offset(atom_count,			   2).
system_register_offset(system_heap_next,	     3).
system_register_offset(firm_heap_next,		       4).
system_register_offset(ref_id_hash_table,	    5).
system_register_offset(integer_key_tree,	     6).
system_register_offset(stream_list,			  7).
system_register_offset(terminal_list,			8).
system_register_offset(current_input_stream,     9).
system_register_offset(current_output_stream,   10).
system_register_offset(clock,					11).
system_register_offset(call_block_free,		      12).
system_register_offset(ref_id_hash_block_free, 13).
system_register_offset(clause_block_free,	    14).
system_register_offset(record_block_free,	    15).
system_register_offset(stream_block_free,	    16).
system_register_offset(state_block_free,	     17).
system_register_offset(terminal_block_free,	  18).
system_register_offset(top_level_b,			  19).
system_register_offset(u0,					   28).
system_register_offset(u1,					   29).
system_register_offset(u2,					   30).
system_register_offset(u3,					   31).
system_register_offset(hb,					   32).
system_register_offset(h,					    33).
system_register_offset(sda_queue,			    41).
system_register_offset(sda_queue_next,		       42).
system_register_offset(tr,					   34).
system_register_offset(e,					    35).
system_register_offset(b,					    36).
system_register_offset(cp,					   37).
system_register_offset(tcp,					  38).
system_register_offset(prolog_context,		       39).
system_register_offset(initial_stack_pointer,	40).
system_register_offset(overflow,                             43).
is_initializer(Symbol/_) :-
	atom_chars(Symbol, Chars),
	is_prefix("$ init_", Chars).
is_prefix([], _) :- !.
is_prefix(_, []) :- !, fail.
is_prefix([C|Cs1], [C|Cs2]) :-
	is_prefix(Cs1, Cs2).
declare_initializer(Procedure, AC+ST+IL, AC+ST+IL) :-
	member(Procedure, IL).
declare_compiled(Atom/Arity, AC0+ST+IL, AC+ST+IL) :- !,
	symbol_table(Atom, Arity, (AtomOrdinal, compiled), ST),
	( var(AtomOrdinal) ->
	    ( Arity =:= 0 ->
		AtomOrdinal = AC0,
		AC is AC0+1
	    ; symbol_table(Atom, 0, (AtomOrdinal, _), ST),
	      ( var(AtomOrdinal) ->
		  AtomOrdinal = AC0,
		  AC is AC0+1
	      ; AC = AC0
	      )
	    )
	; AC = AC0
	).
declare_compiled(_, Chain, Chain).
declare_foreign(Atom/Arity, Routine, AC0+ST+IL, AC+ST+IL) :-
	symbol_table(Atom, Arity, (AtomOrdinal, (foreign, Routine)), ST),
	( var(AtomOrdinal) ->
	    ( Arity =:= 0 ->
		AtomOrdinal = AC0,
		AC is AC0+1
	    ; symbol_table(Atom, 0, (AtomOrdinal, _), ST),
	      ( var(AtomOrdinal) ->
		  AtomOrdinal = AC0,
		  AC is AC0+1
	      ; AC = AC0
	      )
	    )
	; AC = AC0
	).
symbol_table(Atom, Arity, Entry, ST) :-
	atom_chars(Atom, Chars),
	hash_name(Chars, 1023, 0, I),
	Hi is (I >> 5)+1,
	Lo is (I /\ 31)+1,
	functor(ST, tree_32, 32),
	arg(Hi, ST, SubTable),
	functor(SubTable, tree_32, 32),
	arg(Lo, SubTable, Bucket),
	symbol_table_1(Bucket, Atom, Arity, Entry).
symbol_table_1([Atom-[Entry|_]|_], Atom, 0, Entry) :- !.
symbol_table_1([Atom-_|_], Atom, 0, _) :- !, fail.
symbol_table_1([Atom-[_|Functors]|_], Atom, Arity, Entry) :- !,
	symbol_table_2(Functors, Arity, Entry).
symbol_table_1([_|Rest], Atom, Arity, Entry) :-
	symbol_table_1(Rest, Atom, Arity, Entry).
symbol_table_2(tree_2(Arity-Entry,_,_), Arity, Entry) :- !.
symbol_table_2(tree_2(Arity-_,_,_), Arity, _) :- !, fail.
symbol_table_2(tree_2(Arity1-_,Left,_), Arity, Entry) :-
	Arity < Arity1, !,
	symbol_table_2(Left, Arity, Entry).
symbol_table_2(tree_2(_,_,Right), Arity, Entry) :-
	symbol_table_2(Right, Arity, Entry).
hash_name([], _, I, I).
hash_name([C|Cs], N, I0, I) :-
	I1 is ((I0 << 3)+I0+C) /\ N,
	hash_name(Cs, N, I1, I).
make_hash_table(Size, Pairs) -->>
	Mask is (Size >> 2)-1,
	make_template(Pairs, Mask, Template),
	make_hash_table_0(Size, Template).
make_template([], _, _) -->> !.
make_template([Pair|Pairs], Mask, Template) -->>
	hash_pair(Pair, Mask, NormalPair, I),
	make_template_0(I, NormalPair, Template),
	make_template(Pairs, Mask, Template).
hash_pair(Key-Address, Mask, pair(NormalKey, Address), I) -->>
	normalize_immediate(Key, NormalKey),
	hash(NormalKey, Mask, I).
hash(immediate(Hi, Lo), Mask, I) :-
	Lo /\ 7 =:= 3, !,
	I is ((Hi << (16-3))+
	      (Lo >> 3)) /\ Mask.
hash(immediate(Hi, Lo), Mask, I) :-
	Lo /\ 15 =:= 7, !,
	I is ((Hi << (16-4))+
	      (Lo >> 4)) /\ Mask.
hash(immediate(Hi, Lo), Mask, I) :-
	Specifier is 8+4,
	I is ((Hi << (16-Specifier))+
	      (Lo >> Specifier)) /\ Mask.
make_template_0(0, NormalPair, Template) :- !,
	make_template(NormalPair, Template).
make_template_0(I, NormalPair, [_|NormalPairs]) :-
	I1 is I-1,
	make_template_0(I1, NormalPair, NormalPairs).
make_template(NormalPair, [NormalPair|_]) :- !.
make_template(NormalPair, [_|NormalPairs]) :-
	make_template(NormalPair, NormalPairs).
make_hash_table_0(0, _) -->> !.
make_hash_table_0(I, [NormalPair|NormalPairs]) -->>
	make_pair(NormalPair),
	I1 is I-2,
	make_hash_table_0(I1, NormalPairs).
make_pair(NormalPair) -->>
	var(NormalPair), !,
	[word(0),
	 word(0)].
make_pair(pair(NormalKey, Address)) -->>
	[word(NormalKey),
	 word(Address)].
