/*
 * include/tags.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

/*
 * Define tag sizes in bits, masks and values.
 */
#if MC68020 | MIPS | SPARC | PARISC
# define BITS_PER_POINTER_TAG     2
# if FLOAT
#  define BITS_PER_FLOAT_TAG      3
# endif
# define BITS_PER_DENUMERABLE_TAG 4

# define POINTER_TAG_MASK      3
# define NOT_POINTER_TAG_MASK  -4
# if FLOAT
#  define FLOAT_TAG_MASK        7
#  define NOT_FLOAT_TAG_MASK   -8
# endif
# define DENUMERABLE_TAG_MASK 15

#define TVAR  0
#define TLST  1
#define TSTR  2
#if FLOAT
#define TFLT  3
#endif
#define TINT  7
#define TATM 15

#define TATM_NIL TATM

#define NOT_POINTER_TAG 3
#if FLOAT
#define NOT_FLOAT_TAG   7
#endif
#endif

#if SPARC
#define MAXIMUM_IMM_TINT ( MAXIMUM_IMMEDIATE >> BITS_PER_DENUMERABLE_TAG )
#endif

/*
 * NOTE: The following are for use in C code only.  They will not work in
 * Prolog.
 */

#if LANGUAGE_C

/*
 * The following macros test tagged values to determine their data type.
 */


# define isAtomic(T) (((T) & POINTER_TAG_MASK) == NOT_POINTER_TAG)

# if !VLSI_BAM
#  define IS_A_POINTER(X) ( ( (X) & NOT_POINTER_TAG ) != NOT_POINTER_TAG )
# endif

# define isSymbol(F) (((F) & DENUMERABLE_TAG_MASK) == TATM)

/*
 * The following macro converts a tagged pointer into an untagged pointer.
 */

# define referenceLocation(T) \
	((location) (((T) >> BITS_PER_POINTER_TAG) << BITS_PER_POINTER_TAG))

/*
 * The following macros convert untagged pointers into tagged pointers with
 * the indicated tags.
 */

# define var(L)	     ((word) (L)+TVAR)
# define cons(L)	     ((word) (L)+TLST)
# define structure(L) ((word) (L)+TSTR)

/*
 * The following macro converts an untagged integer into a tagged integer.
 */

# define tagged_integer(O) (((O) << BITS_PER_DENUMERABLE_TAG)+TINT)

#endif
