/*
 * compiler/sources/Prolog/compile_options.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Thomas W. Getzinger.
 *
 * This file defines options for the Aquarius Prolog compiler.  It specifies
 * which features should be included, excluded, or selectable in the compiler.
 * If the corresponding symbol is not defined, this means it is selectable by
 * the user.  To select it, the user must provide a :- option(xxx) or
 * :- notoption(xxx).  Actually, that's a lie.  It really varies.  We should
 * either be consistent, or document what reality is.
 */

/*
 * FLOAT_OPTION enables selection of floating point support with option(float).
 * This only makes sense if FLOAT has been defined in config.h.  If this
 * symbol is not defined, floating point support is always provided (unless
 * FLOAT is not defined, then floating pont support is not provided, ever).
 */

#if FLOAT
# define FLOAT_OPTION 1
#endif

/*
 * DEBUG_COMPILER enables the generation of code in the compiler which
 * helps debug the compiler.  For example, it enables the comment and
 * stats compiler options
 */

#if VERSION_fail
# define DEBUG_COMPILER 1
#endif

/*
 * FAIL switches from Peter's original analyzer to my analysis framework,
 * the Framework for Abstract Interpretation of Logic (FAIL).
 */

#if VERSION_fail
# define FAIL          1
# define FAIL_PRODUCT  1
#endif

% Determine if we need to rename variables for predicate entry/exit

#if FAIL_ALIASING
# if FAIL_ALIASING == 4 | FAIL_ALIASING == 5 | FAIL_ALIASING == 6
#   define FAIL_RENAME 1
# endif
#endif

/*
 * COMPLEXITY enables complexity analysis and multiple specialization.
 */

#define COMPLEXITY 0

/*
 * DEPTH_LIMIT sets the limit for the depth of unifications, before they
 * are split into simpler unifications.
 */

#define DEPTH_LIMIT 2

/*
 * FIRSTARG controls argument indexing.  If set, indexing is limited to the
 * first argument only (like the WAM); otherwise, any argument can be used.
 */

#define FIRSTARG 0

/*
 * FLAT is used to flatten switch(unify), if it is generated (currently, it
 * is not
 */

#define FLAT 1

/*
 * FUNCTOR_LIMIT specifies the arity limit for translation of functor (?).
 */

#define FUNCTOR_LIMIT 5

/*
 * HASH_SIZE specifies the minimum size that a hash table must be.  If the
 * table isn't that large, the hash instruction isn't used for indexing.
 */

#define HASH_SIZE 5

/*
 * HIGH_REG specifies the highest temporary register number.  It is used in
 * register allocation.
 */

#define HIGH_REG 300

/*
 * INLINE selects inlining of code for small procedures.  Note: it may actually
 * slow down execution.
 */

#define INLINE 0

/*
 * LOW_PERM specifies the lowest permanent register number.  It is used in
 * register allocation.
 */

#define LOW_PERM 0

/*
 * LOW_REG specifies the lowest temporary register number.  It is used in
 * register allocation and a few other places.
 */

#define LOW_REG 0

/*
 * MERGE_ADD enables merging of adda and push.
 */

/* #define MERGE_ADD 0 */

/*
 * PEEP enables peephole optimization.
 */

/* #define PEEP 1 */

/*
 * SAME_NUMBER_SOLUTIONS specifies that the resulting code should produce the
 * same number of solutions as the original Prolog code.
 */

#define SAME_NUMBER_SOLUTIONS 1

/*
 * SAME_ORDER_SOLUTIONS specifies that the resulting code should produce the
 * solutions in the same order as the original Prolog code.
 */

#define SAME_ORDER_SOLUTIONS 1

/*
 * SHORT_BLOCK specifies the length of a basic block which is considered
 * "short" during peephole optimization.
 */

#define SHORT_BLOCK 6

/*
 * SPLIT_INTEGER selects split integer tags (tpos, tneg) as opposed to 'tint'.
 */

#if VLSI_BAM
# define SPLIT_INTEGER 1
#endif

/*
 * USER_TEST_SIZE_U and USER_TEST_SIZE_T are used in controlling segmentation.
 */

#define USER_TEST_SIZE_U 1
#define USER_TEST_SIZE_T 2

/*
 * WRITE_ONCE selects 'write once' permanent registers; that is, they will
 * never be rewritten.  Disabling it causes code to be generated which isn't
 * handled by the back-end (deref(X)).
 */

#define WRITE_ONCE 1

/*
 * UNI controls generation of the unify_atomic BAM instruction.  When disabled,
 * we generate unify instructions.
 */

#define UNI 1

