/*
 * back_end/sources/Prolog/unification.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "registers.h"
#include "terms.h"

acc_info(state, X, Out, In, Out=[X|In]).
acc_info(  dcg, X, Out, In, Out=[X|In]).

pred_info( get_denumerable_tag, 2, [dcg]).
pred_info( get_float_tag,       2, [dcg]).
pred_info( get_pointer_tag,     2, [dcg]).
pred_info( remove_pointer_tag,  2, [dcg]).


pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_ea_to_i1_operand,        2, [state,dcg]).
pred_info( b_ea_to_i1_register,       2, [state,dcg]).
pred_info( b_immediate_to_i1_operand, 2, [state,dcg]).
pred_info( i1_operand_to_b_aea,       2, [state,dcg]).
#if MC68020
pred_info( i1_data_register_to_b_aea, 2, [state,dcg]).
#endif
pred_info( b_register_to_i1_register, 2, [state,dcg]).
pred_info( i1_operand_to_b_register,  2, [state,dcg]).

pred_info( tag_available,        2, [state]).
pred_info( fetch_push_term_data, 2, [state]).
pred_info( store_push_term_data, 2, [state]).

pred_info( pragma,             1, [state,dcg]).
#if DEREF_WITH_MODE
pred_info( deref,              3, [state,dcg]).
#else
pred_info( deref,              2, [state,dcg]).
#endif
pred_info( unify,              5, [state,dcg]).
pred_info( trail,              1, [state,dcg]).
pred_info( trail_register,     1, [state,dcg]).
pred_info( unify_atomic,       3, [state,dcg]).
pred_info( equal,              5, [state,dcg]).
pred_info( move,               2, [state,dcg]).
pred_info( push,               3, [state,dcg]).
pred_info( adda,               3, [state,dcg]).
pred_info( pad,                1, [state,dcg]).
#if BDA
pred_info( trail_bda,          1, [state,dcg]).
#endif
#if SDA
pred_info( queue_sda,          2, [state,dcg]).
pred_info( step,               0, [state,dcg]).
#endif
#if CONST_TERMS
pred_info( word,               1, [state,dcg]).
#endif
pred_info( unify,              4, [state,dcg]).
pred_info( general_unify,      2, [state,dcg]).
pred_info( push_1,             3, [state,dcg]).
pred_info( scale_displacement, 2, [dcg]).

% pass 1: BAM (.b) to intermediate 1
% unification instructions


#if MC68020
deref(Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	( Destination == Source, !,
	   WorkRegister = SourceRegister
	; var(SourceRegister), !,
	   WorkRegister = SourceRegister
	; [movl(SourceRegister, WorkRegister),
	   maybe_allocate_temporary(WorkRegister)]
	),
	[movl(WorkRegister, Temporary),
	 allocate_data_temporary(Temporary),
	 label(Label1),
	 andl(POINTER_TAG_MASK, Temporary),
# if TVAR != 0
	 cmpb(tvar, Temporary),
# endif
	 jne(Label2),
	 movl([WorkRegister-tvar], Temporary),
	 cmpl(WorkRegister, Temporary),
	 jeq(Label2),
	 movl(Temporary, WorkRegister),
	 free_data_temporary(Temporary),
	 jmp(Label1),
	 label(Label2)],
	i1_operand_to_b_aea(WorkRegister, Destination),
	[maybe_free_temporary(WorkRegister)].
#endif

#if SPARC
# if DEREF_WITH_MODE
deref(Source, Destination, Mode) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	( Destination == Source, !,
	   WorkRegister = SourceRegister
	; var(SourceRegister), !,
	   WorkRegister = SourceRegister
	; [mov(SourceRegister, WorkRegister),
	   maybe_allocate_temporary(WorkRegister)]
	),
	[label(Label1)],
	( Mode == any ->
#  if TVAR != 0
	    get_pointer_tag(WorkRegister, Temporary2),
	    [allocate_temporary(Temporary2),
	     cmp(Temporary2, tvar),
	     free_temporary(Temporary2)],
#  else
	    get_pointer_tag(WorkRegister, zero),
#  endif
	    [bne(Label2),
	     nop,
	     ld([WorkRegister-tvar], Temporary),
	     allocate_temporary(Temporary),
	     cmp(WorkRegister, Temporary),
	     bne(Label1),
	     mov(Temporary, WorkRegister),
	     free_temporary(Temporary),
	     label(Label2)]
	; Mode == var ->
	    [ld([WorkRegister-tvar], Temporary),
	     allocate_temporary(Temporary),
	     cmp(WorkRegister, Temporary),
	     bne(Label1),
	     mov(Temporary, WorkRegister),
	     free_temporary(Temporary)]
	; % Mode == nonvar ->
#  if TVAR != 0
	    get_pointer_tag(WorkRegister, Temporary2),
	    [allocate_temporary(Temporary2),
	     cmp(Temporary2, tvar),
	     free_temporary(Temporary2)],
#  else
	    get_pointer_tag(WorkRegister, zero),
#  endif
	    [bne(Label2),
	     nop,
	     ld([WorkRegister-tvar], WorkRegister),
	     label(Label3)],
#  if TVAR != 0
	    get_pointer_tag(WorkRegister, Temporary3),
	    [allocate_temporary(Temporary3),
	     cmp(Temporary3, tvar),
	     free_temporary(Temporary3)],
#  else
	    get_pointer_tag(WorkRegister, zero),
#  endif
	    ['beq,a'(Label3),
	     ld([WorkRegister-tvar], WorkRegister),
	     label(Label2)]
	),
	i1_operand_to_b_aea(WorkRegister, Destination),
	[maybe_free_temporary(WorkRegister)].
# else
deref(Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	( Destination == Source, !,
	   WorkRegister = SourceRegister
	; var(SourceRegister), !,
	   WorkRegister = SourceRegister
	; [mov(SourceRegister, WorkRegister),
	   maybe_allocate_temporary(WorkRegister)]
	),
	[label(Label1)],
#  if TVAR != 0
	get_pointer_tag(WorkRegister, Temporary2),
	[allocate_temporary(Temporary2),
	 cmp(Temporary2, tvar),
	 free_temporary(Temporary2)],
#  else
	get_pointer_tag(WorkRegister, zero),
#  endif
	[bne(Label2),
	 nop,
	 ld([WorkRegister-tvar], Temporary),
	 allocate_temporary(Temporary),
	 cmp(WorkRegister, Temporary),
	 bne(Label1),
	 mov(Temporary, WorkRegister),
	 free_temporary(Temporary),
	 label(Label2)],
	i1_operand_to_b_aea(WorkRegister, Destination),
	[maybe_free_temporary(WorkRegister)].
# endif
#endif

#if MIPS
deref(Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	( Destination == Source, !,
	   WorkRegister = SourceRegister
	; var(SourceRegister), !,
	   WorkRegister = SourceRegister
	; [move(WorkRegister, SourceRegister),
	   maybe_allocate_temporary(WorkRegister)]
	),
	[label(Label1)],
	get_pointer_tag(WorkRegister, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label2),
	 lw(Temporary, WorkRegister-tvar),
	 noreorder,
	 bne(Temporary, WorkRegister, Label1),
	 move(WorkRegister, Temporary),
	 free_temporary(Temporary),
	 reorder,
	 label(Label2)],
	i1_operand_to_b_aea(WorkRegister, Destination),
	[maybe_free_temporary(WorkRegister)].
#endif

#if PARISC
deref(Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	( Destination == Source, !,
	   WorkRegister = SourceRegister
	; var(SourceRegister), !,
	   WorkRegister = SourceRegister
	; [copy(SourceRegister, WorkRegister),
	   maybe_allocate_temporary(WorkRegister)]
	),
	[copy(WorkRegister, Temporary),
	 allocate_temporary(Temporary),
	 label(Label1),
# if TVAR != 0
	 extru(Temporary, 31, BITS_PER_POINTER_TAG, Temporary),
	 'comib,<>'(tvar, Temporary, Label2),
	 nop,
# else
	 'extru,='(Temporary, 31, BITS_PER_POINTER_TAG, Temporary),
	 b(Label2),
# endif
	 ldw([WorkRegister-tvar], Temporary),
	 'comb,='(WorkRegister, Temporary, Label2),
	 copy(Temporary, WorkRegister),
	 free_temporary(Temporary),
	 b(Label1),
	 nop,
	 label(Label2)],
	i1_operand_to_b_aea(WorkRegister, Destination),
	[maybe_free_temporary(WorkRegister)].
#endif


#if MC68020
equal(Source1, Source2, Address, Insts1, Insts2) -->>
# if BAM_MODS
	optimize_equal(Insts1, Address, EqualAddress, Insts2),
# else
	Insts2 = Insts1,
# endif
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[movl(Source2Operand, Source2Register),
		 allocate_temporary(Source2Register),
		 cmpl(Source1Operand, Source2Register),
		 free_temporary(Source2Register)]
	    ;
		[cmpl(Source1Operand, Source2Operand)]
	    )
	;
	    [cmpl(Source2Operand, Source1Operand)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)],
# if BAM_MODS
	( nonvar(EqualAddress), !,
	  [jeq(EqualAddress)]
	; [jne(Address)]
	).
# else
	[jne(Address)].
# endif
#endif

#if SPARC
equal(Source1, Source2, Address, Insts1, Insts2) -->>
# if BAM_MODS
	optimize_equal(Insts1, Address, EqualAddress, Insts2),
# else
	Insts2 = Insts1,
# endif
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[mov(Source2Operand, Source2Register),
		 allocate_temporary(Source2Register),
		 cmp(Source2Register, Source1Operand),
		 free_temporary(Source2Register)]
	    ;
		[cmp(Source2Operand, Source1Operand)]
	    )
	;
	    [cmp(Source1Operand, Source2Operand)]
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)],
# if BAM_MODS
	( nonvar(EqualAddress), !,
	  [beq(EqualAddress)]
	; [bne(Address)]
	),
	[nop].
# else
	[bne(Address),nop].
# endif
#endif

#if MIPS
equal(Source1, Source2, Address, Insts1, Insts2) -->>
# if BAM_MODS
	optimize_equal(Insts1, Address, EqualAddress, Insts2),
# else
	Insts2 = Insts1,
# endif
	b_ea_to_i1_operand(Source1, Source1Operand),
	b_ea_to_i1_operand(Source2, Source2Operand),
	( i1_immediate(Source1Operand) ->
	    ( i1_immediate(Source2Operand) ->
		[li(Source2Register, Source2Operand),
		 allocate_temporary(Source2Register)],
# if BAM_MODS
		( nonvar(EqualAddress), !,
		  [beq(Source2Register, Source1Operand, EqualAddress)]
		; [bne(Source2Register, Source1Operand, Address)]
		),
# else
		[bne(Source2Register, Source1Operand, Address)],
# endif
		[free_temporary(Source2Register)]
	    ; % \+ i1_immediate(Source2Operand) ->
# if BAM_MODS
		( nonvar(EqualAddress), !,
		  [beq(Source2Operand, Source1Operand, EqualAddress)]
		; [bne(Source2Operand, Source1Operand, Address)]
		)
# else
		[bne(Source2Operand, Source1Operand, Address)]
# endif
	    )
	; % \+ i1_immediate(Source1Operand) ->
# if BAM_MODS
	    ( nonvar(EqualAddress), !,
	      [beq(Source1Operand, Source2Operand, EqualAddress)]
	    ; [bne(Source1Operand, Source2Operand, Address)]
	    )
# else
	    [bne(Source1Operand, Source2Operand, Address)]
# endif
	),
	[maybe_free_temporary(Source1Operand),
	 maybe_free_temporary(Source2Operand)].
#endif

#if PARISC
This is OLD BAM style.  It needs to look like the above
equal(Source1, Source2, Address) -->>
	b_immediate_to_i1_immediate(Source2, Source2Immediate), !,
	b_aea_to_i1_register(Source1, Source1Register),
	['comib,<>'(Source2Immediate, Source1Register, Address),
	 maybe_free_temporary(Source1Register),
	 nop].
equal(Source1, Source2, Address) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	['comb,<>'(Source1Register, Source2Register, Address),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 nop].
#endif

#if BAM_MODS
optimize_equal([jump(EqualLabel),label(Label)|Insts], Label, EqualLabel,
	                        [label(Label)|Insts]) :- !.
optimize_equal([fail,label(Label)|Insts], Label, fail,
	            [label(Label)|Insts]) :- !.
optimize_equal(Insts, _, _, Insts).
#endif


unify(Source1, Source2, Mode1, Mode2, fail) -->>
	b_aea_to_i1_register(Source1, Source1Register),
	b_aea_to_i1_register(Source2, Source2Register),
	( Mode1 == nonvar, !,
	  ( Mode2 == nonvar, !,
	    unify(nonvar, nonvar, Source1Register, Source2Register)
	  ; Mode2 == var, !,
	    unify(nonvar, var, Source1Register, Source2Register)
	  ; % Mode2 == any,
	    unify(nonvar, any, Source1Register, Source2Register)
	  )
	; Mode1 == var, !,
	  ( Mode2 == nonvar, !,
	    unify(nonvar, var, Source2Register, Source1Register)
	  ; Mode2 == var, !,
	    unify(var, var, Source1Register, Source2Register)
	  ; % Mode2 == any,
	    unify(var, any, Source1Register, Source2Register)
	  )
	; % Mode1 == any,
	  ( Mode2 == nonvar, !,
	    unify(nonvar, any, Source2Register, Source1Register)
	  ; Mode2 == var, !,
	    unify(var, any, Source2Register, Source1Register)
	  ; % Mode2 == any,
	    unify(any, any, Source1Register, Source2Register)
	  )
	),
	[maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register)].

#if MC68020
unify(nonvar, nonvar, Source1Register, Source2Register) -->> !,
	general_unify(Source1Register, Source2Register).
unify(nonvar, var, Source1Register, Source2Register) -->> !,
	[movl(Source1Register, [Source2Register-tvar])],
	trail_register(Source2Register),
	[movl(Source1Register, Source2Register)]. % TG 1/12/93
unify(nonvar, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_data_temporary(Temporary),
# if TVAR != 0
	 cmpb(tvar, Temporary),
# endif
	 free_data_temporary(Temporary),
	 jne(Label1)],
	unify(nonvar, var, Source1Register, Source2Register),
	[jmp(Label2),
	 label(Label1)],
	unify(nonvar, nonvar, Source1Register, Source2Register),
	[label(Label2)].
unify(var, var, Source1Register, Source2Register) -->> !,
	[cmpl(Source2Register, Source1Register),
	 jpl(Label1),
	 movl(Source1Register, [Source2Register-tvar])],
	trail_register(Source2Register),
	[jmp(Label2),
	 label(Label1),
	 movl(Source2Register, [Source1Register-tvar])],
	trail_register(Source1Register),
	[label(Label2)].
unify(var, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_data_temporary(Temporary),
# if TVAR != 0
	 cmpb(tvar, Temporary),
# endif
	 free_data_temporary(Temporary),
	 jne(Label1)],
	unify(var, var, Source1Register, Source2Register),
	[jmp(Label2),
	 label(Label1)],
	unify(nonvar, var, Source2Register, Source1Register),
	[label(Label2)].
unify(any, any, Source1Register, Source2Register) -->>
	get_pointer_tag(Source2Register, Temporary),
	[allocate_data_temporary(Temporary),
# if TVAR != 0
	 cmpb(tvar, Temporary),
# endif
	 free_data_temporary(Temporary),
	 jne(Label1)],
	unify(var, any, Source2Register, Source1Register),
	[jmp(Label2),
	 label(Label1)],
	unify(nonvar, any, Source2Register, Source1Register),
	[label(Label2)].
#endif

#if SPARC
unify(nonvar, nonvar, Source1Register, Source2Register) -->> !,
	general_unify(Source1Register, Source2Register).
unify(nonvar, var, Source1Register, Source2Register) -->> !,
	[st(Source1Register, [Source2Register-tvar])],
	trail_register(Source2Register),
	[mov(Source1Register, Source2Register)]. % TG 1/12/93
unify(nonvar, any, Source1Register, Source2Register) -->> !,
# if TVAR != 0
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 cmp(Temporary, tvar),
	 free_temporary(Temporary)],
# else
	get_pointer_tag(Source2Register, zero),
# endif
	[bne(Label1),
	 nop],
	unify(nonvar, var, Source1Register, Source2Register),
	[ba(Label2),nop,
	 label(Label1)],
	unify(nonvar, nonvar, Source1Register, Source2Register),
	[label(Label2)].
unify(var, var, Source1Register, Source2Register) -->> !,
	[cmp(Source1Register, Source2Register),
	 bgeu(Label1),
	 nop,
	 st(Source1Register, [Source2Register-tvar])],
	trail_register(Source2Register),
	[ba(Label2),nop,
	 label(Label1),
	 st(Source2Register, [Source1Register-tvar])],
	trail_register(Source1Register),
	[label(Label2)].
unify(var, any, Source1Register, Source2Register) -->> !,
# if TVAR != 0
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 cmp(Temporary, tvar),
	 free_temporary(Temporary)],
# else
	get_pointer_tag(Source2Register, zero),
# endif
	[bne(Label1),
	 nop],
	unify(var, var, Source1Register, Source2Register),
	[ba(Label2),nop,
	 label(Label1)],
	unify(nonvar, var, Source2Register, Source1Register),
	[label(Label2)].
unify(any, any, Source1Register, Source2Register) -->>
# if TVAR != 0
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 cmp(Temporary, tvar),
	 free_temporary(Temporary)],
# else
	get_pointer_tag(Source2Register, zero),
# endif
	[bne(Label1),
	 nop],
	unify(var, any, Source2Register, Source1Register),
	[ba(Label2),nop,
	 label(Label1)],
	unify(nonvar, any, Source2Register, Source1Register),
	[label(Label2)].
#endif

#if MIPS
unify(nonvar, nonvar, Source1Register, Source2Register) -->> !,
	general_unify(Source1Register, Source2Register).
unify(nonvar, var, Source1Register, Source2Register) -->> !,
	[sw(Source1Register, Source2Register-tvar)],
	trail_register(Source2Register),
	[move(Source2Register, Source1Register)]. % TG 1/12/93
unify(nonvar, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 free_temporary(Temporary)],
	unify(nonvar, var, Source1Register, Source2Register),
	[j(Label2),
	 label(Label1)],
	unify(nonvar, nonvar, Source1Register, Source2Register),
	[label(Label2)].
unify(var, var, Source1Register, Source2Register) -->> !,
	[bgeu(Source1Register, Source2Register, Label1),
	 sw(Source1Register, Source2Register-tvar)],
	trail_register(Source2Register),
	[j(Label2),
	 label(Label1),
	 sw(Source2Register, Source1Register-tvar)],
	trail_register(Source1Register),
	[label(Label2)].
unify(var, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 free_temporary(Temporary)],
	unify(var, var, Source1Register, Source2Register),
	[j(Label2),
	 label(Label1)],
	unify(nonvar, var, Source2Register, Source1Register),
	[label(Label2)].
unify(any, any, Source1Register, Source2Register) -->>
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 free_temporary(Temporary)],
	unify(var, any, Source2Register, Source1Register),
	[j(Label2),
	 label(Label1)],
	unify(nonvar, any, Source2Register, Source1Register),
	[label(Label2)].
#endif

#if PARISC
unify(nonvar, nonvar, Source1Register, Source2Register) -->> !,
	general_unify(Source1Register, Source2Register).
unify(nonvar, var, Source1Register, Source2Register) -->> !,
	[stw(Source1Register, [Source2Register-tvar])],
	trail_register(Source2Register),
	[copy(Source1Register, Source2Register)]. % TG 1/12/93
unify(nonvar, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 'comib,<>'(tvar, Temporary, Label1),
	 free_temporary(Temporary),
	 nop],
	unify(nonvar, var, Source1Register, Source2Register),
	[b(Label2),
	 nop,
	 label(Label1)],
	unify(nonvar, nonvar, Source1Register, Source2Register),
	[label(Label2)].
unify(var, var, Source1Register, Source2Register) -->> !,
	['comb,>>'(Source1Register, Source2Register, Label1),
	 nop,
	 stw(Source1Register, [Source2Register-tvar])],
	trail_register(Source2Register),
	[b(Label2),
	 nop,
	 label(Label1),
	 stw(Source2Register, [Source1Register-tvar])],
	trail_register(Source1Register),
	[label(Label2)].
unify(var, any, Source1Register, Source2Register) -->> !,
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 'comib,<>'(tvar, Temporary, Label1),
	 free_temporary(Temporary),
	 nop],
	unify(var, var, Source1Register, Source2Register),
	[b(Label2),
	 nop,
	 label(Label1)],
	unify(nonvar, var, Source2Register, Source1Register),
	[label(Label2)].
unify(any, any, Source1Register, Source2Register) -->>
	get_pointer_tag(Source2Register, Temporary),
	[allocate_temporary(Temporary),
	 'comib,<>'(tvar, Temporary, Label1),
	 free_temporary(Temporary),
	 nop],
	unify(var, any, Source2Register, Source1Register),
	[b(Label2),
	 nop,
	 label(Label1)],
	unify(nonvar, any, Source2Register, Source1Register),
	[label(Label2)].
#endif

#if MC68020
general_unify(dt(0), at(0)) -->> !,
	[lea(Label, tcp),
	 jmp(general_unify),
	 label(Label)].
general_unify(dt(0), Source2Register) -->> !,
	[movl(Source2Register, at(0)),
	 allocate_address_temporary(at(0)),
	 lea(Label, tcp),
	 jmp(general_unify),
	 free_address_temporary(at(0)),
	 label(Label)].
general_unify(Source1Register, at(0)) -->> !,
	[movl(Source1Register, dt(0)),
	 allocate_data_temporary(dt(0)),
	 lea(Label, tcp),
	 jmp(general_unify),
	 free_data_temporary(dt(0)),
	 label(Label)].
general_unify(Source1Register, Source2Register) -->>
	[movl(Source1Register, dt(0)),
	 allocate_data_temporary(dt(0)),
	 movl(Source2Register, at(0)),
	 allocate_address_temporary(at(0)),
	 lea(Label, tcp),
	 jmp(general_unify),
	 free_address_temporary(at(0)),
	 free_data_temporary(dt(0)),
	 label(Label)].
#endif

#if SPARC
general_unify(t(0), t(1)) -->> !,
	[sethi(hi(general_unify), tcp),
	 jmpl(tcp+lo(general_unify), tcp),
	 nop].
general_unify(t(0), Source2Register) -->> !,
	[mov(Source2Register, t(1)),
	 allocate_temporary(t(1)),
         sethi(hi(general_unify), tcp),
         jmpl(tcp+lo(general_unify), tcp),
         nop,
	 free_temporary(t(1))].
general_unify(Source1Register, t(1)) -->> !,
	[mov(Source1Register, t(0)),
	 allocate_temporary(t(0)),
         sethi(hi(general_unify), tcp),
         jmpl(tcp+lo(general_unify), tcp),
         nop,
	 free_temporary(t(0))].
general_unify(Source1Register, Source2Register) -->>
	[mov(Source1Register, t(0)),
	 allocate_temporary(t(0)),
	 mov(Source2Register, t(1)),
	 allocate_temporary(t(1)),
         sethi(hi(general_unify), tcp),
         jmpl(tcp+lo(general_unify), tcp),
         nop,
	 free_temporary(t(1)),
	 free_temporary(t(0))].
#endif

#if MIPS
general_unify(t(0), t(1)) -->> !,
	[la(tcp, Label),
	 j(general_unify),
	 label(Label)].
general_unify(t(0), Source2Register) -->> !,
	[move(t(1), Source2Register),
	 allocate_temporary(t(1)),
	 la(tcp, Label),
	 j(general_unify),
	 free_temporary(t(1)),
	 label(Label)].
general_unify(Source1Register, t(1)) -->> !,
	[move(t(0), Source1Register),
	 allocate_temporary(t(0)),
	 la(tcp, Label),
	 j(general_unify),
	 free_temporary(t(0)),
	 label(Label)].
general_unify(Source1Register, Source2Register) -->>
	[move(t(0), Source1Register),
	 allocate_temporary(t(0)),
	 move(t(1), Source2Register),
	 allocate_temporary(t(1)),
	 la(tcp, Label),
	 j(general_unify),
	 free_temporary(t(1)),
	 free_temporary(t(0)),
	 label(Label)].
#endif

#if PARISC
general_unify(t(0), t(1)) -->> !,
	[bl(general_unify, tcp),
	 nop].
general_unify(t(0), Source2Register) -->> !,
	[bl(general_unify, tcp),
	 copy(Source2Register, t(1)),
	 allocate_temporary(t(1)),
	 free_temporary(t(1))].
general_unify(Source1Register, t(1)) -->> !,
	[bl(general_unify, tcp),
	 copy(Source1Register, t(0)),
	 allocate_temporary(t(0)),
	 free_temporary(t(0))].
general_unify(Source1Register, Source2Register) -->>
	[copy(Source1Register, t(0)),
	 allocate_temporary(t(0)),
	 bl(general_unify, tcp),
	 copy(Source2Register, t(1)),
	 allocate_temporary(t(1)),
	 free_temporary(t(1)),
	 free_temporary(t(0))].
#endif


trail(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	trail_register(SourceRegister),
	[maybe_free_temporary(SourceRegister)].

#if MC68020
trail_register(SourceRegister) -->>
	[cmpl(hb, SourceRegister),
	 jpl(Label),
# if BDA
	 movl(SourceRegister, [post_increment(tr)]),
# endif
	 movl(SourceRegister, [post_increment(tr)]),
	 label(Label)].
#endif

#if SPARC
trail_register(SourceRegister) -->>
	[cmp(SourceRegister, hb),
	 bgeu(Label),
	 nop,
# if BDA
	 add(tr, word(2), tr),
	 st(SourceRegister, [tr-word(2)]),
# else
	 add(tr, word(1), tr),
# endif
	 st(SourceRegister, [tr-word(1)]),
	 label(Label)].
#endif

#if MIPS
trail_register(SourceRegister) -->>
	[bgeu(SourceRegister, hb, Label),
	 sw(SourceRegister, tr+word(0)),
# if BDA
	 sw(SourceRegister, tr+word(1)),
	 addu(tr, word(2)),
# else
	 addu(tr, word(1)),
# endif
	 label(Label)].
#endif

#if PARISC
trail_register(SourceRegister) -->>
	['comb,>>'(hb, SourceRegister, Label),
	 nop,
# if BDA
	 stwm(SourceRegister, [tr+word(1)]),
# endif
	 stwm(SourceRegister, [tr+word(1)]),
	 label(Label)].
#endif


#if MC68020
unify_atomic(Source1, Source2, Address) -->>
	b_ea_to_i1_operand(Source2, Source2Operand),
	b_aea_to_i1_register(Source1, Source1Register),
	get_pointer_tag(Source1Register, Temporary),
	[allocate_data_temporary(Temporary),
# if TVAR != 0
	 cmpb(tvar, Temporary),
# endif
	 free_data_temporary(Temporary),
	 jne(Label1),
	 movl(Source2Operand, [Source1Register-tvar]),
	 jmp(Label2),
	 label(Label1),
	 cmpl(Source2Operand, Source1Register),
	 maybe_free_temporary(Source2Operand),
	 maybe_free_temporary(Source1Register),
	 jne(Address),
	 label(Label2)].
#endif

#if SPARC
unify_atomic(Source1, Source2, Address) -->>
	b_ea_to_i1_register(Source2, Temporary2),
	b_aea_to_i1_register(Source1, Source1Register),
# if TVAR != 0
	get_pointer_tag(Source1Register, Temporary),
	[allocate_temporary(Temporary),
	 cmp(Temporary, tvar),
	 free_temporary(Temporary)],
# else
	get_pointer_tag(Source1Register, zero),
# endif
	['beq,a'(Label),
	 st(Temporary2, [Source1Register-tvar]),
	 cmp(Source1Register, Temporary2),
	 maybe_free_temporary(Source1Register),
	 maybe_free_temporary(Temporary2),
	 bne(Address),
	 nop,
	 label(Label)].
#endif

#if MIPS
unify_atomic(Source1, Source2, Address) -->>
	b_ea_to_i1_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
	get_pointer_tag(Source1Register, Temporary),
	[allocate_temporary(Temporary),
	 bne(Temporary, tag(tvar), Label1),
	 sw(Source2Register, Source1Register-tvar),
	 free_temporary(Temporary),
	 j(Label2),
	 label(Label1),
	 bne(Source1Register, Source2Register, Address),
	 maybe_free_temporary(Source2Register),
	 maybe_free_temporary(Source1Register),
	 label(Label2)].
#endif

#if PARISC
unify_atomic(Source1, Source2, Address) -->>
	b_ea_to_i1_register(Source2, Source2Operand),
	b_aea_to_i1_register(Source1, Source1Register),
	get_pointer_tag(Source1Register, Temporary),
	[allocate_temporary(Temporary),
	 'comib,<>'(tvar, Temporary, Label1),
	 nop,
	 set(Source2Operand, Temporary),
	 b(Label2),
	 stw(Temporary, [Source1Register-tvar]),
	 free_temporary(Temporary),
	 label(Label1),
	 'comib,<>'(Source2Operand, Source1Register, Address),
	 maybe_free_temporary(Source2Operand),
	 maybe_free_temporary(Source1Register),
	 nop,
	 label(Label2)].
#endif


#if MC68020
move(Tag^(Source+Offset), Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [movl(SourceRegister, DestinationRegister),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addl(Tag+word(Offset)-OldTag, DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addl(Tag+word(Offset), DestinationRegister)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^Source, Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [movl(SourceRegister, DestinationRegister),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addl(Tag-OldTag, DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addl(Tag, DestinationRegister)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Source, Destination) -->>
	b_ea_to_i1_operand(Source, SourceOperand), !,
	i1_operand_to_b_aea(SourceOperand, Destination),
	[maybe_free_temporary(SourceOperand)].
#endif

#if SPARC
move(Tag^(r(h)+Offset), Destination) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [add(h, Tag+word(Offset)+word(HOffset), DestinationRegister)]
	; [add(h, Tag+word(Offset), DestinationRegister)]
	),
	[maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^(Source+Offset), Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [add(SourceRegister, Tag+word(Offset)-OldTag, DestinationRegister),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   add(DestinationRegister, Tag+word(Offset), DestinationRegister)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^r(h), Destination) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [add(h, Tag+word(HOffset), DestinationRegister)]
	; [add(h, Tag, DestinationRegister)]
	),
	[maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# if CONST_TERMS
move(Tag^Label, Destination) -->>
	pointer_tag(Tag), 
	is_a_label(Label), !,
	[set(Tag^Label, DestinationRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
# endif 
move(Tag^Source, Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [add(SourceRegister, Tag-OldTag, DestinationRegister),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   add(DestinationRegister, Tag, DestinationRegister)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Source, Destination) -->>
	b_ea_to_i1_operand(Source, SourceOperand), !,
	i1_operand_to_b_aea(SourceOperand, Destination),
	[maybe_free_temporary(SourceOperand)].
#endif

#if MIPS
move(Tag^(r(h)+Offset), Destination) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(DestinationRegister, h, word(HOffset)+word(Offset)+Tag)]
	; [addu(DestinationRegister, h, word(Offset)+Tag)]
	),
	[maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^(Source+Offset), Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(DestinationRegister, SourceRegister, word(Offset)+Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addu(DestinationRegister, DestinationRegister, word(Offset)+Tag)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^r(h), Destination) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(DestinationRegister, h, word(HOffset)+Tag)]
	; [addu(DestinationRegister, h, Tag)]
	),
	[maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^Source, Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(DestinationRegister, SourceRegister, Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addu(DestinationRegister, DestinationRegister, Tag)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Source, Destination) -->>
	b_ea_to_i1_register(Source, SourceRegister), !,
	i1_operand_to_b_aea(SourceRegister, Destination),
	[maybe_free_temporary(SourceRegister)].
#endif

#if PARISC
move(Tag^(Source+Offset), Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addi(Tag+word(Offset)-OldTag, SourceRegister, DestinationRegister),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addi(Tag+word(Offset), DestinationRegister, DestinationRegister)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Tag^Source, Destination) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addi(Tag-OldTag, SourceRegister, DestinationRegister),
	   maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister)]
	; remove_pointer_tag(SourceRegister, DestinationRegister),
	  [maybe_free_temporary(SourceRegister),
	   maybe_allocate_temporary(DestinationRegister),
	   addi(Tag, DestinationRegister, DestinationRegister)]
	),
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
move(Source, Destination) -->>
	b_ea_to_i1_operand(Source, SourceOperand), !,
	i1_operand_to_b_aea(SourceOperand, Destination),
	[maybe_free_temporary(SourceOperand)].
#endif


#if MC68020
push(Tag^(Source+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [movl(SourceRegister, Temporary),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addl(Tag+word(Offset)-OldTag, Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addl(Tag+word(Offset), Temporary)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^Source, Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [movl(SourceRegister, Temporary),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addl(Tag-OldTag, Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addl(Tag, Temporary)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Source, Pointer, Increment) -->>
	b_ea_to_i1_operand(Source, SourceOperand),
	push_1(SourceOperand, Pointer, Increment),
	[maybe_free_temporary(SourceOperand)].
#endif

#if SPARC
# if CONST_TERMS
push(Tag^Label, Pointer, Increment) -->>
	pointer_tag(Tag), 
	is_a_label(Label),!,
	[set(Tag^Label, Temporary),
	 allocate_temporary(Temporary)],
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
# endif
push(Tag^(r(h)+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [add(h, Tag+word(Offset)+word(HOffset), Temporary)]
	; [add(h, Tag+word(Offset), Temporary)]
	),
	[allocate_temporary(Temporary)],
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^(Source+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [add(SourceRegister, Tag+word(Offset)-OldTag, Temporary),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   add(Temporary, Tag+word(Offset), Temporary)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^r(h), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [add(h, Tag+word(HOffset), Temporary)]
	; [add(h, Tag, Temporary)]
	),
	[allocate_temporary(Temporary)],
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^Source, Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [add(SourceRegister, Tag-OldTag, Temporary),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   add(Temporary, Tag, Temporary)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].

push(Source, Pointer, Increment) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	push_1(SourceRegister, Pointer, Increment),
	[maybe_free_temporary(SourceRegister)].
#endif

#if MIPS
push(Tag^(r(h)+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(Temporary, h, word(HOffset)+word(Offset)+Tag)]
	; [addu(Temporary, h, word(Offset)+Tag)]
	),
	[allocate_temporary(Temporary)],
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^(Source+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(Temporary, SourceRegister, word(Offset)+Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addu(Temporary, Temporary, word(Offset)+Tag)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^r(h), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [addu(Temporary, h, word(HOffset)+Tag)]
	; [addu(Temporary, h, Tag)]
	),
	[allocate_temporary(Temporary)],
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^Source, Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addu(Temporary, SourceRegister, Tag-OldTag),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addu(Temporary, Temporary, Tag)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Source, Pointer, Increment) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	push_1(SourceRegister, Pointer, Increment),
	[maybe_free_temporary(SourceRegister)].
#endif

#if PARISC
push(Tag^(Source+Offset), Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addi(Tag+word(Offset)-OldTag, SourceRegister, Temporary),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addi(Tag+word(Offset), Temporary, Temporary)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Tag^Source, Pointer, Increment) -->>
	pointer_tag(Tag), !,
	b_aea_to_i1_register(Source, SourceRegister),
	( tag_available(Source, OldTag), !,
	  [addi(Tag-OldTag, SourceRegister, Temporary),
	   maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary)]
	; remove_pointer_tag(SourceRegister, Temporary),
	  [maybe_free_temporary(SourceRegister),
	   allocate_temporary(Temporary),
	   addi(Tag, Temporary, Temporary)]
	),
	push_1(Temporary, Pointer, Increment),
	[free_temporary(Temporary)].
push(Source, Pointer, Increment) -->>
	b_ea_to_i1_register(Source, SourceRegister),
	push_1(SourceRegister, Pointer, Increment),
	[maybe_free_temporary(SourceRegister)].
#endif

#if MC68020
push_1(SourceRegister, r(h), 1) -->> !,
	[movl(SourceRegister, [post_increment(h)])].
push_1(SourceRegister, r(h), Increment) -->> !,
	[movl(SourceRegister, [h+word(0)]),
	 addl(word(Increment), h)].
push_1(SourceRegister, Pointer, Increment) -->>
	b_register_to_i1_register(Pointer, PointerRegister),
	( tag_available(Pointer, PointerTag), !,
	  [movl(SourceRegister, [PointerRegister-PointerTag])]
	; remove_pointer_tag(PointerRegister, Temporary),
	  [allocate_data_temporary(Temporary),
	   movl(SourceRegister, [Temporary-0]),
	   free_data_temporary(Temporary)]
	),
	[addl(word(Increment), PointerRegister)],
	i1_operand_to_b_register(PointerRegister, Pointer),
	[maybe_free_temporary(PointerRegister)].
#endif

#if SPARC
% Following assumes maximum offset and maximum immediate are the same
push_1(SourceRegister, r(h), Increment) -->> !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  HOffset1 is HOffset+Increment,
	  ( HOffset1 < MAXIMUM_OFFSET, !,
	    [st(SourceRegister, [h+word(HOffset)])],
	    ( HOffset1 < Size, !,
	      store_push_term_data(HOffset1, Size)
	    ; store_push_term_data(0, 0),
	      [add(h, word(Size), h)]
	    )
	  ; align_offset( HOffset, AOffset ),
	    [st(SourceRegister, [h+word(HOffset)]),
	     add(h, word(AOffset), h)],
	    Size1 is Size - AOffset,
	    Increment1 is Increment + HOffset - AOffset,
	    ( Increment1 < Size1, !,
	      store_push_term_data(Increment1, Size1)
	    ;
	      store_push_term_data(0, 0),
	      [add(h, word(Size1), h)]
	    )
	  )
	; [st(SourceRegister, [h+word(0)]),
	   add(h, word(Increment), h)]
	).
push_1(SourceOperand, Pointer, Increment) -->>
	b_register_to_i1_register(Pointer, PointerRegister),
	( tag_available(Pointer, PointerTag), !,
	  [st(SourceOperand, [PointerRegister-PointerTag])]
	; remove_pointer_tag(PointerRegister, Temporary),
	  [allocate_temporary(Temporary),
	   st(SourceOperand, [Temporary-0]),
	   free_temporary(Temporary)]
	),
	[add(PointerRegister, word(Increment), PointerRegister)],
	i1_operand_to_b_register(PointerRegister, Pointer),
	[maybe_free_temporary(PointerRegister)].
#endif

#if MIPS
push_1(SourceRegister, r(h), Increment) -->> !,
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  ( HOffset < MAXIMUM_OFFSET, !,
	    [sw(SourceRegister, h+word(HOffset))],
	    HOffset1 is HOffset+Increment,
	    ( HOffset1 < Size, !,
	       store_push_term_data(HOffset1, Size)
	    ; store_push_term_data(0, 0),
	      [addu(h, word(Size))]
	    )
	  ; [addu(h, word(HOffset)),
	     sw(SourceRegister, h+word(0))],
	    Size1 is Size-HOffset,
	    ( Increment < Size1, !,
	      store_push_term_data(Increment, Size1)
	    ; store_push_term_data(0, 0),
	      [addu(h, word(Size1))]
	    )
	  )
	; [sw(SourceRegister, h+word(0))],
	  [addu(h, word(Increment))]
	).
push_1(SourceRegister, Pointer, Increment) -->>
	b_register_to_i1_register(Pointer, PointerRegister),
	( tag_available(Pointer, PointerTag), !,
	  [sw(SourceRegister, PointerRegister-PointerTag)]
	; remove_pointer_tag(PointerRegister, Temporary),
	  [allocate_temporary(Temporary),
	   sw(SourceRegister, Temporary-0),
	   free_temporary(Temporary)]
	),
	[addu(PointerRegister, word(Increment))],
	i1_operand_to_b_register(PointerRegister, Pointer),
	[maybe_free_temporary(PointerRegister)].
#endif

#if PARISC
push_1(SourceRegister, r(h), Increment) -->>
	Increment >= 0, !,
	[stwm(SourceRegister, [h+word(Increment)])].
push_1(SourceRegister, r(h), Increment) -->> !,
	[stw(SourceRegister, [h+word(0)]),
	 addi(word(Increment), h, h)].
push_1(SourceRegister, Pointer, Increment) -->>
	b_register_to_i1_register(Pointer, PointerRegister),
	( tag_available(Pointer, PointerTag), !,
	  [stw(SourceRegister, [PointerRegister-PointerTag])]
	; remove_pointer_tag(PointerRegister, Temporary),
	  [allocate_temporary(Temporary),
	   stw(SourceRegister, [Temporary-0]),
	   free_temporary(Temporary)]
	),
	[addi(word(Increment), PointerRegister, PointerRegister)],
	i1_operand_to_b_register(PointerRegister, Pointer),
	[maybe_free_temporary(PointerRegister)].
#endif


#if MC68020
adda(Base, Displacement, Destination) -->>
	integer(Displacement), !,
	b_aea_to_i1_register(Base, BaseRegister),
	[movl(BaseRegister, DestinationRegister),
	 maybe_free_temporary(BaseRegister),
	 maybe_allocate_temporary(DestinationRegister),
	 addl(word(Displacement), DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
adda(Base, Displacement, Base) -->> !,
	b_aea_to_i1_register(Base, BaseRegister),
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, Temporary),
	[maybe_free_temporary(DisplacementRegister),
	 allocate_data_temporary(Temporary),
	 addl(Temporary, BaseRegister),
	 free_data_temporary(Temporary)],
	i1_operand_to_b_aea(BaseRegister, Base),
	[maybe_free_temporary(BaseRegister)].
adda(Base, Displacement, Destination) -->>
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, DestinationRegister),
	[maybe_free_temporary(DisplacementRegister),
	 maybe_allocate_data_temporary(DestinationRegister)],
	b_aea_to_i1_register(Base, BaseRegister),
	[addl(BaseRegister, DestinationRegister),
	 maybe_free_temporary(BaseRegister)],
	i1_data_register_to_b_aea(DestinationRegister, Destination),
	[maybe_free_data_temporary(DestinationRegister)].
#endif

#if SPARC
adda(r(h), Displacement, r(h)) -->>
	integer(Displacement),
        ( fetch_push_term_data(HOffset, Size), Size > 0, !,
           HOffset1 is HOffset+Displacement,
          ( HOffset1 < Size, !,
             store_push_term_data(HOffset1, Size)
          ; store_push_term_data(0, 0),
            [add(h, word(Size), h)]
          )
        ; [add(h, word(Displacement), h)]
        ).
adda(r(h), Displacement, r(h)) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  [add(h, word(Size), h)],
	  store_push_term_data(0, 0)
	; true
	),
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, Temporary),
	[maybe_free_temporary(DisplacementRegister),
	 allocate_temporary(Temporary),
	 add(h, Temporary, h),
	 free_temporary(Temporary)].
adda(Base, Displacement, Destination) -->>
	integer(Displacement), !,
	b_aea_to_i1_register(Base, BaseRegister),
	[add(BaseRegister, word(Displacement), DestinationRegister),
	 maybe_free_temporary(BaseRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
adda(Base, Displacement, Destination) -->>
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, Temporary),
	[maybe_free_temporary(DisplacementRegister),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Base, BaseRegister),
	[add(Temporary, BaseRegister, DestinationRegister),
	 maybe_free_temporary(BaseRegister),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if MIPS
adda(r(h), Displacement, r(h)) -->>
	integer(Displacement), !,
        ( fetch_push_term_data(HOffset, Size), Size > 0, !,
           HOffset1 is HOffset+Displacement,
          ( HOffset1 < Size, !,
             store_push_term_data(HOffset1, Size)
          ; store_push_term_data(0, 0),
            [addu(h, word(Size))]
          )
        ; [addu(h, word(Displacement))]
        ).
adda(Base, Displacement, Destination) -->>
	integer(Displacement), !,
	b_aea_to_i1_register(Base, BaseRegister),
	[addu(DestinationRegister, BaseRegister, word(Displacement)),
	 maybe_free_temporary(BaseRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
adda(Base, Displacement, Destination) -->>
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, Temporary),
	[maybe_free_temporary(DisplacementRegister),
	 allocate_temporary(Temporary)],
	b_aea_to_i1_register(Base, BaseRegister),
	[addu(DestinationRegister, Temporary, BaseRegister),
	 maybe_free_temporary(BaseRegister),
	 free_temporary(Temporary),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif

#if PARISC
adda(Base, Displacement, Destination) -->>
	integer(Displacement), !,
	b_aea_to_i1_register(Base, BaseRegister),
	[addi(word(Displacement), BaseRegister, DestinationRegister),
	 maybe_free_temporary(BaseRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
adda(Base, Displacement, Base) -->> !,
	b_aea_to_i1_register(Base, BaseRegister),
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, Temporary),
	[maybe_free_temporary(DisplacementRegister),
	 allocate_temporary(Temporary),
	 add(Temporary, BaseRegister, BaseRegister),
	 free_temporary(Temporary)],
	i1_operand_to_b_aea(BaseRegister, Base),
	[maybe_free_temporary(BaseRegister)].
adda(Base, Displacement, Destination) -->>
	b_aea_to_i1_register(Displacement, DisplacementRegister),
	scale_displacement(DisplacementRegister, DestinationRegister),
	[maybe_free_temporary(DisplacementRegister),
	 maybe_allocate_temporary(DestinationRegister)],
	b_aea_to_i1_register(Base, BaseRegister),
	[add(BaseRegister, DestinationRegister, DestinationRegister),
	 maybe_free_temporary(BaseRegister)],
	i1_operand_to_b_aea(DestinationRegister, Destination),
	[maybe_free_temporary(DestinationRegister)].
#endif


#if MC68020 | PARISC
% This is a nop on some machines
pad(_Increment) -->> !.
#endif

#if SPARC
pad(Increment) -->>
        ( fetch_push_term_data(HOffset, Size), Size > 0, !,
           HOffset1 is HOffset+Increment,
          ( HOffset1 < Size, !,
             store_push_term_data(HOffset1, Size)
          ; store_push_term_data(0, 0),
            [add(h, word(Size), h)]
          )
        ; [add(h, word(Increment), h)]
        ).
#endif

#if MIPS
pad(Increment) -->>
        ( fetch_push_term_data(HOffset, Size), Size > 0, !,
           HOffset1 is HOffset+Increment,
          ( HOffset1 < Size, !,
             store_push_term_data(HOffset1, Size)
          ; store_push_term_data(0, 0),
            [addu(h, word(Size))]
          )
        ; [addu(h, word(Increment))]
        ).
#endif


#if MC68020 | PARISC
pragma(push(_)) -->>
	true.
#endif

#if MIPS | SPARC
pragma(push(term(Size))) -->> !,
	store_push_term_data(0, Size).
pragma(push(_)) -->>
	true.
#endif


#if BDA
# if MC68020
trail_bda(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[cmpl(hb, SourceRegister),
	 jpl(Label),
	 movl(SourceRegister, Temporary1),
	 maybe_free_temporary(SourceRegister),
	 allocate_prefer_address_temporary(Temporary1)],
	( tag_available(SourceRegister, Tag), !,
	  [subl(Tag, Temporary1)]
	; remove_pointer_tag(Temporary1, Temporary1)
	),
	[movl([Temporary1-0], Temporary2),
	 allocate_temporary(Temporary2),
	 movl(Temporary1, [post_increment(tr)]),
	 movl(Temporary2, [post_increment(tr)]),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 label(Label)].
# endif

# if SPARC
trail_bda(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[cmp(SourceRegister, hb),
	 bgeu(Label)],
	( tag_available(SourceRegister, Tag), !,
	  [sub(SourceRegister, Tag, Temporary1)]
	; remove_pointer_tag(SourceRegister, Temporary1)
	),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1),
	 ld([Temporary1-0], Temporary2),
	 allocate_temporary(Temporary2),
	 st(Temporary1, [tr+word(0)]),
	 st(Temporary2, [tr+word(1)]),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 add(tr, word(2), tr),
	 label(Label)].
# endif

# if MIPS
trail_bda(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[noreorder,
	 bgeu(SourceRegister, hb, Label)],
	( tag_available(SourceRegister, Tag), !,
	  [subu(Temporary1, SourceRegister, Tag)]
	; remove_pointer_tag(SourceRegister, Temporary1)
	),
	[maybe_free_temporary(SourceRegister),
	 allocate_temporary(Temporary1),
	 reorder,
	 lw(Temporary2, Temporary1-0),
	 allocate_temporary(Temporary2),
	 sw(Temporary1, tr+word(0)),
	 sw(Temporary2, tr+word(1)),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 addu(tr, word(2)),
	 label(Label)].
# endif

# if PARISC
trail_bda(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	['comb,>>'(hb, SourceRegister, Label1)],
	( tag_available(SourceRegister, Tag), !,
	  [addi(-Tag, SourceRegister, Temporary1)]
	; remove_pointer_tag(SourceRegister, Temporary1)
	),
	[maybe_free_temporary(SourceRegister),
	 allocate_prefer_address_temporary(Temporary1),
	 ldw([Temporary1-0], Temporary2),
	 allocate_temporary(Temporary2),
	 stwm(Temporary1, [t+word(1)]),
	 stwm(Temporary2, [tr+word(1)]),
	 free_temporary(Temporary2),
	 free_temporary(Temporary1),
	 label(Label)].
# endif
#endif


#if SDA
# if MC68020
queue_sda(Source1, Source2) -->>
	b_ea_to_i1_operand(Source2, Source2Operand),
	[movl([&(sda_queue_next)], Temporary1),
	 allocate_address_temporary(Temporary1)],
	b_aea_to_i1_register(Source1, Source1Register),
	[movl(Source1Register, Temporary2),
	 maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary2)],
        ( tag_available(Source1Register, Tag), !,
	  [subl(Tag, Temporary2)]
	; remove_pointer_tag(Temporary2, Temporary2)
	),
	[movl(Temporary2, [post_increment(Temporary1)]),
	 free_temporary(Temporary2),
	 movl(Source2Operand, [post_increment(Temporary1)]),
	 movl(Temporary1, [&(sda_queue_next)]),
	 free_address_temporary(Temporary1)].
# endif

# if SPARC
queue_sda(Source1, Source2) -->>
	b_ea_to_i1_operand(Source2, Source2Operand),
	b_aea_to_i1_register(Source1, Source1Register),
        ( tag_available(Source1Register, Tag), !,
          [xor(Source1Register, Tag, Temporary1),
           maybe_free_temporary(Source1Register),
           allocate_temporary(Temporary1)]
        ; remove_pointer_tag(Source1Register, Temporary1),
          [maybe_free_temporary(Source1Register),
           allocate_temporary(Temporary1)]
        ),
	[st(Temporary1, [sda_queue_next+word(0)]),
	 free_temporary(Temporary1),
	 st(Source2Operand, [sda_queue_next+word(1)]),
	 maybe_free_temporary(Source2Operand),
	 add(sda_queue_next, word(2), sda_queue_next)].
# endif

# if MIPS
queue_sda(Source1, Source2) -->>
	b_ea_to_i1_register(Source2, Source2Register),
	b_aea_to_i1_register(Source1, Source1Register),
        ( tag_available(Source1Register, Tag), !,
	  [subu(Temporary, Source1Register, Tag)]
	; remove_pointer_tag(Source1Register, Temporary)
	),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary),
	 sw(Temporary, sda_queue_next+word(0)),
	 free_temporary(Temporary),
	 sw(Source2Register, sda_queue_next+word(1)),
	 maybe_free_temporary(Source2Register),
	 addu(sda_queue_next, word(2))].
# endif

# if PARISC
queue_sda(Source1, Source2, Tag) -->>
	b_ea_to_i1_operand(Source2, Source2Operand),
	[ldw([&(sda_queue_next)], Temporary1),
	 allocate_temporary(Temporary1)],
	b_aea_to_i1_register(Source1, Source1Register),
        ( tag_available(Source1Register, Tag), !,
	  [addi(-Tag, Source1Register, Temporary2)]
	; remove_pointer_tag(Source1Register, Temporary2)
	),
	[maybe_free_temporary(Source1Register),
	 allocate_temporary(Temporary2),
	 stwm(Temporary2, [Temporary1+word(1)]),
	 free_temporary(Temporary2),
	 set(Source2Operand, Temporary3),
	 allocate_temporary(Temporary3),
	 stwm(Temporary3, [Temporary1+word(1)]),
	 free_temporary(Temporary3),
	 stw(Temporary1, [&(sda_queue_next)]),
	 free_temporary(Temporary1)].
# endif


# if MC68020
step -->>
	[movl([&(sda_queue)], Temporary1),
	 allocate_address_temporary(Temporary1),
	 cmpl([&(sda_queue_next)], Temporary1),
	 jeq(Label3),
	 label(Label1),
	 movl([post_increment(Temporary1)], Temporary2),
	 allocate_temporary(Temporary2),
	 cmpl(hb, Temporary2),
	 jpl(Label2),
	 movl(Temporary2, [post_increment(tr)]),
	 movl([Temporary2-0], Temporary3),
	 allocate_temporary(Temporary3),
	 movl(Temporary3, [post_increment(tr)]),
	 label(Label2),
	 movl([post_increment(Temporary1)], Temporary3),
	 movl(Temporary3, [Temporary2-0]),
	 free_temporary(Temporary3),
	 free_temporary(Temporary2),
	 cmpl([&(sda_queue_next)], Temporary1),
	 free_address_temporary(Temporary1),
	 jne(Label1),
	 movl([&(sda_queue)], [&(sda_queue_next)]),
	 label(Label3)].
# endif

# if SPARC
step -->>
	[ld([&(sda_queue)], Temporary1),
	 allocate_temporary(Temporary1),
	 cmp(Temporary1, sda_queue_next),
	 beq(Label3),
	 nop,
	 label(Label1),
	 ld([Temporary1+word(0)], Temporary2),
	 allocate_temporary(Temporary2),
	 cmp(Temporary2, hb),
	 bgeu(Label2),
	 nop,
	 st(Temporary2, [tr+word(0)]),
	 ld([Temporary2-0], Temporary3),
	 allocate_temporary(Temporary3),
	 st(Temporary3, [tr+word(1)]),
	 add(tr, word(2), tr),
	 label(Label2),
	 ld([Temporary1+word(1)], Temporary3),
	 add(Temporary1, word(2), Temporary1),
	 st(Temporary3, [Temporary2-0]),
	 free_temporary(Temporary3),
	 free_temporary(Temporary2),
	 cmp(Temporary1, sda_queue_next),
	 bne(Label1),
	 nop,
	 free_temporary(Temporary1),
	 ld([&(sda_queue)], sda_queue_next),
	 label(Label3)].
# endif

# if MIPS
step -->>
	[lw(Temporary1, &(sda_queue)),
	 allocate_temporary(Temporary1),
	 beq(Temporary1, sda_queue_next, Label3),
	 label(Label1),
	 lw(Temporary2, Temporary1+word(0)),
	 allocate_temporary(Temporary2),
	 bgeu(Temporary2, hb, Label2),
	 sw(Temporary2, tr+word(0)),
	 lw(Temporary3, Temporary2-0),
	 allocate_temporary(Temporary3),
	 sw(Temporary3, tr+word(1)),
	 addu(tr, word(2)),
	 label(Label2),
	 lw(Temporary3, Temporary1+word(1)),
	 addu(Temporary1, word(2)),
	 sw(Temporary3, Temporary2-0),
	 free_temporary(Temporary3),
	 free_temporary(Temporary2),
	 bne(Temporary1, sda_queue_next, Label1),
	 free_temporary(Temporary1),
	 lw(sda_queue_next, &(sda_queue)),
	 label(Label3)].
# endif

# if PARISC
step -->>
	[ldw([&(sda_queue)], Temporary1),
	 allocate_temporary(Temporary1),
	 ldw([&(sda_queue_next)], Temporary4),
	 allocate_temporary(Temporary4),
	 stw(Temporary1, [&(sda_queue_next)]),
	 'comb,='([Temporary4, Temporary1, Label3),
	 nop,
	 label(Label1),
	 ldwm([Temporary1+word(1)], Temporary2),
	 allocate_temporary(Temporary2),
	 'comb,>>'(hb, Temporary2, Label2),
	 nop,
	 stwm(Temporary2, [tr+word(1)]),
	 ldw([Temporary2-0], Temporary3),
	 allocate_temporary(Temporary3),
	 stwm(Temporary3, [tr+word(1)]),
	 label(Label2),
	 stw(Temporary3, [Temporary2-0]),
	 free_temporary(Temporary3),
	 free_temporary(Temporary2),
	 ldwm([Temporary1+word(1)], Temporary3),
	 'comb,<>'(Temporary4, Temporary1, Label1),
	 free_temporary(Temporary1),
	 free_temporary(Temporary4),
	 nop,
	 label(Label3)].
# endif
#endif


#if CONST_TERMS
# if SPARC
word(Tag^Label) -->>
	pointer_tag(Tag),
	is_a_label(Label),!,
	[word(Tag^Label)].

word(Source) -->>
	b_immediate_to_i1_immediate(Source, SourceImmediate), !,
	[word(SourceImmediate)].
# endif
#endif

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Utility predicates

#if SPARC
# if HEAP_ALIGN_2
align_offset( Offset, AOffset ) :-
	AOffset is Offset /\ -2. % Assumes two's complement
# else
align_offset( Offset, Offset ).
# endif
#endif


#if MC68020
scale_displacement(SourceRegister, Temporary) -->>
	[movl(SourceRegister, Temporary),
	 lsll(LOG_2_BYTES_PER_WORD, Temporary)].
#endif

#if SPARC
scale_displacement(SourceRegister, Temporary) -->>
	[sll(SourceRegister, LOG_2_BYTES_PER_WORD, Temporary)].
#endif

#if MIPS
scale_displacement(SourceRegister, Temporary) -->>
	[sll(Temporary, SourceRegister, LOG_2_BYTES_PER_WORD)].
#endif

#if PARISC
scale_displacement(SourceRegister, Temporary) -->>
	Specifier is 31 - LOG_2_BYTES_PER_WORD,
	[zdep(SourceRegister, Specifier, Specifier, Temporary)].
#endif


#if CONST_TERMS
% Define some BAM argument classification predicates

is_a_label(l(P,N)) :- proc_label(P), pos(N).
is_a_label(i(P,N)) :- proc_label(P), pos(N).
is_a_label(s(P,N)) :- proc_label(P), pos(N).
is_a_label(n(P,N)) :- proc_label(P), pos(N).
is_a_label(P)      :- proc_label(P).

proc_label(N/A) :- atom(N), nat(A).
proc_label(P) :- atom(P).

pos(N) :- integer(N), N > 0.

nat(N) :- integer(N), N >= 0.

imm(tint^I)     :- integer(I).
imm(tflt^F)     :- float(F).
imm(tatm^(N/A)) :- atom(N), nat(A).
imm(tatm^A)     :- atom(A).
imm(I)          :- integer(I).
#endif
