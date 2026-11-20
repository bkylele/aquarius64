/*
 * manager/sources/Assembly/support.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clark Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"
#include "tags.h"

% general_unify performs general unification of two dereferenced, nonvar terms.
% The other cases of unification is done inline (as expansion of the unify BAM
% instruction).  The arguments to this procedure are in temporary registers
% t(0) and t(1).

#if PARISC | VLSI_BAM
:- bam_input.

% Note: This version is for partial ports.  It allows new ports to be done
% quicker, but this routine should be coded in target assembly, eventually,
% for performance reasons.

% Note: the input is in r(u0) and r(u1).

simple_procedure(general_unify).
	equal(r(u0), r(u1), l(general_unify,1)).
	simple_return.

label(l(general_unify,1)).
	switch(r(u0), [tstr-general_unify_str,
		       tlst-general_unify_lst], fail).

label(general_unify_str).		% Unify a structure with ?
	switch(r(u1), [tstr-l(general_unify_str,1)], fail).
label(l(general_unify_str,1)).		% another structure
	allocate(3).
	move(r(u0), p(0)).		% Save the structure pointers
	move(r(u1), p(1)).
	pragma(tag(r(u1),tstr)).
	move([r(u1)], r(u2)).		% Get the functor/arity
	move(r(u0), r(u1)).
	pragma(tag(r(u1),tstr)).
	move([r(u1)], r(u0)).		% for both structures
	equal(r(u0), r(u2), fail).	% And make sure they match
	ord(arity, r(u2), p(2)).	% Get the arity

label(l(general_unify_str,2)).
	adda(p(0), r(u2), r(u1)).	% Get next arg from 1st structure
	pragma(tag(r(u1),tstr)).
	deref([r(u1)], r(u0)).
	adda(p(1), r(u2), r(u1)).	% Get next arg from 2nd structure
	pragma(tag(r(u1),tstr)).
	deref([r(u1)], r(u1)).
	call(arg_general_unify).	% Unify them
	sub(nt, p(2), 1, p(2)).		% And do the rest of the args
	jump(nt, ne, p(2), 0, l(general_unify_str,2)).
	deallocate(3).
	simple_return.

label(general_unify_lst).		% Unify a list with ?
	switch(r(u1), [tstr-l(general_unify_lst,1)], fail).
label(l(general_unify_lst,1)).		% another list
	allocate(2).
	move(r(u0), p(0)).
	move(r(u1), p(1)).
	pragma(tag(r(u0),tlst)).
	deref([r(u0)], r(u0)).		% Get the list heads
	pragma(tag(r(u1),tlst)).
	deref([r(u1)], r(u1)).
	call(arg_general_unify).	% And unify them
	pragma(tag(p(0),tlst)).
	deref([p(0)+1], r(u0)).		% Get the list tails
	pragma(tag(p(1),tlst)).
	deref([p(1)+1], r(u1)).
	call(arg_general_unify).	% And unify them
	deallocate(2).
	simple_return.

procedure(arg_general_unify).
	equal(r(u0), r(u1), l(arg_general_unify,1)).
	simple_return.

label(l(arg_general_unify,1)).
	switch(r(u0), [tstr-arg_general_unify_str,
		       tlst-arg_general_unify_lst,
		       tvar-arg_general_unify_var], arg_general_unify_atomic).

label(arg_general_unify_atomic).
	switch(r(u1), [tvar-arg_general_unify_nonvar_var], fail).

label(arg_general_unify_str).
	switch(r(u1), [tvar-arg_general_unify_nonvar_var,
		       tstr-l(arg_general_unify_str,1)], fail).
label(l(arg_general_unify_str,1)).
	allocate(3).
	move(r(u0), p(0)).		% Save the structure pointers
	move(r(u1), p(1)).
	pragma(tag(r(u1),tstr)).
	move([r(u1)], r(u2)).		% Get the functor/arity
	move(r(u0), r(u1)).
	pragma(tag(r(u1),tstr)).
	move([r(u1)], r(u0)).		% for both structures
	equal(r(u0), r(u2), fail).	% And make sure they match
	ord(arity, r(u2), p(2)).	% Get the arity

label(l(arg_general_unify_str,2)).
	adda(p(0), r(u2), r(u1)).	% Get next arg from 1st structure
	pragma(tag(r(u1),tstr)).
	deref([r(u1)], r(u0)).
	adda(p(1), r(u2), r(u1)).	% Get next arg from 2nd structure
	pragma(tag(r(u1),tstr)).
	deref([r(u1)], r(u1)).
	call(arg_general_unify).	% Unify them
	sub(nt, p(2), 1, p(2)).		% And do the rest of the args
	jump(nt, ne, p(2), 0, l(arg_general_unify_str,2)).
	deallocate(3).
	return.

label(arg_general_unify_lst).
	switch(r(u1), [tvar-arg_general_unify_nonvar_var,
		       tlst-l(arg_general_unify_lst,1)], fail).
label(l(arg_general_unify_lst,1)).
	allocate(2).
	move(r(u0), p(0)).
	move(r(u1), p(1)).
	pragma(tag(r(u0),tlst)).
	deref([r(u0)], r(u0)).		% Get the list heads
	pragma(tag(r(u1),tlst)).
	deref([r(u1)], r(u1)).
	call(arg_general_unify).	% And unify them
	pragma(tag(p(0),tlst)).
	deref([p(0)+1], r(u0)).		% Get the list tails
	pragma(tag(p(1),tlst)).
	deref([p(1)+1], r(u1)).
	deallocate(2).
	jump(arg_general_unify).	% And unify them, and return

label(arg_general_unify_var).
	switch(r(u1), [tvar-l(arg_general_unify_var,1)],
	       arg_general_unify_var_nonvar).
label(l(arg_general_unify_var,1)).
	jump(nt, geu, r(u1), r(u2), l(arg_general_unify_var,2)).
	pragma(tag(r(u1),tvar)).
	move(r(u0), [r(u1)]).
	trail(r(u1)).
	return.

label(l(arg_general_unify_var,2)).
	pragma(tag(r(u0),tvar)).
	move(r(u1), [r(u0)]).
	trail(r(u0)).
	return.

label(arg_general_unify_var_nonvar).
	pragma(tag(r(u0),tvar)).
	move(r(u1), [r(u0)]).
	trail(r(u0)).
	return.

label(arg_general_unify_nonvar_var).
	pragma(tag(r(u1),tvar)).
	move(r(u0), [r(u1)]).
	trail(r(u1)).
	return.
#endif

#if SPARC
:- intermediate_input.

simple_procedure(general_unify).
	cmp(t(0), t(1)).
	beq(general_unify_match).
	and(t(0), 3, t(2)).
	cmp(t(2), tstr).
	beq(general_unify_str).
	cmp(t(2), tlst).
	bne(fail).
	nop.

label(general_unify_lst).
	and(t(1), 3, t(2)).
	cmp(t(2), tlst).
	bne(fail).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(4), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(t(0), [&(p(0))]).
	st(t(1), [&(p(1))]).
	ld([t(1)-tlst], t(1)).
	mov(t(1), t(2)).
label(2).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(3/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(3/f).
	mov(t(2), t(1)).
	ba(2/b).
	nop.
label(3).
	mov(t(1), t(2)).
	mov(t(0), t(1)).
	mov(t(2), t(0)).
	ld([t(1)-tlst], t(1)).
	mov(t(1), t(2)).
label(4).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(5/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(5/f).
	mov(t(2), t(1)).
	ba(4/b).
	nop.
label(5).
	call(arg_general_unify).
	nop.
	ld([&(p(1))], t(1)).
	ld([t(1)+(word(1)-tlst)], t(1)).
	mov(t(1), t(2)).
label(7).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(8/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(8/f).
	mov(t(2), t(1)).
	ba(7/b).
	nop.
label(8).
	mov(t(1), t(0)).
	ld([&(p(0))], t(1)).
	ld([t(1)+(word(1)-tlst)], t(1)).
	mov(t(1), t(2)).
label(9).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(1/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(1/f).
	mov(t(2), t(1)).
	ba(9/b).
	nop.
label(1).
	call(arg_general_unify).
	nop.
	ld([e-word(1)], cp).
	ld([e-word(2)], e).
	jmp(tcp+8).
	nop.

label(general_unify_match).
	jmp(tcp+8).
	nop.

label(general_unify_str).
	and(t(1), 3, t(2)).
	cmp(t(2), tstr).
	bne(fail).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(5), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(t(0), [&(p(0))]).
	st(t(1), [&(p(1))]).
	ld([t(1)-tstr], t(2)).
	mov(t(0), t(1)).
	ld([t(1)-tstr], t(0)).
	cmp(t(0), t(2)).
	bne(fail).
	and(t(2), 4080, t(2)).
	srl(t(2), 2, t(2)).
label(2).
	st(t(2), [&(p(2))]).
	ld([&(p(0))], t(1)).
	add(t(1), t(2), t(1)).
	ld([t(1)-tstr], t(1)).
	mov(t(1), t(2)).
label(3).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(4/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(4/f).
	mov(t(2), t(1)).
	ba(3/b).
	nop.
label(4).
	mov(t(1), t(0)).
	ld([&(p(2))], t(2)).
	ld([&(p(1))], t(1)).
	add(t(1), t(2), t(1)).
	ld([t(1)-tstr], t(1)).
	mov(t(1), t(2)).
label(5).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(6/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(6/f).
	mov(t(2), t(1)).
	ba(5/b).
	nop.
label(6).
	call(arg_general_unify).
	nop.
	ld([&(p(2))], t(2)).
	subcc(t(2), word(1), t(2)).
	bne(2/b).
	nop.
	ld([e-word(1)], cp).
	ld([e-word(2)], e).
	jmp(tcp+8).
	nop.

procedure(arg_general_unify).
	cmp(t(0), t(1)).
	beq(arg_general_unify_match).
	and(t(0), 3, t(2)).
	cmp(t(2), tstr).
	beq(arg_general_unify_str).
	cmp(t(2), tlst).
	beq(arg_general_unify_lst).
	cmp(t(2), tvar).
	beq(arg_general_unify_var).
	andcc(t(1), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(fail).
	nop.

label(arg_general_unify_nonvar_var).
	st(t(0), [t(1)-tvar]).
	cmp(t(1), hb).
	bgeu(1/f).
	nop.
# if BDA
	add(tr, word(2), tr).
	st(t(1), [tr-word(2)]).
# else
	add(tr, word(1), tr).
# endif
	st(t(1), [tr-word(1)]).
label(1).

label(arg_general_unify_match).
	jmp(cp+8).
	nop.

label(arg_general_unify_str).
	andcc(t(1), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	beq(arg_general_unify_nonvar_var).
	cmp(t(2), tstr).
	bne(fail).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(5), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(t(0), [&(p(0))]).
	st(t(1), [&(p(1))]).
	ld([t(1)-tstr], t(2)).
	mov(t(0), t(1)).
	ld([t(1)-tstr], t(0)).
	cmp(t(0), t(2)).
	bne(fail).
	and(t(2), 4080, t(2)).
	srl(t(2), 2, t(2)).
label(2).
	st(t(2), [&(p(2))]).
	ld([&(p(0))], t(1)).
	add(t(1), t(2), t(1)).
	ld([t(1)-tstr], t(1)).
	mov(t(1), t(2)).
label(3).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(4/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(4/f).
	mov(t(2), t(1)).
	ba(3/b).
	nop.
label(4).
	mov(t(1), t(0)).
	ld([&(p(2))], t(2)).
	ld([&(p(1))], t(1)).
	add(t(1), t(2), t(1)).
	ld([t(1)-tstr], t(1)).
	mov(t(1), t(2)).
label(5).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(6/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(6/f).
	mov(t(2), t(1)).
	ba(5/b).
	nop.
label(6).
	call(arg_general_unify).
	nop.
	ld([&(p(2))], t(2)).
	subcc(t(2), word(1), t(2)).
	bne(2/b).
	nop.
	ld([e-word(1)], cp).
	ld([e-word(2)], e).
	jmp(cp+8).
	nop.

label(arg_general_unify_lst).
	andcc(t(1), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	beq(arg_general_unify_nonvar_var).
	cmp(t(2), tlst).
	bne(fail).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(4), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(t(0), [&(p(0))]).
	st(t(1), [&(p(1))]).
	ld([t(1)-tlst], t(1)).
	mov(t(1), t(2)).
label(2).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(3/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(3/f).
	mov(t(2), t(1)).
	ba(2/b).
	nop.
label(3).
	mov(t(1), t(2)).
	mov(t(0), t(1)).
	mov(t(2), t(0)).
	ld([t(1)-tlst], t(1)).
	mov(t(1), t(2)).
label(4).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(5/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(5/f).
	mov(t(2), t(1)).
	ba(4/b).
	nop.
label(5).
	call(arg_general_unify).
	nop.
	ld([&(p(1))], t(1)).
	ld([t(1)+(word(1)-tlst)], t(1)).
	mov(t(1), t(2)).
label(7).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(8/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(8/f).
	mov(t(2), t(1)).
	ba(7/b).
	nop.
label(8).
	mov(t(1), t(0)).
	ld([&(p(0))], t(1)).
	ld([t(1)+(word(1)-tlst)], t(1)).
	mov(t(1), t(2)).
label(9).
	andcc(t(2), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(1/f).
	nop.
	ld([t(1)-tvar], t(2)).
	cmp(t(1), t(2)).
	beq(1/f).
	mov(t(2), t(1)).
	ba(9/b).
	nop.
label(1).
	call(arg_general_unify).
	nop.
	ld([e-word(1)], cp).
	ld([e-word(2)], e).
	jmp(cp+8).
	nop.

label(arg_general_unify_var).
	andcc(t(1), 3, t(2)).
# if TVAR != 0
	cmp(t(2), tvar).
# endif
	bne(arg_general_unify_var_nonvar).
	cmp(t(0), t(1)).
	bgeu(2/f).
	nop.
	st(t(0), [t(1)-tvar]).
	cmp(t(1), hb).
	bgeu(1/f).
	nop.
# if BDA
	add(tr, word(2), tr).
	st(t(1), [tr-word(2)]).
# else
	add(tr, word(1), tr).
# endif
	st(t(1), [tr-word(1)]).
label(1).
	jmp(cp+8).
	nop.
label(2).
	st(t(1), [t(0)-tvar]).
	cmp(t(0), hb).
	bgeu(3/f).
	nop.
# if BDA
	add(tr, word(2), tr).
	st(t(0), [tr-word(2)]).
# else
	add(tr, word(1), tr).
# endif
	st(t(0), [tr-word(1)]).
label(3).
	jmp(cp+8).
	nop.

label(arg_general_unify_var_nonvar).
	st(t(1), [t(0)-tvar]).
	cmp(t(0), hb).
	bgeu(1/f).
	nop.
# if BDA
	add(tr, word(2), tr).
	st(t(0), [tr-word(2)]).
# else
	add(tr, word(1), tr).
# endif
	st(t(0), [tr-word(1)]).
label(1).
	jmp(cp+8).
	nop.
#endif

#if MIPS
:- intermediate_input.

simple_procedure(general_unify).
	beq(t(0), t(1), general_unify_match).
	and(t(2), t(0), 3).
	beq(t(2), tag(tstr), general_unify_str).
	bne(t(2), tag(tlst), fail).

label(general_unify_lst).
	and(t(2),t(1),3).
	bne(t(2),tag(tlst),fail).
	noreorder.
	bltu(b,e,1/f).
	move(t(2),e).
	reorder.
	move(e,b).
label(1).
	sw(t(2),e+word(2)).
	sw(cp,e+word(3)).
	addu(e,word(4)).
	sw(t(0),&(p(0))).
	sw(t(1),&(p(1))).
	lw(t(0),t(0)-tlst).
label(2).
	and(t(2),t(0),3).
	bne(t(2),tag(tvar),3/f).
	lw(t(2),t(0)-tvar).
	noreorder.
	bne(t(2),t(0),2/b).
	move(t(0),t(2)).
	reorder.
label(3).
	lw(t(1),t(1)-tlst).
label(4).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),5/f).
	lw(t(2),t(1)-tvar).
	noreorder.
	bne(t(2),t(1),4/b).
	move(t(1),t(2)).
	reorder.
label(5).
	jal(arg_general_unify).
	lw(t(0),&(p(0))).
	lw(t(0),t(0)+(word(1)-tlst)).
label(6).
	and(t(2),t(0),3).
	bne(t(2),tag(tvar),7/f).
	lw(t(2),t(0)-tvar).
	noreorder.
	bne(t(2),t(0),6/b).
	move(t(0),t(2)).
	reorder.
label(7).
	lw(t(1),&(p(1))).
	lw(t(1),t(1)+(word(1)-tlst)).
label(8).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),9/f).
	lw(t(2),t(1)-tvar).
	noreorder.
	bne(t(2),t(1),8/b).
	move(t(1),t(2)).
	reorder.
label(9).
	jal(arg_general_unify).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).

label(general_unify_match).
	j(tcp).

label(general_unify_str).
	and(t(2),t(1),3).
	bne(t(2),tag(tstr),fail).
	noreorder.
	bltu(b,e,1/f).
	move(t(2),e).
	reorder.
	move(e,b).
label(1).
	sw(t(2),e+word(3)).
	sw(cp,e+word(4)).
	addu(e,word(5)).
	sw(t(0),&(p(0))).
	sw(t(1),&(p(1))).
	lw(t(0),t(0)-tstr).
	lw(t(1),t(1)-tstr).
	bne(t(0),t(1),fail).
	and(t(2),t(0),4080).
	srl(t(2),2).
label(2).
	sw(t(2),&(p(2))).
	lw(t(0),&(p(0))).
	addu(t(0),t(2)).
	lw(t(0),t(0)-tstr).
label(3).
	and(t(2),t(0),3).
	bne(t(2),tag(tvar),4/f).
	lw(t(2),t(0)-tvar).
	noreorder.
	bne(t(2),t(0),3/b).
	move(t(0),t(2)).
	reorder.
label(4).
	lw(t(2),&(p(2))).
	lw(t(1),&(p(1))).
	addu(t(1),t(2)).
	lw(t(1),t(1)-tstr).
label(5).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),6/f).
	lw(t(2),t(1)-tvar).
	noreorder.
	bne(t(2),t(1),5/b).
	move(t(1),t(2)).
	reorder.
label(6).
	jal(arg_general_unify).
	lw(t(2),&(p(2))).
	subu(t(2),word(1)).
	bne(t(2),0,2/b).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(tcp).

procedure(arg_general_unify).
	beq(t(0), t(1), arg_general_unify_match).
	and(t(2),t(0),3).
	beq(t(2),tag(tstr),arg_general_unify_str).
	beq(t(2),tag(tlst),arg_general_unify_lst).
	beq(t(2),tag(tvar),arg_general_unify_var).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),fail).

label(arg_general_unify_nonvar_var).
	sw(t(0),t(1)-tvar).
	bgeu(t(1),hb,1/f).
	sw(t(1),tr+word(0)).
# if BDA
	sw(t(1),tr+word(1)).
	addu(tr,word(2)).
# else
	addu(tr,word(1)).
# endif
label(1).

label(arg_general_unify_match).
	j(cp).

label(arg_general_unify_str).
	and(t(2),t(1),3).
	beq(t(2),tag(tvar),arg_general_unify_nonvar_var).
	bne(t(2),tag(tstr),fail).
	noreorder.
	bltu(b,e,1/f).
	move(t(2),e).
	reorder.
	move(e,b).
label(1).
	sw(t(2),e+word(3)).
	sw(cp,e+word(4)).
	addu(e,word(5)).
	sw(t(0),&(p(0))).
	sw(t(1),&(p(1))).
	lw(t(0),t(0)-tstr).
	lw(t(1),t(1)-tstr).
	bne(t(0),t(1),fail).
	and(t(2),t(0),4080).
	srl(t(2),2).
label(2).
	sw(t(2),&(p(2))).
	lw(t(0),&(p(0))).
	addu(t(0),t(2)).
	lw(t(0),t(0)-tstr).
label(3).
	and(t(2),t(0),3).
	bne(t(2),tag(tvar),4/f).
	lw(t(2),t(0)-tvar).
	noreorder.
	bne(t(2),t(0),3/b).
	move(t(0),t(2)).
	reorder.
label(4).
	lw(t(2),&(p(2))).
	lw(t(1),&(p(1))).
	addu(t(1),t(2)).
	lw(t(1),t(1)-tstr).
label(5).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),6/f).
	lw(t(2),t(1)-tvar).
	noreorder.
	bne(t(2),t(1),5/b).
	move(t(1),t(2)).
	reorder.
label(6).
	jal(arg_general_unify).
	lw(t(2),&(p(2))).
	subu(t(2),word(1)).
	bne(t(2),0,2/b).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(cp).

label(arg_general_unify_lst).
	and(t(2),t(1),3).
	beq(t(2),tag(tvar),arg_general_unify_nonvar_var).
	bne(t(2),tag(tlst),fail).
	noreorder.
	bltu(b,e,1/f).
	move(t(2),e).
	reorder.
	move(e,b).
label(1).
	sw(t(2),e+word(2)).
	sw(cp,e+word(3)).
	addu(e,word(4)).
	sw(t(0),&(p(0))).
	sw(t(1),&(p(1))).
	lw(t(0),t(0)-tlst).
label(2).
	and(t(2),t(0),3).
	bne(t(2),tag(tvar),3/f).
	lw(t(2),t(0)-tvar).
	noreorder.
	bne(t(2),t(0),2/b).
	move(t(0),t(2)).
	reorder.
label(3).
	lw(t(1),t(1)-tlst).
label(4).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),5/f).
	lw(t(2),t(1)-tvar).
	noreorder.
	bne(t(2),t(1),4/b).
	move(t(1),t(2)).
	reorder.
label(5).
	jal(arg_general_unify).
	lw(t(0),&(p(0))).
	lw(t(0),t(0)+(word(1)-tlst)).
label(6).
	and(t(2),t(0),3).
	bne(t(2),tag(tvar),7/f).
	lw(t(2),t(0)-tvar).
	noreorder.
	bne(t(2),t(0),6/b).
	move(t(0),t(2)).
	reorder.
label(7).
	lw(t(1),&(p(1))).
	lw(t(1),t(1)+(word(1)-tlst)).
label(8).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),9/f).
	lw(t(2),t(1)-tvar).
	noreorder.
	bne(t(2),t(1),8/b).
	move(t(1),t(2)).
	reorder.
label(9).
	jal(arg_general_unify).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(cp).

label(arg_general_unify_var).
	and(t(2),t(1),3).
	bne(t(2),tag(tvar),arg_general_unify_var_nonvar).
	bgeu(t(0),t(1),2/f).
	sw(t(0),t(1)-tvar).
	bgeu(t(1),hb,1/f).
	sw(t(1),tr+word(0)).
# if BDA
	sw(t(1),tr+word(1)).
	addu(tr,word(2)).
# else
	addu(tr,word(1)).
# endif
label(1).
	j(cp).
label(2).
	sw(t(1),t(0)-tvar).
	bgeu(t(0),hb,3/f).
	sw(t(0),tr+word(0)).
# if BDA
	sw(t(0),tr+word(1)).
	addu(tr,word(2)).
# else
	addu(tr,word(1)).
# endif
label(3).
	j(cp).

label(arg_general_unify_var_nonvar).
	sw(t(1),t(0)-tvar).
	bgeu(t(0),hb,1/f).
	sw(t(0),tr+word(0)).
# if BDA
	sw(t(0),tr+word(1)).
	addu(tr,word(2)).
# else
	addu(tr,word(1)).
# endif
label(1).
	j(cp).
#endif

#if MC68020
:- intermediate_input.

% Note: For this machine, the arguments are in dt(0) and at(0).

simple_procedure(general_unify).
	cmpl(dt(0), at(0)).
	jeq(general_unify_match).
	movl(dt(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tstr,dt(1)).
	jeq(general_unify_str).
	cmpb(tlst,dt(1)).
	jne(fail).

label(general_unify_lst).
	movl(at(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tlst,dt(1)).
	jne(fail).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(2),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(dt(0),[&(p(0))]).
	movl(at(0),[&(p(1))]).
	movl([at(0)-tlst],at(0)).
	movl(at(0),dt(1)).
label(2).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(3/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(3/f).
	movl(dt(1),at(0)).
	jmp(2/b).
label(3).
	movl(at(0),dt(1)).
	movl(dt(0),at(0)).
	movl(dt(1),dt(0)).
	movl([at(0)-tlst],at(0)).
	movl(at(0),dt(1)).
label(4).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(5/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(5/f).
	movl(dt(1),at(0)).
	jmp(4/b).
label(5).
	lea(6/f,cp).
	jmp(arg_general_unify).
label(6).
	movl([&(p(1))],at(0)).
	movl([at(0)+(word(1)-tlst)],at(0)).
	movl(at(0),dt(1)).
label(7).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(8/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(8/f).
	movl(dt(1),at(0)).
	jmp(7/b).
label(8).
	movl(at(0),dt(0)).
	movl([&(p(0))],at(0)).
	movl([at(0)+(word(1)-tlst)],at(0)).
	movl(at(0),dt(1)).
label(9).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(1/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(1/f).
	movl(dt(1),at(0)).
	jmp(9/b).
label(1).
	lea(2/f,cp).
	jmp(arg_general_unify).
label(2).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).

label(general_unify_match).
	jmp([tcp]).

label(general_unify_str).
	movl(at(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tstr,dt(1)).
	jne(fail).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(3),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(dt(0),[&(p(0))]).
	movl(at(0),[&(p(1))]).
	movl([at(0)-tstr],dt(1)).
	movl(dt(0),at(0)).
	movl([at(0)-tstr],dt(0)).
	cmpl(dt(1),dt(0)).
	jne(fail).
	andl(4080,dt(1)).
	lsrl(2,dt(1)).
label(2).
	movl(dt(1),[&(p(2))]).
	movl([&(p(0))],at(0)).
	addl(dt(1),at(0)).
	movl([at(0)-tstr],at(0)).
	movl(at(0),dt(1)).
label(3).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(4/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(4/f).
	movl(dt(1),at(0)).
	jmp(3/b).
label(4).
	movl(at(0),dt(0)).
	movl([&(p(2))],dt(1)).
	movl([&(p(1))],at(0)).
	addl(dt(1),at(0)).
	movl([at(0)-tstr],at(0)).
	movl(at(0),dt(1)).
label(5).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(6/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(6/f).
	movl(dt(1),at(0)).
	jmp(5/b).
label(6).
	lea(7/f,cp).
	jmp(arg_general_unify).
label(7).
	movl([&(p(2))],dt(1)).
	subl(word(1),dt(1)).
	cmpl(0,dt(1)).
	jne(2/b).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([tcp]).

procedure(arg_general_unify).
	cmpl(dt(0), at(0)).
	jeq(arg_general_unify_match).
	movl(dt(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tstr,dt(1)).
	jeq(arg_general_unify_str).
	cmpb(tlst,dt(1)).
	jeq(arg_general_unify_lst).
	cmpb(tvar,dt(1)).
	jeq(arg_general_unify_var).
	movl(at(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(fail).

label(arg_general_unify_nonvar_var).
	movl(dt(0),[at(0)-tvar]).
	cmpl(hb,at(0)).
	jpl(1/f).
# if BDA
	movl(at(0),[post_increment(tr)]).
# endif
	movl(at(0),[post_increment(tr)]).
label(1).

label(arg_general_unify_match).
	jmp([cp]).

label(arg_general_unify_str).
	movl(at(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jeq(arg_general_unify_nonvar_var).
	cmpb(tstr,dt(1)).
	jne(fail).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(3),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(dt(0),[&(p(0))]).
	movl(at(0),[&(p(1))]).
	movl([at(0)-tstr],dt(1)).
	movl(dt(0),at(0)).
	movl([at(0)-tstr],dt(0)).
	cmpl(dt(1),dt(0)).
	jne(fail).
	andl(4080,dt(1)).
	lsrl(2,dt(1)).
label(2).
	movl(dt(1),[&(p(2))]).
	movl([&(p(0))],at(0)).
	addl(dt(1),at(0)).
	movl([at(0)-tstr],at(0)).
	movl(at(0),dt(1)).
label(3).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(4/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(4/f).
	movl(dt(1),at(0)).
	jmp(3/b).
label(4).
	movl(at(0),dt(0)).
	movl([&(p(2))],dt(1)).
	movl([&(p(1))],at(0)).
	addl(dt(1),at(0)).
	movl([at(0)-tstr],at(0)).
	movl(at(0),dt(1)).
label(5).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(6/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(6/f).
	movl(dt(1),at(0)).
	jmp(5/b).
label(6).
	lea(7/f,cp).
	jmp(arg_general_unify).
label(7).
	movl([&(p(2))],dt(1)).
	subl(word(1),dt(1)).
	cmpl(0,dt(1)).
	jne(2/b).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([cp]).
label(arg_general_unify_lst).
	movl(at(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jeq(arg_general_unify_nonvar_var).
	cmpb(tlst,dt(1)).
	jne(fail).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(2),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(dt(0),[&(p(0))]).
	movl(at(0),[&(p(1))]).
	movl([at(0)-tlst],at(0)).
	movl(at(0),dt(1)).
label(2).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(3/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(3/f).
	movl(dt(1),at(0)).
	jmp(2/b).
label(3).
	movl(at(0),dt(1)).
	movl(dt(0),at(0)).
	movl(dt(1),dt(0)).
	movl([at(0)-tlst],at(0)).
	movl(at(0),dt(1)).
label(4).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(5/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(5/f).
	movl(dt(1),at(0)).
	jmp(4/b).
label(5).
	lea(6/f,cp).
	jmp(arg_general_unify).
label(6).
	movl([&(p(1))],at(0)).
	movl([at(0)+(word(1)-tlst)],at(0)).
	movl(at(0),dt(1)).
label(7).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(8/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(8/f).
	movl(dt(1),at(0)).
	jmp(7/b).
label(8).
	movl(at(0),dt(0)).
	movl([&(p(0))],at(0)).
	movl([at(0)+(word(1)-tlst)],at(0)).
	movl(at(0),dt(1)).
label(9).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(1/f).
	movl([at(0)-tvar],dt(1)).
	cmpl(at(0),dt(1)).
	jeq(1/f).
	movl(dt(1),at(0)).
	jmp(9/b).
label(1).
	lea(2/f,cp).
	jmp(arg_general_unify).
label(2).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([cp]).

label(arg_general_unify_var).
	movl(at(0),dt(1)).
	andl(3,dt(1)).
	cmpb(tvar,dt(1)).
	jne(arg_general_unify_var_nonvar).
	cmpl(at(0),dt(0)).
	jpl(2/f).
	movl(dt(0),[at(0)-tvar]).
	cmpl(hb,at(0)).
	jpl(1/f).
# if BDA
	movl(at(0),[post_increment(tr)]).
# endif
	movl(at(0),[post_increment(tr)]).
label(1).
	jmp([cp]).
label(2).
	movl(at(0),[dt(0)-tvar]).
	cmpl(hb,dt(0)).
	jpl(3/f).
# if BDA
	movl(dt(0),[post_increment(tr)]).
# endif
	movl(dt(0),[post_increment(tr)]).
label(3).
	jmp([cp]).

label(arg_general_unify_var_nonvar).
	movl(at(0),[dt(0)-tvar]).
	cmpl(hb,dt(0)).
	jpl(1/f).
# if BDA
	movl(dt(0),[post_increment(tr)]).
# endif
	movl(dt(0),[post_increment(tr)]).
label(1).
	jmp([cp]).
#endif


% fail implements the fail BAM instruction (which is expanded as a jump
% to this routine).

#if PARISC | VLSI_BAM
:- bam_input.

% Note: This version is for partial ports.  It allows new ports to be done
% quicker, but this routine should be coded in target assembly, eventually,
% for performance reasons.

simple_procedure(fail).
	pragma(tag(r(b),0)).
	move([r(b)-CHOICE_POINT_TR_OFFSET], r(u0)).
	jump(nt, eq, r(u0), r(tr), l(fail,2)). % Anything to detrail?
label(l(fail,1)).			% Yes, so let's do it.
#if BDA
	adda(r(tr), -2, r(tr)).		% Point to the next trailed item
	pragma(tag(r(tr),0)).
	move([r(tr)+1], r(u2)).		% Get its value
	pragma(tag(r(tr),0)).
	move([r(tr)], r(u1)).		% Get its address
	pragma(tag(r(u1),tvar)).
	move(r(u2), [r(u1)]).		% Restore the value
#else
	adda(r(tr), -1, r(tr)).		% Point to the next trailed item
	pragma(tag(r(tr),0)).
	move([r(tr)], r(u1)).		% Get its address
	pragma(tag(r(u1),tvar)).
	move(r(u1), [r(u1)]).		% Restore it to unbound
#endif
	jump(nt, ne, r(u0), r(tr), l(fail,1)). % loop until done
	
label(l(fail,2)).			% Get the address of the next choice
	pragma(tag(r(b),0)).
	move([r(b)-CHOICE_POINT_RETRY_ADDRESS_OFFSET], r(u1)).
	pragma(tag(r(b),0)).
	move([r(b)-CHOICE_POINT_E_OFFSET], r(e)). % Restore the program state
	pragma(tag(r(b),0)).
	move([r(b)-CHOICE_POINT_CP_OFFSET], r(cp)).
#if SDA
	pragma(tag(r(b),0)).
	move([r(b)-CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET], r(sda_queue_next)).
#endif
	move(r(hb), r(h)).
	jump_ind(r(u1)).		% And continue with that choice
#endif

#if SPARC
:- intermediate_input.

procedure(fail).
	ld([b-word(CHOICE_POINT_TR_OFFSET)], t(0)).
	cmp(t(0), tr).			% Are there things to detrail?
	'beq,a'(3/f).			% No
	ld([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], t(1)).
label(1).				% Yes, so let's do it
# if BDA
	sub(tr, word(2), tr).		% Point to the next trailed item
	ld([tr+word(1)], t(2)).		% Get its value
# else
	sub(tr, word(1), tr).		% No value if we don't have BDA
# endif
	ld([tr], t(1)).			% Get its address
	cmp(t(0), tr).			% Is there anything else?
	bne(1/b).			% Yes, so keep going
# if BDA
	st(t(2), [t(1)-tvar]).		% But first, restore the value
# else
	st(t(1), [t(1)-tvar]).		% or restore to unbound if no BDA
# endif
	
label(2).				% Get the address of the next choice
	ld([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], t(1)).
label(3).				% Restore the program state
	ld([b-word(CHOICE_POINT_E_OFFSET)], e).
	ld([b-word(CHOICE_POINT_CP_OFFSET)], cp).
# if SDA
	ld([b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)], t(0)).
	st(t(0), [&(sda_queue_next)]).
# endif
	jmp(t(1)).			% And continue with that choice
	mov(hb, h).			% More state restoring
#endif

#if MIPS
:- intermediate_input.

procedure(fail).
	noreorder.
	lw(t(0),b-word(CHOICE_POINT_TR_OFFSET)).
	lw(e,b-word(CHOICE_POINT_E_OFFSET)). % Restore the program state
	beq(tr,t(0),2/f).		% Anything to detrail?
	lw(cp,b-word(CHOICE_POINT_CP_OFFSET)). % No, restore state and go on
label(1).				% Yes, so let's do it
	lw(t(1),tr-word(1)).		% Get the trailed addr (value for BDA)
# if BDA
	lw(t(2),tr-word(2)).		% Get the trailed address (for BDA)
	subu(tr,word(2)).		% Update the trail pointer
# else
	subu(tr,word(1)).		% No value trailed if no BDA
# endif
	bne(tr,t(0),1/b).		% Continue as long as stuff to detrail
# if BDA
	sw(t(1),t(2)-tvar).		% But first, restore the value
# else
	sw(t(1),t(1)-tvar).		% or restore to unbound
# endif

label(2).
	lw(t(2),b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)).
# if SDA
	lw(sda_queue_next,b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)).
# else
	nop.
# endif
	j(t(2)).
	move(h,hb).
	reorder.
#endif

#if MC68020
:- intermediate_input.

procedure(fail).
	movl([b-word(CHOICE_POINT_TR_OFFSET)],dt(0)).
	cmpl(dt(0),tr).			% Anything to detrail?
	jeq(2/f).			% No
label(1).				% Yes, so let's do it
# if BDA
	movl([pre_decrement(tr)],dt(1)). % Get the trailed value
# endif
	movl([pre_decrement(tr)],at(0)). % Get the trailed address
# if BDA
	movl(dt(1),[at(0)-tvar]).	% Restore the trailed item
# else
	movl(at(0),[at(0)-tvar]).	% Restore it to unbound
# endif
	cmpl(dt(0),tr).			% Anything more?
	jne(1/b).			% Yes, so keep going
label(2).				% No, so now let's restore the state
	movl([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)],at(0)).
	movl([b-word(CHOICE_POINT_E_OFFSET)],e).
	movl([b-word(CHOICE_POINT_CP_OFFSET)],cp).
# if SDA
	movl([b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)],[&(sda_queue_next)]).
# endif
	movl(hb,h).
	jmp([at(0)]).			% And jump to the next choice
#endif


% probe_hash_table is used in the expansion of the BAM hash instruction to
% do hash table lookup.  Immediately following the call to this procedure is
% a word containing the address to jump to if the lookup fails.  Following that
% is the hash table.  t(0) contains the key (Atomic value or functor).  t(1)
% contains the address within the hash_table at which to start searching.
% The hash table consists of pairs of key values and addresses.  Collisions
% are handled by placing the pair in the next empty slot.  An empty slot is
% indicated by an untagged integer zero in the first word of the pair (the
% key value).  When a match is found, this procedure returns to the address
% in the second word of the pair.  If a match is not found, it returns to
% the address immediately following the call to the procedure.

#if PARISC | VLSI_BAM
:- bam_input.

% Note: This version is for partial ports.  It allows new ports to be done
% quicker, but this routine should be coded in target assembly, eventually,
% for performance reasons.

% Note: r(u0) contains the key and r(u1) contains the starting address.

simple_procedure(probe_hash_table).
	adda(tcp, 1, r(u2)).		% Get the failure address
	adda(r(u2), r(u1), r(u1)).	% Get the starting address of the table

label(l(probe_hash_table,1)).
	pragma(tag(r(u1),0)).
	move([r(u1)], r(u2)).		% Get the key for this entry
	equal(r(u0), r(u2), l(probe_hash_table,2)).
	pragma(tag(r(u1),0)).		% We found a match
	jump_ind([r(u1)+1]).		% Jump to appropriate address

label(l(probe_hash_table,2)).
	jump(nt, eq, r(u2), 0, l(probe_hash_table,3)).
	adda(r(u1), 2, r(u1)).		% There's still a chance
	jump(l(probe_hash_table,1)).	% So try next consecutive bucket

label(l(probe_hash_table,3)).
	pragma(tag(r(tcp),0)).		% No match
	jump_ind([r(tcp)]).		% Jump to probe failure address
#endif

#if SPARC
:- intermediate_input.

% Later, we can swap input registers and table entries and use ldd to
% read from the table.  We must make sure the table is aligned.

simple_procedure(probe_hash_table).
	add(tcp, word(3), t(2)).
	add(t(2), t(1), t(1)).		% Get the starting address of the table
	ld([tcp+word(2)], tcp).		% Get the failure address
label(l(probe_hash_table,1)).
	ld([t(1)+word(0)], t(2)).
	cmp(t(0), t(2)).
	beq(l(probe_hash_table,2)).	% if key match...1
	tst(t(2)).
	bne(l(probe_hash_table,1)).	% if key null...2
	add(t(1), word(2), t(1)).
	jmp(tcp).			% probe failed
	nop.
label(l(probe_hash_table,2)).
	ld([t(1)+word(1)], t(1)).	% 1...probe succeeds
	jmp(t(1)).
	nop.
#endif

#if MIPS
:- intermediate_input.

simple_procedure(probe_hash_table).
	noreorder.
	noat.
	addu(t(2), tcp, word(1)).
	addu(t(1), t(2)).
	lw(tcp,tcp+word(0)).
	lw(t(2),t(1)+word(0)).
label(1).
	lw(at,t(1)+word(1)).
	beq(t(2),t(0),2/f).		% if key match...1
	addu(t(1),word(2)).
	bne(t(2),0,1/b).		% if key null...2
	lw(t(2),t(1)+word(0)).
	j(tcp).				% 2...probe fails
	nop.
label(2).
	j(at).				% 1...probe succeeds
	nop.
	at.
	reorder.
#endif

#if MC68020
:- intermediate_input.

% Note: the key is it dt(0) and the starting address is in dt(1).

simple_procedure(probe_hash_table).
	movl(tcp, at(0)).
	addl(word(1), at(0)).
	addl(dt(1), at(0)).
	movl([tcp+word(0)],tcp).
label(1).
	movl([at(0)+word(0)],dt(1)).
	cmpl(dt(0),dt(1)).
	jeq(2/f).			% if key match...1
	addl(word(2),at(0)).
	cmpl(0,dt(1)).
	jne(1/b).			% if key null...2
	jmp([tcp]).			% 2...probe fails
label(2).
	movl([at(0)+word(1)],at(0)).	% 1...probe succeeds
	jmp([at(0)]).
#endif


#if GC
% handle_overflows invokes the (memory section) overflow handler.  It is
% called at procedure entry if the overflow register is nonzero.  This occurs
% when the memory overflow timer is signalled.  t(0) is the (machine integer)
% arity of the procedure which has just been entered, indicating the number of
% active argument registers.

# if SPARC
:- intermediate_input.

simple_procedure(handle_overflows).

	st(hb, [&(hb)]).			% Save stack pointers
	st(h, [&(h)]).
	st(tr, [&(tr)]).
	st(e, [&(e)]).
	st(b, [&(b)]).

	st(r(0), [&(r(0))]).		% Save onboard registers
	st(r(1), [&(r(1))]).
	st(r(2), [&(r(2))]).
	st(r(3), [&(r(3))]).
	st(r(4), [&(r(4))]).
	st(r(5), [&(r(5))]).
	st(r(6), [&(r(6))]).
	st(r(7), [&(r(7))]).
	st(r(8), [&(r(8))]).
	st(r(9), [&(r(9))]).
	st(r(10), [&(r(10))]).
	st(r(11), [&(r(11))]).

	call_c('_handleOverflows', [t(0)]). % Handle the overflow

	ld([&(hb)], hb).		% Restore the stack pointers
	ld([&(h)], h).
	ld([&(tr)], tr).
	ld([&(e)], e).
	ld([&(b)], b).

	ld([&(r(0))], r(0)).		% Restore the onboard registers
	ld([&(r(1))], r(1)).
	ld([&(r(2))], r(2)).
	ld([&(r(3))], r(3)).
	ld([&(r(4))], r(4)).
	ld([&(r(5))], r(5)).
	ld([&(r(6))], r(6)).
	ld([&(r(7))], r(7)).
	ld([&(r(8))], r(8)).
	ld([&(r(9))], r(9)).
	ld([&(r(10))], r(10)).

	jmp(tcp+8).			% And return
	ld([&(r(11))], r(11)).
# endif

# if MIPS
:- intermediate_input.

simple_procedure(handle_overflows).
	sw(hb,&(hb)).
	sw(h,&(h)).
#  if SDA
	sw(sda_queue_next,&(sda_queue_next)).
#  endif
	sw(tr,&(tr)).
	sw(e,&(e)).
	sw(b,&(b)).

	call_c(handleOverflows,[t(0)]).

	lw(hb,&(hb)).
	lw(h,&(h)).
#  if SDA
	lw(sda_queue_next,&(sda_queue_next)).
#  endif
	lw(tr,&(tr)).
	lw(e,&(e)).
	lw(b,&(b)).

	j(tcp).
# endif

# if MC68020
:- intermediate_input.

% Note: the arity is in dt(0).

simple_procedure(handle_overflows).
	movl(hb,[&(hb)]).
	movl(h,[&(h)]).
	movl(tr,[&(tr)]).
	movl(e,[&(e)]).
	movl(b,[&(b)]).
	movl(tcp,[&(tcp)]).
	movl(r(0),[&(r(0))]).
	movl(r(1),[&(r(1))]).
	movl(r(2),[&(r(2))]).

	call_c('_handleOverflows',[dt(0)]).

	movl([&(hb)],hb).
	movl([&(h)],h).
	movl([&(tr)],tr).
	movl([&(e)],e).
	movl([&(b)],b).
	movl([&(r(0))],r(0)).
	movl([&(r(1))],r(1)).
	movl([&(r(2))],r(2)).

	jmp([tcp]).
# endif
#endif


% trace_procedure provides for Procedure tracing.  It calls the C function,
% traceProcedure.  The back_end can be built to call this procedure at the
% entry of every Prolog predicate.  t(0) is the functor for the predicate.

#if SPARC
:- intermediate_input.

simple_procedure(trace_procedure).

	st(hb, [&(hb)]).			% Save stack pointers
	st(h, [&(h)]).
	st(tr, [&(tr)]).
	st(e, [&(e)]).
	st(b, [&(b)]).

	st(r(0), [&(r(0))]).		% Save onboard registers
	st(r(1), [&(r(1))]).
	st(r(2), [&(r(2))]).
	st(r(3), [&(r(3))]).
	st(r(4), [&(r(4))]).
	st(r(5), [&(r(5))]).
	st(r(6), [&(r(6))]).
	st(r(7), [&(r(7))]).
	st(r(8), [&(r(8))]).
	st(r(9), [&(r(9))]).
	st(r(10), [&(r(10))]).
	st(r(11), [&(r(11))]).

	call_c('_traceProcedure', [t(0)]). % Trace the procedure

	ld([&(hb)], hb).		% Restore the stack pointers
	ld([&(h)], h).
	ld([&(tr)], tr).
	ld([&(e)], e).
	ld([&(b)], b).

	ld([&(r(0))], r(0)).		% Restore the onboard registers
	ld([&(r(1))], r(1)).
	ld([&(r(2))], r(2)).
	ld([&(r(3))], r(3)).
	ld([&(r(4))], r(4)).
	ld([&(r(5))], r(5)).
	ld([&(r(6))], r(6)).
	ld([&(r(7))], r(7)).
	ld([&(r(8))], r(8)).
	ld([&(r(9))], r(9)).
	ld([&(r(10))], r(10)).

	jmp(tcp+8).			% And return
	ld([&(r(11))], r(11)).
#endif

#if MIPS
:- intermediate_input.

simple_procedure(trace_procedure).
	sw(hb,&(hb)).
	sw(h,&(h)).
# if SDA
	sw(sda_queue_next,&(sda_queue_next)).
# endif
	sw(tr,&(tr)).
	sw(e,&(e)).
	sw(b,&(b)).

	call_c(traceProcedure,[t(0)]).

	lw(hb,&(hb)).
	lw(h,&(h)).
# if SDA
	lw(sda_queue_next,&(sda_queue_next)).
# endif
	lw(tr,&(tr)).
	lw(e,&(e)).
	lw(b,&(b)).

	j(tcp).
#endif

#if MC68020
:- intermediate_input.

% Note: the functor is in dt(0)

simple_procedure(trace_procedure).
	movl(hb,[&(hb)]).
	movl(h,[&(h)]).
	movl(tr,[&(tr)]).
	movl(e,[&(e)]).
	movl(b,[&(b)]).
	movl(tcp,[&(tcp)]).
	movl(r(0),[&(r(0))]).
	movl(r(1),[&(r(1))]).
	movl(r(2),[&(r(2))]).

	call_c('_traceProcedure',[dt(0)]).

	movl([&(hb)],hb).
	movl([&(h)],h).
	movl([&(tr)],tr).
	movl([&(e)],e).
	movl([&(b)],b).
	movl([&(r(0))],r(0)).
	movl([&(r(1))],r(1)).
	movl([&(r(2))],r(2)).

	jmp([tcp]).
#endif


% '# mul' provides integer multiplication for processors without multiply
% instructions.  It multiplies the untagged values in t(0) and t(1), returning
% the result in t(0).

#if SPARC
:- intermediate_input.

% This procedure may modify registers t(0),t(1),t(2), %o3,%o4,%o5.

simple_procedure('# mul').
	st(r(0), [&(r(0))]).
	st(r(1), [&(r(1))]).
 	call_c('.mul', [t(0), t(1)], t(0)).
	ld([&(r(0))], r(0)).
	jmp(tcp+8).
	ld([&(r(1))], r(1)).
#endif


% '# mod' provides integer remainder for processors without divide
% instructions.  It divides the untagged integer in t(0) by t(1), returning
% the remainder in t(0).

#if SPARC
:- intermediate_input.

% This procedure may modify registers t(0),t(1),t(2), %o3,%o4,%o5.

simple_procedure('# mod').
	st(r(0), [&(r(0))]).
	st(r(1), [&(r(1))]).
 	call_c('.rem', [t(0), t(1)], t(0)).
	ld([&(r(0))], r(0)).
	jmp(tcp+8).
	ld([&(r(1))], r(1)).
#endif


% '# div' provides integer division for processors without divide
% instructions.  It divides the untagged integer in t(0) by t(1), returning
% the result in t(0).

#if SPARC
:- intermediate_input.

% This procedure may modify registers t(0),t(1),t(2), %o3,%o4,%o5.

simple_procedure('# div').
	st(r(0), [&(r(0))]).
	st(r(1), [&(r(1))]).
 	call_c('.div', [t(0), t(1)], t(0)).
	ld([&(r(0))], r(0)).
	jmp(tcp+8).
	ld([&(r(1))], r(1)).
#endif


#if FLOAT

% single_to_29 rounds an IEEE single-precision number to the nearest
% (1 sign bit) + (8 exponent bits) + (20 fraction bits) = 29-bit number, that
% is, it rounds an IEEE 23-bit fraction to the nearest 20-bit fraction.
% Halfway cases are rounded to even.  t(0) is both source and destination.

# if SPARC
:- intermediate_input.

simple_procedure(single_to_29).
	andcc(t(0), 4, zero).
	bne(2/f).			% bit 2 set?
	andcc(t(0), 3, zero).

label(1).				% (x0yy), so round down (x000)
	jmp(tcp+8).
	and(t(0), -8, t(0)).

label(2).				% (x1yy) - check yy
	bne(3/f).			% jump if yy non-zero (round up)
	andcc(t(0), 8, zero).

	bne(4/f).			% (x100) - round up if x=1 (odd)
	and(t(0), -8, t(0)).
	jmp(tcp+8).
	nop.

label(3).				% round up
	and(t(0), -8, t(0)).
label(4).
	jmp(tcp+8).
	add(t(0), 8, t(0)).
# endif

# if MIPS
:- intermediate_input.

simple_procedure(single_to_29).
	noreorder.
	and(t(1),t(0),4).
	bne(t(1),0,1/f).		% bit 2 set?
	and(t(1),t(0),3).
	srl(t(0),3).
	j(tcp).
	sll(t(0),3).
label(1).				% bit 2 set
	bne(t(1),0,2/f).		% bit 0 set or bit 1 set?
	srl(t(0),3).
	and(t(1),t(0),1).
	bne(t(1),0,3/f).		% bit 3 set?
	sll(t(0),3).
	j(tcp).
	nop.
label(2).				% round up
	sll(t(0),3).
label(3).
	j(tcp).
	addu(t(0),8).
	reorder.
# endif

# if MC68020
:- intermediate_input.

% Note: the input ad output are in dt(0).

simple_procedure(single_to_29).
	movl(dt(0),dt(1)).
	andl(4,dt(1)).
	cmpl(0,dt(1)).
	jne(1/f).			% bit 2 set?
	lsrl(3,dt(0)).
	lsll(3,dt(0)).
	jmp([tcp]).
label(1).				% bit 2 set
	movl(dt(0),dt(1)).
	andl(3,dt(1)).
	lsrl(3,dt(0)).
	lsll(3,dt(0)).
	cmpl(0,dt(1)).
	jne(2/f).			% bit 0 set or bit 1 set?
	movl(dt(0),dt(1)).
	andl(8,dt(1)).
	cmpl(0,dt(1)).
	jne(2/f).			% bit 3 set?
	jmp([tcp]).
label(2).				% round up
	addl(8,dt(0)).
	jmp([tcp]).
# endif
#endif
