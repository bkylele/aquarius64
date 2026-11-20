macro(call_c(Routine, Args),
      (SaveRegisters,
       Call,
       RestoreRegisters
       ,SetPrologContext
	)) :-
	save_registers(SaveRegisters),
	call(Routine, Args, Call),
	SetPrologContext = (li(t(0),1),
			    sw(t(0),&(prolog_context)),
			    lw(overflow,&(overflow))),
	restore_registers(RestoreRegisters).
macro(call_c(Routine, Args, ReturnValue),
      (SaveRegisters,
       Call,
       RestoreRegisters,
       move(ReturnValue, t(0))
       ,SetPrologContext
	)) :-
	save_registers(SaveRegisters),
	call(Routine, Args, Call),
	restore_registers(RestoreRegisters),
	SetPrologContext = (li(t(0),1),
			    sw(t(0),&(prolog_context)),
			    lw(overflow,&(overflow)))
	,( ReturnValue = t(0) ->
	    fatal('return value from C cannot be t(0) in macro call_c/3')
	; true
	)
	.
save_registers((sw(r(0), &(r(0))),
		sw(r(1), &(r(1))),
		sw(r(2), &(r(2))),
		sw(r(3), &(r(3))),
		sw(r(4), &(r(4))),
		sw(r(5), &(r(5))),
		sw(r(6), &(r(6))),
		sw(r(7), &(r(7))),
		sw(cp, &(cp)))).
call(Routine, [],
     (
      ClearPrologContext,
      subu(sp, word(4)),
      jal(Routine),
      addu(sp, word(4)))) :- !
	,ClearPrologContext = (li(tag(tlst),0),
			       sw(tag(tlst),&(prolog_context)))
	.
call(Routine, Args,
     (
      ClearPrologContext,
      subu(sp, word(4)),
      HandleArgs,
      jal(Routine),
      addu(sp, word(4)))) :-
	ClearPrologContext = (li(tag(tlst),0),
			      sw(tag(tlst),&(prolog_context))),
	handle_args(0, Args, HandleArgs).
handle_args(I, _, _) :-
	I > 3, !,
	fatal('too many arguments to C in macro call_c/[2,3]').
handle_args(I, [Arg], move(Arg_I, Arg)) :- !,
	arg_register(I, Arg_I),
	( Arg = tag(tlst) ->
	    fatal('argument to C cannot be tag(tlst) in macro call_c/[2,3]')
	; Arg = tag(tstr) ->
	    fatal('argument to C cannot be tag(tstr) in macro call_c/[2,3]')
	; Arg = tag(tflt) ->
	    fatal('argument to C cannot be tag(tflt) in macro call_c/[2,3]')
	; Arg = tag(tint) ->
	    fatal('argument to C cannot be tag(tint) in macro call_c/[2,3]')
	; true
	).
handle_args(I, [Arg|Args], (move(Arg_I, Arg), HandleArgs)) :-
	arg_register(I, Arg_I),
	( Arg = tag(tlst) ->
	    fatal('argument to C cannot be tag(tlst) in macro call_c/[2,3]')
	; Arg = tag(tstr) ->
	    fatal('argument to C cannot be tag(tstr) in macro call_c/[2,3]')
	; Arg = tag(tflt) ->
	    fatal('argument to C cannot be tag(tflt) in macro call_c/[2,3]')
	; Arg = tag(tint) ->
	    fatal('argument to C cannot be tag(tint) in macro call_c/[2,3]')
	; true
	),
	I1 is I+1,
	handle_args(I1, Args, HandleArgs).
restore_registers((li(tag(tlst), tlst),
		   li(tag(tstr), tstr),
		   li(tag(tflt), tflt),
		   li(tag(tint), tint),
		   li(tag(tatm), tatm),
		   lw(r(0), &(r(0))),
		   lw(r(1), &(r(1))),
		   lw(r(2), &(r(2))),
		   lw(r(3), &(r(3))),
		   lw(r(4), &(r(4))),
		   lw(r(5), &(r(5))),
		   lw(r(6), &(r(6))),
		   lw(r(7), &(r(7))),
		   lw(cp, &(cp)))).
arg_register(0, tag(tlst)).
arg_register(1, tag(tstr)).
arg_register(2, tag(tflt)).
arg_register(3, tag(tint)).
