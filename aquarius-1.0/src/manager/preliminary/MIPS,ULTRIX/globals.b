:- intermediate_input.
procedure(globalSuccess0).
	li(tag(tlst),0).
	sw(tag(tlst),&(prolog_context)).
	j(globalSuccess).
:- intermediate_input.
procedure(globalFailure0).
	li(tag(tlst),0).
	sw(tag(tlst),&(prolog_context)).
	j(globalFailure).
