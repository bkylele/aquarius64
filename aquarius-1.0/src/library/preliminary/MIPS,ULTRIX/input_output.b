:- intermediate_input.
	lcomm(input_work_space,1024).
	data.
label(input_work_space_next).
	word(input_work_space).
	text.
simple_procedure('@ get0'/1).
	lw(t(0),input_work_space_next).	% check input_work_space for a char
	la(t(2),input_work_space).	%  left there by '@ unget'/1
	beq(t(0),t(2),1/f).
	subu(t(0),word(1)).
	lw(r(0),t(0)-0).
	sw(t(0),input_work_space_next).
	j(tcp).
label(1).
	lw(t(2),&(current_input_stream)).
	lw(t(0),t(2)+word(0)).
	subu(t(0),tint).
	call_c(fgetc,[t(0)],r(0)).
	sll(r(0),4).
	addu(r(0),tint).
	lw(t(2),&(current_input_stream)).
	lw(t(2),t(2)+word(4)).
	lw(t(0),t(2)+word(2)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(2)).
	beq(r(0),tint^10,2/f).		% branch if newline
	lw(t(0),t(2)+word(4)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(4)).
	j(tcp).
label(2).
	lw(t(0),t(2)+word(3)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(3)).
	li(t(0),tint^0).
	sw(t(0),t(2)+word(4)).
	j(tcp).
simple_procedure('@ unget'/1).
	lw(t(2),input_work_space_next).	% leave a char in input_work_space
	sw(r(0),t(2)-0).
	addu(t(2),word(1)).
	sw(t(2),input_work_space_next).
	j(tcp).
simple_procedure('@ put'/1).
	sra(t(0),r(0),4).
	lw(t(2),&(current_output_stream)).
	lw(t(1),t(2)+word(0)).
	subu(t(1),tint).
	call_c(fputc,[t(0),t(1)]).
	lw(t(2),&(current_output_stream)).
	lw(t(2),t(2)+word(4)).
	lw(t(0),t(2)+word(2)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(2)).
	beq(r(0),tint^10,1/f).		% branch if newline
	lw(t(0),t(2)+word(4)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(4)).
	j(tcp).
label(1).
	lw(t(0),t(2)+word(3)).
	addu(t(0),tint^1-tint).
	sw(t(0),t(2)+word(3)).
	li(t(0),tint^0).
	sw(t(0),t(2)+word(4)).
	j(tcp).
