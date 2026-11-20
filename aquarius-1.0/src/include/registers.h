/*
 * include/registers.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

/*
 * Define register assignments.  WARNING: changing register assignments may
 * break macro call_c/[2,3] (back_end/sources/Prolog/macros.cpp) or routine
 * '@ call_c'/4 (library/sources/<CPU>/foreign.cpp), which handle registers
 * according to conventions governing linkage to routines written in C.
 *
 * WARNING: In order for the peephole optimizer (back_end/sources/Prolog/
 * peephole.cpp) to work correctly, it must be aware of the forms of register
 * names.  Also, there should be no aliases.  Earlier, register used when
 * calling foreign (C) routines had new names.  This is now handled
 * by defining the intemediate register names to be used when calling C.
 */

#if MC68020
#define MAXIMUM_ONBOARD_ARGUMENT_REGISTER 2

#if HPUX
#define		       DT0_REGISTER '%d0'
#define		       DT1_REGISTER '%d1'
#define		       DT2_REGISTER '%d2'
#if GC
#define		  OVERFLOW_REGISTER '%d3'
#endif
#define			R0_REGISTER '%d4'
#define			R1_REGISTER '%d5'
#define			R2_REGISTER '%d6'
#define			HB_REGISTER '%d7'
#define		       AT0_REGISTER '%a0'
#define	OFFBOARD_REGISTERS_REGISTER '%a1'
#define			 H_REGISTER '%a2'
#define			TR_REGISTER '%a3'
#define			 B_REGISTER '%a4'
#define		       TCP_REGISTER '%a5'
#define			 E_REGISTER '%a6'
#define			CP_REGISTER '%a7'
#define			SP_REGISTER '%a7'
#define			F0_REGISTER '%fp0'
#define			F1_REGISTER '%fp1'
#define			F2_REGISTER '%fp2'
#define			F3_REGISTER '%fp3'
#define			F4_REGISTER '%fp4'
#define			F5_REGISTER '%fp5'
#define			F6_REGISTER '%fp6'
#define			F7_REGISTER '%fp7'
#endif
#if SUNOS
#define		       DT0_REGISTER d0
#define		       DT1_REGISTER d1
#define		       DT2_REGISTER d2
#if GC
#define		  OVERFLOW_REGISTER d3
#endif
#define			R0_REGISTER d4
#define			R1_REGISTER d5
#define			R2_REGISTER d6
#define			HB_REGISTER d7
#define		       AT0_REGISTER a0
#define	OFFBOARD_REGISTERS_REGISTER a1
#define			 H_REGISTER a2
#define			TR_REGISTER a3
#define			 B_REGISTER a4
#define		       TCP_REGISTER a5
#define			 E_REGISTER a6
#define			CP_REGISTER a7
#define			SP_REGISTER a7
#define			F0_REGISTER fp0
#define			F1_REGISTER fp1
#define			F2_REGISTER fp2
#define			F3_REGISTER fp3
#define			F4_REGISTER fp4
#define			F5_REGISTER fp5
#define			F6_REGISTER fp6
#define			F7_REGISTER fp7
#endif

#if HPUX
#define OVERFLOW_REGISTER_NUMBER 3
#endif

#define		    RETURN_REGISTER dt(0)

#endif

#if SPARC
#define MAXIMUM_ONBOARD_ARGUMENT_REGISTER 11

#define                  Y_REGISTER '%y'
#define               ZERO_REGISTER '%g0'
#if GC
#define           OVERFLOW_REGISTER '%g1'
#endif
#define                 R0_REGISTER '%g2'
#define                 R1_REGISTER '%g3'
#define                 R2_REGISTER '%g4'
#define                 R3_REGISTER '%g5'
#define                 R4_REGISTER '%g6'
#define                 R5_REGISTER '%g7'
#define                 R6_REGISTER '%i0'
#define                 R7_REGISTER '%i1'
#define                 R8_REGISTER '%i2'
#define                 R9_REGISTER '%i3'
#define                R10_REGISTER '%i4'
#define                R11_REGISTER '%i5'
/* Note: %i6 is the frame pointer and %i7 is some kind of return address */
#if SDA
#define     SDA_QUEUE_NEXT_REGISTER '%l0'
#endif
#define                  E_REGISTER '%l1'
#define                  B_REGISTER '%l2'
#define                 HB_REGISTER '%l3'
#define                  H_REGISTER '%l4'
#define                 TR_REGISTER '%l5'
#define                TCP_REGISTER '%l6'
#define OFFBOARD_REGISTERS_REGISTER '%l7'
#define                 T0_REGISTER '%o0'
#define                 T1_REGISTER '%o1'
#define                 T2_REGISTER '%o2'
#define                 T3_REGISTER '%o3'
#define                 T4_REGISTER '%o4'
#define                 T5_REGISTER '%o5'
#define                 SP_REGISTER '%sp'
#define                 CP_REGISTER '%o7'
#define			F0_REGISTER '%f0'
#define			F1_REGISTER '%f2'
#define			F2_REGISTER '%f4'
#define			F3_REGISTER '%f6'
#define			F4_REGISTER '%f8'
#define			F5_REGISTER '%f10'
#define			F6_REGISTER '%f12'
#define			F7_REGISTER '%f14'
#define			F8_REGISTER '%f16'
#define			F9_REGISTER '%f18'
#define		       F10_REGISTER '%f20'
#define		       F11_REGISTER '%f22'
#define		       F12_REGISTER '%f24'
#define		       F13_REGISTER '%f26'
#define		       F14_REGISTER '%f28'
#define		       F15_REGISTER '%f30'

#define		    RETURN_REGISTER t(0)
#define               ARG0_REGISTER t(0)
#define               ARG1_REGISTER t(1)
#define               ARG2_REGISTER t(2)
#define               ARG3_REGISTER t(3)
#define               ARG4_REGISTER t(4)
#define               ARG5_REGISTER t(5)
#endif

#if MIPS
#define	MAXIMUM_ONBOARD_ARGUMENT_REGISTER 7

#define		      TVAR_REGISTER '$0'
#define			AT_REGISTER '$at'
#define			T0_REGISTER '$2'
#define			T1_REGISTER '$3'
#define		      TLST_REGISTER '$4'
#define		      TSTR_REGISTER '$5'
#define		      TFLT_REGISTER '$6'
#define		      TINT_REGISTER '$7'
#define			T2_REGISTER '$8'
#define		      TATM_REGISTER '$9'
#define			R0_REGISTER '$10'
#define			R1_REGISTER '$11'
#define			R2_REGISTER '$12'
#define			R3_REGISTER '$13'
#define			R4_REGISTER '$14'
#define			R5_REGISTER '$15'
#define OFFBOARD_REGISTERS_REGISTER '$16'
#define			HB_REGISTER '$17'
#define			 H_REGISTER '$18'
#if SDA
#define	    SDA_QUEUE_NEXT_REGISTER '$19'
#endif
#define			TR_REGISTER '$20'
#define			 B_REGISTER '$21'
#define		       TCP_REGISTER '$22'
#if GC
#define		  OVERFLOW_REGISTER '$23'
#endif
#define		        R6_REGISTER '$24'
#define		        R7_REGISTER '$25'
#define			SP_REGISTER '$sp'
#define			 E_REGISTER '$30'
#define			CP_REGISTER '$31'
#define			F0_REGISTER '$f0'
#define			F1_REGISTER '$f2'
#define			F2_REGISTER '$f4'
#define			F3_REGISTER '$f6'
#define			F4_REGISTER '$f8'
#define			F5_REGISTER '$f10'
#define			F6_REGISTER '$f12'
#define			F7_REGISTER '$f14'
#define			F8_REGISTER '$f16'
#define			F9_REGISTER '$f18'
#define		       F10_REGISTER '$f20'
#define		       F11_REGISTER '$f22'
#define		       F12_REGISTER '$f24'
#define		       F13_REGISTER '$f26'
#define		       F14_REGISTER '$f28'
#define		       F15_REGISTER '$f30'

#define              H_REGISTER_NUMBER 18
#if SDA
#define SDA_QUEUE_NEXT_REGISTER_NUMBER 19
#endif
#define             TR_REGISTER_NUMBER 20
#define              B_REGISTER_NUMBER 21
#if GC
#define       OVERFLOW_REGISTER_NUMBER 23
#endif
#define              E_REGISTER_NUMBER 30

#define		    RETURN_REGISTER t(0)
#define		      ARG0_REGISTER tag(tlst)
#define		      ARG1_REGISTER tag(tstr)
#define		      ARG2_REGISTER tag(tflt)
#define		      ARG3_REGISTER tag(tint)

#endif

#if PARISC
#define MAXIMUM_ONBOARD_ARGUMENT_REGISTER 11

#define               ZERO_REGISTER '%r0'
#define          IMMEDIATE_REGISTER '%r1'
#define                 R0_REGISTER '%r2'
#define                 R1_REGISTER '%r3'
#define                 R2_REGISTER '%r4'
#define                 R3_REGISTER '%r5'
#define                 R4_REGISTER '%r6'
#define                 R5_REGISTER '%r7'
#define                 R6_REGISTER '%r8'
#define                 R7_REGISTER '%r9'
#define                 R8_REGISTER '%r10'
#define                 R9_REGISTER '%r11'
#define                R10_REGISTER '%r12'
#define                R11_REGISTER '%r13'
#if SDA
#define     SDA_QUEUE_NEXT_REGISTER '%r14'
#endif
#define                  E_REGISTER '%r15'
#define                  B_REGISTER '%r16'
#define                 HB_REGISTER '%r17'
#define                  H_REGISTER '%r18'
#define                 TR_REGISTER '%r19'
#define                TCP_REGISTER '%r20'
#define OFFBOARD_REGISTERS_REGISTER '%r21'
#define                 T0_REGISTER '%r22'
#define                 T1_REGISTER '%r23'
#define                 T2_REGISTER '%r24'
#define                 T3_REGISTER '%r25'
#define                 T4_REGISTER '%r26'
#define                 T5_REGISTER '%r27'
#define                 SP_REGISTER '%r28'
#define                 CP_REGISTER '%r29'
#if GC
#define           OVERFLOW_REGISTER '%r30'
#endif
#define			F0_REGISTER '%fr0l'
#define			F1_REGISTER '%fr1l'
#define			F2_REGISTER '%fr2l'
#define			F3_REGISTER '%fr3l'
#define			F4_REGISTER '%fr4l'
#define			F5_REGISTER '%fr5l'
#define			F6_REGISTER '%fr6l'
#define			F7_REGISTER '%fr7l'
#define			F8_REGISTER '%fr8l'
#define			F9_REGISTER '%fr9l'
#define		       F10_REGISTER '%fr10l'
#define		       F11_REGISTER '%fr11l'
#define		       F12_REGISTER '%fr12l'
#define		       F13_REGISTER '%fr13l'
#define		       F14_REGISTER '%fr14l'
#define		       F15_REGISTER '%fr15l'

#define    OVERFLOW_REGISTER_NUMBER 30
#define		    RETURN_REGISTER t(0)
#define               ARG0_REGISTER t(0)
#define               ARG1_REGISTER t(1)
#define               ARG2_REGISTER t(2)
#define               ARG3_REGISTER t(3)
#define               ARG4_REGISTER t(4)
#define               ARG5_REGISTER t(5)
#endif

#if VLSI_BAM
#define MAXIMUM_ONBOARD_ARGUMENT_REGISTER 15

#define                 R0_REGISTER 'r(0)'
#define                 R1_REGISTER 'r(1)'
#define                 R2_REGISTER 'r(2)'
#define                 R3_REGISTER 'r(3)'
#define                 R4_REGISTER 'r(4)'
#define                 R5_REGISTER 'r(5)'
#define                 R6_REGISTER 'r(6)'
#define                 R7_REGISTER 'r(7)'
#define                 R8_REGISTER 'r(8)'
#define                 R9_REGISTER 'r(9)'
#define                R10_REGISTER 'r(10)'
#define                R11_REGISTER 'r(11)'
#define                R12_REGISTER 'r(12)'
#define                R13_REGISTER 'r(13)'
#define                R14_REGISTER 'r(14)'
#define                R15_REGISTER 'r(15)'
#if SDA
#define     SDA_QUEUE_NEXT_REGISTER 'r(25)'
#endif
/* Note: the following is from the Old VLSI-BAM system.  We might want to */
/* change this */
#define                  E_REGISTER 'r(30)'
#define                  B_REGISTER 'r(27)'
#define                 HB_REGISTER 'r(23)'
#define                  H_REGISTER 'r(29)'
#define                 TR_REGISTER 'r(28)'
#define                TCP_REGISTER 'r(24)'
#define OFFBOARD_REGISTERS_REGISTER 'r(22)'
#define                 T0_REGISTER 'r(16)'
#define                 T1_REGISTER 'r(17)'
#define                 T2_REGISTER 'r(18)'
#define                 T3_REGISTER 'r(19)'
#define                 T4_REGISTER 'r(20)'
#define                 T5_REGISTER 'r(21)'
#if GC
#define           OVERFLOW_REGISTER 'r(26)'
#endif

#define    OVERFLOW_REGISTER_NUMBER 26
#endif
