/*
 * library/sources/Assembly/copy.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"

/*
 * Note: the following routines are provided in BAM code for quick porting
 * to new architectures.  These routines have a significant (?) impact on
 * system performance, however, and should be hand-coded in the target
 * assembly code, eventually.  Actually, it would be nice if the back-end
 * could make efficient versions directly.  Well, maybe some day.
 */

#if PARISC  || VLSI_BAM
:- bam_input.

/*
 * WARNING: The overflow handler must not be invoked during execution of
 * '@ make_copy'/2 and '@ continue_copy'/2.  These routines may receive
 * as arguments or save in environments pointers to the firm heap, and
 * such pointers would be invisible to the firm heap garbage collector,
 * which does not inspect argument registers or the stack; thus garbage
 * collection in the firm heap must not occur during execution of these
 * routines.  '@ make_firm_copy'/2 and '@ continue_firm_copy'/2 are the
 * only other routines in the library to which this restriction applies,
 * as all other operations involving pointers to the firm heap are done
 * using macros.  Also, '@ make_copy'/2 may deposit in the system heap
 * pairs of variable addresses (an address in the firm heap matched to
 * the address in the heap to which it has been copied) for the use of
 * a subsequent '@ continue_copy'/2 call.  These pointers too would be
 * invisible to garbage collection in the firm heap, nor would they be
 * visible to garbage collection in the heap; thus garbage collection
 * in the heap must not occur either during or *between* execution of
 * these routines.
 */

% '@ make_copy'(+Term, -Copy), '@ continue_copy'(+Term, -Copy)
% :- mode('@ make_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
% :- mode('@ continue_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
% '@ make_copy'/2, '@ continue_copy'/2 is mapped by hand from '# make_copy'/2,
% '# continue_copy'/2:
simple_procedure('@ make_copy'/2).
	pragma(tag(r(system_heap_next),0)).
	move(0,[r(system_heap_next)]). % Untagged zero
simple_procedure('@ continue_copy'/2).
# if BAM_MODS
	switch(r(0),[tstr-'@ copy_str',tlst-'@ copy_lst',tvar-'@ copy_var'],
		    '@ copy_other').
# else
	test(eq,tstr,r(0),'@ copy_str').
	switch(tlst,r(0),'@ copy_var','@ copy_lst','@ copy_other').
# endif
label('@ copy_other').
	move(r(0),r(1)).
	simple_return.
label('@ copy_var').
	move(r(system_heap_next),r(u0)).
label(l('@ copy_var',1)).
	pragma(tag(r(u0),0)).
	move([r(u0)],r(u1)).
	jump(nt,eq,r(u1),r(0),l('@ copy_var',2)).
	jump(nt,eq,r(u1),0,l('@ copy_var',3)).
	adda(r(u0),2,r(u0)).
	jump(l('@ copy_var',1)).
label(l('@ copy_var',2)).
	pragma(tag(r(u0),0)).
	move([r(u0)+1],r(1)).
	simple_return.
label(l('@ copy_var',3)).
	move(tvar^r(h),r(1)).
	push(r(1),r(h),1).
	pragma(tag(r(u0),0)).
	move(r(0),[r(u0)]).
	pragma(tag(r(u0),0)).
	move(r(1),[r(u0)+1]).
	pragma(tag(r(u0),0)).
	move(r(u1),[r(u0)+2]).
	simple_return.
label('@ copy_lst').
	move(tlst^r(h),r(1)).
	adda(r(h),2,r(h)).
	allocate(2).
	move(r(0),p(0)).
	move(r(1),p(1)).
	pragma(tag(r(0),tlst)).
	deref([r(0)],r(0)).
	call('@ arg_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)]).
	pragma(tag(p(0),tlst)).
	deref([p(0)+1],r(0)).
	call('@ arg_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)+1]).
	move(p(0),r(0)).
	move(p(1),r(1)).
	deallocate(2).
	simple_return.
label('@ copy_str').
	move(tstr^r(h),r(1)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(u0)).
	push(r(u0),r(h),1).
	ord(arity,r(u0),r(u0)).
	adda(r(h),r(u0),r(h)).
	allocate(4).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(u0),p(2)).
	move(1,r(u0)). % untagged
label(l('@ copy_str',1)).
	move(r(u0),p(3)).
	adda(p(0),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)],r(0)).
	call('@ arg_copy').
	move(p(3),r(u0)).
	adda(p(1),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	move(r(1),[r(u1)]).
	add(nt,r(u0),1,r(u0)).
	jump(nt,leu,r(u0),p(2),l('@ copy_str',1)).
	move(p(0),r(0)).
	sub(ti,r(u1),p(2),r(1)).
	deallocate(4).
	simple_return.

label('@ arg_copy').
# if BAM_MODS
	switch(r(0),[tstr-'@ arg_copy_str',
		     tlst-'@ arg_copy_lst',
		     tvar-'@ arg_copy_var'], '@ arg_copy_other').
# else
	test(eq,tstr,r(0),'@ arg_copy_str').
	switch(tlst,r(0),'@ arg_copy_var','@ arg_copy_lst','@ arg_copy_other').
# endif
label('@ arg_copy_other').
	move(r(0),r(1)).
	return.
label('@ arg_copy_var').
	move(r(system_heap_next),r(u0)).
label(l('@ arg_copy_var',1)).
	pragma(tag(r(u0),0)).
	move([r(u0)],r(u1)).
	jump(nt,eq,r(u1),r(0),l('@ arg_copy_var',2)).
	jump(nt,eq,r(u1),0,l('@ arg_copy_var',3)).
	adda(r(u0),2,r(u0)).
	jump(l('@ arg_copy_var',1)).
label(l('@ arg_copy_var',2)).
	pragma(tag(r(u0),0)).
	move([r(u0)+1],r(1)).
	return.
label(l('@ arg_copy_var',3)).
	move(tvar^r(h),r(1)).
	push(r(1),r(h),1).
	pragma(tag(r(u0),0)).
	move(r(0),[r(u0)]).
	pragma(tag(r(u0),0)).
	move(r(1),[r(u0)+1]).
	pragma(tag(r(u0),0)).
	move(r(u1),[r(u0)+2]).
	return.
label('@ arg_copy_lst').
	move(tlst^r(h),r(1)).
	adda(r(h),2,r(h)).
	allocate(2).
	move(r(0),p(0)).
	move(r(1),p(1)).
	pragma(tag(r(0),tlst)).
	deref([r(0)],r(0)).
	call('@ arg_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)]).
	pragma(tag(p(0),tlst)).
	deref([p(0)+1],r(0)).
	call('@ arg_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)+1]).
	move(p(0),r(0)).
	move(p(1),r(1)).
	deallocate(2).
	return.
label('@ arg_copy_str').
	move(tstr^r(h),r(1)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(u0)).
	push(r(u0),r(h),1).
	ord(arity,r(u0),r(u0)).
	adda(r(h),r(u0),r(h)).
	allocate(4).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(u0),p(2)).
	move(1,r(u0)).
label(l('@ arg_copy_str',1)).
	move(r(u0),p(3)).
	adda(p(0),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)],r(0)).
	call('@ arg_copy').
	move(p(3),r(u0)).
	adda(p(1),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	move(r(1),[r(u1)]).
	add(nt,r(u0),1,r(u0)).
	jump(nt,leu,r(u0),p(2),l('@ arg_copy_str',1)).
	move(p(0),r(0)).
	sub(ti,r(u1),p(2),r(1)).
	deallocate(4).
	return.
#endif /* #if PARISC || VLSI_BAM */

#if SPARC
:- intermediate_input.
simple_procedure('@ make_copy'/2).
	ld([&(system_heap_next)], t(0)).
	st(zero, [t(0)]).
simple_procedure('@ continue_copy'/2).
	mov(r(0), t(1)).
	and(t(1), 3, t(1)).
	cmp(t(1), tstr).
	beq('@ copy_str').
	cmp(t(1), tlst).
	beq('@ copy_lst').
	cmp(t(1), tvar).
	beq('@ copy_var').
	nop.
	jmp(tcp+8).
	mov(r(0), r(1)).

label('@ copy_var').
	ld([&(system_heap_next)], t(0)).
label(1).
	ld([t(0)], t(1)).
	cmp(r(0), t(1)).
	beq(2/f).
	tst(t(1)).
	beq(3/f).
	nop.
	ba(1/b).
	add(t(0), word(2), t(0)).

label(2).
	jmp(tcp+8).
	ld([t(0)+word(1)], r(1)).

label(3).
	add(h, tvar, r(1)).
	st(r(1), [h+word(0)]).
	add(h, word(2), h).	 	% Double-word padding
	st(r(0), [t(0)+word(0)]).
	st(r(1), [t(0)+word(1)]).
	jmp(tcp+8).
	st(t(1), [t(0)+word(2)]).

label('@ copy_lst').
	add(h, tlst, r(1)).
	add(h, word(2), h).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(1)).
	mov(b, e).
label(1).
	add(e, word(4), e).
	st(t(1), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).
	st(r(1), [&(p(1))]).
	ld([r(0)-tlst], r(0)).
	mov(r(0), t(1)).
label(2).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(3/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(3/f).
	nop.
	ba(2/b).
	mov(t(1), r(0)).

label(3).
	call('@ arg_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)-tlst]).
	ld([&(p(0))], t(0)).
	ld([t(0)+(word(1)-tlst)], r(0)).
	mov(r(0), t(1)).
label(5).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(6/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(6/f).
	nop.
	ba(5/b).
	mov(t(1), r(0)).

label(6).
	call('@ arg_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)+(word(1)-tlst)]).
	ld([&(p(0))], r(0)).
	mov(t(0), r(1)).
	ld([e-word(1)], cp).
	jmp(tcp+8).
	ld([e-word(2)], e).

label('@ copy_str').
	add(h, tstr, r(1)).		% Create a structure pointer to heap
	ld([r(0)-tstr], t(1)).		% Get the functor/arity of the struct.
	st(t(1), [h+word(0)]).		% Put it on the heap
	add(h, word(1), h).		% Skip to arguments on heap
	and(t(1), 4080, t(1)).		% Get the arity
	srl(t(1), 2, t(1)).		% Convert to a word count
	add(h, t(1), h).		% Make arg space on heap
	add(h, 4, h).			% Double-word align the heap
	and(h, -8, h).
	cmp(b, e).			% Create an environment
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(6), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).		% Save old str. pointer
	st(r(1), [&(p(1))]).
	st(t(1), [&(p(2))]).
	mov(word(1), t(2)).
label(2).
	st(t(2), [&(p(3))]).		% Save the argument count
	ld([&(p(0))], t(0)).		% Get the old str. pointer
	add(t(0), t(2), t(0)).		% Get address of old argument
	ld([t(0)-tstr], r(0)).		% Get old argument
	mov(r(0), t(1)).
label(3).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).		% Dereference it
# endif
	bne(4/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(4/f).
	nop.
	ba(3/b).
	mov(t(1), r(0)).

label(4).
	call('@ arg_copy').		% Copy that argument
	nop.
	ld([&(p(3))], t(2)).
	ld([&(p(1))], t(0)).
	ld([&(p(2))], t(1)).
	add(t(0), t(2), t(0)).
	st(r(1), [t(0)-tstr]).
	add(t(2), word(1), t(2)).
	cmp(t(2), t(1)).
	ble(2/b).
	nop.
	ld([&(p(0))], r(0)).
	sub(t(0), t(1), r(1)).
	ld([e-word(1)], cp).
	jmp(tcp+8).
	ld([e-word(2)], e).

label('@ arg_copy').
	mov(r(0), t(1)).
	and(t(1), 3, t(1)).
	cmp(t(1), tstr).
	beq('@ arg_copy_str').
	cmp(t(1), tlst).
	beq('@ arg_copy_lst').
	cmp(t(1), tvar).
	beq('@ arg_copy_var').
	nop.
	jmp(cp+8).
	mov(r(0), r(1)).

label('@ arg_copy_var').
	ld([&(system_heap_next)], t(0)).
label(1).
	ld([t(0)-0], t(1)).
	cmp(r(0), t(1)).
	beq(2/f).
	cmp(t(1), zero).
	beq(3/f).
	nop.
	ba(1/b).
	add(t(0), word(2), t(0)).

label(2).
	jmp(cp+8).
	ld([t(0)+word(1)], r(1)).

label(3).
	add(h, tvar, r(1)).
	st(r(1), [h+word(0)]).
	add(h, word(2), h).		% Double-word pad
	st(r(0), [t(0)+word(0)]).
	st(r(1), [t(0)+word(1)]).
	jmp(cp+8).
	st(t(1), [t(0)+word(2)]).

label('@ arg_copy_lst').
	add(h, tlst, r(1)).
	add(h, word(2), h).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(1)).
	mov(b, e).
label(1).
	add(e, word(4), e).
	st(t(1), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).
	st(r(1), [&(p(1))]).
	ld([r(0)-tlst], r(0)).
	mov(r(0), t(1)).
label(2).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(3/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(3/f).
	nop.
	ba(2/b).
	mov(t(1), r(0)).

label(3).
	call('@ arg_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)-tlst]).
	ld([&(p(0))], t(0)).
	ld([t(0)+(word(1)-tlst)], r(0)).
	mov(r(0), t(1)).
label(5).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(6/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(6/f).
	nop.
	ba(5/b).
	mov(t(1), r(0)).

label(6).
	call('@ arg_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)+(word(1)-tlst)]).
	ld([&(p(0))], r(0)).
	mov(t(0), r(1)).
	ld([e-word(1)], cp).
	jmp(cp+8).
	ld([e-word(2)], e).

label('@ arg_copy_str').
	add(h, tstr, r(1)).
	ld([r(0)-tstr], t(1)).
	st(t(1), [h+word(0)]).
	add(h, word(1), h).
	and(t(1), 4080, t(1)).
	srl(t(1), 2, t(1)).
	add(h, t(1), h).
	add(h, 4, h).		% Double-word align the heap
	and(h, -8, h).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(6), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).
	st(r(1), [&(p(1))]).
	st(t(1), [&(p(2))]).
	mov(word(1), t(2)).
label(2).
	st(t(2), [&(p(3))]).
	ld([&(p(0))], t(0)).
	add(t(0), t(2), t(0)).
	ld([t(0)-tstr], r(0)).
	mov(r(0), t(1)).
label(3).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(4/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(4/f).
	nop.
	ba(3/b).
	mov(t(1), r(0)).

label(4).
	call('@ arg_copy').
	nop.
	ld([&(p(3))], t(2)).
	ld([&(p(1))], t(0)).
	ld([&(p(2))], t(1)).
	add(t(0), t(2), t(0)).
	st(r(1), [t(0)-tstr]).
	add(t(2), word(1), t(2)).
	cmp(t(2), t(1)).
	ble(2/b).
	nop.
	ld([&(p(0))], r(0)).
	sub(t(0), t(1), r(1)).
	ld([e-word(1)], cp).
	jmp(cp+8).
	ld([e-word(2)], e).
#endif /* #if SPARC */

#if MC68020
:- intermediate_input.

simple_procedure('@ make_copy'/2).
	movl([&(system_heap_next)],at(0)).
	movl(0,[at(0)-0]).
simple_procedure('@ continue_copy'/2).
	movl(r(0),dt(0)).
	andl(3,dt(0)).
	cmpb(tstr,dt(0)).
	jeq('@ copy_str').
	cmpb(tlst,dt(0)).
	jeq('@ copy_lst').
	cmpb(tvar,dt(0)).
	jeq('@ copy_var').
	movl(r(0),r(1)).
	jmp([tcp]).
label('@ copy_var').
	movl([&(system_heap_next)],at(0)).
label(1).
	movl([at(0)-0],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(2/f).
	cmpl(0,dt(0)).
	jeq(3/f).
	addl(word(2),at(0)).
	jmp(1/b).
label(2).
	movl([at(0)+word(1)],r(1)).
	jmp([tcp]).
label(3).
	movl(h,r(1)).
	addl(tvar,r(1)).
	movl(r(1),[h+word(0)]).
	addl(word(1),h).
	movl(r(0),[at(0)+word(0)]).
	movl(r(1),[at(0)+word(1)]).
	movl(dt(0),[at(0)+word(2)]).
	jmp([tcp]).
label('@ copy_lst').
	movl(h,r(1)).
	addl(tlst,r(1)).
	addl(word(2),h).
	movl(e,dt(0)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(2),e).
	movl(dt(0),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
	movl([r(0)-tlst],r(0)).
	movl(r(0),dt(0)).
label(2).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(3/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(3/f).
	movl(dt(0),r(0)).
	jmp(2/b).
label(3).
	lea(4/f,cp).
	jmp('@ arg_copy').
label(4).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)-tlst]).
	movl([&(p(0))],at(0)).
	movl([at(0)+(word(1)-tlst)],r(0)).
	movl(r(0),dt(0)).
label(5).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(6/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(6/f).
	movl(dt(0),r(0)).
	jmp(5/b).
label(6).
	lea(7/f,cp).
	jmp('@ arg_copy').
label(7).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)+(word(1)-tlst)]).
	movl([&(p(0))],r(0)).
	movl(at(0),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([tcp]).
label('@ copy_str').
	movl(h,r(1)).
	addl(tstr,r(1)).
	movl([r(0)-tstr],dt(0)).
	movl(dt(0),[h+word(0)]).
	addl(word(1),h).
	andl(4080,dt(0)).
	lsrl(2,dt(0)).
	addl(dt(0),h).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(4),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
	movl(dt(0),[&(p(2))]).
	movl(word(1),dt(1)).
label(2).
	movl(dt(1),[&(p(3))]).
	movl([&(p(0))],at(0)).
	addl(dt(1),at(0)).
	movl([at(0)-tstr],r(0)).
	movl(r(0),dt(0)).
label(3).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(4/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(4/f).
	movl(dt(0),r(0)).
	jmp(3/b).
label(4).
	lea(5/f,cp).
	jmp('@ arg_copy').
label(5).
	movl([&(p(3))],dt(1)).
	movl([&(p(1))],at(0)).
	movl([&(p(2))],dt(0)).
	addl(dt(1),at(0)).
	movl(r(1),[at(0)-tstr]).
	addl(word(1),dt(1)).
	cmpl(dt(0),dt(1)).
	jle(2/b).
	movl([&(p(0))],r(0)).
	movl(at(0),r(1)).
	subl(dt(0),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([tcp]).

label('@ arg_copy').
	movl(r(0),dt(0)).
	andl(3,dt(0)).
	cmpb(tstr,dt(0)).
	jeq('@ arg_copy_str').
	cmpb(tlst,dt(0)).
	jeq('@ arg_copy_lst').
	cmpb(tvar,dt(0)).
	jeq('@ arg_copy_var').
	movl(r(0),r(1)).
	jmp([cp]).
label('@ arg_copy_var').
	movl([&(system_heap_next)],at(0)).
label(1).
	movl([at(0)-0],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(2/f).
	cmpl(0,dt(0)).
	jeq(3/f).
	addl(word(2),at(0)).
	jmp(1/b).
label(2).
	movl([at(0)+word(1)],r(1)).
	jmp([cp]).
label(3).
	movl(h,r(1)).
	addl(tvar,r(1)).
	movl(r(1),[h+word(0)]).
	addl(word(1),h).
	movl(r(0),[at(0)+word(0)]).
	movl(r(1),[at(0)+word(1)]).
	movl(dt(0),[at(0)+word(2)]).
	jmp([cp]).
label('@ arg_copy_lst').
	movl(h,r(1)).
	addl(tlst,r(1)).
	addl(word(2),h).
	movl(e,dt(0)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(2),e).
	movl(dt(0),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
	movl([r(0)-tlst],r(0)).
	movl(r(0),dt(0)).
label(2).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(3/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(3/f).
	movl(dt(0),r(0)).
	jmp(2/b).
label(3).
	lea(4/f,cp).
	jmp('@ arg_copy').
label(4).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)-tlst]).
	movl([&(p(0))],at(0)).
	movl([at(0)+(word(1)-tlst)],r(0)).
	movl(r(0),dt(0)).
label(5).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(6/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(6/f).
	movl(dt(0),r(0)).
	jmp(5/b).
label(6).
	lea(7/f,cp).
	jmp('@ arg_copy').
label(7).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)+(word(1)-tlst)]).
	movl([&(p(0))],r(0)).
	movl(at(0),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([cp]).
label('@ arg_copy_str').
	movl(h,r(1)).
	addl(tstr,r(1)).
	movl([r(0)-tstr],dt(0)).
	movl(dt(0),[h+word(0)]).
	addl(word(1),h).
	andl(4080,dt(0)).
	lsrl(2,dt(0)).
	addl(dt(0),h).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(4),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
	movl(dt(0),[&(p(2))]).
	movl(word(1),dt(0)).
label(2).
	movl(dt(0),[&(p(3))]).
	movl([&(p(0))],at(0)).
	addl(dt(0),at(0)).
	movl([at(0)-tstr],r(0)).
	movl(r(0),dt(0)).
label(3).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(4/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(4/f).
	movl(dt(0),r(0)).
	jmp(3/b).
label(4).
	lea(5/f,cp).
	jmp('@ arg_copy').
label(5).
	movl([&(p(3))],dt(0)).
	movl([&(p(1))],at(0)).
	addl(dt(0),at(0)).
	movl(r(1),[at(0)-tstr]).
	movl([&(p(2))],dt(1)).
	addl(word(1),dt(0)).
	cmpl(dt(1),dt(0)).
	jle(2/b).
	movl([&(p(0))],r(0)).
	movl(at(0),r(1)).
	subl(dt(1),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([cp]).
#endif /* #if MC68020 */

#if MIPS
:- intermediate_input.
simple_procedure('@ make_copy'/2).
	lw(t(2),&(system_heap_next)).
	li(t(0),0).
	sw(t(0),t(2)-0).
simple_procedure('@ continue_copy'/2).
	and(t(0),r(0),3).
	beq(t(0),tag(tstr),'@ copy_str').
	beq(t(0),tag(tlst),'@ copy_lst').
	beq(t(0),tag(tvar),'@ copy_var').
	move(r(1),r(0)).
	j(tcp).
label('@ copy_var').
	lw(t(2),&(system_heap_next)).
label(1).
	lw(t(0),t(2)-0).
	beq(t(0),r(0),2/f).
	noreorder.
	beq(t(0),0,3/f).
	addu(t(2),word(2)).
	reorder.
	j(1/b).
label(2).
	lw(r(1),t(2)+word(1)).
	j(tcp).
label(3).
	addu(r(1),h,tvar).
	sw(r(1),h+word(0)).
	addu(h,word(1)).
	sw(r(0),t(2)-word(2)).
	sw(r(1),t(2)-word(1)).
	sw(t(0),t(2)-0).
	j(tcp).
label('@ copy_lst').
	addu(r(1),h,tlst).
	addu(h,word(2)).
	noreorder.
	bltu(b,e,1/f).
	move(t(0),e).
	reorder.
	move(e,b).
label(1).
	sw(t(0),e+word(2)).
	sw(cp,e+word(3)).
	addu(e,word(4)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
	lw(r(0),r(0)-tlst).
label(2).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),3/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),2/b).
	move(r(0),t(0)).
	reorder.
label(3).
	jal('@ arg_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)-tlst).
	lw(t(2),&(p(0))).
	lw(r(0),t(2)+(word(1)-tlst)).
label(4).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),5/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),4/b).
	move(r(0),t(0)).
	reorder.
label(5).
	jal('@ arg_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)+(word(1)-tlst)).
	lw(r(0),&(p(0))).
	move(r(1),t(2)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(tcp).
label('@ copy_str').
	addu(r(1),h,tstr).
	lw(t(0),r(0)-tstr).
	sw(t(0),h+word(0)).
	addu(h,word(1)).
	and(t(0),4080).
	srl(t(0),2).
	addu(h,t(0)).
	noreorder.
	bltu(b,e,1/f).
	move(t(1),e).
	reorder.
	move(e,b).
label(1).
	sw(t(1),e+word(4)).
	sw(cp,e+word(5)).
	addu(e,word(6)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
	sw(t(0),&(p(2))).
	li(t(0),word(1)).
label(2).
	sw(t(0),&(p(3))).
	lw(t(2),&(p(0))).
	addu(t(2),t(0)).
	lw(r(0),t(2)-tstr).
label(3).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),4/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),3/b).
	move(r(0),t(0)).
	reorder.
label(4).
	jal('@ arg_copy').
	lw(t(0),&(p(3))).
	lw(t(2),&(p(1))).
	lw(t(1),&(p(2))).
	addu(t(2),t(0)).
	sw(r(1),t(2)-tstr).
	addu(t(0),word(1)).
	bleu(t(0),t(1),2/b).
	lw(r(0),&(p(0))).
	subu(r(1),t(2),t(1)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(tcp).

label('@ arg_copy').
	and(t(0),r(0),3).
	beq(t(0),tag(tstr),'@ arg_copy_str').
	beq(t(0),tag(tlst),'@ arg_copy_lst').
	beq(t(0),tag(tvar),'@ arg_copy_var').
	move(r(1),r(0)).
	j(cp).
label('@ arg_copy_var').
	lw(t(2),&(system_heap_next)).
label(1).
	lw(t(0),t(2)-0).
	beq(t(0),r(0),2/f).
	noreorder.
	beq(t(0),0,3/f).
	addu(t(2),word(2)).
	reorder.
	j(1/b).
label(2).
	lw(r(1),t(2)+word(1)).
	j(cp).
label(3).
	addu(r(1),h,tvar).
	sw(r(1),h+word(0)).
	addu(h,word(1)).
	sw(r(0),t(2)-word(2)).
	sw(r(1),t(2)-word(1)).
	sw(t(0),t(2)-0).
	j(cp).
label('@ arg_copy_lst').
	addu(r(1),h,tlst).
	addu(h,word(2)).
	noreorder.
	bltu(b,e,1/f).
	move(t(0),e).
	reorder.
	move(e,b).
label(1).
	sw(t(0),e+word(2)).
	sw(cp,e+word(3)).
	addu(e,word(4)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
	lw(r(0),r(0)-tlst).
label(2).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),3/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),2/b).
	move(r(0),t(0)).
	reorder.
label(3).
	jal('@ arg_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)-tlst).
	lw(t(2),&(p(0))).
	lw(r(0),t(2)+(word(1)-tlst)).
label(4).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),5/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),4/b).
	move(r(0),t(0)).
	reorder.
label(5).
	jal('@ arg_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)+(word(1)-tlst)).
	lw(r(0),&(p(0))).
	move(r(1),t(2)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(cp).
label('@ arg_copy_str').
	addu(r(1),h,tstr).
	lw(t(0),r(0)-tstr).
	sw(t(0),h+word(0)).
	addu(h,word(1)).
	and(t(0),4080).
	srl(t(0),2).
	addu(h,t(0)).
	noreorder.
	bltu(b,e,1/f).
	move(t(1),e).
	reorder.
	move(e,b).
label(1).
	sw(t(1),e+word(4)).
	sw(cp,e+word(5)).
	addu(e,word(6)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
	sw(t(0),&(p(2))).
	li(t(0),word(1)).
label(2).
	sw(t(0),&(p(3))).
	lw(t(2),&(p(0))).
	addu(t(2),t(0)).
	lw(r(0),t(2)-tstr).
label(3).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),4/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),3/b).
	move(r(0),t(0)).
	reorder.
label(4).
	jal('@ arg_copy').
	lw(t(0),&(p(3))).
	lw(t(2),&(p(1))).
	lw(t(1),&(p(2))).
	addu(t(2),t(0)).
	sw(r(1),t(2)-tstr).
	addu(t(0),word(1)).
	bleu(t(0),t(1),2/b).
	lw(r(0),&(p(0))).
	subu(r(1),t(2),t(1)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(cp).
#endif /* #if MIPS */


/* 
 * WARNING: The overflow handler must not be invoked during execution of
 * '@ make_firm_copy'/2 and '@ continue_firm_copy'/2.  These routines may
 * save in environments pointers to the firm heap, and such pointers would
 * be invisible to the firm heap garbage collector, which does not inspect
 * the stack; thus garbage collection in the firm heap must not occur during
 * execution of these routines.  '@ make_copy'/2 and '@ continue_copy'/2 are
 * the only other routines in the library to which this restriction applies,
 * as all other operations involving pointers to the firm heap are done using
 * macros.  Also, '@ make_firm_copy'/2 may deposit in the system heap pairs
 * of variable addresses (an address in the heap matched to the address in
 * the firm heap to which it has been copied) for the use of a subsequent
 * '@ continue_firm_copy'/2 call.  These pointers too would be invisible to
 * garbage collection in the firm heap, nor would they be visible to garbage
 * collection in the heap; thus garbage collection in the heap must not occur
 * either during or *between* execution of these routines.
 */

#if PARISC || VLSI_BAM
:- bam_input.

% '@ make_firm_copy'(+Term, -Copy), '@ continue_firm_copy'(+Term, -Copy)
% :- mode('@ make_firm_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),y).
% :- mode('@ continue_firm_copy'(A,B),(deref(A),uninit_reg(B)),true,rderef(B),
% 	  y).
% '@ make_firm_copy'/2, '@ continue_firm_copy'/2 is mapped by hand from
% '# make_firm_copy'/2, '# continue_firm_copy'/2:
simple_procedure('@ make_firm_copy'/2).
	pragma(tag(r(system_heap_next),0)).
	move(0,[r(system_heap_next)]). % Untagged
simple_procedure('@ continue_firm_copy'/2).
# if BAM_MODS
	switch(r(0),[tstr-'@ firm_copy_str',
		     tlst-'@ firm_copy_lst',
		     tvar-'@ firm_copy_var'], '@ firm_copy_other').
# else
	test(eq,tstr,r(0),'@ firm_copy_str').
	switch(tlst,r(0),'@ firm_copy_var','@ firm_copy_lst',
			 '@ firm_copy_other').
# endif
label('@ firm_copy_other').
	move(r(0),r(1)).
	simple_return.
label('@ firm_copy_var').
	move(r(system_heap_next),r(u0)).
label(l('@ firm_copy_var',1)).
	pragma(tag(r(u0),0)).
	move([r(u0)],r(u1)).
	jump(nt,eq,r(u1),r(0),l('@ firm_copy_var',2)).
	jump(nt,eq,r(u1),0,l('@ firm_copy_var',3)).
	adda(r(u0),2,r(u0)).
	jump(l('@ firm_copy_var',1)).
label(l('@ firm_copy_var',2)).
	pragma(tag(r(u0),0)).
	move([r(u0)+1],r(1)).
	simple_return.
label(l('@ firm_copy_var',3)).
	move(r(firm_heap_next),r(u1)).
	move(tvar^r(u1),r(1)).
	pragma(tag(r(u1),0)).
	move(r(1),[r(u1)]).
	adda(r(u1),1,r(firm_heap_next)).
	pragma(tag(r(u0),0)).
	move(r(0),[r(u0)]).
	pragma(tag(r(u0),0)).
	move(r(1),[r(u0)+1]).
	pragma(tag(r(u0),0)).
	move(0,[r(u0)+2]). % Untagged zero
	simple_return.
label('@ firm_copy_lst').
	move(r(firm_heap_next),r(u0)).
	move(tlst^r(u0),r(1)).
	adda(r(u0),2,r(firm_heap_next)).
	allocate(2).
	move(r(0),p(0)).
	move(r(1),p(1)).
	pragma(tag(r(0),tlst)).
	deref([r(0)],r(0)).
	call('@ arg_firm_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)]).
	pragma(tag(p(0),tlst)).
	deref([p(0)+1],r(0)).
	call('@ arg_firm_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)+1]).
	move(p(0),r(0)).
	move(p(1),r(1)).
	deallocate(2).
	simple_return.
label('@ firm_copy_str').
	move(r(firm_heap_next),r(u1)).
	move(tstr^r(u1),r(1)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(u0)).
	pragma(tag(r(u1),0)).
	move(r(u0),[r(u1)]).
	adda(r(u1),1,r(u1)).
	ord(arity,r(u0),r(u0)).
	adda(r(u1),r(u0),r(u1)).
	move(r(u1),r(firm_heap_next)).
	allocate(3).
	move(r(0),p(0)).
	move(r(1),p(1)).
label(l('@ firm_copy_str',1)).
	move(r(u0),p(2)).
	adda(p(0),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)],r(0)).
	call('@ arg_firm_copy').
	move(p(2),r(u0)).
	adda(p(1),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	move(r(1),[r(u1)]).
	sub(nt,r(u0),1,r(u0)).
	jump(nt,ne,r(u0),0,l('@ firm_copy_str',1)).
	move(p(0),r(0)).
	move(p(1),r(1)).
	deallocate(3).
	simple_return.

label('@ arg_firm_copy').
# if BAM_MODS
	switch(r(0),[tstr-'@ arg_firm_copy_str',
		     tlst-'@ arg_firm_copy_lst',
		     tvar-'@ arg_firm_copy_var'], '@ arg_firm_copy_other').
# else
	test(eq,tstr,r(0),'@ arg_firm_copy_str').
	switch(tlst,r(0),'@ arg_firm_copy_var','@ arg_firm_copy_lst',
			 '@ arg_firm_copy_other').
# endif
label('@ arg_firm_copy_other').
	move(r(0),r(1)).
	return.
label('@ arg_firm_copy_var').
	move(r(system_heap_next),r(u0)).
label(l('@ arg_firm_copy_var',1)).
	pragma(tag(r(u0),0)).
	move([r(u0)],r(u1)).
	jump(nt,eq,r(u1),r(0),l('@ arg_firm_copy_var',2)).
	jump(nt,eq,r(u1),0,l('@ arg_firm_copy_var',3)).
	adda(r(u0),2,r(u0)).
	jump(l('@ arg_firm_copy_var',1)).
label(l('@ arg_firm_copy_var',2)).
	pragma(tag(r(u0),0)).
	move([r(u0)+1],r(1)).
	return.
label(l('@ arg_firm_copy_var',3)).
	move(r(firm_heap_next),r(u1)).
	move(tvar^r(u1),r(1)).
	pragma(tag(r(u1),0)).
	move(r(1),[r(u1)]).
	adda(r(u1),1,r(firm_heap_next)).
	pragma(tag(r(u0),0)).
	move(r(0),[r(u0)]).
	pragma(tag(r(u0),0)).
	move(r(1),[r(u0)+1]).
	pragma(tag(r(u0),0)).
	move(0,[r(u0)+2]). % Untagged zero
	return.
label('@ arg_firm_copy_lst').
	move(r(firm_heap_next),r(u0)).
	move(tlst^r(u0),r(1)).
	adda(r(u0),2,r(firm_heap_next)).
	allocate(2).
	move(r(0),p(0)).
	move(r(1),p(1)).
	pragma(tag(r(0),tlst)).
	deref([r(0)],r(0)).
	call('@ arg_firm_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)]).
	pragma(tag(p(0),tlst)).
	deref([p(0)+1],r(0)).
	call('@ arg_firm_copy').
	pragma(tag(p(1),tlst)).
	move(r(1),[p(1)+1]).
	move(p(0),r(0)).
	move(p(1),r(1)).
	deallocate(2).
	return.
label('@ arg_firm_copy_str').
	move(r(firm_heap_next),r(u1)).
	move(tstr^r(u1),r(1)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(u0)).
	pragma(tag(r(u1),0)).
	move(r(u0),[r(u1)]).
	adda(r(u1),1,r(u1)).
	ord(arity,r(u0),r(u0)).
	adda(r(u1),r(u0),r(u1)).
	move(r(u1),r(firm_heap_next)).
	allocate(3).
	move(r(0),p(0)).
	move(r(1),p(1)).
label(l('@ arg_firm_copy_str',1)).
	move(r(u0),p(2)).
	adda(p(0),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)],r(0)).
	call('@ arg_firm_copy').
	move(p(2),r(u0)).
	adda(p(1),r(u0),r(u1)).
	pragma(tag(r(u1),tstr)).
	move(r(1),[r(u1)]).
	sub(nt,r(u0),1,r(u0)).
	jump(nt,ne,r(u0),0,l('@ arg_firm_copy_str',1)).
	move(p(0),r(0)).
	move(p(1),r(1)).
	deallocate(3).
	return.
#endif /* #if PARISC || VLSI_BAM */

#if SPARC
:- intermediate_input.

simple_procedure('@ make_firm_copy'/2).
	ld([&(system_heap_next)], t(0)).
	st(zero, [t(0)-0]).
simple_procedure('@ continue_firm_copy'/2).
	and(r(0), 3, t(1)).
	cmp(t(1), tstr).
	beq('@ firm_copy_str').
	cmp(t(1), tlst).
	beq('@ firm_copy_lst').
	cmp(t(1), tvar).
	beq('@ firm_copy_var').
	nop.
	jmp(tcp+8).
	mov(r(0), r(1)).

label('@ firm_copy_var').
	ld([&(system_heap_next)], t(0)).
label(1).
	ld([t(0)-0], t(1)).
	cmp(r(0), t(1)).
	beq(2/f).
	cmp(t(1), zero).
	beq(3/f).
	nop.
	ba(1/b).
	add(t(0), word(2), t(0)).

label(2).
	jmp(tcp+8).
	ld([t(0)+word(1)], r(1)).

label(3).
	ld([&(firm_heap_next)], t(2)).
	add(t(2), tvar, r(1)).
	st(r(1), [t(2)+word(0)]).
	add(t(2), word(1), t(2)).
	st(t(2), [&(firm_heap_next)]).
	st(r(0), [t(0)+word(0)]).
	st(r(1), [t(0)+word(1)]).
	jmp(tcp+8).
	st(t(1), [t(0)+word(2)]).

label('@ firm_copy_lst').
	ld([&(firm_heap_next)], t(1)).
	add(t(1), tlst, r(1)).
	add(t(1), word(2), t(1)).
	st(t(1), [&(firm_heap_next)]).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(1)).
	mov(b, e).
label(1).
	add(e, word(4), e).
	st(t(1), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).
	st(r(1), [&(p(1))]).
	ld([r(0)-tlst], r(0)).
	mov(r(0), t(1)).
label(2).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(3/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(3/f).
	nop.
	ba(2/b).
	mov(t(1), r(0)).

label(3).
	call('@ arg_firm_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)-tlst]).
	ld([&(p(0))], t(0)).
	ld([t(0)+(word(1)-tlst)], r(0)).
	mov(r(0), t(1)).
label(5).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(6/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(6/f).
	nop.
	ba(5/b).
	mov(t(1), r(0)).

label(6).
	call('@ arg_firm_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)+(word(1)-tlst)]).
	ld([&(p(0))], r(0)).
	mov(t(0), r(1)).
	ld([e-word(1)], cp).
	jmp(tcp+8).
	ld([e-word(2)], e).

label('@ firm_copy_str').
	ld([&(firm_heap_next)], t(0)).
	add(t(0), tstr, r(1)).
	ld([r(0)-tstr], t(1)).
	st(t(1), [t(0)-0]).
	add(t(0), word(1), t(0)).
	and(t(1), 4080, t(1)).
	srl(t(1), 2, t(1)).
	add(t(0), t(1), t(0)).
	st(t(0), [&(firm_heap_next)]).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(5), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).
	st(r(1), [&(p(1))]).
label(2).
	st(t(1), [&(p(2))]).
	ld([&(p(0))], t(0)).
	add(t(0), t(1), t(0)).
	ld([t(0)-tstr], r(0)).
	mov(r(0), t(1)).
label(3).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(4/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(4/f).
	nop.
	ba(3/b).
	mov(t(1), r(0)).

label(4).
	call('@ arg_firm_copy').
	nop.
	ld([&(p(2))], t(1)).
	ld([&(p(1))], t(0)).
	add(t(0), t(1), t(0)).
	st(r(1), [t(0)-tstr]).
	subcc(t(1), word(1), t(1)).
	bne(2/b).
	nop.
	ld([&(p(0))], r(0)).
	sub(t(0), word(1), t(0)).
	mov(t(0), r(1)).
	ld([e-word(1)], cp).
	jmp(tcp+8).
	ld([e-word(2)], e).

label('@ arg_firm_copy').
	and(r(0), 3, t(1)).
	cmp(t(1), tstr).
	beq('@ arg_firm_copy_str').
	cmp(t(1), tlst).
	beq('@ arg_firm_copy_lst').
	cmp(t(1), tvar).
	beq('@ arg_firm_copy_var').
	nop.
	jmp(cp+8).
	mov(r(0), r(1)).

label('@ arg_firm_copy_var').
	ld([&(system_heap_next)], t(0)).
label(1).
	ld([t(0)-0], t(1)).
	cmp(r(0), t(1)).
	beq(2/f).
	cmp(t(1), zero).
	beq(3/f).
	nop.
	ba(1/b).
	add(t(0), word(2), t(0)).

label(2).
	jmp(cp+8).
	ld([t(0)+word(1)], r(1)).

label(3).
	ld([&(firm_heap_next)], t(2)).
	add(t(2), tvar, r(1)).
	st(r(1), [t(2)+word(0)]).
	add(t(2), word(1), t(2)).
	st(t(2), [&(firm_heap_next)]).
	st(r(0), [t(0)+word(0)]).
	st(r(1), [t(0)+word(1)]).
	jmp(cp+8).
	st(t(1), [t(0)+word(2)]).

label('@ arg_firm_copy_lst').
	ld([&(firm_heap_next)], t(1)).
	add(t(1), tlst, r(1)).
	add(t(1), word(2), t(1)).
	st(t(1), [&(firm_heap_next)]).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(1)).
	mov(b, e).
label(1).
	add(e, word(4), e).
	st(t(1), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).
	st(r(1), [&(p(1))]).
	ld([r(0)-tlst], r(0)).
	mov(r(0), t(1)).
label(2).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(3/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(3/f).
	nop.
	ba(2/b).
	mov(t(1), r(0)).

label(3).
	call('@ arg_firm_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)-tlst]).
	ld([&(p(0))], t(0)).
	ld([t(0)+(word(1)-tlst)], r(0)).
	mov(r(0), t(1)).
label(5).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(6/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(6/f).
	nop.
	ba(5/b).
	mov(t(1), r(0)).

label(6).
	call('@ arg_firm_copy').
	nop.
	ld([&(p(1))], t(0)).
	st(r(1), [t(0)+(word(1)-tlst)]).
	ld([&(p(0))], r(0)).
	mov(t(0), r(1)).
	ld([e-word(1)], cp).
	jmp(cp+8).
	ld([e-word(2)], e).

label('@ arg_firm_copy_str').
	ld([&(firm_heap_next)], t(0)).
	add(t(0), tstr, r(1)).
	ld([r(0)-tstr], t(1)).
	st(t(1), [t(0)-0]).
	add(t(0), word(1), t(0)).
	and(t(1), 4080, t(1)).
	srl(t(1), 2, t(1)).
	add(t(0), t(1), t(0)).
	st(t(0), [&(firm_heap_next)]).
	cmp(b, e).
	bleu(1/f).
	mov(e, t(2)).
	mov(b, e).
label(1).
	add(e, word(5), e).
	st(t(2), [e-word(2)]).
	st(cp, [e-word(1)]).
	st(r(0), [&(p(0))]).
	st(r(1), [&(p(1))]).
label(2).
	st(t(1), [&(p(2))]).
	ld([&(p(0))], t(0)).
	add(t(0), t(1), t(0)).
	ld([t(0)-tstr], r(0)).
	mov(r(0), t(1)).
label(3).
	andcc(t(1), 3, t(1)).
# if TVAR != 0
	cmp(t(1), tvar).
# endif
	bne(4/f).
	nop.
	ld([r(0)-tvar], t(1)).
	cmp(r(0), t(1)).
	beq(4/f).
	nop.
	ba(3/b).
	mov(t(1), r(0)).

label(4).
	call('@ arg_firm_copy').
	nop.
	ld([&(p(2))], t(1)).
	ld([&(p(1))], t(0)).
	add(t(0), t(1), t(0)).
	st(r(1), [t(0)-tstr]).
	subcc(t(1), word(1), t(1)).
	bne(2/b).
	nop.
	ld([&(p(0))], r(0)).
	sub(t(0), word(1), t(0)).
	mov(t(0), r(1)).
	ld([e-word(1)], cp).
	jmp(cp+8).
	ld([e-word(2)], e).

% '@ make_name_firm_copy'(+Name, -FirmName)
% :- mode('@ make_name_firm_copy'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ make_name_firm_copy'/2).
	cmp(r(0), tatm^[]).
	beq(3/f).
	nop.
	ld([&(firm_heap_next)], t(1)).
	add(t(1), tlst, r(1)).
	mov(r(0), t(0)).
label(1).
	ld([t(0)-tlst], t(2)).
	ld([t(0)+(word(1)-tlst)], t(0)).
	add(t(1), word(2), t(1)).
	st(t(2), [t(1)-word(2)]).
	cmp(t(0), tatm^[]).
	beq(2/f).
	nop.
	add(t(1), tlst, t(2)).
	ba(1/b).
	st(t(2), [t(1)-word(1)]).

label(2).
	st(t(0), [t(1)-word(1)]).
	jmp(tcp+8).
	st(t(1), [&(firm_heap_next)]).

label(3).
	jmp(tcp+8).
	mov(r(0), r(1)).
#endif /* #if SPARC */

#if MC68020
:- intermediate_input.

simple_procedure('@ make_firm_copy'/2).
	movl([&(system_heap_next)],at(0)).
	movl(0,[at(0)-0]).
simple_procedure('@ continue_firm_copy'/2).
	movl(r(0),dt(0)).
	andl(3,dt(0)).
	cmpb(tstr,dt(0)).
	jeq('@ firm_copy_str').
	cmpb(tlst,dt(0)).
	jeq('@ firm_copy_lst').
	cmpb(tvar,dt(0)).
	jeq('@ firm_copy_var').
	movl(r(0),r(1)).
	jmp([tcp]).
label('@ firm_copy_var').
	movl([&(system_heap_next)],at(0)).
label(1).
	movl([at(0)-0],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(2/f).
	cmpl(0,dt(0)).
	jeq(3/f).
	addl(word(2),at(0)).
	jmp(1/b).
label(2).
	movl([at(0)+word(1)],r(1)).
	jmp([tcp]).
label(3).
	movl([&(firm_heap_next)],dt(1)).
	movl(dt(1),r(1)).
	addl(tvar,r(1)).
	movl(r(1),[dt(1)+word(0)]).
	addl(word(1),dt(1)).
	movl(dt(1),[&(firm_heap_next)]).
	movl(r(0),[at(0)+word(0)]).
	movl(r(1),[at(0)+word(1)]).
	movl(dt(0),[at(0)+word(2)]).
	jmp([tcp]).
label('@ firm_copy_lst').
	movl([&(firm_heap_next)],dt(0)).
	movl(dt(0),r(1)).
	addl(tlst,r(1)).
	addl(word(2),dt(0)).
	movl(dt(0),[&(firm_heap_next)]).
	movl(e,dt(0)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(2),e).
	movl(dt(0),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
	movl([r(0)-tlst],r(0)).
	movl(r(0),dt(0)).
label(2).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(3/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(3/f).
	movl(dt(0),r(0)).
	jmp(2/b).
label(3).
	lea(4/f,cp).
	jmp('@ arg_firm_copy').
label(4).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)-tlst]).
	movl([&(p(0))],at(0)).
	movl([at(0)+(word(1)-tlst)],r(0)).
	movl(r(0),dt(0)).
label(5).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(6/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(6/f).
	movl(dt(0),r(0)).
	jmp(5/b).
label(6).
	lea(7/f,cp).
	jmp('@ arg_firm_copy').
label(7).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)+(word(1)-tlst)]).
	movl([&(p(0))],r(0)).
	movl(at(0),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([tcp]).
label('@ firm_copy_str').
	movl([&(firm_heap_next)],at(0)).
	movl(at(0),r(1)).
	addl(tstr,r(1)).
	movl([r(0)-tstr],dt(0)).
	movl(dt(0),[at(0)-0]).
	addl(word(1),at(0)).
	andl(4080,dt(0)).
	lsrl(2,dt(0)).
	addl(dt(0),at(0)).
	movl(at(0),[&(firm_heap_next)]).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(3),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
label(2).
	movl(dt(0),[&(p(2))]).
	movl([&(p(0))],at(0)).
	addl(dt(0),at(0)).
	movl([at(0)-tstr],r(0)).
	movl(r(0),dt(0)).
label(3).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(4/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(4/f).
	movl(dt(0),r(0)).
	jmp(3/b).
label(4).
	lea(5/f,cp).
	jmp('@ arg_firm_copy').
label(5).
	movl([&(p(2))],dt(0)).
	movl([&(p(1))],at(0)).
	addl(dt(0),at(0)).
	movl(r(1),[at(0)-tstr]).
	subl(word(1),dt(0)).
	cmpl(0,dt(0)).
	jne(2/b).
	movl([&(p(0))],r(0)).
	subl(word(1),at(0)).
	movl(at(0),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([tcp]).

label('@ arg_firm_copy').
	movl(r(0),dt(0)).
	andl(3,dt(0)).
	cmpb(tstr,dt(0)).
	jeq('@ arg_firm_copy_str').
	cmpb(tlst,dt(0)).
	jeq('@ arg_firm_copy_lst').
	cmpb(tvar,dt(0)).
	jeq('@ arg_firm_copy_var').
	movl(r(0),r(1)).
	jmp([cp]).
label('@ arg_firm_copy_var').
	movl([&(system_heap_next)],at(0)).
label(1).
	movl([at(0)-0],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(2/f).
	cmpl(0,dt(0)).
	jeq(3/f).
	addl(word(2),at(0)).
	jmp(1/b).
label(2).
	movl([at(0)+word(1)],r(1)).
	jmp([cp]).
label(3).
	movl([&(firm_heap_next)],dt(1)).
	movl(dt(1),r(1)).
	addl(tvar,r(1)).
	movl(r(1),[dt(1)+word(0)]).
	addl(word(1),dt(1)).
	movl(dt(1),[&(firm_heap_next)]).
	movl(r(0),[at(0)+word(0)]).
	movl(r(1),[at(0)+word(1)]).
	movl(dt(0),[at(0)+word(2)]).
	jmp([cp]).
label('@ arg_firm_copy_lst').
	movl([&(firm_heap_next)],dt(0)).
	movl(dt(0),r(1)).
	addl(tlst,r(1)).
	addl(word(2),dt(0)).
	movl(dt(0),[&(firm_heap_next)]).
	movl(e,dt(0)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(2),e).
	movl(dt(0),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
	movl([r(0)-tlst],r(0)).
	movl(r(0),dt(0)).
label(2).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(3/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(3/f).
	movl(dt(0),r(0)).
	jmp(2/b).
label(3).
	lea(4/f,cp).
	jmp('@ arg_firm_copy').
label(4).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)-tlst]).
	movl([&(p(0))],at(0)).
	movl([at(0)+(word(1)-tlst)],r(0)).
	movl(r(0),dt(0)).
label(5).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(6/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(6/f).
	movl(dt(0),r(0)).
	jmp(5/b).
label(6).
	lea(7/f,cp).
	jmp('@ arg_firm_copy').
label(7).
	movl([&(p(1))],at(0)).
	movl(r(1),[at(0)+(word(1)-tlst)]).
	movl([&(p(0))],r(0)).
	movl(at(0),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([cp]).
label('@ arg_firm_copy_str').
	movl([&(firm_heap_next)],at(0)).
	movl(at(0),r(1)).
	addl(tstr,r(1)).
	movl([r(0)-tstr],dt(0)).
	movl(dt(0),[at(0)-0]).
	addl(word(1),at(0)).
	andl(4080,dt(0)).
	lsrl(2,dt(0)).
	addl(dt(0),at(0)).
	movl(at(0),[&(firm_heap_next)]).
	movl(e,dt(1)).
	cmpl(e,b).
	jls(1/f).
	movl(b,e).
label(1).
	addl(word(3),e).
	movl(dt(1),[post_increment(e)]).
	movl(cp,[post_increment(e)]).
	movl(r(0),[&(p(0))]).
	movl(r(1),[&(p(1))]).
label(2).
	movl(dt(0),[&(p(2))]).
	movl([&(p(0))],at(0)).
	addl(dt(0),at(0)).
	movl([at(0)-tstr],r(0)).
	movl(r(0),dt(0)).
label(3).
	andl(3,dt(0)).
	cmpb(tvar,dt(0)).
	jne(4/f).
	movl([r(0)-tvar],dt(0)).
	cmpl(r(0),dt(0)).
	jeq(4/f).
	movl(dt(0),r(0)).
	jmp(3/b).
label(4).
	lea(5/f,cp).
	jmp('@ arg_firm_copy').
label(5).
	movl([&(p(2))],dt(0)).
	movl([&(p(1))],at(0)).
	addl(dt(0),at(0)).
	movl(r(1),[at(0)-tstr]).
	subl(word(1),dt(0)).
	cmpl(0,dt(0)).
	jne(2/b).
	movl([&(p(0))],r(0)).
	subl(word(1),at(0)).
	movl(at(0),r(1)).
	movl([e-word(1)],cp).
	movl([e-word(2)],e).
	jmp([cp]).

% '@ make_name_firm_copy'(+Name, -FirmName)
% :- mode('@ make_name_firm_copy'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ make_name_firm_copy'/2).
	cmpl(tatm^[],r(0)).
	jeq(3/f).
	movl([&(firm_heap_next)],dt(0)).
	movl(dt(0),r(1)).
	addl(tlst,r(1)).
	movl(r(0),at(0)).
label(1).
	movl([at(0)-tlst],dt(1)).
	movl([at(0)+(word(1)-tlst)],at(0)).
	addl(word(2),dt(0)).
	movl(dt(1),[dt(0)-word(2)]).
	cmpl(tatm^[],at(0)).
	jeq(2/f).
	movl(dt(0),dt(1)).
	addl(tlst,dt(1)).
	movl(dt(1),[dt(0)-word(1)]).
	jmp(1/b).
label(2).
	movl(at(0),[dt(0)-word(1)]).
	movl(dt(0),[&(firm_heap_next)]).
	jmp([tcp]).
label(3).
	movl(r(0),r(1)).
	jmp([tcp]).
#endif /* #if MC68020 */

#if MIPS 
:- intermediate_input.

simple_procedure('@ make_firm_copy'/2).
	lw(t(2),&(system_heap_next)).
	li(t(0),0).
	sw(t(0),t(2)-0).
simple_procedure('@ continue_firm_copy'/2).
	and(t(0),r(0),3).
	beq(t(0),tag(tstr),'@ firm_copy_str').
	beq(t(0),tag(tlst),'@ firm_copy_lst').
	beq(t(0),tag(tvar),'@ firm_copy_var').
	move(r(1),r(0)).
	j(tcp).
label('@ firm_copy_var').
	lw(t(2),&(system_heap_next)).
label(1).
	lw(t(0),t(2)-0).
	beq(t(0),r(0),2/f).
	noreorder.
	beq(t(0),0,3/f).
	addu(t(2),word(2)).
	reorder.
	j(1/b).
label(2).
	lw(r(1),t(2)+word(1)).
	j(tcp).
label(3).
	lw(t(1),&(firm_heap_next)).
	addu(r(1),t(1),tvar).
	sw(r(1),t(1)+word(0)).
	addu(t(1),word(1)).
	sw(t(1),&(firm_heap_next)).
	sw(r(0),t(2)-word(2)).
	sw(r(1),t(2)-word(1)).
	sw(t(0),t(2)-0).
	j(tcp).
label('@ firm_copy_lst').
	lw(t(0),&(firm_heap_next)).
	addu(r(1),t(0),tlst).
	addu(t(0),word(2)).
	sw(t(0),&(firm_heap_next)).
	noreorder.
	bltu(b,e,1/f).
	move(t(0),e).
	reorder.
	move(e,b).
label(1).
	sw(t(0),e+word(2)).
	sw(cp,e+word(3)).
	addu(e,word(4)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
	lw(r(0),r(0)-tlst).
label(2).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),3/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),2/b).
	move(r(0),t(0)).
	reorder.
label(3).
	jal('@ arg_firm_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)-tlst).
	lw(t(2),&(p(0))).
	lw(r(0),t(2)+(word(1)-tlst)).
label(4).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),5/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),4/b).
	move(r(0),t(0)).
	reorder.
label(5).
	jal('@ arg_firm_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)+(word(1)-tlst)).
	lw(r(0),&(p(0))).
	move(r(1),t(2)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(tcp).
label('@ firm_copy_str').
	lw(t(2),&(firm_heap_next)).
	addu(r(1),t(2),tstr).
	lw(t(0),r(0)-tstr).
	sw(t(0),t(2)-0).
	addu(t(2),word(1)).
	and(t(0),4080).
	srl(t(0),2).
	addu(t(2),t(0)).
	sw(t(2),&(firm_heap_next)).
	noreorder.
	bltu(b,e,1/f).
	move(t(1),e).
	reorder.
	move(e,b).
label(1).
	sw(t(1),e+word(3)).
	sw(cp,e+word(4)).
	addu(e,word(5)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
label(2).
	sw(t(0),&(p(2))).
	lw(t(2),&(p(0))).
	addu(t(2),t(0)).
	lw(r(0),t(2)-tstr).
label(3).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),4/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),3/b).
	move(r(0),t(0)).
	reorder.
label(4).
	jal('@ arg_firm_copy').
	lw(t(0),&(p(2))).
	lw(t(2),&(p(1))).
	addu(t(2),t(0)).
	sw(r(1),t(2)-tstr).
	subu(t(0),word(1)).
	bne(t(0),0,2/b).
	lw(r(0),&(p(0))).
	subu(r(1),t(2),word(1)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(tcp).

label('@ arg_firm_copy').
	and(t(0),r(0),3).
	beq(t(0),tag(tstr),'@ arg_firm_copy_str').
	beq(t(0),tag(tlst),'@ arg_firm_copy_lst').
	beq(t(0),tag(tvar),'@ arg_firm_copy_var').
	move(r(1),r(0)).
	j(cp).
label('@ arg_firm_copy_var').
	lw(t(2),&(system_heap_next)).
label(1).
	lw(t(0),t(2)-0).
	beq(t(0),r(0),2/f).
	noreorder.
	beq(t(0),0,3/f).
	addu(t(2),word(2)).
	reorder.
	j(1/b).
label(2).
	lw(r(1),t(2)+word(1)).
	j(cp).
label(3).
	lw(t(1),&(firm_heap_next)).
	addu(r(1),t(1),tvar).
	sw(r(1),t(1)+word(0)).
	addu(t(1),word(1)).
	sw(t(1),&(firm_heap_next)).
	sw(r(0),t(2)-word(2)).
	sw(r(1),t(2)-word(1)).
	sw(t(0),t(2)-0).
	j(cp).
label('@ arg_firm_copy_lst').
	lw(t(0),&(firm_heap_next)).
	addu(r(1),t(0),tlst).
	addu(t(0),word(2)).
	sw(t(0),&(firm_heap_next)).
	noreorder.
	bltu(b,e,1/f).
	move(t(0),e).
	reorder.
	move(e,b).
label(1).
	sw(t(0),e+word(2)).
	sw(cp,e+word(3)).
	addu(e,word(4)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
	lw(r(0),r(0)-tlst).
label(2).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),3/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),2/b).
	move(r(0),t(0)).
	reorder.
label(3).
	jal('@ arg_firm_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)-tlst).
	lw(t(2),&(p(0))).
	lw(r(0),t(2)+(word(1)-tlst)).
label(4).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),5/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),4/b).
	move(r(0),t(0)).
	reorder.
label(5).
	jal('@ arg_firm_copy').
	lw(t(2),&(p(1))).
	sw(r(1),t(2)+(word(1)-tlst)).
	lw(r(0),&(p(0))).
	move(r(1),t(2)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(cp).
label('@ arg_firm_copy_str').
	lw(t(2),&(firm_heap_next)).
	addu(r(1),t(2),tstr).
	lw(t(0),r(0)-tstr).
	sw(t(0),t(2)-0).
	addu(t(2),word(1)).
	and(t(0),4080).
	srl(t(0),2).
	addu(t(2),t(0)).
	sw(t(2),&(firm_heap_next)).
	noreorder.
	bltu(b,e,1/f).
	move(t(1),e).
	reorder.
	move(e,b).
label(1).
	sw(t(1),e+word(3)).
	sw(cp,e+word(4)).
	addu(e,word(5)).
	sw(r(0),&(p(0))).
	sw(r(1),&(p(1))).
label(2).
	sw(t(0),&(p(2))).
	lw(t(2),&(p(0))).
	addu(t(2),t(0)).
	lw(r(0),t(2)-tstr).
label(3).
	and(t(0),r(0),3).
	bne(t(0),tag(tvar),4/f).
	lw(t(0),r(0)-tvar).
	noreorder.
	bne(t(0),r(0),3/b).
	move(r(0),t(0)).
	reorder.
label(4).
	jal('@ arg_firm_copy').
	lw(t(0),&(p(2))).
	lw(t(2),&(p(1))).
	addu(t(2),t(0)).
	sw(r(1),t(2)-tstr).
	subu(t(0),word(1)).
	bne(t(0),0,2/b).
	lw(r(0),&(p(0))).
	subu(r(1),t(2),word(1)).
	lw(cp,e-word(1)).
	lw(e,e-word(2)).
	j(cp).

% '@ make_name_firm_copy'(+Name, -FirmName)
% :- mode('@ make_name_firm_copy'(A,B),uninit_reg(B),
%	  (list(A),ground(A),rderef(A)),(list(B),ground(B),rderef(B)),y).
simple_procedure('@ make_name_firm_copy'/2).
	noreorder.
	lw(t(0),&(firm_heap_next)).
	beq(r(0),tatm^[],3/f).
	addu(r(1),t(0),tlst).
	move(t(1),r(0)).
label(1).
	lw(t(2),t(1)-tlst).
	lw(t(1),t(1)+(word(1)-tlst)).
	addu(t(0),word(2)).
	sw(t(2),t(0)-word(2)).
	beq(t(1),tatm^[],2/f).
	addu(t(2),t(0),tlst).
	j(1/b).
	sw(t(2),t(0)-word(1)).
label(2).
	sw(t(1),t(0)-word(1)).
	j(tcp).
	sw(t(0),&(firm_heap_next)).
label(3).
	j(tcp).
	move(r(1),r(0)).
	reorder.
#endif
