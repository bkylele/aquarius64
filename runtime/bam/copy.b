% Adapted from aquarius-1.0/src/library/sources/Assembly/copy.cpp,
% the portable BAM branch (#if PARISC || VLSI_BAM) of '@ make_copy'/2,
% '@ continue_copy'/2, '@ make_firm_copy'/2 and '@ continue_firm_copy'/2.
% Copyright (C) 1992 Ralph Clarke Haygood.
% Preprocessing: BAM_MODS off (the switch/5 form of the shipped MIPS BAM).
% Allocation order, argument order and BAM-stack recursion match the MIPS
% branch, which the shipped library was built against. One correction,
% recorded in docs/source-disagreements.md: the portable structure copy ended
% with sub(ti,r(u1),p(2),r(1)), which as a tagged-integer subtraction does not
% yield the copied structure; MIPS computes the structure address p(1)
% (subu(r(1),t(2),t(1))), so this file moves p(1).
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
	test(eq,tstr,r(0),'@ copy_str').
	switch(tlst,r(0),'@ copy_var','@ copy_lst','@ copy_other').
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
	move(p(1),r(1)).
	deallocate(4).
	simple_return.

label('@ arg_copy').
	test(eq,tstr,r(0),'@ arg_copy_str').
	switch(tlst,r(0),'@ arg_copy_var','@ arg_copy_lst','@ arg_copy_other').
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
	move(p(1),r(1)).
	deallocate(4).
	return.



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
	test(eq,tstr,r(0),'@ firm_copy_str').
	switch(tlst,r(0),'@ firm_copy_var','@ firm_copy_lst',
			 '@ firm_copy_other').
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
	test(eq,tstr,r(0),'@ arg_firm_copy_str').
	switch(tlst,r(0),'@ arg_firm_copy_var','@ arg_firm_copy_lst',
			 '@ arg_firm_copy_other').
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
