:- bam_input.
procedure('# ensure_functor_block'/4).
	entry('# ensure_functor_block'/4,4).
	equal(r(0),tint^0,l('# ensure_functor_block'/4,2)).
	move(r(system_heap_next),r(0)).
	adda(r(0),3,r(system_heap_next)).
	pragma(tag(r(0),0)).
	move(r(3),[r(0)+0]).
	pragma(tag(r(0),0)).
	move(tint^0,[r(0)+1]).
	pragma(tag(r(0),0)).
	move(tint^0,[r(0)+2]).
	equal(r(2),tint^0,l('# ensure_functor_block'/4,1)).
	pragma(tag(r(1),0)).
	move(r(0),[r(1)+5]).
	return.
label(l('# ensure_functor_block'/4,1)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+2]).
	return.
label(l('# ensure_functor_block'/4,2)).
	pragma(tag(r(0),0)).
	move([r(0)+0],r(4)).
	jump(ti,ne,r(3),r(4),l('# ensure_functor_block'/4,3)).
	return.
label(l('# ensure_functor_block'/4,3)).
	jump(ti,gts,r(3),r(4),l('# ensure_functor_block'/4,5)).
	move(r(system_heap_next),r(4)).
	adda(r(4),3,r(system_heap_next)).
	pragma(tag(r(4),0)).
	move(r(3),[r(4)+0]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+1]).
	pragma(tag(r(4),0)).
	move(r(0),[r(4)+2]).
	equal(r(2),tint^0,l('# ensure_functor_block'/4,4)).
	pragma(tag(r(1),0)).
	move(r(4),[r(1)+5]).
	return.
label(l('# ensure_functor_block'/4,4)).
	pragma(tag(r(2),0)).
	move(r(4),[r(2)+2]).
	return.
label(l('# ensure_functor_block'/4,5)).
	move(r(0),r(2)).
	pragma(tag(r(0),0)).
	move([r(0)+2],r(0)).
	jump('# ensure_functor_block'/4).
procedure('# get_atom'/2).
	entry('# get_atom'/2,2).
	move(r(1),r(4)).
	simple_call('@ make_copy'/2).
	move(r(1),r(5)).
	move(r(1),r(0)).
	move(tint^1023,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	ord(integer,r(3),r(0)).
	adda(r(name_hash_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	move(r(3),r(1)).
	move(tint^0,r(2)).
	move(r(5),r(3)).
	jump('# get_atom'/5).
procedure('# get_atom'/5).
	entry('# get_atom'/5,5).
	equal(r(0),tint^0,l('# get_atom'/5,3)).
	move(r(atom_count),r(0)).
	val(tatm,r(0),0,r(5)).
	add(nt,r(0),1,r(atom_count)).
	pragma(tag(r(4),tvar)).
	move(r(5),[r(4)]).
	move(r(system_heap_next),r(4)).
	adda(r(4),6,r(system_heap_next)).
	pragma(tag(r(4),0)).
	move(r(5),[r(4)+0]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+2]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+3]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+4]).
	pragma(tag(r(4),0)).
	move(tint^0,[r(4)+5]).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move(r(4),[r(0)]).
	equal(r(2),tint^0,l('# get_atom'/5,1)).
	ord(integer,r(1),r(0)).
	adda(r(name_hash_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move(r(4),[r(0)]).
	jump(l('# get_atom'/5,2)).
label(l('# get_atom'/5,1)).
	pragma(tag(r(2),0)).
	move(r(4),[r(2)+4]).
label(l('# get_atom'/5,2)).
	move(r(3),r(0)).
	simple_call('@ make_name_firm_copy'/2).
	pragma(tag(r(4),0)).
	move(r(1),[r(4)+1]).
	return.
label(l('# get_atom'/5,3)).
	move(r(0),r(2)).
	pragma(tag(r(0),0)).
	move([r(0)+1],r(1)).
	allocate(4).
	move(r(2),p(0)).
	move(r(3),p(1)).
	move(r(4),p(2)).
	move(tvar^r(h),r(0)).
	adda(r(h),1,r(h)).
	move(r(0),p(3)).
	move(r(3),r(2)).
	call('# compare_names'/3).
	pragma(tag(p(3),tvar)).
	equal([p(3)],tatm^(=),l('# get_atom'/5,4)).
	pragma(tag(p(0),0)).
	move([p(0)+0],r(0)).
	pragma(tag(p(2),tvar)).
	move(r(0),[p(2)]).
	deallocate(4).
	return.
label(l('# get_atom'/5,4)).
	move(p(2),r(4)).
	move(p(1),r(3)).
	move(p(0),r(2)).
	pragma(tag(r(2),0)).
	move([r(2)+4],r(0)).
	deallocate(4).
	jump('# get_atom'/5).
simple_procedure('# hash_name'/4).
	equal(r(0),tatm^[],l('# hash_name'/4,1)).
	move(r(2),r(3)).
	simple_return.
label(l('# hash_name'/4,1)).
	pragma(tag(r(0),tlst)).
	move([r(0)],r(3)).
	add(ti,r(2),r(3),r(3)).
	sll(ti,r(2),tint^3,r(2)).
	add(ti,r(2),r(3),r(3)).
	and(ti,r(3),r(1),r(2)).
	pragma(tag(r(0),tlst)).
	move([r(0)+1],r(0)).
	equal(r(0),tatm^[],l('# hash_name'/4,1)).
	move(r(2),r(3)).
	simple_return.
