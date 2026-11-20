/*
 * back_end/sources/Prolog/back_end.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"

#if MODULAR
module	i4_to_i5.
export	i4_to_i5/2.
#endif

#if MODULAR && SOURCE
#if AQUARIUS
:- option(analyze).
:- option(float).
:- notoption(comment).
#endif

:- prolog_flag(character_escapes, _, on).
#endif


% pass 5: intermediate 4 to intermediate 5

#if MODULAR && (MODES | SOURCE)
:- ENTRY(i4_to_i5(A,B),uninit(B),true,(nonvar(A),nonvar(B)),n).
#endif

#if SOURCE
#if MC68020
#if HPUX
i4_to_i5(I4_items, I5_items) :-
	arithmetics(I4_items, I5_items0, []),
	branches(I5_items0, [unknown|1]+_, I5_items1, []),
	numeric_labels(I5_items1, [unknown|1]+_+_, I5_items, []).
#endif
#if SUNOS
i4_to_i5(I4_items, I5_items) :-
	arithmetics(I4_items, I5_items, []).
#endif
#endif

#if SPARC
i4_to_i5(I4_items, I5_items) :-
	arithmetics(I4_items, I5_items, []).
#endif

#if MIPS
i4_to_i5(I4_items, I5_items) :-
	arithmetics(I4_items, I5_items0, []),
	branches(no, I5_items0, I5_items).
#endif

#if PARISC
i4_to_i5(I4_items, I5_items) :-
	immediates(I4_items, I5_items0, []),
	numeric_labels(I5_items0, [unknown|1]+_+_, I5_items, []).
#endif


#if MC68020
arithmetics([]) -->
	{true}.
arithmetics([addl(0, _)|Items]) --> !,
	arithmetics(Items).
arithmetics([addl(immediate(0, 0), _)|Items]) --> !,
	arithmetics(Items).
arithmetics([addl(immediate(0, Lo), X)|Items]) -->
	{Lo =< 8}, !,
	[addql(immediate(0, Lo), X)],
	arithmetics(Items).
arithmetics([subl(0, _)|Items]) --> !,
	arithmetics(Items).
arithmetics([subl(immediate(0, 0), _)|Items]) --> !,
	arithmetics(Items).
arithmetics([subl(immediate(0, Lo), X)|Items]) -->
	{Lo =< 8}, !,
	[subql(immediate(0, Lo), X)],
	arithmetics(Items).
arithmetics([lsll(0, _)|Items]) --> !,
	arithmetics(Items).
arithmetics([lsll(Specifier, X)|Items]) -->
	{integer(Specifier), Specifier > 8}, !,
	[lsll(8, X)],
	{Specifier1 is Specifier-8},
	arithmetics([lsll(Specifier1, X)|Items]).
arithmetics([asrl(0, _)|Items]) --> !,
	arithmetics(Items).
arithmetics([asrl(Specifier, X)|Items]) -->
	{integer(Specifier), Specifier > 8}, !,
	[asrl(8, X)],
	{Specifier1 is Specifier-8},
	arithmetics([asrl(Specifier1, X)|Items]).
arithmetics([lsrl(0, _)|Items]) --> !,
	arithmetics(Items).
arithmetics([lsrl(Specifier, X)|Items]) -->
	{integer(Specifier), Specifier > 8}, !,
	[lsrl(8, X)],
	{Specifier1 is Specifier-8},
	arithmetics([lsrl(Specifier1, X)|Items]).
arithmetics([Item|Items]) -->
	[Item],
	arithmetics(Items).
#endif

#if HPUX
# if MC68020
branches([], _) -->
	{true}.
branches([jeq(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jeq(Address1)],
	branches(Items, State).
branches([jne(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jne(Address1)],
	branches(Items, State).
branches([jlt(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jlt(Address1)],
	branches(Items, State).
branches([jge(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jge(Address1)],
	branches(Items, State).
branches([jgt(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jgt(Address1)],
	branches(Items, State).
branches([jle(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jle(Address1)],
	branches(Items, State).
branches([jmi(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jmi(Address1)],
	branches(Items, State).
branches([jpl(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jpl(Address1)],
	branches(Items, State).
branches([jhi(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jhi(Address1)],
	branches(Items, State).
branches([jls(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[jls(Address1)],
	branches(Items, State).
branches([fjgt(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[fjgt(Address1)],
	branches(Items, State).
branches([fjle(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[fjle(Address1)],
	branches(Items, State).
branches([fjlt(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[fjlt(Address1)],
	branches(Items, State).
branches([fjge(Address)|Items], State) --> !,
	{maybe_hop(Address, Address1, State)},
	[fjge(Address1)],
	branches(Items, State).
branches([jmp(AddressOrRegister)|Items], State) --> !,
	[jmp(AddressOrRegister)],
	insert_hops(State, State1),
	branches(Items, State1).
branches([procedure(Procedure)|Items], State) --> !,
	{reinitialize_label_data(Procedure, State, State1)},
	[procedure(Procedure)],
	branches(Items, State1).
branches([simple_procedure(Procedure)|Items], State) --> !,
	{reinitialize_label_data(Procedure, State, State1)},
	[simple_procedure(Procedure)],
	branches(Items, State1).
branches([Item|Items], State) -->
	[Item],
	branches(Items, State).

maybe_hop(e(Procedure), HopLabel, State) :- !,
	declare_hop(e(Procedure), HopLabel, State).
maybe_hop(Atom/Arity, HopLabel, State) :-
	atom(Atom),
	nonnegative(Arity), !,
	declare_hop(Atom/Arity, HopLabel, State).
maybe_hop(Atom, HopLabel, State) :-
	atom(Atom), !,
	declare_hop(Atom, HopLabel, State).
maybe_hop(Address, Address, _).


declare_hop(Address, HopLabel, _+Hops) :-
	member(Address-HopLabel, Hops).


insert_hops([Procedure|I0]+Hops, [Procedure|I]+_) -->
	insert_hops(Hops, Procedure, I0, I).

insert_hops([], _, I, I) --> !.
insert_hops([Address-HopLabel|Hops], Procedure, I0, I) -->
	{HopLabel = s(Procedure, I0),
	 I1 is I0+1},
	[label(HopLabel),
	 jmp(Address)],
	insert_hops(Hops, Procedure, I1, I).


reinitialize_label_data(Procedure, _+Hops, [Procedure|1]+Hops).

numeric_labels([], _) -->
	{true}.
numeric_labels([jeq(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jeq(Address1)],
	numeric_labels(Items, State).
numeric_labels([jne(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jne(Address1)],
	numeric_labels(Items, State).
numeric_labels([jlt(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jlt(Address1)],
	numeric_labels(Items, State).
numeric_labels([jge(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jge(Address1)],
	numeric_labels(Items, State).
numeric_labels([jgt(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jgt(Address1)],
	numeric_labels(Items, State).
numeric_labels([jle(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jle(Address1)],
	numeric_labels(Items, State).
numeric_labels([jmi(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jmi(Address1)],
	numeric_labels(Items, State).
numeric_labels([jpl(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jpl(Address1)],
	numeric_labels(Items, State).
numeric_labels([jhi(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jhi(Address1)],
	numeric_labels(Items, State).
numeric_labels([jls(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jls(Address1)],
	numeric_labels(Items, State).
numeric_labels([fjgt(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[fjgt(Address1)],
	numeric_labels(Items, State).
numeric_labels([fjle(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[fjle(Address1)],
	numeric_labels(Items, State).
numeric_labels([fjlt(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[fjlt(Address1)],
	numeric_labels(Items, State).
numeric_labels([fjge(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[fjge(Address1)],
	numeric_labels(Items, State).
numeric_labels([jmp(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[jmp(Address1)],
	numeric_labels(Items, State).
numeric_labels([lea(Address, Destination)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[lea(Address1, Destination)],
	numeric_labels(Items, State).
numeric_labels([procedure(Procedure)|Items], State) --> !,
	{reinitialize_label_data_1(Procedure, State, State1)},
	[procedure(Procedure)],
	numeric_labels(Items, State1).
numeric_labels([simple_procedure(Procedure)|Items], State) --> !,
	{reinitialize_label_data_1(Procedure, State, State1)},
	[simple_procedure(Procedure)],
	numeric_labels(Items, State1).
numeric_labels([label(Label)|Items], State) --> !,
	{maybe_replace_definition(Label, Label1, State, State1)},
	[label(Label1)],
	numeric_labels(Items, State1).
numeric_labels([Item|Items], State) -->
	[Item],
	numeric_labels(Items, State).
# endif

# if PARISC
immediates([]) -->
	{true}.
immediates([addi(0, X, X)|Items]) --> !,
	immediates(Items).
immediates([addi(0, X, Y)|Items]) --> !,
	[copy(X, Y)],
	immediates(Items).
immediates([addi(immediate(0, 0), X, X)|Items]) --> !,
	immediates(Items).
immediates([addi(immediate(0, 0), X, Y)|Items]) --> !,
	[copy(X, Y)],
	immediates(Items).
immediates(['comib,='(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,='(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,<>'(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,<>'(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,>'(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,>'(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,<='(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,<='(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,<'(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,<'(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,>='(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,>='(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,>>'(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,>>'(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,<<='(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,<<='(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,<<'(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,<<'(immediate,Source,Address)],
	immediates(Items).
immediates(['comib,>>='(Immediate,Source,Address)|Items]) -->
	{immediate_too_large(Immediate)}, !,
	[ldi(Immediate,immediate),
	 'comb,>>='(immediate,Source,Address)],
	immediates(Items).
immediates([Item|Items]) -->
	[Item],
	immediates(Items).

numeric_labels([], _) -->
	{true}.
numeric_labels(['comib,='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,<>'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,<>'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,>'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,>'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,>='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,>='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,<'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,<'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,<='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,<='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,>>'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,>>'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,>>='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,>>='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,<<'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,<<'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comib,<<='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comib,<<='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,<>'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,<>'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,>'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,>'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,>='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,>='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,<'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,<'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,<='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,<='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,>>'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,>>'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,>>='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,>>='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,<<'(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,<<'(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels(['comb,<<='(S1,S2,Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	['comb,<<='(S1,S2,Address1)],
	numeric_labels(Items, State).
numeric_labels([b(Address)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[b(Address1)],
	numeric_labels(Items, State).
numeric_labels([bl(Address, Reg)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[bl(Address1, Reg)],
	numeric_labels(Items, State).
numeric_labels([set(Address, Destination)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[set(Address1, Destination)],
	numeric_labels(Items, State).
numeric_labels([ldil(left(Address), Destination)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[ldil(left(Address1), Destination)],
	numeric_labels(Items, State).
numeric_labels([ldo(Source+right(Address), Destination)|Items], State) --> !,
	{maybe_replace_reference(Address, Address1, State)},
	[ldo(Source+right(Address1), Destination)],
	numeric_labels(Items, State).
numeric_labels([procedure(Procedure)|Items], State) --> !,
	{reinitialize_label_data_1(Procedure, State, State1)},
	[procedure(Procedure)],
	numeric_labels(Items, State1).
numeric_labels([simple_procedure(Procedure)|Items], State) --> !,
	{reinitialize_label_data_1(Procedure, State, State1)},
	[simple_procedure(Procedure)],
	numeric_labels(Items, State1).
numeric_labels([label(Label)|Items], State) --> !,
	{maybe_replace_definition(Label, Label1, State, State1)},
	[label(Label1)],
	numeric_labels(Items, State1).
numeric_labels([Item|Items], State) -->
	[Item],
	numeric_labels(Items, State).

immediate_too_large(Immediate) :-
	integer(Immediate), !,
	( Immediate > 15 ; Immediate < -16 ), !.
immediate_too_large(immediate(Hi,Lo)) :- !,
	( Hi ==  0, Lo >  15
	; Hi == -1, Lo < -16
	; true ), !.
# endif

maybe_replace_reference(NumericLabel/b, ReplaceLabel, State) :- !,
	replace_backward_reference(NumericLabel, ReplaceLabel, State).
maybe_replace_reference(NumericLabel/f, ReplaceLabel, State) :- !,
	replace_forward_reference(NumericLabel, ReplaceLabel, State).
maybe_replace_reference(Address, Address, _).

maybe_replace_definition(NumericLabel, ReplaceLabel, State0, State) :-
	positive(NumericLabel), !,
	replace_definition(NumericLabel, ReplaceLabel, State0, State).
maybe_replace_definition(Label, Label, State, State).


replace_backward_reference(NumericLabel, ReplaceLabel,
			   _+Backwards+_) :-
	( specified_member(NumericLabel-ReplaceLabel, Backwards) ->
	    true
	; fatal('backward reference to unknown numeric label')
	).


replace_forward_reference(NumericLabel, ReplaceLabel,
			  _+_+Forwards) :-
	member(NumericLabel-ReplaceLabel, Forwards).


replace_definition(NumericLabel, ReplaceLabel,
		   [Procedure|I0]+Backwards0+Forwards0,
		   [Procedure|I]+Backwards+Forwards) :-
	ReplaceLabel = n(Procedure, I0),
	I is I0+1,
	delete(NumericLabel-ReplaceLabel, Forwards0, Forwards),
	delete(NumericLabel-_, Backwards0, Backwards),
	member(NumericLabel-ReplaceLabel, Backwards).


reinitialize_label_data_1(Procedure,
			  _+Backwards+Forwards,
			  [Procedure|1]+Backwards+Forwards).
#endif

#if SPARC
arithmetics([]) -->
	{true}.
arithmetics([add(X, 0, X)|Items]) --> !,
	arithmetics(Items).
arithmetics([add(X, immediate(0, 0), X)|Items]) --> !,
	arithmetics(Items).
arithmetics([add(X, 0, Y)|Items]) --> !,
	[mov(X, Y)],
        arithmetics(Items).
arithmetics([add(X, immediate(0, 0), Y)|Items]) --> !,
	[mov(X, Y)],
        arithmetics(Items).
arithmetics([sub(X, 0, X)|Items]) --> !,
	arithmetics(Items).
arithmetics([sub(X, immediate(0, 0), X)|Items]) --> !,
	arithmetics(Items).
arithmetics([sub(X, 0, Y)|Items]) --> !,
	[mov(X, Y)],
        arithmetics(Items).
arithmetics([sub(X, immediate(0, 0), Y)|Items]) --> !,
	[mov(X, Y)],
        arithmetics(Items).
arithmetics([or(X, 0, X)|Items]) --> !,
	arithmetics(Items).
arithmetics([or(X, immediate(0, 0), X)|Items]) --> !,
	arithmetics(Items).
arithmetics([or(X, 0, Y)|Items]) --> !,
	[mov(X, Y)],
        arithmetics(Items).
arithmetics([or(X, immediate(0, 0), Y)|Items]) --> !,
	[mov(X, Y)],
        arithmetics(Items).
arithmetics([Item|Items]) -->
	[Item],
	arithmetics(Items).
#endif

#if MIPS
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
	     Offset-Offset1 < MAXIMUM_BRANCH_OFFSET
	;  % Offset1 >= Offset ->
	     Offset1-Offset < MAXIMUM_BRANCH_OFFSET
	), !.
maybe_hop(e(Procedure), _, _, HopLabel, State0, State) :- !,
	declare_hop(e(Procedure), HopLabel, State0, State).
maybe_hop(Address, Offset, AT, Address, State, State) :-
	address_table(Address, Offset1, AT),
	nonvar(Offset1),
	(  Offset1 < Offset ->
	     Offset-Offset1 < MAXIMUM_BRANCH_OFFSET
	;  % Offset1 >= Offset ->
	     Offset1-Offset < MAXIMUM_BRANCH_OFFSET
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
#endif
#endif

#if MODULAR
end i4_to_i5.
#endif
