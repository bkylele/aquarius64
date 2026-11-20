/*
 * include/config.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Thomas W. Getzinger.
 *
 * This file defines the configuration for Aquarius Prolog.  It specifies
 * which features should be included in the system.  This should be included
 * as the first include file in all pre-processed files.
 */

/*
 * FLOAT enables support for floating point. If your machine does not
 * have floating point support or if you do not make use of it, you might
 * consider removing this option.  This will reduce the size of the runtime
 * and slightly speed up execution.
 */

#if ! VERSION_timing && ! VLSI_BAM
# define FLOAT 1
#endif

/*
 * GC enables implicit and explicit garbage collection.  You should have
 * garbage collection in any real implementation.  This is provided to
 * perform comparisons will older versions of Aquarius, which didn't
 * support garbage collection.
 * (Note: we should separate implicit and explicit garbage collection)
 */

#if !VERSION_timing && !VLSI_BAM
#define GC 1
#endif

/*
 * HEAP_ALIGN_2 ensures that compound terms begin at an even word address on
 * the heap.  This is useful for architectures with double word loads and
 * stores.  In order to ensure this, the heap pointer should be even word
 * aligned on predicate entry.  Within a predicate, variables do not need
 * to be even word aligned, but usually will be.  Variables which are
 * aliased with structure arguments will not be aligned about half the time.
 */

#if SPARC || VLSI_BAM
#define HEAP_ALIGN_2 1
#endif

/*
 * FIRM_HEAP_ALIGN_2 does the same thing for the firm heap.  Why aren't we
 * using this for the SPARC?
 */

#if VLSI_BAM
#define FIRM_HEAP_ALIGN_2 1
#endif

/*
 * SDA enables support for steppable destructive assignment (step, steparg).
 * When included, this adds another dynamic memory region and increases the
 * size of choice points.
 */

#if !VERSION_timing
# define SDA 1
#endif

/*
 * BDA enables support for backtrackable destructive assignment (setarg).
 * When included, this can double the size of the trail stack and increse
 * execution time during trailing and untrailing.  Note: BDA support must
 * be included if SDA support is.
 */

#if !VERSION_timing || SDA
# define BDA 1
#endif

/*
 * NOFOREIGN disables support for calling foreign procedures.  With this
 * disabled, I/O support is limited and variables are printed as '_'.
 */

#if NO_OS
# define NOFOREIGN 1
#endif
/**************************************************************************
* The following are for bud.
*/
#if VERSION_bud
#define CONST_TERMS 1
#endif

/**************************************************************************
 * The following defines are for modifications to Aquarius made by Tom
 * Getzinger.  They are individually conditionalized to allow testing of
 * the impact of each change.
 */

/*
 * C_STRINGS enables the use of C style strings for atom names in the
 * initial memory image.  This should reduce the size of the .s, .o, and
 * executable image files.
 */

#if !VLSI_BAM
# define C_STRINGS 1
#endif

/*
 * BAM_MODS switches to the new BAM model.  This includes some simplifications
 * and cosmetic changes made to make the BAM a "better" instruction set and
 * changes made to allow better code generation.
 */

#if VERSION_newbam || VLSI_BAM
# define BAM_MODS 1
#endif

#if VERSION_bud
# define DEREF_WITH_MODE 1
# define YOU_WANT_A_PREDICATE_ENTRY_TRACE 1
#endif
