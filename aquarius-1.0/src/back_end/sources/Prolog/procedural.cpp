/*
 * back_end/sources/Prolog/procedural.cpp is part of Aquarius Prolog.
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

pred_info( b_aea_to_i1_register,      2, [state,dcg]).
pred_info( b_register_to_i1_register, 2, [state,dcg]).
#if MC68020
pred_info( b_aea_to_i1_address_register, 2, [state,dcg]).
#endif

pred_info( fetch_push_term_data, 2, [state]).
pred_info( store_push_term_data, 2, [state]).

pred_info( procedure,        1, [state,dcg]).
pred_info( entry,            2, [state,dcg]).
pred_info( allocate,         1, [state,dcg]).
#if CONST_TERMS
pred_info( data_label,       1, [state,dcg]).
#endif
pred_info( deallocate,       1, [state,dcg]).
pred_info( call,             1, [state,dcg]).
pred_info( return,           0, [state,dcg]).
pred_info( label,            1, [state,dcg]).
pred_info( jump,             1, [state,dcg]).
pred_info( simple_procedure, 1, [state,dcg]).
pred_info( simple_call,      1, [state,dcg]).
pred_info( simple_return,    0, [state,dcg]).
pred_info( jump_ind,         1, [state,dcg]).

% pass 1: BAM (.b) to intermediate 1
% procedural control flow instructions


#if MC68020
procedure(Procedure) -->> !,
	[procedure(Procedure)],
	( profile, !,
	    [movl(cp, [&(cp)]),
	     movl([&(initial_stack_pointer)], sp),
	     lea(Label2, at(0)),
	     allocate_temporary(at(0)),
	     jsr(mcount),
	     free_temporary(at(0)),
	     movl([&(cp)], cp),
	     data,
	     label(Label2),
	     word(0),
	     text]
	; [] ).
#endif

#if SPARC
procedure(Procedure) -->> !,
	[procedure(Procedure)],
	( profile, !,
	    [st(cp, [&(cp)]),
	     sethi(hi(Label2), t(0)),
	     allocate_temporary(t(0)),
	     call(mcount),
	     or(t(0), lo(Label2), t(0)),
	     free_temporary(t(0)),
	     bss,
	     label(Label2),
	     '.skip'(4),
	     text,
	     ld([&(cp)], cp)]
	; [] ).
#endif
	
#if MIPS | PARISC | VLSI_BAM
procedure(Procedure) -->>
	[procedure(Procedure)].
#endif


#if MC68020
entry(_Procedure, ActiveRegs) -->> !,
# if GC
	[cmpb(0, overflow),
	 jeq(Label),
	 movl(ActiveRegs, dt(0)),
	 allocate_data_temporary(dt(0)),
	 lea(Label, tcp),
	 jmp(handle_overflows),
	 free_data_temporary(dt(0)),
	 label(Label)],
# endif
	( etrace, !,
	    [movl(tatm^(Name/Arity), dt(0)),
	     allocate_data_temporary(dt(0)),
	     lea(Label2, tcp),
	     jmp(trace_procedure),
	     free_data_temporary(dt(0)),
	     label(Label2)]
	; [] ).
#endif

#if SPARC
entry(Name/Arity, ActiveRegs) -->> !,
# if GC
	[cmp(overflow, zero),
	 beq(Label),
	 sethi(hi(handle_overflows), tcp),
	 jmpl(tcp+lo(handle_overflows), tcp),
	 mov(ActiveRegs, t(0)),
	 allocate_temporary(t(0)),
	 free_temporary(t(0)),
	 label(Label)],
# endif
	( etrace, !,
	    [set(tatm^(Name/Arity), t(0)),
	     allocate_temporary(t(0)),
	     sethi(hi(trace_procedure), tcp),
	     jmpl(tcp+lo(trace_procedure), tcp),
	     nop,
	     free_temporary(t(0))]
	; [] ).
#endif
	
#if MIPS
entry(_Procedure, ActiveRegs) -->> !,
# if GC
	[beq(overflow, 0, Label),
	 li(t(0), ActiveRegs),
	 allocate_temporary(t(0)),
	 la(tcp, Label),
	 j(handle_overflows),
	 free_temporary(t(0)),
	 label(Label)],
# endif
	( etrace, !,
	    [li(t(0), tatm^(Name/Arity)),
	     allocate_temporary(t(0)),
	     la(tcp, Label2),
	     j(trace_procedure),
	     free_temporary(t(0)),
	     label(Label2)]
	; [] ).
#endif

#if PARISC
entry(_Procedure, ActiveRegs) -->> !,
# if GC
	['comb,='(overflow, zero, Label),
	 bl(handle_overflows,tcp),
	 set(ActiveRegs, t(0)),
	 allocate_temporary(t(0)),
	 free_temporary(t(0)),
	 label(Label)],
# endif
	( etrace, !,
	    [bl(trace_procedure, tcp),
	     set(tatm^(Name/Arity), t(0)),
	     allocate_temporary(t(0)),
	     free_temporary(t(0))]
	; [] ).
#endif

#if VLSI_BAM
entry(_Procedure, ActiveRegs) -->> !,
# if GC
	[cmpi(eq, overflow, 0),
	 bt(Label),
	 ldi(ActiveRegs, t(0)),
	 allocate_temporary(t(0)),
	 rd(pc, tcp),
	 jmp(handle_overflows),
	 free_temporary(t(0)),
	 label(Label)],
# endif
	( etrace, !,
	    [ldi(tatm^(Name/Arity), t(0)),
	     allocate_temporary(t(0)),
	     rd(pc, tcp),
	     jmp(trace_procedure),
	     free_temporary(t(0))]
	; [] ).
#endif


#if MC68020
allocate(NumberOfPermanents) -->>
	[movl(e, Temporary),
	 allocate_temporary(Temporary),
	 cmpl(e, b),
	 jls(Label),
	 movl(b, e),
	 label(Label),
	 addl(word(NumberOfPermanents), e),
	 movl(Temporary, [post_increment(e)]),
	 free_temporary(Temporary),
	 movl(cp, [post_increment(e)])].
#endif

#if SPARC
allocate(NumberOfPermanents) -->>
	{ Space is NumberOfPermanents + (NumberOfPermanents /\ 1) + 2 },
	[cmp(b, e),
	 bleu(Label),
	 mov(e, Temporary),
	 allocate_temporary(Temporary),
	 mov(b, e),
	 label(Label),
	 add(e, word(Space), e),
	 st(Temporary, [e-word(2)]),
	 free_temporary(Temporary),
	 st(cp, [e-word(1)])].
#endif

#if MIPS
allocate(NumberOfPermanents) -->>
	[noreorder,
	 bltu(b, e, Label),
	 move(Temporary, e),
	 allocate_temporary(Temporary),
	 reorder,
	 move(e, b),
	 label(Label),
	 sw(Temporary, e+(word(NumberOfPermanents)+word(0))),
	 free_temporary(Temporary),
	 sw(cp, e+(word(NumberOfPermanents)+word(1))),
	 addu(e, word(NumberOfPermanents)+word(2))].
#endif

#if PARISC
allocate(NumberOfPermanents) -->>
	[copy(e, Temporary),
	 allocate_temporary(Temporary),
	 'comclr,>>='(e, b, zero),
	 copy(b, e),
	 addi(word(NumberOfPermanents), e, e),
	 stwm(Temporary, [e+word(1)]),
	 free_temporary(Temporary),
	 stwm(cp, [e+word(1)])].
#endif

#if VLSI_BAM
allocate(NumberOfPermanents) -->>
	{ Space is NumberOfPermanents + (NumberOfPermanents /\ 1) },
	[mov(e, Temporary),
	 allocate_temporary(Temporary),
	 umax(b, e, e),
	 addi(e, word(Space), e),
	 pushd(Temporary/cp, e),
	 free_temporary(Temporary)].
#endif


#if MC68020
deallocate(_) -->>
	[movl([e-word(1)], cp),
	 movl([e-word(2)], e)].
#endif

#if SPARC
deallocate(_) -->>
	[ld([e-word(1)], cp),
	 ld([e-word(2)], e)].
#endif

#if MIPS
deallocate(_) -->>
	[lw(cp, e-word(1)),
	 lw(e, e-word(2))].
#endif

#if PARISC
deallocate(_) -->>
	[ldw([e-word(1)], cp),
	 ldw([e-word(2)], e)].
#endif

#if VLSI_BAM
deallocate(_) -->>
	[ldd(e-word(2), e/cp].
#endif


#if MC68020
call(Procedure) -->>
	[lea(Label, cp),
	 jmp(Procedure),
	 label(Label)].
#endif

#if SPARC
call(Procedure) -->>
	[call(Procedure),
	 nop].
#endif

#if MIPS
call(Procedure) -->>
	[jal(Procedure)].
#endif

#if PARISC
call(Procedure) -->>
	[bl(Procedure,cp),
	 nop].
#endif

#if VLSI_BAM
call(Procedure) -->>
	[call(Procedure)].
#endif


#if MC68020
return -->>
	[jmp([cp])].
#endif

#if SPARC
return -->>
	[jmp(cp+8),
	 nop].
#endif

#if MIPS
return -->>
	[j(cp)].
#endif

#if PARISC
return -->>
	[bv(cp),
	 nop].
#endif

#if VLSI_BAM
return -->>
	[jmpr(cp+word(1))].
#endif


#if MC68020 | VLSI_BAM
label(Label) -->>
	[label(Label)].
#endif

#if SPARC
label(Label) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [add(h, word(HOffset), h)]
	; []
	),
	[label(Label)].
#endif

#if MIPS
label(Label) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [addu(h, word(HOffset))]
	; []
	),
	[label(Label)].
#endif

#if PARISC
label(Label) -->>
	[label(Label)].
#endif


#if CONST_TERMS
# if MC68020 | VLSI_BAMs
data_label(Label) -->>
#  if HEAP_ALIGN_2
	[align(8)],
#  else
	[align(4)],
#  endif
	[label(Label)].
# endif

# if SPARC
data_label(Label) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [add(h, word(HOffset), h)]
	; []
	),
#  if HEAP_ALIGN_2
	[align(8)],
#  else
	[align(4)],
#  endif
	[label(Label)].
# endif

# if MIPS
data_label(Label) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [addu(h, word(HOffset))]
	; []
	),
#  if HEAP_ALIGN_2
	[align(8)],
#  else
	[align(4)],
#  endif
	[label(Label)].
# endif

# if PARISC
data_label(Label) -->>
#  if HEAP_ALIGN_2
	[align(8)],
#  else
	[align(4)],
#  endif
	[label(Label)].
# endif
#endif


#if MC68020
jump(Address) -->>
	[jmp(Address)].
#endif

#if SPARC
jump(Address) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [add(h, word(HOffset), h)]
	; []
	),
	[ba(Address),nop].
#endif

#if MIPS
jump(Address) -->>
	( fetch_push_term_data(HOffset, Size), Size > 0, !,
	  Size1 is Size-HOffset,
	  store_push_term_data(0, Size1),
	  [addu(h, word(HOffset))]
	; []
	),
	[j(Address)].
#endif

#if PARISC
jump(Address) -->>
	[b(Address),
	 nop].
#endif

#if VLSI_BAM
jump(Addres) -->>
	[jmp(Address)].
#endif


#if MC68020
jump_ind(Source) -->>
	b_aea_to_i1_address_register(Source, SourceRegister),
	[jmp([SourceRegister]),
	 maybe_free_address_temporary(SourceRegister)].
#endif

#if SPARC
jump_ind(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[jmp(SourceRegister),
	 maybe_free_temporary(SourceRegister),
	 nop].
#endif

#if MIPS
jump_ind(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[j(SourceRegister),
	 maybe_free_temporary(SourceRegister)].
#endif

#if PARISC
jump_ind(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[bv(SourceRegister),
	 maybe_free_temporary(SourceRegister),
	 nop].
#endif

#if VLSI_BAM
jump_ind(Source) -->>
	b_aea_to_i1_register(Source, SourceRegister),
	[jmp(SourceRegister),
	 maybe_free_temporary(SourceRegister)].
#endif


simple_procedure(Procedure) -->>
	[simple_procedure(Procedure)].


#if MC68020
simple_call(Procedure) -->>
	[lea(Label, tcp),
	 jmp(Procedure),
	 label(Label)].
#endif

#if SPARC
simple_call(Procedure) -->>
	[sethi(hi(Procedure), tcp),
	 jmpl(tcp+lo(Procedure), tcp),
	 nop].
#endif

#if MIPS
simple_call(Procedure) -->>
	[la(tcp, Label),
	 j(Procedure),
	 label(Label)].
#endif

#if PARISC
simple_call(Procedure) -->>
	[bl(Procedure,tcp),
	 nop].
#endif

#if VLSI_BAM
simple_call(Procedure) -->>
	[rd(pc, tcp),
	 jmp(Procedure)].
#endif


#if MC68020
simple_return -->>
	[jmp([tcp])].
#endif

#if SPARC
simple_return -->>
	[jmp(tcp+8),
	 nop].
#endif

#if MIPS
simple_return -->>
	[j(tcp)].
#endif

#if PARISC
simple_return -->>
	[bv(tcp),
	 nop].
#endif

#if VLSI_BAM
simple_return -->>
	[jmpr(tcp+word(2))].
#endif
