/*
 * back_end/sources/Prolog/i3_to_i4.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"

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


% pass 4: intermediate 3 (.i) to intermediate 4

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


#if MC68020
i3_to_i4(cmpl(Source1, Source2)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	[cmpl(NormalSource1, Source2)].
i3_to_i4(cmpl([Source1Address], Source2)) -->> !,
	normalize_address(Source1Address, NormalSource1Address),
	[cmpl([NormalSource1Address], Source2)].

i3_to_i4(cmpb(Tag, Source)) -->>
	normalize_tag(Tag, NormalTag), !,
	[cmpb(NormalTag, Source)].

i3_to_i4(movl(val(tatm, Source1, Source2), Destination)) -->> !,
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	Hi is Source1 >> (16-Specifier),
	Lo is ((Source1 /\ ((1 << (16-Specifier))-1)) << Specifier)+
	      (Source2 << BITS_PER_DENUMERABLE_TAG)+TATM,
	[movl(immediate(Hi, Lo), Destination)].
i3_to_i4(movl(ord(atom, Source), Destination)) -->> !,
	symbol_to_ordinals(Source, AtomOrdinal, _),
	[movl(AtomOrdinal, Destination)].
i3_to_i4(movl(Source, [DestinationAddress])) -->>
	normalize_immediate(Source, NormalSource), !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[movl(NormalSource, [NormalDestinationAddress])].
i3_to_i4(movl(Source, [DestinationAddress])) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[movl(NormalSource, [NormalDestinationAddress])].
i3_to_i4(movl(Source, Destination)) -->>
	normalize_immediate(Source, NormalSource), !,
	[movl(NormalSource, Destination)].
i3_to_i4(movl(Source, Destination)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[movl(NormalSource, Destination)].
i3_to_i4(movl([SourceAddress], [DestinationAddress])) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[movl([NormalSourceAddress], [NormalDestinationAddress])].
i3_to_i4(movl([SourceAddress], Destination)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[movl([NormalSourceAddress], Destination)].
i3_to_i4(movl(Source, [DestinationAddress])) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[movl(Source, [NormalDestinationAddress])].

i3_to_i4(movb(Source, [DestinationAddress])) -->>
	normalize_immediate(Source, NormalSource), !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[movb(NormalSource, [NormalDestinationAddress])].
i3_to_i4(movb([SourceAddress], [DestinationAddress])) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[movb([NormalSourceAddress], [NormalDestinationAddress])].
i3_to_i4(movb([SourceAddress], Destination)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[movb([NormalSourceAddress], Destination)].
i3_to_i4(movb(Source, [DestinationAddress])) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[movb(Source, [NormalDestinationAddress])].

i3_to_i4(addl(tatm, Destination)) -->> !,
	[addl(immediate(0, TATM), Destination)].
i3_to_i4(addl(tint, Destination)) -->> !,
	[addl(immediate(0, TINT), Destination)].
i3_to_i4(addl(tflt, Destination)) -->> !,
	[addl(immediate(0, TFLT), Destination)].
i3_to_i4(addl(Source, Destination)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[addl(NormalSource, Destination)].
i3_to_i4(addl(Source, Destination)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[addl(NormalSource, Destination)].

i3_to_i4(subl(tint, Destination)) -->> !,
	[subl(immediate(0, TINT), Destination)].
i3_to_i4(subl(tflt, Destination)) -->> !,
	[subl(immediate(0, TFLT), Destination)].
i3_to_i4(subl(Source, Destination)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[subl(NormalSource, Destination)].
i3_to_i4(subl(Source, Destination)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[subl(NormalSource, Destination)].

i3_to_i4(andl(Source, Destination)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[andl(NormalSource, Destination)].

i3_to_i4(orl(Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
        [orl(NormalizedTag, Destination)].
i3_to_i4(orl(Source, Destination)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[orl(NormalSource, Destination)].

i3_to_i4(eorl(Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
        [eorl(NormalizedTag, Destination)].
i3_to_i4(eorl(Source, Destination)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[eorl(NormalSource, Destination)].

i3_to_i4(fadds(Source, Destination)) -->>
	normalize_immediate(Source, NormalizedSource), !,
	[fsubs(NormalizedSource, Destination)].
i3_to_i4(fsubs(Source, Destination)) -->>
	normalize_immediate(Source, NormalizedSource), !,
	[fsubs(NormalizedSource, Destination)].
i3_to_i4(fmuls(Source, Destination)) -->>
	normalize_immediate(Source, NormalizedSource), !,
	[fmuls(NormalizedSource, Destination)].
i3_to_i4(fdivs(Source, Destination)) -->>
	normalize_immediate(Source, NormalizedSource), !,
	[fdivs(NormalizedSource, Destination)].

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
#endif

#if SPARC
i3_to_i4(jmp(Address)) -->>
	normalize_address(Address, NormalAddress),
	[jmp(NormalAddress)].

i3_to_i4(cmp(Source1, Source2)) -->>
	normalize_immediate(Source2, NormalSource2), !,
	[cmp(Source1, NormalSource2)].

i3_to_i4(cmp(Source, Tag)) -->>
	normalize_tag(Tag, NormalTag), !,
	[cmp(Source, NormalTag)].

i3_to_i4(set(Source, Destination)) -->>
	normalize_immediate(Source, immediate(SHi,SLo)), !,
	( SHi =:= 0, SLo >= 0, SLo =< 4095, !,
	    [mov(SLo,Destination)]
        ; SHi =:= -1, SLo < 0, SLo >= -4096, !,
	    [mov(SLo,Destination)]
	; SLo /\ 1023 =:= 0, !,
	    Hi is (SHi << 6) \/ (SLo >> 10),
	    [sethi(Hi,Destination)]
	;   Hi is (SHi << 6) \/ ((SLo >> 12) << 2),
	    Lo is SLo /\ 4095,
	    [sethi(Hi,Destination),
	     or(Destination,Lo,Destination)] ).

i3_to_i4(mov(val(tatm, Source1, Source2), Destination)) -->> !,
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	Hi is Source1 >> (16-Specifier),
	Lo is ((Source1 /\ ((1 << (16-Specifier))-1)) << Specifier)+
	      (Source2 << BITS_PER_DENUMERABLE_TAG)+TATM,
	[set(immediate(Hi, Lo), Destination)].
i3_to_i4(set(ord(atom, Source), Destination)) -->> !,
	symbol_to_ordinals(Source, AtomOrdinal, _),
	[set(AtomOrdinal, Destination)].


#if CONST_TERMS
%needs to be after the set for normalize_immediate()

i3_to_i4(set(Tag^Label,Destination)) -->>
	normalize_tag(Tag,NTag),!,
	[sethi(hi(Label),Destination),
	 or(Destination,lo(Label+NTag),Destination)].

i3_to_i4(word(Source)) -->>
	normalize_immediate(Source, NormalImmediate), !,
	[word(NormalImmediate)].

% This assumes tags at the bottom.  Is that okay?
i3_to_i4(word(Tag^Label)) -->>
	normalize_tag(Tag,NTag),!,
	[word(Label+NTag)].
#endif

i3_to_i4(st(Source, [DestinationAddress])) -->>
	normalize_immediate(Source, NormalSource), !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[st(NormalSource, [NormalDestinationAddress])].
i3_to_i4(st(Source, [DestinationAddress])) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[st(Source, [NormalDestinationAddress])].
i3_to_i4(std(Source, [DestinationAddress])) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[std(Source, [NormalDestinationAddress])].
i3_to_i4(mov(Source, Destination)) -->>
	normalize_immediate(Source, NormalSource), !,
	[mov(NormalSource, Destination)].
i3_to_i4(mov(Source, Destination)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[mov(NormalSource, Destination)].
i3_to_i4(ld([SourceAddress], Destination)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[ld([NormalSourceAddress], Destination)].

%i3_to_i4(movb(Source, [DestinationAddress])) -->>
%	normalize_immediate(Source, NormalSource), !,
%	normalize_address(DestinationAddress, NormalDestinationAddress),
%	[movb(NormalSource, [NormalDestinationAddress])].
%i3_to_i4(movb([SourceAddress], [DestinationAddress])) -->> !,
%	normalize_address(SourceAddress, NormalSourceAddress),
%	normalize_address(DestinationAddress, NormalDestinationAddress),
%	[movb([NormalSourceAddress], [NormalDestinationAddress])].
%i3_to_i4(movb([SourceAddress], Destination)) -->> !,
%	normalize_address(SourceAddress, NormalSourceAddress),
%	[movb([NormalSourceAddress], Destination)].
%i3_to_i4(movb(Source, [DestinationAddress])) -->> !,
%	normalize_address(DestinationAddress, NormalDestinationAddress),
%	[movb(Source, [NormalDestinationAddress])].

i3_to_i4(add(Source, Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[add(Source, NormalizedTag, Destination)].
i3_to_i4(add(Source1, Source2, Destination)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[add(Source1, NormalSource2, Destination)].
i3_to_i4(add(Source1, Source2, Destination)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[add(Source1, NormalSource2, Destination)].

i3_to_i4(addcc(Source, Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[addcc(Source, NormalizedTag, Destination)].
i3_to_i4(addcc(Source1, Source2, Destination)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[addcc(Source1, NormalSource2, Destination)].
i3_to_i4(addcc(Source1, Source2, Destination)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[addcc(Source1, NormalSource2, Destination)].

i3_to_i4(sub(Source, Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[sub(Source, NormalizedTag, Destination)].
i3_to_i4(sub(Source1, Source2, Destination)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[sub(Source1, NormalSource2, Destination)].
i3_to_i4(sub(Source1, Source2, Destination)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[sub(Source1, NormalSource2, Destination)].

i3_to_i4(subcc(Source, Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[subcc(Source, NormalizedTag, Destination)].
i3_to_i4(subcc(Source1, Source2, Destination)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[subcc(Source1, NormalSource2, Destination)].
i3_to_i4(subcc(Source1, Source2, Destination)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[subcc(Source1, NormalSource2, Destination)].

i3_to_i4(and(Source1, Source2, Destination)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[and(Source1, NormalSource2, Destination)].

i3_to_i4(or(Source, Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[or(Source, NormalizedTag, Destination)].
i3_to_i4(or(Source1, Source2, Destination)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[or(Source1, NormalSource2, Destination)].

i3_to_i4(xor(Source, Tag, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[xor(Source, NormalizedTag, Destination)].
i3_to_i4(xor(Source1, Source2, Destination)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[xor(Source1, NormalSource2, Destination)].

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
#endif

#if MIPS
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
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	Hi is Source1 >> (16-Specifier),
	Lo is ((Source1 /\ ((1 << (16-Specifier))-1)) << Specifier)+
	      (Source2 << BITS_PER_DENUMERABLE_TAG)+TATM,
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
	[addu(Destination, Source1, immediate(0, TATM))].
i3_to_i4(addu(Destination, Source1, tint)) -->> !,
	[addu(Destination, Source1, immediate(0, TINT))].
i3_to_i4(addu(Destination, Source1, tflt)) -->> !,
	[addu(Destination, Source1, immediate(0, TFLT))].
i3_to_i4(addu(Destination, Source1, Source2)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[addu(Destination, Source1, NormalSource2)].
i3_to_i4(addu(Destination, Source1, Source2)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[addu(Destination, Source1, NormalSource2)].

i3_to_i4(addu(Destination, tatm)) -->> !,
	[addu(Destination, immediate(0, TATM))].
i3_to_i4(addu(Destination, tint)) -->> !,
	[addu(Destination, immediate(0, TINT))].
i3_to_i4(addu(Destination, tflt)) -->> !,
	[addu(Destination, immediate(0, TFLT))].
i3_to_i4(addu(Destination, Source)) -->>
	normalize_displacement_expression(Source, NormalSource), !,
	[addu(Destination, NormalSource)].
i3_to_i4(addu(Destination, Source)) -->>
	normalize_tagged_integer_expression(Source, NormalSource), !,
	[addu(Destination, NormalSource)].

i3_to_i4(subu(Destination, Source1, tint)) -->> !,
	[subu(Destination, Source1, immediate(0, TINT))].
i3_to_i4(subu(Destination, Source1, tflt)) -->> !,
	[subu(Destination, Source1, immediate(0, TFLT))].
i3_to_i4(subu(Destination, Source1, Source2)) -->>
	normalize_displacement_expression(Source2, NormalSource2), !,
	[subu(Destination, Source1, NormalSource2)].
i3_to_i4(subu(Destination, Source1, Source2)) -->>
	normalize_tagged_integer_expression(Source2, NormalSource2), !,
	[subu(Destination, Source1, NormalSource2)].

i3_to_i4(subu(Destination, tint)) -->> !,
	[subu(Destination, immediate(0, TINT))].
i3_to_i4(subu(Destination, tflt)) -->> !,
	[subu(Destination, immediate(0, TFLT))].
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
#endif

#if PARISC
i3_to_i4(set(Source, Destination)) -->>
	normalize_immediate(Source, immediate(SHi,SLo)), !,
	( SHi =:= 0, SLo >= 0, SLo =< 8191, !,
	    [ldi(SLo,Destination)]
        ; SHi =:= -1, SLo < 0, SLo >= -8192, !,
	    [ldi(SLo,Destination)]
	; SLo /\ 2047 =:= 0 , !,
	    Hi is (SHi << 5) \/ (SLo >> 11),
	    [ldil(Hi,Destination)]
	;   Hi is (SHi << 5) \/ (SLo >> 11),
	    Lo is SLo /\ 2047,
	    [ldil(Hi,Destination),
	     ldo([Destination+Lo],Destination)] ).
i3_to_i4(set(val(tatm, Source1, Source2), Destination)) -->> !,
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	SHi is Source1 >> (16-Specifier),
	SLo is ((Source1 /\ ((1 << (16-Specifier))-1)) << Specifier)+
	       (Source2 << BITS_PER_DENUMERABLE_TAG)+TATM,
	( SHi =:= 0, SLo >= 0, SLo =< 8191, !,
	    [ldi(SLo,Destination)]
        ; SHi =:= -1, SLo < 0, SLo >= -8192, !,
	    [ldi(SLo,Destination)]
	; SLo /\ 2047 =:= 0, !,
	    Hi is (SHi << 5) \/ (SLo >> 11),
	    [ldil(Hi,Destination)]
	;   Hi is (SHi << 5) \/ (SLo >> 11),
	    Lo is SLo /\ 2047,
	    [ldil(Hi,Destination),
	     ldo([Destination+Lo],Destination)] ).
i3_to_i4(set(ord(atom, Source), Destination)) -->> !,
	symbol_to_ordinals(Source, AtomOrdinal, _),
	( AtomOrdinal =< 8191, !,
	    [ldi(AtomOrdinal,Destination)]
        ; AtomOrdinal /\ 2047 =:= 0, !,
	    Hi is AtomOrdinal >> 11,
	    [ldil(Hi,Destination)]
	;   Hi is AtomOrdinal >> 11,
	    Lo is AtomOrdinal /\ 2047,
	    [ldil(Hi,Destination),
	     ldo([Destination+Lo],Destination)] ).

i3_to_i4(stw(Source, [DestinationAddress])) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[stw(Source, [NormalDestinationAddress])].
i3_to_i4(fstws(Source, [DestinationAddress])) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[fstws(Source, [NormalDestinationAddress])].
i3_to_i4(stwm(Source, [DestinationAddress])) -->> !,
	normalize_address(DestinationAddress, NormalDestinationAddress),
	[stwm(Source, [NormalDestinationAddress])].
i3_to_i4(ldw([SourceAddress], Destination)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[ldw([NormalSourceAddress], Destination)].
i3_to_i4(fldws([SourceAddress], Destination)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[fldws([NormalSourceAddress], Destination)].
i3_to_i4(ldwm([SourceAddress], Destination)) -->> !,
	normalize_address(SourceAddress, NormalSourceAddress),
	[ldwm([NormalSourceAddress], Destination)].

i3_to_i4('comib,='(Tag, Source, Address)) -->>
	normalize_tag(Tag, NormalTag), !,
	['comib,='(NormalTag, Source, Address)].
i3_to_i4('comib,='(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,='(NormalSource1, Source2, Address)].
i3_to_i4('comib,<>'(Tag, Source, Address)) -->>
	normalize_tag(Tag, NormalTag), !,
	['comib,<>'(NormalTag, Source, Address)].
i3_to_i4('comib,<>'(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,<>'(NormalSource1, Source2, Address)].
i3_to_i4('comib,>'(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,>'(NormalSource1, Source2, Address)].
i3_to_i4('comib,>='(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,>='(NormalSource1, Source2, Address)].
i3_to_i4('comib,<'(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,<'(NormalSource1, Source2, Address)].
i3_to_i4('comib,<='(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,<='(NormalSource1, Source2, Address)].
i3_to_i4('comib,>>'(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,>>'(NormalSource1, Source2, Address)].
i3_to_i4('comib,>>='(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,>>='(NormalSource1, Source2, Address)].
i3_to_i4('comib,<<'(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,<<'(NormalSource1, Source2, Address)].
i3_to_i4('comib,<<='(Source1, Source2, Address)) -->>
	normalize_immediate(Source1, NormalSource1), !,
	['comib,<<='(NormalSource1, Source2, Address)].

i3_to_i4(addi(Tag, Source, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[addi(NormalizedTag, Source, Destination)].
i3_to_i4(addi(Imm, Source, Destination)) -->>
	normalize_displacement_expression(Imm, NormalImm), !,
	[addi(NormalImm, Source, Destination)].
i3_to_i4(addi(Imm, Source, Destination)) -->>
	normalize_tagged_integer_expression(Imm, NormalImm), !,
	[addi(NormalImm, Source, Destination)].

i3_to_i4(subi(Tag, Source, Destination)) -->>
	normalize_tag(Tag, NormalizedTag), !,
	[subi(NormalizedTag, Source, Destination)].
i3_to_i4(subi(Imm, Source, Destination)) -->>
	normalize_displacement_expression(Imm, NormalImm), !,
	[subi(NormalImm, Source, Destination)].
i3_to_i4(subi(Imm, Source, Destination)) -->>
	normalize_tagged_integer_expression(Imm, NormalImm), !,
	[subi(NormalImm, Source, Destination)].

%i3_to_i4(andl(Source, Destination)) -->>
%	normalize_tagged_integer_expression(Source, NormalSource), !,
%	[andl(NormalSource, Destination)].

%i3_to_i4(orl(Source, Destination)) -->>
%	normalize_tagged_integer_expression(Source, NormalSource), !,
%	[orl(NormalSource, Destination)].

%i3_to_i4(eorl(Source, Destination)) -->>
%	normalize_tagged_integer_expression(Source, NormalSource), !,
%	[eorl(NormalSource, Destination)].

i3_to_i4(extru(Source, Position, Length, Destination)) -->>
	normalize_immediate(Position, NormalPosition),
	normalize_immediate(Length, NormalLength), !,
	[extru(Source, NormalPosition, NormalLength, Destination)].

i3_to_i4(zdep(Source, Position, Length, Destination)) -->>
	normalize_immediate(Position, NormalPosition),
        normalize_immediate(Length, NormalLength), !,
        [zdep(Source, NormalPosition, NormalLength, Destination)].

i3_to_i4(depi(Source, Position, Length, Destination)) -->>
	normalize_tag(Source, NormalSource),
	normalize_immediate(Position, NormalPositio),
        normalize_immediate(Length, NormalLength), !,
        [depi(NormalSource, NormalPosition, NormalLength, Destination)].
i3_to_i4(depi(Source, Position, Length, Destination)) -->>
	normalize_immediate(Source, NormalSource),
	normalize_immediate(Position, NormalPosition),
        normalize_immediate(Length, NormalLength), !,
        [depi(NormalSource, NormalPosition, NormalLength, Destination)].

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
#endif


normalize_immediate(Integer, immediate(0,Integer)) -->>
	integer(Integer), !.
#if SPARC | PARISC
normalize_immediate(I1-I2, immediate(Hi,Lo)) -->>
	integer(I1), integer(I2), !,
	Imm is I1 - I2,
	Hi is Imm >> 16,
	Lo is Imm /\ 16.
#if FLOAT
normalize_immediate(Float, Immediate) -->>
	float(Float), !,
	normalize_float(Float, Immediate).
#endif
#endif
normalize_immediate(Tag, Immediate) -->>
	normalize_tag(Tag, Immediate), !.
#if FLOAT
normalize_immediate(TaggedFloatExpression, Immediate) -->>
	normalize_tagged_float(TaggedFloatExpression, Immediate), !.
#endif
normalize_immediate(TaggedIntegerExpression, Immediate) -->>
	normalize_tagged_integer_expression(TaggedIntegerExpression,
					    Immediate), !.
normalize_immediate(Symbol, Immediate) -->>
	normalize_symbol(Symbol, Immediate).

#if MC68020 | MIPS
normalize_tag(tvar, immediate(0, TVAR)).
normalize_tag(tlst, immediate(0, TLST)).
normalize_tag(tstr, immediate(0, TSTR)).
#if FLOAT
normalize_tag(tflt, immediate(0, TFLT)).
#endif
normalize_tag(tint, immediate(0, TINT)).
normalize_tag(tatm, immediate(0, TATM)).
#endif
#if SPARC | PARISC
normalize_tag(-Tag, MNormTag) :-
	normalize_tag(Tag, NormTag),
	MNormTag is -NormTag.
normalize_tag(tvar, TVAR).
normalize_tag(tlst, TLST).
normalize_tag(tstr, TSTR).
normalize_tag(tflt, TFLT).
normalize_tag(tint, TINT).
normalize_tag(tatm, TATM).
#endif

#if FLOAT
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
	Lo is ((IEEE_mantissa /\ 8191) << 3)+TFLT.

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
#endif

normalize_tagged_integer_expression(tint^Ordinal-tint, immediate(Hi, Lo)) :- !,
	Hi is (Ordinal >> (16-BITS_PER_DENUMERABLE_TAG)) /\ 65535,
	Lo is (Ordinal /\ ((1 << (16-BITS_PER_DENUMERABLE_TAG))-1)) <<
	      BITS_PER_DENUMERABLE_TAG.
normalize_tagged_integer_expression(tint-tint^Ordinal, immediate(Hi, Lo)) :- !,
	MOrdinal is -Ordinal,
	Hi is (MOrdinal >> (16-BITS_PER_DENUMERABLE_TAG)) /\ 65535,
	Lo is (MOrdinal /\ ((1 << (16-BITS_PER_DENUMERABLE_TAG))-1)) <<
	      BITS_PER_DENUMERABLE_TAG.
normalize_tagged_integer_expression(tint^Ordinal, immediate(Hi, Lo)) :-
	Hi is (Ordinal >> (16-BITS_PER_DENUMERABLE_TAG)) /\ 65535,
	Lo is ((Ordinal /\ ((1 << (16-BITS_PER_DENUMERABLE_TAG))-1)) <<
	       BITS_PER_DENUMERABLE_TAG)+TINT.

normalize_symbol(Symbol, immediate(Hi, Lo)) -->>
	symbol_to_ordinals(Symbol, AtomOrdinal, Arity),
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
	Hi is AtomOrdinal >> (16-Specifier),
	Lo is ((AtomOrdinal /\ ((1 << (16-Specifier))-1)) << Specifier)+
	      (Arity << BITS_PER_DENUMERABLE_TAG)+TATM.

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
	Integer is Displacement << LOG_2_BYTES_PER_WORD.
normalize_displacement_expression(Tag, Integer) :-
	normalize_pointer_tag(Tag, Integer).

normalize_pointer_tag(tvar, TVAR).
normalize_pointer_tag(tlst, TLST).
normalize_pointer_tag(tstr, TSTR).

normalize_address(&(OffboardRegister), Address) :- !,
	offboard_register_address(OffboardRegister, Address).
#if SPARC
normalize_address(Register+lo(Symbol), Register+lo(Symbol)) :- !.
#endif
normalize_address(Register+DisplacementExpression, Register+Integer) :- !,
	normalize_displacement_expression(DisplacementExpression, Integer).
normalize_address(Register-DisplacementExpression, Register-Integer) :- !,
	normalize_displacement_expression(DisplacementExpression, Integer).
normalize_address(Address, Address).

offboard_register_address(r(I), offboard_registers+Integer) :- !,
	Integer is (R0_OFFSET+I) << LOG_2_BYTES_PER_WORD.
offboard_register_address(p(I), e-Integer) :- !,
	Integer is (3+I) << LOG_2_BYTES_PER_WORD.
offboard_register_address(SystemRegister, offboard_registers+Integer) :-
	system_register_offset(SystemRegister, Offset),
	Integer is Offset << LOG_2_BYTES_PER_WORD.

system_register_offset(name_hash_table,		      NAME_HASH_TABLE_OFFSET).
system_register_offset(atom_table,			   ATOM_TABLE_OFFSET).
system_register_offset(atom_count,			   ATOM_COUNT_OFFSET).
system_register_offset(system_heap_next,	     SYSTEM_HEAP_NEXT_OFFSET).
system_register_offset(firm_heap_next,		       FIRM_HEAP_NEXT_OFFSET).
system_register_offset(ref_id_hash_table,	    REF_ID_HASH_TABLE_OFFSET).
system_register_offset(integer_key_tree,	     INTEGER_KEY_TREE_OFFSET).
system_register_offset(stream_list,			  STREAM_LIST_OFFSET).
system_register_offset(terminal_list,			TERMINAL_LIST_OFFSET).
system_register_offset(current_input_stream,     CURRENT_INPUT_STREAM_OFFSET).
system_register_offset(current_output_stream,   CURRENT_OUTPUT_STREAM_OFFSET).
system_register_offset(clock,					CLOCK_OFFSET).
system_register_offset(call_block_free,		      CALL_BLOCK_FREE_OFFSET).
system_register_offset(ref_id_hash_block_free, REF_ID_HASH_BLOCK_FREE_OFFSET).
system_register_offset(clause_block_free,	    CLAUSE_BLOCK_FREE_OFFSET).
system_register_offset(record_block_free,	    RECORD_BLOCK_FREE_OFFSET).
system_register_offset(stream_block_free,	    STREAM_BLOCK_FREE_OFFSET).
system_register_offset(state_block_free,	     STATE_BLOCK_FREE_OFFSET).
system_register_offset(terminal_block_free,	  TERMINAL_BLOCK_FREE_OFFSET).
system_register_offset(top_level_b,			  TOP_LEVEL_B_OFFSET).
system_register_offset(u0,					   U0_OFFSET).
system_register_offset(u1,					   U1_OFFSET).
system_register_offset(u2,					   U2_OFFSET).
system_register_offset(u3,					   U3_OFFSET).
system_register_offset(hb,					   HB_OFFSET).
system_register_offset(h,					    H_OFFSET).
#if SDA
system_register_offset(sda_queue,			    SDA_QUEUE_OFFSET).
system_register_offset(sda_queue_next,		       SDA_QUEUE_NEXT_OFFSET).
#endif
system_register_offset(tr,					   TR_OFFSET).
system_register_offset(e,					    E_OFFSET).
system_register_offset(b,					    B_OFFSET).
system_register_offset(cp,					   CP_OFFSET).
system_register_offset(tcp,					  TCP_OFFSET).
#if GC
system_register_offset(prolog_context,		       PROLOG_CONTEXT_OFFSET).
#endif
system_register_offset(initial_stack_pointer,	INITIAL_STACK_POINTER_OFFSET).
system_register_offset(overflow,                             OVERFLOW_OFFSET).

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

#if FLOAT
hash(immediate(Hi, Lo), Mask, I) :-
	Lo /\ FLOAT_TAG_MASK =:= TFLT, !,
	I is ((Hi << (16-BITS_PER_FLOAT_TAG))+
	      (Lo >> BITS_PER_FLOAT_TAG)) /\ Mask.
#endif
hash(immediate(Hi, Lo), Mask, I) :-
	Lo /\ DENUMERABLE_TAG_MASK =:= TINT, !,
	I is ((Hi << (16-BITS_PER_DENUMERABLE_TAG))+
	      (Lo >> BITS_PER_DENUMERABLE_TAG)) /\ Mask.
hash(immediate(Hi, Lo), Mask, I) :-
	Specifier is BITS_PER_SYMBOL_ARITY+BITS_PER_DENUMERABLE_TAG,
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
