:- mode('# compare_addresses'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(atom(C),deref(C)),y).
:- macro(('# compare_addresses'(A,B,C) :-
	jump(nt,leu,A,B,L1),
	move(tatm^(>),C),
	jump(L3),
label(L1),
	jump(nt,eq,A,B,L2),
	move(tatm^(<),C),
	jump(L3),
label(L2),
	move(tatm^(=),C),
label(L3))).
:- mode('# compare_vars'(A,B,C),(deref(A),deref(B),uninit_reg(C)),true,
	(atom(C),deref(C)),y).
:- macro(('# compare_vars'(A,B,C) :-
	jump(nt,leu,A,B,L1),
	move(tatm^(>),C),
	jump(L3),
label(L1),
	jump(nt,eq,A,B,L2),
	move(tatm^(<),C),
	jump(L3),
label(L2),
	move(tatm^(=),C),
label(L3))).
