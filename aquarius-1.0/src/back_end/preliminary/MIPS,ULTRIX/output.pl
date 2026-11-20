output_assembly(I5_items) :-
	o(Stream),
	set_output(Stream),
	output_assembly(I5_items, unknown).
output_assembly([], State) :-
	end_procedure(State).
output_assembly([Item|Items], State) :-
	( output_assembly(Item, State, State1), !,
	  output_assembly(Items, State1)
	; error('invalid assembly item', Item),
	  output_assembly([invalid(assembly,Item)|Items], State)
	).
output_assembly(procedure(Procedure), State0, State) :- !,
	( dbx ->
	    procedure_data(Procedure0, Procedure, State0, State),
	    ( Procedure0 \== unknown ->
		format("\t.end\t", []),
		output_procedure(Procedure0),
		nl
	    ; true
	    )
	; State = State0
	),
	output_split,
	format("\t.globl\t", []),
	output_procedure(Procedure),
	nl,
	( dbx ->
	    format("\t.ent\t", []),
	    output_procedure(Procedure),
	    nl
	; true
	),
	output_procedure(Procedure),
	format(":\n", []).
output_assembly(simple_procedure(Procedure), State0, State) :- !,
	( dbx ->
	    procedure_data(Procedure0, Procedure, State0, State),
	    ( Procedure0 \== unknown ->
		format("\t.end\t", []),
		output_procedure(Procedure0),
		nl
	    ; true
	    )
	; State = State0
	),
	output_split,
	format("\t.globl\t", []),
	output_procedure(Procedure),
	nl,
	( dbx ->
	    format("\t.ent\t", []),
	    output_procedure(Procedure),
	    nl
	; true
	),
	output_procedure(Procedure),
	format(":\n", []).
output_assembly(label(Label), State, State) :-
	procedure(Label), !,
	output_procedure(Label),
	format(":\n", []).
output_assembly(label(Label), State, State) :-
	output_local_label(Label), !,
	format(":\n", []).
output_assembly(label(Label), State, State) :- !,
	output_numeric_label(Label),
	format(":\n", []).
output_assembly(lcomm(Atom, Words), State, State) :- !,
	atom_chars(Atom, Chars),
	Bytes is Words << 2,
	format("\t.lcomm\t", []),
	output_chars(Chars),
	format(",~d\n", Bytes).
output_assembly(verbose(Item), State, State) :- !,
	format(" # ~q\n", Item).
output_assembly(invalid(Place,Item), State, State) :- !,
	format(" # ERROR: invalid ~q item: ~q\n", [Place,Item]).
output_assembly(Item, State, State) :-
	functor(Item, Functor, Arity),
	output_functor(Functor, Arity),
	( Arity > 0 ->
	    output_args(1, Arity, Item)
	; true
	),
	nl.
end_procedure(State) :-
	( dbx ->
	    procedure_data(Procedure, _, State, _),
	    ( Procedure \== unknown ->
		format("\t.end\t", []),
		output_procedure(Procedure),
		nl
	    ; true
	    )
	; true
	).
output_functor(word, _) :- !,
	format("\t.word\t", []).
output_functor(data, _) :- !,
	format("\t.data", []).
output_functor(text, _) :- !,
	format("\t.text", []).
output_functor(reorder, _) :- !,
	format("\t.set\treorder", []).
output_functor(noreorder, _) :- !,
	format("\t.set\tnoreorder", []).
output_functor(at, _) :- !,
	format("\t.set\tat", []).
output_functor(noat, _) :- !,
	format("\t.set\tnoat", []).
output_functor(Functor, 0) :- !,
	format("\t~a", Functor).
output_functor(Functor, _) :-
	format("\t~a\t", Functor).
output_args(Current, Arity, Item) :-
	Current =:= Arity, !,
	arg(Current, Item, Arg),
	output_arg(Arg).
output_args(Current, Arity, Item) :-
	Current =\= Arity,
	arg(Current, Item, Arg),
	output_arg(Arg),
	format(",", []),
	Next is Current+1,
	output_args(Next, Arity, Item).
output_arg(Float) :-
	float(Float), !,
	format("~e", Float).
output_arg(Integer) :-
	integer(Integer), !,
	format("~d", Integer).
output_arg(immediate(Hi, Lo)) :- !,
	( Hi > 0 ->
	    format("0x~16r", Hi),
	    ( Lo < 16 ->
		format("000~16r", Lo)
	    ; Lo < 256 ->
		format("00~16r", Lo)
	    ; Lo < 4096 ->
		format("0~16r", Lo)
	    ; % Lo < 65536 ->
		format("~16r", Lo)
	    )
	; % Hi =:= 0 ->
	    format("0x~16r", Lo)
	).
output_arg(Register+Integer) :- !,
	normalize_register(Register, NormalRegister),
	format("~d(~a)", [Integer, NormalRegister]).
output_arg(Register-Integer) :- !,
	normalize_register(Register, NormalRegister),
	( Integer > 0 ->
	    format("-~d(~a)", [Integer, NormalRegister])
	; % Integer =< 0 ->
	    Integer1 is -Integer,
	    format("~d(~a)", [Integer1, NormalRegister])
	).
output_arg(Register) :-
	normalize_register(Register, NormalRegister), !,
	format("~a", NormalRegister).
output_arg(Address) :-
	output_label_expression(Address).
normalize_register(h,					'$18').
normalize_register(b,					'$21').
normalize_register(r(0),			       '$10').
normalize_register(r(1),			       '$11').
normalize_register(r(2),			       '$12').
normalize_register(r(3),			       '$13').
normalize_register(r(4),			       '$14').
normalize_register(r(5),			       '$15').
normalize_register(r(6),			       '$24').
normalize_register(r(7),			       '$25').
normalize_register(hb,				       '$17').
normalize_register(sda_queue_next,	   '$19').
normalize_register(tr,				       '$20').
normalize_register(e,					'$30').
normalize_register(cp,				       '$31').
normalize_register(tcp,				      '$22').
normalize_register(overflow,			 '$23').
normalize_register(offboard_registers, '$16').
normalize_register(tag(tvar),   		     '$0').
normalize_register(tag(tlst),   		     '$4').
normalize_register(tag(tstr),   		     '$5').
normalize_register(tag(tflt),   		     '$6').
normalize_register(tag(tint),   		     '$7').
normalize_register(tag(tatm),   		     '$9').
normalize_register(t(0),			       '$2').
normalize_register(t(1),			       '$3').
normalize_register(t(2),			       '$8').
normalize_register(at,				       '$at').
normalize_register(sp,				       '$sp').
normalize_register(f(0),			       '$f0').
normalize_register(f(1),			       '$f2').
normalize_register(f(2),			       '$f4').
normalize_register(f(3),			       '$f6').
normalize_register(f(4),			       '$f8').
normalize_register(f(5),			       '$f10').
normalize_register(f(6),			       '$f12').
normalize_register(f(7),			       '$f14').
normalize_register(f(8),			       '$f16').
normalize_register(f(9),			       '$f18').
normalize_register(f(10),			      '$f20').
normalize_register(f(11),			      '$f22').
normalize_register(f(12),			      '$f24').
normalize_register(f(13),			      '$f26').
normalize_register(f(14),			      '$f28').
normalize_register(f(15),			      '$f30').
output_label_expression(Procedure) :-
	procedure(Procedure), !,
	output_procedure(Procedure).
output_label_expression(LocalLabel) :-
	output_local_label(LocalLabel), !.
output_label_expression(NumericLabel/f) :- !,
	output_numeric_label(NumericLabel),
	format("f", []).
output_label_expression(NumericLabel/b) :-
	output_numeric_label(NumericLabel),
	format("b", []).
procedure(Atom/Arity) :-
	atom(Atom),
	nonnegative(Arity), !.
procedure(Atom) :-
	atom(Atom).
output_procedure(Atom/Arity) :- !,
	atom_chars(Atom, Chars),
	output_chars(Chars),
	format("_~d", Arity).
output_procedure(Atom) :-
	atom_chars(Atom, Chars),
	output_chars(Chars).
output_local_label(l(Procedure, I)) :-
	write('Ll_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(i(Procedure, I)) :-
	write('Li_'),
	output_procedure(Procedure),
	format("_~d", I).
output_local_label(s(Procedure, I)) :-
	write('Ls_'),
	output_procedure(Procedure),
	format("_~d", I).
output_numeric_label(I) :-
	format("~d", I).
output_chars([]).
output_chars([0'Z|Cs]) :- !,	% 0'Z is an escape character.
        put(0'Z), put(0'Z),
        output_chars(Cs).
output_chars([0'X|Cs]) :- !,	% 0'X is an escape character.
        put(0'X), put(0'X),
        output_chars(Cs).
output_chars([C|Cs]) :-
        C >= 0'0, C =< 0'9, !,
        put(C),
        output_chars(Cs).
output_chars([C|Cs]) :-
        C >= 0'A, C =< 0'W, !,
        put(C),
        output_chars(Cs).
output_chars([0'Y|Cs]) :- !,
        put(0'Y),
        output_chars(Cs).
output_chars([C|Cs]) :-
        C >= 0'a, C =< 0'z, !,
        put(C),
        output_chars(Cs).
output_chars([0'_|Cs]) :- !,
        put(0'_),
        output_chars(Cs).
output_chars([0'#|Cs]) :- !,
        put(0'Z), put(0'B),
        output_chars(Cs).
output_chars([0'$|Cs]) :- !,
        put(0'Z), put(0'C),
        output_chars(Cs).
output_chars([0'&|Cs]) :- !,
        put(0'Z), put(0'D),
        output_chars(Cs).
output_chars([0'*|Cs]) :- !,
        put(0'Z), put(0'F),
        output_chars(Cs).
output_chars([0'+|Cs]) :- !,
        put(0'Z), put(0'G),
        output_chars(Cs).
output_chars([0'-|Cs]) :- !,
        put(0'Z), put(0'H),
        output_chars(Cs).
output_chars([0'.|Cs]) :- !,
        put(0'Z), put(0'J),
        output_chars(Cs).
output_chars([0'/|Cs]) :- !,
        put(0'Z), put(0'K),
        output_chars(Cs).
output_chars([0':|Cs]) :- !,
        put(0'Z), put(0'L),
        output_chars(Cs).
output_chars([0'<|Cs]) :- !,
        put(0'Z), put(0'M),
        output_chars(Cs).
output_chars([0'=|Cs]) :- !,
        put(0'Z), put(0'N),
        output_chars(Cs).
output_chars([0'>|Cs]) :- !,
        put(0'Z), put(0'P),
        output_chars(Cs).
output_chars([0'?|Cs]) :- !,
        put(0'Z), put(0'Q),
        output_chars(Cs).
output_chars([0'@|Cs]) :- !,
        put(0'Z), put(0'R),
        output_chars(Cs).
output_chars([0'\\|Cs]) :- !,
        put(0'Z), put(0'S),
        output_chars(Cs).
output_chars([0'^|Cs]) :- !,
        put(0'Z), put(0'T),
        output_chars(Cs).
output_chars([0'`|Cs]) :- !,
        put(0'Z), put(0'V),
        output_chars(Cs).
output_chars([0'~|Cs]) :- !,
        put(0'Z), put(0'W),
        output_chars(Cs).
output_chars([0'(|Cs]) :- !,
        put(0'X), put(0'B),
        output_chars(Cs).
output_chars([0')|Cs]) :- !,
        put(0'X), put(0'C),
        output_chars(Cs).
output_chars([0',|Cs]) :- !,
        put(0'X), put(0'D),
        output_chars(Cs).
output_chars([0'[|Cs]) :- !,
        put(0'X), put(0'F),
        output_chars(Cs).
output_chars([0']|Cs]) :- !,
        put(0'X), put(0'G),
        output_chars(Cs).
output_chars([0'{|Cs]) :- !,
        put(0'X), put(0'H),
        output_chars(Cs).
output_chars([0'||Cs]) :- !,
        put(0'X), put(0'J),
        output_chars(Cs).
output_chars([0'}|Cs]) :- !,
        put(0'X), put(0'K),
        output_chars(Cs).
output_chars([0'"|Cs]) :- !,
        put(0'X), put(0'L),
        output_chars(Cs).
output_chars([0''|Cs]) :- !,
        put(0'X), put(0'M),
        output_chars(Cs).
output_chars([0';|Cs]) :- !,
        put(0'X), put(0'N),
        output_chars(Cs).
output_chars([0'!|Cs]) :- !,
        put(0'X), put(0'P),
        output_chars(Cs).
output_chars([_|Cs]) :-
        put(0'X), put(0'Q),
        output_chars(Cs).
procedure_data(Procedure0, Procedure, Procedure0, Procedure).
encode_chain(AC+ST+IL, FirstProcedure) :-
	o(Stream),
	set_output(Stream),
	output_initialize(IL, FirstProcedure),
	encode_name_hash_table(ST, Buckets),
	encode_initial_atom_table(AC),
	encode_initial_system_heap(Buckets, Names),
	encode_initial_firm_heap(Names),
	encode_offboard_registers.
output_initialize(IL, FirstProcedure) :-
	normalize_register(t(0), T0),
	normalize_register(b, B),
	normalize_register(e, E),
	normalize_register(cp, CP),
	output_split,
	format("\t.globl\tinitialize\n", []),	% procedure(initialize).
	( dbx ->				% "
	    format("\t.ent\tinitialize\n", [])	% "
	; true					% "
	),					% "
	format("initialize:\n", []),		% "
	format("\t.set\tnoreorder\n", []),	% allocate(0).
	format("\tbltu\t~a,~a,1f\n", [B, E]),	% "
	format("\tmove\t~a,~a\n", [T0, E]),	% "
	format("\t.set\treorder\n", []),	% "
	format("\tmove\t~a,~a\n", [E, B]),	% "
	format("1:\n", []),			% "
	format("\tsw\t~a,0(~a)\n", [T0, E]),	% "
	format("\tsw\t~a,4(~a)\n", [CP, E]),	% "
	format("\taddu\t~a,8\n", E),		% "
	output_initializer_calls(IL),
	format("\tlw\t~a,-4(~a)\n", [CP, E]),	% deallocate(0).
	format("\tlw\t~a,-8(~a)\n", [E, E]),	% "
	format("\tj\t", []),			% jump(FirstProcedure).
	output_procedure(FirstProcedure),	% "
	nl,					% "
	( dbx ->
	    format("\t.end\tinitialize\n", [])
	; true
	).
output_initializer_calls([]) :- !.
output_initializer_calls([Procedure|IL]) :-
	format("\tjal\t", []),			% call(Procedure).
	output_procedure(Procedure),		% "
	nl,					% "
	output_initializer_calls(IL).
encode_name_hash_table(ST, Buckets) :-
	output_table_header('NameHashTable'),
	functor(ST, tree_32, 32),
	encode_name_hash_table(0, ST, Buckets, []).
encode_name_hash_table(32, _) --> !.
encode_name_hash_table(I0, ST) -->
	{I is I0+1,
	 arg(I, ST, SubTable),
	 functor(SubTable, tree_32, 32)},
	encode_name_hash_table_1(0, SubTable),
	encode_name_hash_table(I, ST).
encode_name_hash_table_1(32, _) --> !.
encode_name_hash_table_1(I0, SubTable) -->
	{I is I0+1,
	 arg(I, SubTable, Bucket)},
	encode_bucket(Bucket),
	encode_name_hash_table_1(I, SubTable).
encode_bucket(Bucket) -->
	{var(Bucket), !,
	 output_word_integer(0)},
	[0].
encode_bucket(Bucket) -->
	{Bucket = [_-[(AtomOrdinal,_)|_]|_],
	 output_word_atom_block_label(AtomOrdinal)},
	[Bucket].
encode_initial_atom_table(AC) :-
	output_table_header('InitialAtomTable'),
	encode_initial_atom_table(0, AC),
	output_table_trailer('InitialAtomTableNext').
encode_initial_atom_table(AC, AC) :- !.
encode_initial_atom_table(AtomOrdinal, AC) :-
	output_word_atom_block_label(AtomOrdinal),
	AtomOrdinal1 is AtomOrdinal+1,
	encode_initial_atom_table(AtomOrdinal1, AC).
encode_initial_system_heap(Buckets, Names) :-
	output_table_header('InitialSystemHeap'),
	encode_initial_system_heap(Buckets, Names, []),
	output_table_trailer('InitialSystemHeapNext').
encode_initial_system_heap([]) -->
	{true}.
encode_initial_system_heap([0|Buckets]) --> !,
	encode_initial_system_heap(Buckets).
encode_initial_system_heap([Bucket|Buckets]) -->
	encode_bucket(Bucket, _),
	encode_initial_system_heap(Buckets).
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)]], AtomOrdinal) --> !,
	[AtomOrdinal-Atom],
	{encode_atom(AtomOrdinal, Atom, ProcedureType, _, _)}.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)|Functors]], AtomOrdinal) -->
!,	[AtomOrdinal-Atom],
	{encode_functors(Functors, Atom, _, FirstFunctorArity),
	 encode_atom(AtomOrdinal, Atom, ProcedureType, _, FirstFunctorArity)}.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)]|Bucket], AtomOrdinal) --> !,
	[AtomOrdinal-Atom],
	encode_bucket(Bucket, NextAtomOrdinal),
	{encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal, _)}.
encode_bucket([Atom-[(AtomOrdinal,ProcedureType)|Functors]|Bucket],
	      AtomOrdinal) -->
	[AtomOrdinal-Atom],
	encode_bucket(Bucket, NextAtomOrdinal),
	{encode_functors(Functors, Atom, _, FirstFunctorArity),
	 encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal,
		     FirstFunctorArity)}.
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),0,0), Atom,
		NextFunctorArity, Arity) :- !,
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       NextFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),0,Right), Atom,
		NextFunctorArity, Arity) :- !,
	encode_functors(Right, Atom, NextFunctorArity, RightFirstFunctorArity),
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       RightFirstFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),Left,0), Atom,
		NextFunctorArity, LeftFirstFunctorArity) :- !,
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       NextFunctorArity),
	encode_functors(Left, Atom, Arity, LeftFirstFunctorArity).
encode_functors(tree_2(Arity-(AtomOrdinal,ProcedureType),Left,Right), Atom,
		NextFunctorArity, LeftFirstFunctorArity) :-
	encode_functors(Right, Atom, NextFunctorArity, RightFirstFunctorArity),
	encode_functor(AtomOrdinal, Arity, ProcedureType, Atom,
		       RightFirstFunctorArity),
	encode_functors(Left, Atom, Arity, LeftFirstFunctorArity).
encode_atom(AtomOrdinal, Atom, ProcedureType, NextAtomOrdinal,
	    FirstFunctorArity) :-
	output_atom_block_label(AtomOrdinal),
	output_word_atom(AtomOrdinal),
	( Atom \== '' ->
	    output_word_name_label(AtomOrdinal)
	; output_word_atom(0)
	),
	( nonvar(ProcedureType) ->
	    output_word_databases_block_label(AtomOrdinal, 0)
	; output_word_integer(0)
	),
	output_word_integer(0),
	( nonvar(NextAtomOrdinal) ->
	    output_word_atom_block_label(NextAtomOrdinal)
	; output_word_integer(0)
	),
	( nonvar(FirstFunctorArity) ->
	    output_word_functor_block_label(AtomOrdinal, FirstFunctorArity)
	; output_word_integer(0)
	),
	( nonvar(ProcedureType) ->
	    output_databases_block_label(AtomOrdinal, 0),
	    ( ProcedureType = compiled ->
		output_word_integer(2),
		output_word_procedure(Atom/0),
		output_word_integer(0)
	    ; ProcedureType = (foreign, Routine) ->
		output_word_integer(3),
		output_word_procedure(Routine),
		output_word_integer(0)
	    )
	; true
	).
encode_functor(AtomOrdinal, Arity, ProcedureType, Atom, NextFunctorArity) :-
	output_functor_block_label(AtomOrdinal, Arity),
	output_word_integer(Arity),
	( nonvar(ProcedureType) ->
	    output_word_databases_block_label(AtomOrdinal, Arity)
	; output_word_integer(0)
	),
	( nonvar(NextFunctorArity) ->
	    output_word_functor_block_label(AtomOrdinal, NextFunctorArity)
	; output_word_integer(0)
	),
	( nonvar(ProcedureType) ->
	    output_databases_block_label(AtomOrdinal, Arity),
	    ( ProcedureType = compiled ->
		output_word_integer(2),
		output_word_procedure(Atom/Arity),
		output_word_integer(0)
	    ; ProcedureType = (foreign, Routine) ->
		output_word_integer(3),
		output_word_procedure(Routine),
		output_word_integer(0)
	    )
	; true
	).
encode_initial_firm_heap(Names) :-
	output_table_header('InitialFirmHeap'),
	encode_initial_firm_heap_1(Names),
	output_table_trailer('InitialFirmHeapNext').
encode_initial_firm_heap_1([]).
encode_initial_firm_heap_1([_-''|Names]) :- !,
	encode_initial_firm_heap_1(Names).
encode_initial_firm_heap_1([AtomOrdinal-Atom|Names]) :-
	atom_chars(Atom, Name),
	output_name_label(AtomOrdinal),
	format("\t.ascii\t\"", []),
	encode_name(Name),
	format("\\X00\"\n", []),
	encode_initial_firm_heap_1(Names).
encode_name([]) :- !.
encode_name([C|Cs]) :-
	encode_name_char(C),
	encode_name(Cs).
encode_name_char(0'") :- !,
	put(0'\\), put(0'").
encode_name_char(0'\\) :- !,
	put(0'\\), put(0'\\).
encode_name_char(C) :- C < 16, !,
	format("\\X0~16r", [C]).
encode_name_char(C) :- C < 32, !,
	format("\\X~16r", [C]).
encode_name_char(C) :-
	put(C).
encode_offboard_registers :-
	output_table_header('OffboardRegisters'),
	output_word_integer(0), % Name hash table
	output_word_integer(0), % Atom table
	output_word_integer(0), % Atom count
	output_word_integer(0), % System heap next
	output_word_integer(0), % Firm heap next
	output_word_integer(0), % Ref ID hash table
	output_word_integer(0), % Integer key tree
	output_word_integer(0), % Stream list
	output_word_integer(0), % Terminal list
	output_word_integer(0), % Current input stream
	output_word_integer(0), % Current output stream
	output_word_integer(0), % Clock
	output_word_integer(0), % Call block free
	output_word_integer(0), % Ref ID hash block free
	output_word_integer(0), % Clause block free
	output_word_integer(0), % Record block free
	output_word_integer(0), % Stream block free
	output_word_integer(0), % State block free
	output_word_integer(0), % Terminal block free
	output_word_integer(0), % Top level B
	output_skip(300).
output_word_integer(Ordinal) :-
	Hi is (Ordinal >> (16-4)) /\ 65535,
	Lo is ((Ordinal /\ ((1 << (16-4))-1)) <<
	       4)+7,
	format("\t.word\t", []),
	output_arg(immediate(Hi, Lo)),
	nl.
output_word_atom(AtomOrdinal) :-
	Specifier is 8+4,
	Hi is AtomOrdinal >> (16-Specifier),
	Lo is ((AtomOrdinal /\ ((1 << (16-Specifier))-1)) << Specifier)+15,
	format("\t.word\t", []),
	output_arg(immediate(Hi, Lo)),
	nl.
output_atom_block_label(AtomOrdinal) :-
	output_global_label(atomBlock, AtomOrdinal).
output_global_label(Prefix, Number) :-
	format("\t.globl\t~a~16r\n", [Prefix, Number]),
	format("~a~16r:\n", [Prefix, Number]).
output_word_atom_block_label(AtomOrdinal) :-
	output_word_label(atomBlock, AtomOrdinal).
output_word_label(Prefix, Number) :-
	format("\t.word\t~a~16r\n", [Prefix, Number]).
output_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.globl\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r0~16r:\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.globl\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r~16r:\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.globl\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity]),
	    format("functorBlock~16r_~16r_:\n", [AtomOrdinal, Arity])
	).
output_word_functor_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.word\tfunctorBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.word\tfunctorBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.word\tfunctorBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
output_databases_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("databasesBlock~16r0~16r:\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("databasesBlock~16r~16r:\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("databasesBlock~16r_~16r_:\n", [AtomOrdinal, Arity])
	).
output_word_databases_block_label(AtomOrdinal, Arity) :-
	( Arity < 16 ->
	    format("\t.word\tdatabasesBlock~16r0~16r\n", [AtomOrdinal, Arity])
	; Arity < 256 ->
	    format("\t.word\tdatabasesBlock~16r~16r\n", [AtomOrdinal, Arity])
	; % Arity >= 256 ->
	    format("\t.word\tdatabasesBlock~16r_~16r_\n", [AtomOrdinal, Arity])
	).
output_word_procedure(Procedure) :-
	format("\t.word\t", []),
	output_procedure(Procedure),
	nl.
output_name_label(AtomOrdinal) :-
	format("\t.align\t4\n", []),
	format("\t.globl\tname~16r\n", AtomOrdinal),
	format("name~16r:\n", AtomOrdinal).
output_word_name_label(AtomOrdinal) :-
	format("\t.word\tname~16r\n", [AtomOrdinal]).
output_skip(Words) :-
	Bytes is Words << 2,
	format("\t.space\t~d\n", Bytes).
output_table_header(Name) :-
	output_split,
	format("\t.data\n", []),
	format("\t.align\t2\n", []),
	output_C_global(Name).
output_table_trailer(Name) :-
	output_C_global(Name).
output_C_global(Name) :-
	format("\t.globl\t~a\n", [Name]),
	format("~a:\n", [Name]).
output_split :-
	format(" # split\n\t.set\tnobopt\n", []).
output_intermediate(I3_items) :-
	o(Stream),
	set_output(Stream),
	output_intermediate_1(I3_items).
output_intermediate_1([]).
output_intermediate_1([procedure(Procedure)|Items]) :- !,
	format("procedure(~q).\n", Procedure),
	output_intermediate_1(Items).
output_intermediate_1([simple_procedure(Procedure)|Items]) :- !,
	format("simple_procedure(~q).\n", Procedure),
	output_intermediate_1(Items).
output_intermediate_1([label(Label)|Items]) :- !,
	format("label(~q).\n", Label),
	output_intermediate_1(Items).
output_intermediate_1([verbose(Item)|Items]) :- !,
	format("% ~q\n", Item),
	output_intermediate_1(Items).
output_intermediate_1([invalid(Place,Item)|Items]) :- !,
	format("% ERROR: invalid ~q item: ~q\n", [Place,Item]),
	output_intermediate_1(Items).
output_intermediate_1([Item|Items]) :-
	format("\t~q.\n", Item),
	output_intermediate_1(Items).
