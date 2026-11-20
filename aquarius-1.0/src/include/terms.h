/*
 * include/terms.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "tags.h"

/*
 * Define symbol arity size in bits and mask.
 */
#if MC68020 | MIPS | SPARC | PARISC | VLSI_BAM
#define BITS_PER_SYMBOL_ARITY 8
#endif

#if MC68020 | MIPS | SPARC | PARISC
#define SYMBOL_ARITY_MASK 4080
#endif

/* Is this how BAM does it? */
#if VLSI_BAM
# define SYMBOL_ARITY_MASK 255
#endif

/*
 * NOTE: The following are for use in C code only.  They will not work in
 * Prolog.
 */

#if LANGUAGE_C

/*
 * The following macro returns the arity of a symbol
 */

# define arity(F) \
	((nonnegative) ((F) & SYMBOL_ARITY_MASK) >> BITS_PER_DENUMERABLE_TAG)

/*
 * The following macro returns the ordinal value of the atom in a symbol.
 */

# define atom(F) \
        ((nonnegative) ((F) >> \
			(BITS_PER_DENUMERABLE_TAG+BITS_PER_SYMBOL_ARITY)))

#endif
