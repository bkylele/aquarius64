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
module i2_to_i3.
export i2_to_i3/2.
#endif

#if MODULAR && SOURCE
#if AQUARIUS
:- option(analyze).
:- option(float).
:- notoption(comment).
#endif

:- prolog_flag(character_escapes, _, on).
#endif


% pass 3: intermediate 2 to intermediate 3 (.i)

#if MODULAR && (MODES | SOURCE)
:- ENTRY(i2_to_i3(A,B),uninit(B),true,(nonvar(A),nonvar(B)),n).
#endif

#if SOURCE
i2_to_i3(I2_items, I3_items) :-
	i2_to_i3(I2_items, I3_items, []).


#if MC68020
i2_to_i3([]) -->
	{true}.
i2_to_i3([movl(X, [Y]), movl([Y], X)|Items]) --> !,
	[movl(X, [Y])],
	i2_to_i3(Items).
i2_to_i3([movl(X, [Y]), movl([Y], Z)|Items]) --> !,
	[movl(X, [Y]),
	 movl(X, Z)],
	i2_to_i3(Items).
i2_to_i3([movl(X, X)|Items]) --> !,
	i2_to_i3(Items).
i2_to_i3([Item|Items]) -->
	[Item],
	i2_to_i3(Items).
#endif

#if SPARC
i2_to_i3([]) -->
	{true}.
i2_to_i3([st(X, Y), ld(Y, X)|Items]) --> !,
	[st(X, Y)],
	i2_to_i3(Items).
% Removed following until we can differentiate fp and non-fp registers
%i2_to_i3([st(X, Y), ld(Y, Z)|Items]) --> !,
%	[st(X, Y),
%	 mov(X, Z)],
%	i2_to_i3(Items).
i2_to_i3([mov(X, X)|Items]) --> !,
	i2_to_i3(Items).
i2_to_i3([Item|Items]) -->
	[Item],
	i2_to_i3(Items).
#endif

#if MIPS
i2_to_i3([]) -->
	{true}.
i2_to_i3([sw(X, Y), lw(X, Y)|Items]) --> !,
	[sw(X, Y)],
	i2_to_i3(Items).
i2_to_i3([sw(X, Y), lw(Z, Y)|Items]) --> !,
	[sw(X, Y),
	 move(Z, X)],
	i2_to_i3(Items).
i2_to_i3([addu(X, X, Y)|Items]) --> !,
	[addu(X, Y)],
	i2_to_i3(Items).
i2_to_i3([subu(X, X, Y)|Items]) --> !,
	[subu(X, Y)],
	i2_to_i3(Items).
i2_to_i3([and(X, X, Y)|Items]) --> !,
	[and(X, Y)],
	i2_to_i3(Items).
i2_to_i3([div(X, X, Y)|Items]) --> !,
	[div(X, Y)],
	i2_to_i3(Items).
i2_to_i3([xor(X, X, Y)|Items]) --> !,
	[xor(X, Y)],
	i2_to_i3(Items).
i2_to_i3([mul(X, X, Y)|Items]) --> !,
	[mul(X, Y)],
	i2_to_i3(Items).
i2_to_i3([or(X, X, Y)|Items]) --> !,
	[or(X, Y)],
	i2_to_i3(Items).
i2_to_i3([rem(X, X, Y)|Items]) --> !,
	[rem(X, Y)],
	i2_to_i3(Items).
i2_to_i3([sll(X, X, Y)|Items]) --> !,
	[sll(X, Y)],
	i2_to_i3(Items).
i2_to_i3([sra(X, X, Y)|Items]) --> !,
	[sra(X, Y)],
	i2_to_i3(Items).
i2_to_i3([srl(X, X, Y)|Items]) --> !,
	[srl(X, Y)],
	i2_to_i3(Items).
i2_to_i3([Item|Items]) -->
	[Item],
	i2_to_i3(Items).
#endif

#if PARISC
i2_to_i3([]) -->
	{true}.
i2_to_i3([stw(X, Y), ldw(Y, X)|Items]) --> !,
	[stw(X, Y)],
	i2_to_i3(Items).
i2_to_i3([stw(X, Y), ldw(Y, Z)|Items]) --> !,
	[stw(X, Y),
	 copy(X, Z)],
	i2_to_i3(Items).
i2_to_i3([copy(X, X)|Items]) --> !,
	i2_to_i3(Items).
i2_to_i3([Item|Items]) -->
	[Item],
	i2_to_i3(Items).
#endif
#endif

#if MODULAR
end i2_to_i3.
#endif
