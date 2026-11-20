:- mode('# call_compiled'(A),deref(A),true,true,n).
:- macro(('# call_compiled'(A) :-
	jump_ind(A))).
:- mode('# get_top_level_choice_point'(A),uninit_reg(A),true,
	(ground(A),rderef(A)),y).
:- macro(('# get_top_level_choice_point'(A) :-
	move(r(top_level_b),A))).
:- mode('# set_top_level_choice_point'(A),deref(A),true,true,y).
:- macro(('# set_top_level_choice_point'(A) :-
	move(A,r(top_level_b)))).
