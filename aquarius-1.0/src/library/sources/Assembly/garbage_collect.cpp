/*
 * library/sources/Assembly/garbage_collect.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"

% '@ garbage_collect'/0 provides an interface from the Prolog garbage_collect/0
% builtin, which explicitly requests garbage collection, and the C routines
% in the manager, which implement this.  This routine needs to deal with the
% naming convention of the C compiler.

% Note: This routine is removed when garbage collection isn't included in
% Aquarius.  It would be nice, some day, to be able to remove periodic
% garbage collection, but still allow explicit garbage collection.

#if GC

% :- mode('@ garbage_collect',true,true,true,y).

# if SPARC
:- intermediate_input.

simple_procedure('@ garbage_collect'/0).
	% Try to order following for double loads and stores
	st(hb, [&(hb)]).
	st(h, [&(h)]).
	st(tr, [&(tr)]).
	st(e, [&(e)]).
	st(b, [&(b)]).

	call_c('_garbageCollect', []).

	ld([&(hb)], hb).
	ld([&(h)], h).

	jmp(tcp+8).
	ld([&(tr)], tr).
# endif

# if MC68020
:- intermediate_input.

simple_procedure('@ garbage_collect'/0).
	movl(hb,[&(hb)]).
	movl(h,[&(h)]).
	movl(tr,[&(tr)]).
	movl(e,[&(e)]).
	movl(b,[&(b)]).

	call_c('_garbageCollect',[]).

	movl([&(hb)],hb).
	movl([&(h)],h).
	movl([&(tr)],tr).

	jmp([tcp]).
# endif 

# if MIPS
:- intermediate_input.

simple_procedure('@ garbage_collect'/0).
	sw(hb,&(hb)).
	sw(h,&(h)).
#  if SDA
	sw(sda_queue_next,&(sda_queue_next)).
#  endif
	sw(tr,&(tr)).
	sw(e,&(e)).
	sw(b,&(b)).

	call_c(garbageCollect,[]).

	lw(hb,&(hb)).
	lw(h,&(h)).
	lw(tr,&(tr)).

	j(tcp).
# endif

# if PARISC
:- intermediate_input.

simple_procedure('@ garbage_collect'/0).
	stw(hb, [&(hb)]).
	stw(h, [&(h)]).
	stw(tr, [&(tr)]).
	stw(e, [&(e)]).
	stw(b, [&(b)]).

	call_c('_garbageCollect', []).

	ldw([&(hb)], hb).
	ldw([&(h)], h).

	bv(tcp).
	ldw([&(tr)], tr).
# endif

# if VLSI_BAM
:- intermediate_input.

% Note that this was copied from the SPARC

simple_procedure('@ garbage_collect'/0).
	% Try to order following for double loads and stores
	st(hb, [&(hb)]).
	st(h, [&(h)]).
	st(tr, [&(tr)]).
	st(e, [&(e)]).
	st(b, [&(b)]).

	call_c('_garbageCollect', []).

	ld([&(hb)], hb).
	ld([&(h)], h).

	jmp(tcp+8).
	ld([&(tr)], tr).
# endif

#endif
