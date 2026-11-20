/*
 * back_end/sources/Prolog/macros.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "registers.h"

#if MODULAR
module	macros.
dynamic	macro/2.
#endif

#if MODULAR && SOURCE
:- dynamic macro/2.
#endif

% macro call_c/[2,3]

#if MC68020

% Args must be registers or machine integers (no other immediates
% or displacement expressions).  ReturnValue must be a register.
% Note that call_c/[2,3] does not preserve dt(0)-dt(1) or at(0).

#if SOURCE
macro(call_c(Routine, Args),
      (SaveRegisters,
       Call,
       RestoreRegisters
#if GC
       ,movl(1, [&(prolog_context)]),
        movl([&(overflow)], overflow)
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),

	restore_registers(RestoreRegisters).


macro(call_c(Routine, Args, ReturnValue),
      (SaveRegisters,
       Call,
       RestoreRegisters,
       movl(RETURN_REGISTER, ReturnValue)
#if GC
       ,movl(1, [&(prolog_context)]),
        movl([&(overflow)], overflow)
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),

	restore_registers(RestoreRegisters),

	( ReturnValue = dt(0) ->
	    fatal('return value from C cannot be dt(0) in macro call_c/3')
	; true
	).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((save_registers(A):-var(A))).
#endif

#if SOURCE
save_registers(movl(cp, [&(cp)])).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((call(A,B,C):-var(C))).
#endif

#if SOURCE
call(Routine, [],
     (
#if GC
      movl(0, [&(prolog_context)]),
#endif
      movl([&(initial_stack_pointer)], sp),
      jsr(Routine))) :- !.

call(Routine, Args,
     (
#if GC
      movl(0, [&(prolog_context)]),
#endif
      movl([&(initial_stack_pointer)], sp),
      HandleArgs,
      jsr(Routine))) :-

	handle_args(Args, HandleArgs).


handle_args([Arg], movl(Arg, [pre_decrement(sp)])) :- !.
handle_args([Arg|Args], (HandleArgs, movl(Arg, [pre_decrement(sp)]))) :-
	handle_args(Args, HandleArgs).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((restore_registers(A):-var(A))).
#endif

#if SOURCE
restore_registers((lea('_OffboardRegisters', offboard_registers),
		   movl([&(cp)], cp))).
#endif
#endif

#if SPARC

% Args must be registers or machine integers (no other immediates
% or displacement expressions).  ReturnValue must be a register.
% Note that call_c/[2,3] does not preserve t(0)-t(2).

#if SOURCE
macro(call_c(Routine, Args),
      (SaveRegisters,
       Call,
       RestoreRegisters
#if GC
      ,mov(1, t(1)),
       st(t(1), [&(prolog_context)]),
       ld([&(overflow)], overflow)
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),

	restore_registers(RestoreRegisters).


macro(call_c(Routine, Args, ReturnValue),
      (SaveRegisters,
       Call,
       RestoreRegisters,
       mov(RETURN_REGISTER, ReturnValue)
#if GC
      ,mov(1, t(1)),
       st(t(1), [&(prolog_context)]),
       ld([&(overflow)], overflow)
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),

	restore_registers(RestoreRegisters),

	( ReturnValue = t(1) ->
	    fatal('return value from C cannot be t(1) in macro call_c/3')
	; true
	).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((save_registers(A):-var(A))).
#endif

#if SOURCE
save_registers(st(cp, [&(cp)])).
#endif

% Note: move the st(zero) in place of the nop
#if AQUARIUS && (MODES | SOURCE)
:- entry((call(A,B,C):-var(C))).
#endif

#if SOURCE
call(Routine, [],
     (
#if GC
      st(zero, [&(prolog_context)]),
#endif
      ld([&(initial_stack_pointer)], sp),
      sub(sp,word(18),sp),
      call(Routine),
      nop)) :- !.

call(Routine, Args,
     (
#if GC
      st(zero, [&(prolog_context)]),
#endif
      ld([&(initial_stack_pointer)], sp),
      HandleArgs,
      call(Routine),
      nop)) :-

	handle_args(Args, HandleArgs).


handle_args(Args, (sub(sp,word(FrameSize),sp), StoreArgs, LoadArgs)) :-
	length(Args, NArgs),
	FrameSize is ( ( 17 + NArgs + 1 ) /\ -2 ),
	store_args( Args, 17, StoreArgs ),
	load_short_args( NArgs, LoadArgs ).

store_args( [Arg], N, st(Arg, [sp+word(N)]) ) :- !.
store_args( [Arg|Args], N, ( st(Arg, [sp+word(N)]), StoreArgs ) ) :- !,
	N1 is N + 1,
	store_args( Args, N1, StoreArgs ).

load_short_args( Nargs, LoadArgs ) :- Nargs > 6, !,
	load_short_args( 6, LoadArgs ).
load_short_args( 1, ld([sp+word(17)], ARG0_REGISTER) ) :- !.
load_short_args( N, ( ld([sp+word(SO)], Arg_N1), LoadArgs ) ) :- !,
	SO is N + 16,
	N1 is N - 1,
	arg_register(N1, Arg_N1),
	load_short_args( N1, LoadArgs ).
#endif


#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((restore_registers(A):-var(A))).
#endif

#if SOURCE
restore_registers((set('_OffboardRegisters', offboard_registers),
		   ld([&(cp)], cp))).

arg_register(0, ARG0_REGISTER).
arg_register(1, ARG1_REGISTER).
arg_register(2, ARG2_REGISTER).
arg_register(3, ARG3_REGISTER).
arg_register(4, ARG4_REGISTER).
arg_register(5, ARG5_REGISTER).
#endif
#endif

#if MIPS

% Args must be registers (no immediates or displacement expressions) other
% than tag(tlst)-tag(tint) (since these are the argument registers).  This
% limitation should not inconvenient.  No more than four args are acceptable.
% ReturnValue must be a register other than t(0).  Note that call_c/[2,3] does
% not preserve t(0)-t(2).

#if SOURCE
macro(call_c(Routine, Args),
      (SaveRegisters,
       Call,
       RestoreRegisters
#if GC
       ,SetPrologContext
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),
#if GC
	SetPrologContext = (li(t(0),1),
			    sw(t(0),&(prolog_context)),
			    lw(overflow,&(overflow))),
#endif
	restore_registers(RestoreRegisters).


macro(call_c(Routine, Args, ReturnValue),
      (SaveRegisters,
       Call,
       RestoreRegisters,
       move(ReturnValue, RETURN_REGISTER)
#if GC
       ,SetPrologContext
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),

	restore_registers(RestoreRegisters),
#if GC
	SetPrologContext = (li(t(0),1),
			    sw(t(0),&(prolog_context)),
			    lw(overflow,&(overflow)))
#endif
	,( ReturnValue = t(0) ->
	    fatal('return value from C cannot be t(0) in macro call_c/3')
	; true
	)
#endif
	.

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((save_registers(A):-var(A))).
#endif

#if SOURCE
save_registers((sw(r(0), &(r(0))),
		sw(r(1), &(r(1))),
		sw(r(2), &(r(2))),
		sw(r(3), &(r(3))),
		sw(r(4), &(r(4))),
		sw(r(5), &(r(5))),
		sw(r(6), &(r(6))),
		sw(r(7), &(r(7))),
		sw(cp, &(cp)))).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((call(A,B,C):-var(C))).
#endif

#if SOURCE
call(Routine, [],
     (
#if GC
      ClearPrologContext,
#endif
      subu(sp, word(4)),
      jal(Routine),
      addu(sp, word(4)))) :- !
#if GC
	,ClearPrologContext = (li(ARG0_REGISTER,0),
			       sw(ARG0_REGISTER,&(prolog_context)))
#endif
	.

call(Routine, Args,
     (
#if GC
      ClearPrologContext,
#endif
      subu(sp, word(4)),
      HandleArgs,
      jal(Routine),
      addu(sp, word(4)))) :-
#if GC
	ClearPrologContext = (li(ARG0_REGISTER,0),
			      sw(ARG0_REGISTER,&(prolog_context))),
#endif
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
#endif


#if AQUARIUS && (MODES | SOURCE)
:- entry((restore_registers(A):-var(A))).
#endif

#if SOURCE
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

arg_register(0, ARG0_REGISTER).
arg_register(1, ARG1_REGISTER).
arg_register(2, ARG2_REGISTER).
arg_register(3, ARG3_REGISTER).
#endif
#endif


#if PARISC

% Args must be registers or machine integers (no other immediates
% or displacement expressions).  ReturnValue must be a register.
% Note that call_c/[2,3] does not preserve dt(0)-dt(1) or at(0).

#if SOURCE
macro(call_c(Routine, Args),
      (SaveRegisters,
       Call,
       RestoreRegisters
#if GC
       ,stw(offboard_registers, [&(prolog_context)]),
	ldw([&(overflow)], overflow)
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),

	restore_registers(RestoreRegisters).


macro(call_c(Routine, Args, ReturnValue),
      (SaveRegisters,
       Call,
       RestoreRegisters,
       copy(RETURN_REGISTER, ReturnValue)
#if GC
       ,stw(offboard_registers, [&(prolog_context)])
	ldw([&(overflow)], overflow)
#endif
	)) :-

	save_registers(SaveRegisters),

	call(Routine, Args, Call),

	restore_registers(RestoreRegisters),

	( ReturnValue = t(1) ->
	    fatal('return value from C cannot be t(1) in macro call_c/3')
	; true
	).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((save_registers(A):-var(A))).
#endif

#if SOURCE
save_registers(stw(cp, [&(cp)])).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((call(A,B,C):-var(C))).
#endif

#if SOURCE
call(Routine, [],
     (
#if GC
      stw(zero, [&(prolog_context)]),
#endif
      bl(Routine, tcp),
      ldw([&(initial_stack_pointer)], sp))) :- !.

call(Routine, Args,
     (
#if GC
      stw(zero, [&(prolog_context)]),
#endif
      HandleArgs,
      bl(Routine, tcp),
      ldw([&(initial_stack_pointer)], sp))) :-

	handle_args(Args, HandleArgs).


handle_args([Arg], stwm(Arg, [sp-word(1)])) :- !.
handle_args([Arg|Args], (HandleArgs, stwm(Arg, [sp-word(1)]))) :-
	handle_args(Args, HandleArgs).
#endif

#if AQUARIUS && (MODES | SOURCE)
:- ENTRY((restore_registers(A):-var(A))).
#endif

#if SOURCE
restore_registers((ldil(left('_OffboardRegisters'), offboard_registers),
		   ldo(offboard_registers+right('_OffboardRegisters'),
			offboard_registers),
		   ldw([&(cp)], cp))).
#endif
#endif

#if MODULAR
end macros.
#endif
