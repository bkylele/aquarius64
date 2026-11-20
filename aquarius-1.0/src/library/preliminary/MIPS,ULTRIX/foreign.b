:- intermediate_input.
	lcomm(foreign_work_space,1024).
	data.
label(foreign_work_space_next).
	word(foreign_work_space).
	text.
simple_procedure('@ prolog_address_to_c_address'/2).
	subu(r(1),r(0),tint).
	j(tcp).
simple_procedure('@ prolog_integer_to_c_integer'/2).
	move(r(1), r(0)).
	srl(r(1), 4).
	j(tcp).
simple_procedure('@ prolog_name_to_c_string'/2).
	lw(r(1),foreign_work_space_next).
	move(t(2),r(1)).
	beq(r(0),tatm^[],2/f).
	move(t(0),r(0)).
label(1).
	lw(t(1),t(0)-tlst).
	srl(t(1),4).
	sb(t(1),t(2)-0).
	addu(t(2),1).
	lw(t(0),t(0)+(word(1)-tlst)).
	bne(t(0),tatm^[],1/b).
label(2).
	li(t(0),0).
	sb(t(0),t(2)-0).
	addu(t(2),1).
	sw(t(2),foreign_work_space_next).
	j(tcp).
simple_procedure('@ prolog_term_to_c_word'/2).
	move(r(1),r(0)).
	j(tcp).
simple_procedure('@ reserve_c_integer'/1).
	lw(r(0), foreign_work_space_next).
	addu(t(2), r(0), 4).
	sw(t(2), foreign_work_space_next).
	j(tcp).
procedure('@ call_c'/4).
	li(tag(tlst),0).		% clear prolog_context
	sw(tag(tlst),&(prolog_context)).
	srl(t(0),r(2),4).		% t(0) <- arg count (ordinal)
	bgt(t(0),4,1/f).
	li(r(3),16).			% r(3) <- frame size (bytes)
	j(2/f).
label(1).
	sll(r(3),t(0),2).		% r(3) <- frame size (bytes)
label(2).
	subu(sp,r(3)).			% push frame, handle args
	beq(t(0),0,4/f).
	lw(tag(tlst),r(1)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).
	lw(t(2),r(1)+(word(1)-tlst)).
	lw(tag(tstr),t(2)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).
	lw(t(2),t(2)+(word(1)-tlst)).
	lw(tag(tflt),t(2)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).
	lw(t(2),t(2)+(word(1)-tlst)).
	lw(tag(tint),t(2)-tlst).
	subu(t(0),1).
	beq(t(0),0,4/f).
	addu(t(1),sp,16).
label(3).
	lw(t(2),t(2)+(word(1)-tlst)).
	lw(r(1),t(2)-tlst).		% The datum passed in r(1) is not
	sw(r(1),t(1)-0).		% needed anymore, so r(1) can be
	subu(t(0),1).			% used like a temporary.
	beq(t(0),0,4/f).
	addu(t(1),4).
	j(3/b).
label(4).
	sw(r(3),&(r(3))).		% save registers
	sw(cp,&(cp)).
	jal(r(0)).
	li(tag(tlst),tlst).		% restore registers
	li(tag(tstr),tstr).
	li(tag(tflt),tflt).
	li(tag(tint),tint).
	li(tag(tatm),tatm).
	lw(r(3),&(r(3))).
	lw(cp,&(cp)).
	addu(sp,r(3)).			% pop frame
	move(r(3),t(0)).	% handle return value
	la(t(0),foreign_work_space).	% reset foreign_work_space_next
	sw(t(0),foreign_work_space_next).
	li(t(0),1).			% set prolog_context
	sw(t(0),&(prolog_context)).
	lw(overflow,&(overflow)).
	j(cp).
simple_procedure('@ c_address_to_prolog_address'/2).
	addu(r(1),r(0),tint).
	j(tcp).
simple_procedure('@ c_integer_to_prolog_integer'/2).
	sll(r(1),r(0),4).
	addu(r(1),tint).
	j(tcp).
simple_procedure('@ c_integer_output_to_prolog_integer'/2).
	lw(r(1), r(0)+0).
	sll(r(1), r(1), 4).
	addu(r(1), tint).
	j(tcp).
simple_procedure('@ c_vector_descriptor_address_to_prolog_list'/2).
	lw(t(0),r(0)+0).
	bne(t(0),0,1/f).
	li(r(1),tatm^[]).
	j(tcp).
label(1).
	addu(r(1),h,tlst).
	lw(t(2),r(0)+4).
label(2).
	lw(t(1),t(2)-0).
	addu(h,word(2)).
	sw(t(1),h-word(2)).
	subu(t(0),1).
	beq(t(0),0,3/f).
	addu(t(1),h,tlst).
	sw(t(1),h-word(1)).
	addu(t(2),4).
	j(2/b).
label(3).
	li(t(0),tatm^[]).
	sw(t(0),h-word(1)).
	j(tcp).
simple_procedure('@ c_string_to_prolog_name'/2).
	li(t(0),0).
	lb(t(0),r(0)-0).
	bne(t(0),0,1/f).
	li(r(1),tatm^[]).
	j(tcp).
label(1).
	addu(r(1),h,tlst).
	addu(t(2),r(0),1).
label(2).
	sll(t(0),4).
	addu(t(0),tint).
	addu(h,word(2)).
	sw(t(0),h-word(2)).
	li(t(0),0).
	lb(t(0),t(2)-0).
	beq(t(0),0,3/f).
	addu(t(1),h,tlst).
	sw(t(1),h-word(1)).
	addu(t(2),1).
	j(2/b).
label(3).
	li(t(0),tatm^[]).
	sw(t(0),h-word(1)).
	j(tcp).
