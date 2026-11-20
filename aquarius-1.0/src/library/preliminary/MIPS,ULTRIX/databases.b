:- bam_input.
procedure('# erase_item'/6).
	entry('# erase_item'/6,6).
	equal(r(0),tint^0,l('# erase_item'/6,1)).
	move(r(3),r(0)).
	move(r(4),r(1)).
	move(r(5),r(2)).
	jump('$ delete_item'/3).
label(l('# erase_item'/6,1)).
	move(r(0),r(6)).
	move(r(1),r(7)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(6),0)).
	move([r(6)+1],r(1)).
	jump(nt,ltu,r(0),r(1),l('# erase_item'/6,2)).
	move(r(1),r(0)).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(6),0)).
	move([r(6)+2],r(0)).
	jump(nt,eq,r(0),r(1),l('# erase_item'/6,3)).
label(l('# erase_item'/6,2)).
	allocate(6).
	move(r(2),p(0)).
	move(r(3),r(0)).
	move(r(0),p(1)).
	move(r(4),p(2)).
	move(r(5),r(3)).
	move(r(3),p(3)).
	move(r(6),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	move(r(2),p(4)).
	move(r(7),p(5)).
	call('$ delete_call'/4).
	move(p(4),r(0)).
	move(p(5),r(1)).
	move(p(0),r(2)).
	move(p(1),r(3)).
	move(p(2),r(4)).
	move(p(3),r(5)).
	deallocate(6).
	jump('# erase_item'/6).
label(l('# erase_item'/6,3)).
	move(r(6),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+3],r(1)).
	jump(ti,gts,r(7),r(1),l('# erase_item'/6,4)).
	pragma(tag(r(0),0)).
	move([r(0)+6],r(0)).
	move(r(7),r(1)).
	jump('# erase_item'/6).
label(l('# erase_item'/6,4)).
	pragma(tag(r(0),0)).
	move([r(0)+0],r(1)).
	jump(ti,lts,r(2),r(1),l('# erase_item'/6,5)).
	move(r(3),r(0)).
	move(r(4),r(1)).
	move(r(5),r(2)).
	jump('$ delete_item'/3).
label(l('# erase_item'/6,5)).
	move(r(3),r(0)).
	move(r(4),r(1)).
	jump('$ erase_item'/2).
procedure('# clause 1 *2 *3'/3).
	entry('# clause 1 *2 *3'/3,3).
	test(ne,tatm,r(0),l('# clause 1 *2 *3'/3,2)).
	move(r(0),r(3)).
	ord(atom,r(3),r(3)).
	adda(r(atom_table),r(3),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)],r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+2],r(3)).
	equal(r(3),tint^0,l('# clause 1 *2 *3'/3,1)).
	fail.
label(l('# clause 1 *2 *3'/3,1)).
	pragma(tag(r(3),0)).
	move([r(3)+1],r(3)).
	equal(r(3),tint^0,'# nonindexed_clause'/4).
	fail.
label(l('# clause 1 *2 *3'/3,2)).
	move(r(0),r(3)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(3)).
	ord(arity,r(3),r(4)).
	val(tint,r(4),r(4)).
	ord(atom,r(3),r(3)).
	adda(r(atom_table),r(3),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)],r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+5],r(3)).
label(l('# clause 1 *2 *3'/3,3)).
	pragma(tag(r(3),0)).
	move([r(3)+0],r(5)).
	jump(ti,eq,r(4),r(5),l('# clause 1 *2 *3'/3,4)).
	pragma(tag(r(3),0)).
	move([r(3)+2],r(3)).
	jump(l('# clause 1 *2 *3'/3,3)).
label(l('# clause 1 *2 *3'/3,4)).
	pragma(tag(r(3),0)).
	move([r(3)+1],r(3)).
	equal(r(3),tint^0,l('# clause 1 *2 *3'/3,5)).
	fail.
label(l('# clause 1 *2 *3'/3,5)).
	pragma(tag(r(3),0)).
	move([r(3)+1],r(3)).
	equal(r(3),tint^0,l('# clause 1 *2 *3'/3,6)).
	fail.
label(l('# clause 1 *2 *3'/3,6)).
	pragma(tag(r(0),tstr)).
	move([r(0)+1],r(4)).
	deref(r(4),r(4)).
	test(eq,tvar,r(4),'# nonindexed_clause'/4).
label(l('# clause 1 *2 *3'/3,7)).
	test(ne,tint,r(4),l('# clause 1 *2 *3'/3,8)).
	and(ti,r(4),tint^63,r(4)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,8)).
	test(ne,tflt,r(4),l('# clause 1 *2 *3'/3,9)).
	f2i(r(4),r(4)).
	and(ti,r(4),tint^63,r(4)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,9)).
	test(ne,tatm,r(4),l('# clause 1 *2 *3'/3,11)).
	move(r(0),r(5)).
	move(r(1),r(6)).
	move(r(2),r(7)).
	move(r(3),r(8)).
	ord(atom,r(4),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+1],r(0)).
	move(tint^63,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	move(r(3),r(4)).
	move(r(8),r(3)).
	move(r(7),r(2)).
	move(r(6),r(1)).
	move(r(5),r(0)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,11)).
	test(ne,tstr,r(4),l('# clause 1 *2 *3'/3,12)).
	move(r(0),r(5)).
	move(r(1),r(6)).
	move(r(2),r(7)).
	move(r(3),r(8)).
	pragma(tag(r(4),tstr)).
	move([r(4)],r(0)).
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+1],r(0)).
	move(tint^63,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	move(r(3),r(4)).
	move(r(8),r(3)).
	move(r(7),r(2)).
	move(r(6),r(1)).
	move(r(5),r(0)).
	jump('# indexed_clause'/5).
label(l('# clause 1 *2 *3'/3,12)).
	move(tint^0,r(4)).
	jump('# indexed_clause'/5).
procedure('# nonindexed_clause'/4).
	entry('# nonindexed_clause'/4,4).
	pragma(tag(r(3),0)).
	move([r(3)+0],r(4)).
	equal(r(4),tint^0,l('# nonindexed_clause'/4,1)).
	fail.
label(l('# nonindexed_clause'/4,1)).
	allocate(5).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	pragma(tag(r(3),0)).
	move([r(3)+6],r(0)).
	move(tatm^clause,r(1)).
	move(r(3),r(2)).
	call('# sweep_call_stack'/3).
	move(r(clock),r(1)).
	move(r(call_block_free),r(2)).
	equal(r(2),tint^0,l('# nonindexed_clause'/4,2)).
	move(r(system_heap_next),r(2)).
	adda(r(2),7,r(system_heap_next)).
	jump(l('# nonindexed_clause'/4,3)).
label(l('# nonindexed_clause'/4,2)).
	pragma(tag(r(2),0)).
	move([r(2)],r(call_block_free)).
label(l('# nonindexed_clause'/4,3)).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+0]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+1]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+2]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+3]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+4]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+5]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+6]).
	move(p(3),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+6],r(0)).
	equal(r(0),tint^0,l('# nonindexed_clause'/4,4)).
	jump(l('# nonindexed_clause'/4,5)).
label(l('# nonindexed_clause'/4,4)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+6]).
	pragma(tag(r(0),0)).
	move(r(2),[r(0)+5]).
label(l('# nonindexed_clause'/4,5)).
	pragma(tag(r(3),0)).
	move(r(2),[r(3)+6]).
	move(p(0),r(4)).
	move(p(1),r(5)).
	move(p(2),r(6)).
	move(p(4),r(0)).
	deallocate(5).
	jump('# nonindexed_clause'/7).
procedure('# nonindexed_clause'/7).
	entry('# nonindexed_clause'/7,7).
	pragma(tag(r(0),0)).
	move([r(0)+3],r(7)).
	jump(ti,gts,r(1),r(7),l('# nonindexed_clause'/7,1)).
	move(tatm^clause,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	call('$ delete_call'/4).
	fail.
label(l('# nonindexed_clause'/7,1)).
	pragma(tag(r(0),0)).
	move([r(0)+9],r(7)).
	equal(r(7),tint^0,l('# nonindexed_clause'/7,2)).
	allocate(7).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(4),p(3)).
	move(r(5),p(4)).
	move(r(6),p(5)).
	move(r(7),p(6)).
	move(tatm^clause,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	call('$ delete_call'/4).
	move(p(0),r(0)).
	move(p(1),r(1)).
	pragma(tag(r(0),0)).
	move([r(0)+4],r(2)).
	jump(ti,lts,r(2),r(1),fail).
	move(p(2),r(2)).
	move(p(3),r(4)).
	move(p(4),r(5)).
	move(p(5),r(6)).
	move(p(6),r(7)).
	deallocate(7).
	jump(l('# nonindexed_clause'/7,3)).
label(l('# nonindexed_clause'/7,2)).
	pragma(tag(r(2),0)).
	move(r(7),[r(2)+4]).
	pragma(tag(r(0),0)).
	move([r(0)+4],r(8)).
	jump(ti,lts,r(8),r(1),l('# nonindexed_clause'/7,6)).
	choice(1/2,[1,2,3,4,5,6],l('# nonindexed_clause'/7,5)).
label(l('# nonindexed_clause'/7,3)).
	move(r(0),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+0],r(0)).
	simple_call('@ make_copy'/2).
	unify(r(4),r(1),nonvar,nonvar,fail).
	pragma(tag(r(3),0)).
	move([r(3)+1],r(0)).
	simple_call('@ continue_copy'/2).
	pragma(tag(r(5),tvar)).
	move(r(1),[r(5)]).
	pragma(tag(r(3),0)).
	move([r(3)+2],r(0)).
	pragma(tag(r(6),tvar)).
	move(r(0),[r(6)]).
	equal(r(7),tint^0,l('# nonindexed_clause'/7,4)).
	return.
label(l('# nonindexed_clause'/7,4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+1]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+2]).
	pragma(tag(r(3),0)).
	move([r(3)+6],r(0)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+3]).
	return.
label(l('# nonindexed_clause'/7,5)).
	choice(2/2,[1,2,3,4,5,6],fail).
label(l('# nonindexed_clause'/7,6)).
	pragma(tag(r(2),0)).
	move([r(2)+4],r(0)).
	jump('# nonindexed_clause'/7).
procedure('# indexed_clause'/5).
	entry('# indexed_clause'/5,5).
	pragma(tag(r(3),0)).
	move([r(3)+3],r(5)).
	equal(r(5),tint^0,l('# indexed_clause'/5,1)).
	jump(l('# indexed_clause'/5,2)).
label(l('# indexed_clause'/5,1)).
	pragma(tag(r(5),0)).
	move([r(5)+0],r(5)).
label(l('# indexed_clause'/5,2)).
	ord(integer,r(4),r(4)).
	pragma(tag(r(3),0)).
	move([r(3)+2],r(6)).
	adda(r(6),r(4),r(4)).
	pragma(tag(r(4),0)).
	move([r(4)],r(4)).
	equal(r(4),tint^0,l('# indexed_clause'/5,3)).
	jump(l('# indexed_clause'/5,4)).
label(l('# indexed_clause'/5,3)).
	pragma(tag(r(4),0)).
	move([r(4)+0],r(4)).
label(l('# indexed_clause'/5,4)).
	equal(r(5),tint^0,l('# indexed_clause'/5,5)).
	equal(r(4),tint^0,l('# indexed_clause'/5,5)).
	jump(fail).
label(l('# indexed_clause'/5,5)).
	allocate(6).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	move(r(5),p(5)).
	pragma(tag(r(3),0)).
	move([r(3)+6],r(0)).
	move(tatm^clause,r(1)).
	move(r(3),r(2)).
	call('# sweep_call_stack'/3).
	move(r(clock),r(0)).
	move(r(call_block_free),r(1)).
	equal(r(1),tint^0,l('# indexed_clause'/5,6)).
	move(r(system_heap_next),r(1)).
	adda(r(1),7,r(system_heap_next)).
	jump(l('# indexed_clause'/5,7)).
label(l('# indexed_clause'/5,6)).
	pragma(tag(r(1),0)).
	move([r(1)],r(call_block_free)).
label(l('# indexed_clause'/5,7)).
	pragma(tag(r(1),0)).
	move(r(0),[r(1)+0]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+1]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+2]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+3]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+4]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+5]).
	pragma(tag(r(1),0)).
	move(tint^0,[r(1)+6]).
	move(p(3),r(2)).
	pragma(tag(r(2),0)).
	move([r(2)+6],r(3)).
	equal(r(3),tint^0,l('# indexed_clause'/5,8)).
	jump(l('# indexed_clause'/5,9)).
label(l('# indexed_clause'/5,8)).
	pragma(tag(r(1),0)).
	move(r(3),[r(1)+6]).
	pragma(tag(r(3),0)).
	move(r(1),[r(3)+5]).
label(l('# indexed_clause'/5,9)).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+6]).
	equal(p(5),tint^0,l('# indexed_clause'/5,11)).
	move(p(2),r(7)).
	move(p(1),r(6)).
	move(p(0),r(5)).
	move(r(2),r(4)).
	move(r(1),r(3)).
	move(r(0),r(2)).
	move(p(4),r(0)).
	deallocate(6).
	pragma(tag(r(0),0)).
	move([r(0)+6],r(1)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/5,11)).
	equal(p(4),tint^0,l('# indexed_clause'/5,12)).
	move(p(2),r(7)).
	move(p(1),r(6)).
	move(p(0),r(5)).
	move(r(2),r(4)).
	move(r(1),r(3)).
	move(r(0),r(2)).
	move(p(5),r(0)).
	deallocate(6).
	pragma(tag(r(0),0)).
	move([r(0)+6],r(1)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/5,12)).
	move(p(2),r(9)).
	move(p(1),r(8)).
	move(p(0),r(7)).
	move(r(2),r(6)).
	move(r(1),r(5)).
	move(r(0),r(4)).
	move(p(4),r(0)).
	move(p(5),r(2)).
	deallocate(6).
	pragma(tag(r(0),0)).
	move([r(0)+6],r(1)).
	pragma(tag(r(2),0)).
	move([r(2)+6],r(3)).
	jump(ti,gts,r(1),r(3),l('# indexed_clause'/5,13)).
	jump('# indexed_clause'/10).
label(l('# indexed_clause'/5,13)).
	move(r(0),r(10)).
	move(r(2),r(0)).
	move(r(10),r(2)).
	move(r(1),r(10)).
	move(r(3),r(1)).
	move(r(10),r(3)).
	jump('# indexed_clause'/10).
procedure('# indexed_clause'/8).
	entry('# indexed_clause'/8,8).
	pragma(tag(r(0),0)).
	move([r(0)+3],r(8)).
	jump(ti,gts,r(2),r(8),l('# indexed_clause'/8,1)).
	move(tatm^clause,r(0)).
	move(r(3),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	move(r(4),r(3)).
	call('$ delete_call'/4).
	fail.
label(l('# indexed_clause'/8,1)).
	pragma(tag(r(0),0)).
	move([r(0)+12],r(8)).
	equal(r(8),tint^0,l('# indexed_clause'/8,2)).
	allocate(8).
	move(r(0),p(0)).
	move(r(2),p(1)).
	move(r(1),p(2)).
	move(r(3),p(3)).
	move(r(5),p(4)).
	move(r(6),p(5)).
	move(r(7),p(6)).
	move(r(8),p(7)).
	move(tatm^clause,r(0)).
	move(r(3),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	move(r(4),r(3)).
	call('$ delete_call'/4).
	move(p(0),r(0)).
	move(p(1),r(2)).
	pragma(tag(r(0),0)).
	move([r(0)+4],r(1)).
	jump(ti,lts,r(1),r(2),fail).
	move(p(2),r(1)).
	move(p(3),r(3)).
	move(p(4),r(5)).
	move(p(5),r(6)).
	move(p(6),r(7)).
	move(p(7),r(8)).
	deallocate(8).
	jump(l('# indexed_clause'/8,3)).
label(l('# indexed_clause'/8,2)).
	pragma(tag(r(3),0)).
	move(r(8),[r(3)+4]).
	pragma(tag(r(0),0)).
	move([r(0)+4],r(9)).
	jump(ti,lts,r(9),r(2),l('# indexed_clause'/8,6)).
	choice(1/2,[2,3,4,5,6,7],l('# indexed_clause'/8,5)).
label(l('# indexed_clause'/8,3)).
	move(r(0),r(2)).
	move(r(1),r(4)).
	pragma(tag(r(2),0)).
	move([r(2)+0],r(0)).
	simple_call('@ make_copy'/2).
	unify(r(5),r(1),nonvar,nonvar,fail).
	pragma(tag(r(2),0)).
	move([r(2)+1],r(0)).
	simple_call('@ continue_copy'/2).
	pragma(tag(r(6),tvar)).
	move(r(1),[r(6)]).
	pragma(tag(r(2),0)).
	move([r(2)+2],r(0)).
	pragma(tag(r(7),tvar)).
	move(r(0),[r(7)]).
	equal(r(8),tint^0,l('# indexed_clause'/8,4)).
	return.
label(l('# indexed_clause'/8,4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(3),0)).
	move(r(0),[r(3)+1]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(3),0)).
	move(r(1),[r(3)+2]).
	pragma(tag(r(3),0)).
	move(r(4),[r(3)+3]).
	return.
label(l('# indexed_clause'/8,5)).
	choice(2/2,[2,3,4,5,6,7],fail).
label(l('# indexed_clause'/8,6)).
	pragma(tag(r(3),0)).
	move([r(3)+4],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+6],r(1)).
	jump('# indexed_clause'/8).
procedure('# indexed_clause'/10).
	entry('# indexed_clause'/10,10).
	pragma(tag(r(0),0)).
	move([r(0)+3],r(10)).
	jump(ti,gts,r(4),r(10),l('# indexed_clause'/10,1)).
	move(r(2),r(0)).
	move(r(3),r(1)).
	move(r(4),r(2)).
	move(r(5),r(3)).
	move(r(6),r(4)).
	move(r(7),r(5)).
	move(r(8),r(6)).
	move(r(9),r(7)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/10,1)).
	pragma(tag(r(0),0)).
	move([r(0)+12],r(10)).
	pragma(tag(r(5),0)).
	move(r(10),[r(5)+4]).
	pragma(tag(r(0),0)).
	move([r(0)+4],r(11)).
	jump(ti,lts,r(11),r(4),l('# indexed_clause'/10,3)).
	choice(1/2,[2,3,4,5,6,7,8,9],l('# indexed_clause'/10,2)).
	move(r(0),r(2)).
	move(r(1),r(3)).
	pragma(tag(r(2),0)).
	move([r(2)+0],r(0)).
	simple_call('@ make_copy'/2).
	unify(r(7),r(1),nonvar,nonvar,fail).
	pragma(tag(r(2),0)).
	move([r(2)+1],r(0)).
	simple_call('@ continue_copy'/2).
	pragma(tag(r(8),tvar)).
	move(r(1),[r(8)]).
	pragma(tag(r(2),0)).
	move([r(2)+2],r(0)).
	pragma(tag(r(9),tvar)).
	move(r(0),[r(9)]).
	simple_call('@ get_choice_point'/1).
	move(r(5),r(2)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+1]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+2]).
	pragma(tag(r(2),0)).
	move(r(3),[r(2)+3]).
	return.
label(l('# indexed_clause'/10,2)).
	choice(2/2,[2,3,4,5,6,7,8,9],fail).
label(l('# indexed_clause'/10,3)).
	pragma(tag(r(5),0)).
	move([r(5)+4],r(0)).
	equal(r(0),tint^0,l('# indexed_clause'/10,4)).
	move(r(2),r(0)).
	move(r(3),r(1)).
	move(r(4),r(2)).
	move(r(5),r(3)).
	move(r(6),r(4)).
	move(r(7),r(5)).
	move(r(8),r(6)).
	move(r(9),r(7)).
	jump('# indexed_clause'/8).
label(l('# indexed_clause'/10,4)).
	pragma(tag(r(0),0)).
	move([r(0)+6],r(1)).
	jump(ti,gts,r(3),r(1),l('# indexed_clause'/10,5)).
	move(r(0),r(10)).
	move(r(1),r(11)).
	move(r(2),r(0)).
	move(r(3),r(1)).
	move(r(10),r(2)).
	move(r(11),r(3)).
label(l('# indexed_clause'/10,5)).
	jump('# indexed_clause'/10).
procedure('# hash_arg'/2).
	entry('# hash_arg'/2,2).
	test(ne,tint,r(0),l('# hash_arg'/2,1)).
	and(ti,r(0),tint^63,r(0)).
	pragma(tag(r(1),tvar)).
	move(r(0),[r(1)]).
	return.
label(l('# hash_arg'/2,1)).
	test(ne,tflt,r(0),l('# hash_arg'/2,2)).
	f2i(r(0),r(0)).
	and(ti,r(0),tint^63,r(0)).
	pragma(tag(r(1),tvar)).
	move(r(0),[r(1)]).
	return.
label(l('# hash_arg'/2,2)).
	test(ne,tatm,r(0),l('# hash_arg'/2,3)).
	move(r(1),r(4)).
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+1],r(0)).
	move(tint^63,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	pragma(tag(r(4),tvar)).
	move(r(3),[r(4)]).
	return.
label(l('# hash_arg'/2,3)).
	test(ne,tstr,r(0),l('# hash_arg'/2,4)).
	move(r(1),r(4)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(0)).
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+1],r(0)).
	move(tint^63,r(1)).
	move(tint^0,r(2)).
	simple_call('# hash_name'/4).
	pragma(tag(r(4),tvar)).
	move(r(3),[r(4)]).
	return.
label(l('# hash_arg'/2,4)).
	pragma(tag(r(1),tvar)).
	move(tint^0,[r(1)]).
	return.
procedure('# recorded 1 *2 *3'/3).
	entry('# recorded 1 *2 *3'/3,3).
	test(ne,tint,r(0),l('# recorded 1 *2 *3'/3,2)).
	move(r(integer_key_tree),r(4)).
	equal(r(4),tint^0,l('# recorded 1 *2 *3'/3,1)).
	fail.
label(l('# recorded 1 *2 *3'/3,1)).
	move(r(2),r(3)).
	move(r(1),r(2)).
	move(r(0),r(1)).
	move(r(4),r(0)).
	jump('$ integer_key_recorded'/4).
label(l('# recorded 1 *2 *3'/3,2)).
	test(ne,tatm,r(0),l('# recorded 1 *2 *3'/3,3)).
	ord(atom,r(0),r(0)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+2],r(0)).
	equal(r(0),tint^0,l('# recorded 1 *2 *3'/3,8)).
	fail.
label(l('# recorded 1 *2 *3'/3,3)).
	test(ne,tstr,r(0),l('# recorded 1 *2 *3'/3,7)).
	pragma(tag(r(0),tstr)).
	move([r(0)],r(0)).
	ord(arity,r(0),r(3)).
	val(tint,r(3),r(3)).
	ord(atom,r(0),r(0)).
label(l('# recorded 1 *2 *3'/3,4)).
	adda(r(atom_table),r(0),r(0)).
	pragma(tag(r(0),0)).
	move([r(0)],r(0)).
	pragma(tag(r(0),0)).
	move([r(0)+5],r(0)).
label(l('# recorded 1 *2 *3'/3,5)).
	pragma(tag(r(0),0)).
	move([r(0)+0],r(4)).
	jump(ti,eq,r(3),r(4),l('# recorded 1 *2 *3'/3,6)).
	pragma(tag(r(0),0)).
	move([r(0)+2],r(0)).
	jump(l('# recorded 1 *2 *3'/3,5)).
label(l('# recorded 1 *2 *3'/3,6)).
	pragma(tag(r(0),0)).
	move([r(0)+1],r(0)).
	equal(r(0),tint^0,l('# recorded 1 *2 *3'/3,8)).
	fail.
label(l('# recorded 1 *2 *3'/3,7)).
	move(2,r(3)).
	ord(atom,tatm^'.',r(0)).
	jump(l('# recorded 1 *2 *3'/3,4)).
label(l('# recorded 1 *2 *3'/3,8)).
	pragma(tag(r(0),0)).
	move([r(0)+2],r(3)).
	equal(r(3),tint^0,l('# recorded 1 *2 *3'/3,9)).
	fail.
label(l('# recorded 1 *2 *3'/3,9)).
	move(r(1),r(0)).
	move(r(2),r(1)).
	move(r(3),r(2)).
	jump('# recorded'/3).	
procedure('# recorded'/3).
	entry('# recorded'/3,3).
	pragma(tag(r(2),0)).
	move([r(2)+1],r(3)).
	equal(r(3),tint^0,l('# recorded'/3,1)).
	fail.
label(l('# recorded'/3,1)).
	allocate(4).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	pragma(tag(r(2),0)).
	move([r(2)+5],r(0)).
	move(tatm^record,r(1)).
	call('# sweep_call_stack'/3).
	move(r(clock),r(1)).
	move(r(call_block_free),r(2)).
	equal(r(2),tint^0,l('# recorded'/3,2)).
	move(r(system_heap_next),r(2)).
	adda(r(2),7,r(system_heap_next)).
	jump(l('# recorded'/3,3)).
label(l('# recorded'/3,2)).
	pragma(tag(r(2),0)).
	move([r(2)],r(call_block_free)).
label(l('# recorded'/3,3)).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+0]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+1]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+2]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+3]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+4]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+5]).
	pragma(tag(r(2),0)).
	move(tint^0,[r(2)+6]).
	move(p(2),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+5],r(0)).
	equal(r(0),tint^0,l('# recorded'/3,4)).
	jump(l('# recorded'/3,5)).
label(l('# recorded'/3,4)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+6]).
	pragma(tag(r(0),0)).
	move(r(2),[r(0)+5]).
label(l('# recorded'/3,5)).
	pragma(tag(r(3),0)).
	move(r(2),[r(3)+5]).
	move(p(0),r(4)).
	move(p(1),r(5)).
	move(p(3),r(0)).
	deallocate(4).
	jump('# recorded'/6).
procedure('# recorded'/6).
	entry('# recorded'/6,6).
	pragma(tag(r(0),0)).
	move([r(0)+2],r(6)).
	jump(ti,gts,r(1),r(6),l('# recorded'/6,1)).
	move(tatm^record,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	call('$ delete_call'/4).
	fail.
label(l('# recorded'/6,1)).
	pragma(tag(r(0),0)).
	move([r(0)+8],r(6)).
	equal(r(6),tint^0,l('# recorded'/6,2)).
	allocate(6).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(4),p(3)).
	move(r(5),p(4)).
	move(r(6),p(5)).
	move(tatm^record,r(0)).
	move(r(2),r(1)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	call('$ delete_call'/4).
	move(p(0),r(0)).
	move(p(1),r(1)).
	pragma(tag(r(0),0)).
	move([r(0)+3],r(2)).
	jump(ti,lts,r(2),r(1),fail).
	move(p(2),r(2)).
	move(p(3),r(4)).
	move(p(4),r(5)).
	move(p(5),r(6)).
	deallocate(6).
	jump(l('# recorded'/6,3)).
label(l('# recorded'/6,2)).
	pragma(tag(r(2),0)).
	move(r(6),[r(2)+4]).
	pragma(tag(r(0),0)).
	move([r(0)+3],r(7)).
	jump(ti,lts,r(7),r(1),l('# recorded'/6,6)).
	choice(1/2,[1,2,3,4,5],l('# recorded'/6,5)).
label(l('# recorded'/6,3)).
	move(r(0),r(3)).
	pragma(tag(r(3),0)).
	move([r(3)+0],r(0)).
	simple_call('@ make_copy'/2).
	pragma(tag(r(4),tvar)).
	move(r(1),[r(4)]).
	pragma(tag(r(3),0)).
	move([r(3)+1],r(0)).
	pragma(tag(r(5),tvar)).
	move(r(0),[r(5)]).
	equal(r(6),tint^0,l('# recorded'/6,4)).
	return.
label(l('# recorded'/6,4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+1]).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(2),0)).
	move(r(1),[r(2)+2]).
	pragma(tag(r(3),0)).
	move([r(3)+5],r(0)).
	pragma(tag(r(2),0)).
	move(r(0),[r(2)+3]).
	return.
label(l('# recorded'/6,5)).
	choice(2/2,[1,2,3,4,5],fail).
label(l('# recorded'/6,6)).
	pragma(tag(r(2),0)).
	move([r(2)+4],r(0)).
	jump('# recorded'/6).
procedure('# sweep_call_stack'/3).
	entry('# sweep_call_stack'/3,3).
	equal(r(0),tint^0,l('# sweep_call_stack'/3,1)).
	return.
label(l('# sweep_call_stack'/3,1)).
	move(r(0),r(3)).
	move(r(1),r(4)).
	simple_call('@ get_choice_point'/1).
	pragma(tag(r(3),0)).
	move([r(3)+1],r(1)).
	jump(nt,ltu,r(0),r(1),l('# sweep_call_stack'/3,2)).
	move(r(1),r(0)).
	simple_call('@ get_retry_address'/2).
	pragma(tag(r(3),0)).
	move([r(3)+2],r(0)).
	jump(nt,eq,r(0),r(1),l('# sweep_call_stack'/3,3)).
label(l('# sweep_call_stack'/3,2)).
	allocate(3).
	move(r(4),r(0)).
	move(r(0),p(0)).
	move(r(3),r(1)).
	move(r(2),p(1)).
	move(r(2),r(3)).
	pragma(tag(r(1),0)).
	move([r(1)+6],r(2)).
	move(r(2),p(2)).
	call('$ delete_call'/4).
	move(p(2),r(0)).
	move(p(0),r(1)).
	move(p(1),r(2)).
	deallocate(3).
	jump('# sweep_call_stack'/3).
label(l('# sweep_call_stack'/3,3)).
	pragma(tag(r(3),0)).
	move([r(3)+6],r(0)).
	move(r(4),r(1)).
	jump('# sweep_call_stack'/3).
