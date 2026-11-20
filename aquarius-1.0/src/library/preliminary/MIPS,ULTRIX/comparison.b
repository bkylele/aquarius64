:- bam_input.
simple_procedure('# type_number'/2).
	test(ne,tvar,r(0),l('# type_number'/2,1)).
	move(tint^0,r(1)).
	simple_return.
label(l('# type_number'/2,1)).
	test(ne,tatm,r(0),l('# type_number'/2,2)).
	move(tint^2,r(1)).
	simple_return.
label(l('# type_number'/2,2)).
	test(ne,tstr,r(0),l('# type_number'/2,3)).
	move(tint^3,r(1)).
	simple_return.
label(l('# type_number'/2,3)).
	test(ne,tlst,r(0),l('# type_number'/2,4)).
	move(tint^3,r(1)).
	simple_return.
label(l('# type_number'/2,4)).
	move(tint^1,r(1)).
	simple_return.
procedure('# compare'/4).
	entry('# compare'/4,4).
	equal(r(0),tint^0,'# compare 1').
	jump(nt,leu,r(2),r(3),l('# compare'/4,1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare'/4,1)).
	jump(nt,eq,r(2),r(3),l('# compare'/4,2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare'/4,2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ =,[r(1)]).
	return.
label('# compare 1').
	equal(r(0),tint^1,'# compare 2').
	test(eq,tflt,r(2),'# compare 1 B').
	test(eq,tflt,r(3),'# compare 1 A').
	jump(ti,les,r(2),r(3),l('# compare 1',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare 1',1)).
	jump(ti,eq,r(2),r(3),l('# compare 1',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare 1',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ =,[r(1)]).
	return.
label('# compare 1 A').
	i2f(r(2),r(2)).
	jump(tf,les,r(2),r(3),l('# compare 1 A',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare 1 A',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label('# compare 1 B').
	test(eq,tflt,r(3),'# compare 1 C').
	i2f(r(3),r(3)).
	jump(tf,ges,r(2),r(3),l('# compare 1 B',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare 1 B',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label('# compare 1 C').
	jump(tf,les,r(2),r(3),l('# compare 1 C',1)).
	pragma(tag(r(1),tvar)).
	move(tatm^ >,[r(1)]).
	return.
label(l('# compare 1 C',1)).
	jump(tf,eq,r(2),r(3),l('# compare 1 C',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ <,[r(1)]).
	return.
label(l('# compare 1 C',2)).
	pragma(tag(r(1),tvar)).
	move(tatm^ =,[r(1)]).
	return.
label('# compare 2').
	equal(r(0),tint^2,'# compare 3').
	allocate(3).
	move(r(1),p(0)).
	move(r(3),p(1)).
	move(r(2),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(r(1),p(2)).
	move(p(1),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(r(1),r(2)).
	move(p(2),r(1)).
	move(p(0),r(0)).
	deallocate(3).
	jump('# compare_names'/3).
label('# compare 3').
	allocate(7).
	move(r(1),p(0)).
	move(r(2),p(1)).
	move(r(3),p(2)).
	move(r(2),r(0)).
	call('$ functor 1 *2 *3'/3).
	move(r(1),p(3)).
	move(r(2),p(4)).
	move(p(2),r(0)).
	call('$ functor 1 *2 *3'/3).
	move(p(4),r(0)).
	jump(ti,les,r(0),r(2),l('# compare 3',1)).
	pragma(tag(p(0),tvar)).
	move(tatm^ >,[p(0)]).
	deallocate(7).
	return.
label(l('# compare 3',1)).
	jump(nt,eq,r(0),r(2),l('# compare 3',2)).
	pragma(tag(p(0),tvar)).
	move(tatm^ <,[p(0)]).
	deallocate(7).
	return.
label(l('# compare 3',2)).
	move(r(1),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(r(1),p(5)).
	move(p(3),r(0)).
	call('$ atom_chars 1 *2'/2).
	move(tvar^r(h),r(0)).
	adda(r(h),1,r(h)).
	move(r(0),p(6)).
	move(p(5),r(2)).
	call('# compare_names'/3).
	pragma(tag(p(6),tvar)).
	move([p(6)],r(0)).
	equal(r(0),tatm^ =,l('# compare 3',3)).
	move(tint^0,r(0)).
	move(p(4),r(1)).
	move(p(0),r(2)).
	move(p(1),r(3)).
	move(p(2),r(4)).
	deallocate(7).
	jump('# compare_args'/5).
label(l('# compare 3',3)).
	pragma(tag(p(0),tvar)).
	move(r(0),[p(0)]).
	deallocate(7).
	return.
procedure('# compare_names'/3).
	entry('# compare_names'/3,3).
	equal(r(1),tatm^[],l('# compare_names'/3,2)).
	equal(r(2),tatm^[],l('# compare_names'/3,1)).
	pragma(tag(r(0),tvar)).
	move(tatm^ =,[r(0)]).
	return.
label(l('# compare_names'/3,1)).
	pragma(tag(r(0),tvar)).
	move(tatm^ <,[r(0)]).
	return.
label(l('# compare_names'/3,2)).
	equal(r(2),tatm^[],l('# compare_names'/3,3)).
	pragma(tag(r(0),tvar)).
	move(tatm^ >,[r(0)]).
	return.
label(l('# compare_names'/3,3)).
	pragma(tag(r(1),tlst)).
	move([r(1)],r(3)).
	pragma(tag(r(2),tlst)).
	move([r(2)],r(4)).
	jump(ti,les,r(3),r(4),l('# compare_names'/3,4)).
	pragma(tag(r(0),tvar)).
	move(tatm^ >,[r(0)]).
	return.
label(l('# compare_names'/3,4)).
	jump(ti,eq,r(3),r(4),l('# compare_names'/3,5)).
	pragma(tag(r(0),tvar)).
	move(tatm^ <,[r(0)]).
	return.
label(l('# compare_names'/3,5)).
	pragma(tag(r(1),tlst)).
	move([r(1)+1],r(1)).
	pragma(tag(r(2),tlst)).
	move([r(2)+1],r(2)).
	jump('# compare_names'/3).
procedure('# compare_args'/5).
	entry('# compare_args'/5,5).
	jump(ti,ne,r(0),r(1),l('# compare_args'/5,1)).
	pragma(tag(r(2),tvar)).
	move(tatm^ =,[r(2)]).
	return.
label(l('# compare_args'/5,1)).
	add(ti,r(0),tint^1,r(0)).
	allocate(7).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	move(r(3),r(1)).
	call('$ arg 1 2 *3'/3).
	move(r(2),p(5)).
	move(p(0),r(0)).
	move(p(4),r(1)).
	call('$ arg 1 2 *3'/3).
	move(tvar^r(h),r(0)).
	adda(r(h),1,r(h)).
	move(r(0),p(6)).
	move(p(5),r(1)).
	call('$ compare *1'/3).
	pragma(tag(p(6),tvar)).
	move([p(6)],r(0)).
	equal(r(0),tatm^ =,l('# compare_args'/5,2)).
	move(p(0),r(0)).
	move(p(1),r(1)).
	move(p(2),r(2)).
	move(p(3),r(3)).
	move(p(4),r(4)).
	deallocate(7).
	jump('# compare_args'/5).
label(l('# compare_args'/5,2)).
	pragma(tag(p(2),tvar)).
	move(r(0),[p(2)]).
	deallocate(7).
	return.
procedure('# merge'/5).
	entry('# merge'/5,5).
	deref(r(2),r(2)).
	deref(r(3),r(3)).
	equal(r(2),tatm^[],l('# merge'/5,2)).
	equal(r(3),tatm^[],l('# merge'/5,1)).
	pragma(tag(r(4),tvar)).
	move(r(2),[r(4)]).
	return.
label(l('# merge'/5,1)).
	pragma(tag(r(4),tvar)).
	move(r(3),[r(4)]).
	return.
label(l('# merge'/5,2)).
	equal(r(3),tatm^[],l('# merge'/5,3)).
	pragma(tag(r(4),tvar)).
	move(r(2),[r(4)]).
	return.
label(l('# merge'/5,3)).
	pragma(tag(r(2),tlst)).
	deref([r(2)],r(5)).	% TG 12/22/92
	pragma(tag(r(3),tlst)).
	deref([r(3)],r(6)).	% TG 12/22/92
	allocate(9).
	move(r(0),p(0)).
	move(r(1),p(1)).
	move(r(2),p(2)).
	move(r(3),p(3)).
	move(r(4),p(4)).
	move(r(5),p(5)).
	move(r(6),p(6)).
	equal(r(0),tint^0,l('# merge'/5,4)).
	move(tvar^r(h),r(0)).
	adda(r(h),1,r(h)).
	move(r(0),p(7)).
	move(r(5),r(1)).	% TG 12/22/92
	move(r(6),r(2)).	% TG 12/22/92
	call('$ compare *1'/3).
	jump(l('# merge'/5,5)).
label(l('# merge'/5,4)).
	move(r(5),r(1)).
	call('$ arg 1 2 *3'/3).
	move(r(2),p(8)).
	move(p(0),r(0)).
	move(p(6),r(1)).
	call('$ arg 1 2 *3'/3).
	move(tvar^r(h),r(0)).
	adda(r(h),1,r(h)).
	move(r(0),p(7)).
	move(p(8),r(1)).
	call('$ compare *1'/3).
label(l('# merge'/5,5)).
	move(p(1),r(0)).
	pragma(tag(p(7),tvar)).
	move([p(7)],r(1)).
	call('$ sense'/3).
	move(p(0),r(0)).
	move(p(1),r(1)).
	jump(ti,ne,r(2),tint^2,l('# merge'/5,6)).
	move(p(2),r(2)).
	pragma(tag(p(3),tlst)).
	move([p(3)+1],r(3)).
	pragma(tag(p(4),tvar)).
	move(tlst^r(h),[p(4)]).
	pragma(push(term(2))).
	pragma(push(cons)).
	push(p(6),r(h),1).
	move(tvar^r(h),r(4)).
	adda(r(h),1,r(h)).
	deallocate(9).
	jump('# merge'/5).
label(l('# merge'/5,6)).
	jump(ti,ne,r(2),tint^1,l('# merge'/5,7)).
	pragma(tag(p(2),tlst)).
	move([p(2)+1],r(2)).
	move(p(3),r(3)).
	pragma(tag(p(4),tvar)).
	move(tlst^r(h),[p(4)]).
	pragma(push(term(2))).
	pragma(push(cons)).
	push(p(5),r(h),1).
	move(tvar^r(h),r(4)).
	adda(r(h),1,r(h)).
	deallocate(9).
	jump('# merge'/5).
label(l('# merge'/5,7)).
	pragma(tag(p(2),tlst)).
	move([p(2)+1],r(2)).
	pragma(tag(p(3),tlst)).
	move([p(3)+1],r(3)).
	pragma(tag(p(4),tvar)).
	move(tlst^r(h),[p(4)]).
	pragma(push(term(2))).
	pragma(push(cons)).
	push(p(5),r(h),1).
	move(tvar^r(h),r(4)).
	adda(r(h),1,r(h)).
	deallocate(9).
	jump('# merge'/5).
