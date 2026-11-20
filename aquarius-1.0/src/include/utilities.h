/*
 * include/utilities.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#define maximum(X1, X2) (((X1) > (X2)) ? (X1) : (X2))
#define minimum(X1, X2) (((X1) < (X2)) ? (X1) : (X2))

#if HEAP_ALIGN_2 || FIRM_HEAP_ALIGN_2

/*
 * The following two functions (even and odd) test an address to see if it is
 * even or odd word aligned, respectively.
 */

#define ALIGN_MASK ( (1 << (1+LOG_2_BYTES_PER_WORD)) - 1 )

#define even(X)	((((unsigned) (X)) & ALIGN_MASK) == 0)
#define odd(X)	((((unsigned) (X)) & ALIGN_MASK) != 0)

/*
 * The following function provides the correct word alignment to a word
 * count.
 */

#define align(X) ( ( (unsigned) (X) + 1 ) & -2 )

#else

#define align(X) ( X )

#endif
