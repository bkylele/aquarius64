/*
 * include/cpu.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

/*
 * Define word size in bytes, where a word is the storage occupied by a basic
 * Prolog datum (constant or pointer), and a byte is the smallest addressable
 * storage unit of the processor.
 */

#if MC68020 | MIPS | SPARC | PARISC
# define LOG_2_BYTES_PER_WORD 2
#endif

#if VLSI_BAM
# define LOG_2_BYTES_PER_WORD 0
#endif

/*
 * Define maximum (word) offset for register indirect with offset
 * addressing.  On the positive side, the immediate value
 * must be less than the defined value.  On the negative side, it must be
 * greater than or equal to.  This supports two's complement machines.
 */

#if MIPS
#define MAXIMUM_OFFSET 8192
#endif

#if SPARC
#define MAXIMUM_OFFSET 1024
#endif

/*
 * Define immediate value range.  On the positive side, the immediate value
 * must be less than the defined value.  On the negative side, it must be
 * greater than or equal to.  This supports two's complement machines.
 */

#if SPARC
#define MAXIMUM_IMMEDIATE 4096
#endif

/*
 * Define maximum (word) offset for MIPS branch addresses.  Technically,
 * the limit is 8191 for forward branches or 8192 for backward branches,
 * but we use a more restrictive figure to be sure reordering and macro-
 * instruction expansion by the MIPS assembler do not trouble us.
 */

#if MIPS
#define MAXIMUM_BRANCH_OFFSET 4095
#endif
