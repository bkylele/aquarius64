/*
 * back_end/sources/Prolog/back_end.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"

#if MODULAR
module	i1_to_i2.
import	fatal/1,
	insert_element/3,
	remove_element/3.
export	i1_to_i2/2.
#endif

#if MODULAR && SOURCE
#if AQUARIUS
#include "top.modes"
:- option(analyze).
:- option(float).
:- notoption(comment).
#endif

:- prolog_flag(character_escapes, _, on).
#endif


% pass 2: intermediate 1 to intermediate 2

#if MODULAR && (MODES | SOURCE)
:- ENTRY(i1_to_i2(A,B),uninit(B),true,nonvar(A),n).
#endif

#if SOURCE
#if MC68020
i1_to_i2(I1_items, I2_items) :-
	i1_to_i2(I1_items, [0,1,2]+[0]+[unknown|1], I2_items, []).
#endif

#if MIPS | SPARC | PARISC
i1_to_i2(I1_items, I2_items) :-
	i1_to_i2(I1_items, [0,1,2]+[unknown|1], I2_items, []).
#endif


#if MC68020
i1_to_i2([], _) -->
	{true}.
i1_to_i2([label(i(Procedure, I)), label(i(Procedure, I))|Items], State) --> !,
	i1_to_i2([label(i(Procedure, I))|Items], State).
i1_to_i2([jmp(Address), label(i(Procedure, I)), jmp(i(Procedure, I))|Items],
	 State) --> !,
	[jmp(Address)],
	i1_to_i2(Items, State).
i1_to_i2([Item|Items], State) -->
%%	{write(Item), nl, write(State), nl},
	i1_to_i2(Item, State, State1),
	i1_to_i2(Items, State1).
#endif

#if SPARC
i1_to_i2([], _) -->
	{true}.
i1_to_i2([label(i(Procedure, I)), label(i(Procedure, I))|Items], State) --> !,
	i1_to_i2([label(i(Procedure, I))|Items], State).
i1_to_i2([ba(Address), nop, label(i(Procedure, I)),
	  ba(i(Procedure, I)), nop|Items], State) --> !,
	[ba(Address),nop],
	i1_to_i2(Items, State).
i1_to_i2([Item|Items], State) -->
%%	{write(Item), nl, write(State), nl},
	i1_to_i2(Item, State, State1),
	i1_to_i2(Items, State1).
#endif

#if MIPS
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
#endif

#if PARISC
i1_to_i2([], _) -->
	{true}.
i1_to_i2([label(i(Procedure, I)), label(i(Procedure, I))|Items], State) --> !,
	i1_to_i2([label(i(Procedure, I))|Items], State).
i1_to_i2([b(Address), nop, label(i(Procedure, I)),
	  b(i(Procedure, I)), nop|Items], State) --> !,
	[b(Address),nop],
	i1_to_i2(Items, State).
i1_to_i2([Item|Items], State) -->
%%	{write(Item), nl, write(State), nl},
	i1_to_i2(Item, State, State1),
	i1_to_i2(Items, State1).
#endif


i1_to_i2(allocate_temporary(Temporary), State0, State) --> !,
	{allocate_temporary(Temporary, State0, State)}.

#if MC68020
i1_to_i2(allocate_prefer_address_temporary(Temporary), State0, State) --> !,
	{allocate_prefer_address_temporary(Temporary, State0, State)}.

i1_to_i2(allocate_data_temporary(Temporary), State0, State) --> !,
	{allocate_data_temporary(Temporary, State0, State)}.

i1_to_i2(allocate_address_temporary(Temporary), State0, State) --> !,
	{allocate_address_temporary(Temporary, State0, State)}.
#endif

i1_to_i2(free_temporary(Temporary), State0, State) --> !,
	{free_temporary(Temporary, State0, State)}.

#if MC68020
i1_to_i2(free_data_temporary(Temporary), State0, State) --> !,
	{free_data_temporary(Temporary, State0, State)}.

i1_to_i2(free_address_temporary(Temporary), State0, State) --> !,
	{free_address_temporary(Temporary, State0, State)}.
#endif

i1_to_i2(maybe_allocate_temporary(Register), State0, State) --> !,
	{maybe_allocate_temporary(Register, State0, State)}.

#if MC68020
i1_to_i2(maybe_allocate_prefer_address_temporary(Register), State0, State) -->
!,	{maybe_allocate_prefer_address_temporary(Register, State0, State)}.

i1_to_i2(maybe_allocate_data_temporary(Register), State0, State) --> !,
	{maybe_allocate_data_temporary(Register, State0, State)}.

i1_to_i2(maybe_allocate_address_temporary(Register), State0, State) --> !,
	{maybe_allocate_address_temporary(Register, State0, State)}.
#endif

i1_to_i2(maybe_free_temporary(Register), State0, State) --> !,
	{maybe_free_temporary(Register, State0, State)}.

#if MC68020
i1_to_i2(maybe_free_data_temporary(Register), State0, State) --> !,
	{maybe_free_data_temporary(Register, State0, State)}.

i1_to_i2(maybe_free_address_temporary(Register), State0, State) --> !,
	{maybe_free_address_temporary(Register, State0, State)}.
#endif

i1_to_i2(label(i(Procedure, I)), State0, State) --> !,
	{fetch_label_data(State0, Procedure, I),
	 I1 is I+1,
	 store_label_data(Procedure, I1, State0, State)},
	[label(i(Procedure, I))].

i1_to_i2(procedure(Procedure), State0, State) --> !,
%%	{write(procedure(Procedure)), nl, write(State0), nl},
	{store_label_data(Procedure, 1, State0, State)},
	[procedure(Procedure)].

i1_to_i2(simple_procedure(Procedure), State0, State) --> !,
	{store_label_data(Procedure, 1, State0, State)},
	[simple_procedure(Procedure)].

i1_to_i2(Item, State, State) -->
	[Item].


#if MC68020
allocate_temporary(dt(X),
		   DataTemporaries0+AddressTemporaries+LabelData,
		   DataTemporaries+AddressTemporaries+LabelData) :-
	(  remove_element(DataTemporaries0, X, DataTemporaries) ->
	     true
	;  nonvar(X) ->
	     DataTemporaries = DataTemporaries0
	), !.
allocate_temporary(at(X),
		   DataTemporaries+AddressTemporaries0+LabelData,
		   DataTemporaries+AddressTemporaries+LabelData) :-
	( remove_element(AddressTemporaries0, X, AddressTemporaries) ->
	    true
	; nonvar(X) ->
	    AddressTemporaries = AddressTemporaries0
	; fatal('cannot allocate temporary')
	).

allocate_prefer_address_temporary(at(X),
				  DataTemporaries+AddressTemporaries0+
				  LabelData,
				  DataTemporaries+AddressTemporaries+
				  LabelData) :-
	(  remove_element(AddressTemporaries0, X, AddressTemporaries) ->
	     true
	;  nonvar(X) ->
	     AddressTemporaries = AddressTemporaries0
	), !.
allocate_prefer_address_temporary(dt(X),
				  DataTemporaries0+AddressTemporaries+
				  LabelData,
				  DataTemporaries+AddressTemporaries+
				  LabelData) :-
	( remove_element(DataTemporaries0, X, DataTemporaries) ->
	    true
	; nonvar(X) ->
	    DataTemporaries = DataTemporaries0
	; fatal('cannot allocate temporary')
	).

allocate_data_temporary(dt(X),
			DataTemporaries0+AddressTemporaries+LabelData,
			DataTemporaries+AddressTemporaries+LabelData) :-
	( remove_element(DataTemporaries0, X, DataTemporaries) ->
	    true
	; nonvar(X) ->
	    DataTemporaries = DataTemporaries0
	; fatal('cannot allocate data temporary')
	).

allocate_address_temporary(at(X),
			   DataTemporaries+AddressTemporaries0+LabelData,
			   DataTemporaries+AddressTemporaries+LabelData) :-
	( remove_element(AddressTemporaries0, X, AddressTemporaries) ->
	    true
	; nonvar(X) ->
	    AddressTemporaries = AddressTemporaries0
	; fatal('cannot allocate address temporary')
	).
#endif

#if MIPS | SPARC | PARISC
allocate_temporary(t(X),
		   Temporaries0+LabelData,
		   Temporaries+LabelData) :-
	( remove_element(Temporaries0, X, Temporaries) ->
	    true
	; nonvar(X) ->
	    Temporaries = Temporaries0
	; fatal('cannot allocate temporary')
	).
#endif

#if MC68020
free_temporary(dt(I),
	       DataTemporaries0+AddressTemporaries+LabelData,
	       DataTemporaries+AddressTemporaries+LabelData) :- !,
	insert_element(DataTemporaries0, I, DataTemporaries).
free_temporary(at(I),
	       DataTemporaries+AddressTemporaries0+LabelData,
	       DataTemporaries+AddressTemporaries+LabelData) :-
	insert_element(AddressTemporaries0, I, AddressTemporaries).

free_data_temporary(dt(I),
		    DataTemporaries0+AddressTemporaries+LabelData,
		    DataTemporaries+AddressTemporaries+LabelData) :-
	insert_element(DataTemporaries0, I, DataTemporaries).

free_address_temporary(at(I),
		       DataTemporaries+AddressTemporaries0+LabelData,
		       DataTemporaries+AddressTemporaries+LabelData) :-
	insert_element(AddressTemporaries0, I, AddressTemporaries).
#endif

#if MIPS | SPARC | PARISC
free_temporary(t(I),
	       Temporaries0+LabelData,
	       Temporaries+LabelData) :-
	insert_element(Temporaries0, I, Temporaries).
#endif

#if MC68020
maybe_allocate_temporary(dt(X),
			 DataTemporaries0+AddressTemporaries+LabelData,
			 DataTemporaries+AddressTemporaries+LabelData) :-
	(  remove_element(DataTemporaries0, X, DataTemporaries) ->
	     true
	;  nonvar(X) ->
	     DataTemporaries = DataTemporaries0
	), !.
maybe_allocate_temporary(at(X),
			 DataTemporaries+AddressTemporaries0+LabelData,
			 DataTemporaries+AddressTemporaries+LabelData) :- !,
	( remove_element(AddressTemporaries0, X, AddressTemporaries) ->
	    true
	; nonvar(X) ->
	    AddressTemporaries = AddressTemporaries0
	; fatal('cannot allocate temporary')
	).
maybe_allocate_temporary(_,
			 State,
			 State).

maybe_allocate_prefer_address_temporary(at(X),
					DataTemporaries+AddressTemporaries0+
					LabelData,
					DataTemporaries+AddressTemporaries+
					LabelData) :-
	(  remove_element(AddressTemporaries0, X, AddressTemporaries) ->
	     true
	;  nonvar(X) ->
	     AddressTemporaries = AddressTemporaries0
	), !.
maybe_allocate_prefer_address_temporary(dt(X),
					DataTemporaries0+AddressTemporaries+
					LabelData,
					DataTemporaries+AddressTemporaries+
					LabelData) :- !,
	( remove_element(DataTemporaries0, X, DataTemporaries) ->
	    true
	; nonvar(X) ->
	    DataTemporaries = DataTemporaries0
	; fatal('cannot allocate temporary')
	).
maybe_allocate_prefer_address_temporary(_,
					State,
					State).

maybe_allocate_data_temporary(dt(X),
			      DataTemporaries0+AddressTemporaries+LabelData,
			      DataTemporaries+AddressTemporaries+LabelData) :-
!,	( remove_element(DataTemporaries0, X, DataTemporaries) ->
	    true
	; nonvar(X) ->
	    DataTemporaries = DataTemporaries0
	; fatal('cannot allocate data temporary')
	).
maybe_allocate_data_temporary(_,
			      State,
			      State).

maybe_allocate_address_temporary(at(X),
				 DataTemporaries+AddressTemporaries0+LabelData,
				 DataTemporaries+AddressTemporaries+LabelData)
:- !,	( remove_element(AddressTemporaries0, X, AddressTemporaries) ->
	    true
	; nonvar(X) ->
	    AddressTemporaries = AddressTemporaries0
	; fatal('cannot allocate address temporary')
	).
maybe_allocate_address_temporary(_,
				 State,
				 State).
#endif

#if MIPS | SPARC | PARISC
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
#endif

#if MC68020
maybe_free_temporary(dt(I),
		     DataTemporaries0+AddressTemporaries+LabelData,
		     DataTemporaries+AddressTemporaries+LabelData) :- !,
	insert_element(DataTemporaries0, I, DataTemporaries).
maybe_free_temporary(at(I),
		     DataTemporaries+AddressTemporaries0+LabelData,
		     DataTemporaries+AddressTemporaries+LabelData) :- !,
	insert_element(AddressTemporaries0, I, AddressTemporaries).
maybe_free_temporary(_,
		     State,
		     State).

maybe_free_data_temporary(dt(I),
			  DataTemporaries0+AddressTemporaries+LabelData,
			  DataTemporaries+AddressTemporaries+LabelData) :- !,
	insert_element(DataTemporaries0, I, DataTemporaries).
maybe_free_data_temporary(_,
			  State,
			  State).

maybe_free_address_temporary(at(I),
			     DataTemporaries+AddressTemporaries0+LabelData,
			     DataTemporaries+AddressTemporaries+LabelData) :-
!,	insert_element(AddressTemporaries0, I, AddressTemporaries).
maybe_free_address_temporary(_,
			     State,
			     State).
#endif

#if MIPS | SPARC | PARISC
maybe_free_temporary(t(I),
		     Temporaries0+LabelData,
		     Temporaries+LabelData) :- !,
	insert_element(Temporaries0, I, Temporaries).
maybe_free_temporary(_,
		     State,
		     State).
#endif


#if MC68020
store_label_data(Procedure, I,
		 DataTemporaries+AddressTemporaries+_,
		 DataTemporaries+AddressTemporaries+[Procedure|I]).
#endif

#if MIPS | SPARC | PARISC
store_label_data(Procedure, I,
		 Temporaries+_,
		 Temporaries+[Procedure|I]).
#endif

#if MC68020
fetch_label_data(_+_+[Procedure|I], Procedure, I).
#endif

#if MIPS | SPARC | PARISC
fetch_label_data(_+[Procedure|I], Procedure, I).
#endif
#endif

#if MODULAR
end i1_to_i2.
#endif
