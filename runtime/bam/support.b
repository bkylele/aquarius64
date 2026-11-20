% Replacements for the MIPS intermediate-code (per-CPU) parts of
% aquarius-1.0/src/library/sources/Assembly/{choice_points,control,copy,
% foreign,garbage_collect,input_output}.cpp, MIPS branches.
% Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
% Register moves and list walks are BAM; routines that need C, the
% representation parameters or host stdio use call_c/1, which reaches
% runtime/natives.c through the single aq_runtime_service gateway.
:- bam_input.

% choice_points.cpp: move(r(0),b); j(tcp).
simple_procedure('@ get_choice_point'/1).
	move(r(b),r(0)).
	simple_return.
% choice_points.cpp: lw(r(1),r(0)-word(1)).
simple_procedure('@ get_retry_address'/2).
	call_c(get_retry_address).
	simple_return.

% control.cpp '@ halt'/0: j(globalSuccess0).
procedure('@ halt'/0).
	call_c(halt).
	return.
% control.cpp '@ abort'/0: with no top-level choicepoint, global failure;
% otherwise restore from the top-level choicepoint, call '$ reset'/0 and
% resume at its retry address with its CP.
procedure('@ abort'/0).
	equal(r(top_level_b),tint^0,l('@ abort'/0,1)).
	call_c(global_failure).
	return.
label(l('@ abort'/0,1)).
	move(r(top_level_b),r(b)).
	call_c(abort_restore).
	call('$ reset'/0).
	call_c(abort_resume).
	jump_ind(r(u0)).

% copy.cpp MIPS '@ make_name_firm_copy'/2: copy a ground name (list of
% character codes) into the firm heap as consecutive cells.
simple_procedure('@ make_name_firm_copy'/2).
	equal(r(0),tatm^[],l('@ make_name_firm_copy'/2,1)).
	move(r(0),r(1)).
	simple_return.
label(l('@ make_name_firm_copy'/2,1)).
	move(r(firm_heap_next),r(u0)).
	move(tlst^r(u0),r(1)).
	move(r(0),r(u1)).
label(l('@ make_name_firm_copy'/2,2)).
	move([r(u1)],r(u2)).
	move([r(u1)+1],r(u1)).
	move(r(u2),[r(u0)]).
	adda(r(u0),2,r(u0)).
	equal(r(u1),tatm^[],l('@ make_name_firm_copy'/2,3)).
	move(r(u1),[r(u0)+(-1)]).
	move(r(u0),r(firm_heap_next)).
	simple_return.
label(l('@ make_name_firm_copy'/2,3)).
	move(tlst^r(u0),r(u2)).
	move(r(u2),[r(u0)+(-1)]).
	jump(l('@ make_name_firm_copy'/2,2)).

% garbage_collect.cpp: save registers, call_c(garbageCollect,[]).
simple_procedure('@ garbage_collect'/0).
	call_c(garbage_collect).
	simple_return.

% input_output.cpp: character I/O on the current stream blocks.
simple_procedure('@ get0'/1).
	call_c(get0).
	simple_return.
simple_procedure('@ unget'/1).
	call_c(unget).
	simple_return.
simple_procedure('@ put'/1).
	call_c(put).
	simple_return.

% foreign.cpp: conversions between Prolog and C values, and '@ call_c'/4.
simple_procedure('@ prolog_address_to_c_address'/2).
	call_c(prolog_address_to_c_address).
	simple_return.
simple_procedure('@ prolog_integer_to_c_integer'/2).
	call_c(prolog_integer_to_c_integer).
	simple_return.
simple_procedure('@ prolog_name_to_c_string'/2).
	call_c(prolog_name_to_c_string).
	simple_return.
simple_procedure('@ prolog_term_to_c_word'/2).
	move(r(0),r(1)).
	simple_return.
simple_procedure('@ reserve_c_integer'/1).
	call_c(reserve_c_integer).
	simple_return.
procedure('@ call_c'/4).
	call_c(call_c).
	return.
simple_procedure('@ c_address_to_prolog_address'/2).
	call_c(c_address_to_prolog_address).
	simple_return.
simple_procedure('@ c_integer_to_prolog_integer'/2).
	call_c(c_integer_to_prolog_integer).
	simple_return.
simple_procedure('@ c_integer_output_to_prolog_integer'/2).
	call_c(c_integer_output_to_prolog_integer).
	simple_return.
simple_procedure('@ c_vector_descriptor_address_to_prolog_list'/2).
	call_c(c_vector_descriptor_address_to_prolog_list).
	simple_return.
simple_procedure('@ c_string_to_prolog_name'/2).
	call_c(c_string_to_prolog_name).
	simple_return.
