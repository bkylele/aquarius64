:- intermediate_input.
simple_procedure('@ get_choice_point'/1).
	move(r(0),b).
	j(tcp).
simple_procedure('@ get_retry_address'/2).
	lw(r(1),r(0)-word(1)).
	j(tcp).
