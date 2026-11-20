/*
 * include/types.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

/*
 * Define mnemonic types.
 */
#if LANGUAGE_C
 typedef char byte;
 typedef int enumeration;
 typedef int nonnegative;
 typedef float nonnegative_float;
 typedef char *string;
 typedef unsigned word;
#endif

/*
 * Define enumeration type primitives.
 */
#if LANGUAGE_C
# define	pred(X) ((X)-1) /* no bound check; assume appropriate use */
# define	succ(X) ((X)+1) /* no bound check; assume appropriate use */
#endif

/*
 * Define boolean type.
 */
#if LANGUAGE_C
 typedef enumeration boolean;
# define	FALSE 0
# define	TRUE  1
# define	CARD_BOOLEAN 2
#endif

/*
 * Define static_section type.
 */
#if LANGUAGE_C
 typedef enumeration static_section;
#endif
#define	OFFBOARD_REGISTERS 0
#define	NAME_HASH_TABLE    1
#define	REF_ID_HASH_TABLE  2
#define	CARD_STATIC_SECTION 3

/*
 * Define dynamic_section type.
 */
#if LANGUAGE_C
 typedef enumeration dynamic_section;
#endif
#define	FIRM_HEAP   0
#define	SYSTEM_HEAP 1
#define	ATOM_TABLE  2
#define	HEAP	    3
#define	TRAIL	    4
#define	STACK	    5
#if SDA
#define	SDA_QUEUE   6
#define CARD_DYNAMIC_SECTION 7
#else
#define CARD_DYNAMIC_SECTION 6
#endif

#if LANGUAGE_C

/*
 * Define dynamic_section_set type and primitives.  Assume
 * CARD_DYNAMIC_SECTION <= bits per word.
 */
typedef word dynamic_section_set;
#define	EMPTY_DYNAMIC_SECTION_SET 0
#define	singletonDynamicSectionSet(DS)		  (1<<(DS))
#define	dynamicSectionSetUnion(DSS1, DSS2)	  ((DSS1) | (DSS2))
#define	dynamicSectionSetIntersection(DSS1, DSS2) ((DSS1) & (DSS2))

/*
 * Define location type.
 */
typedef word *location;

/*
 * Define static_section_descriptor type.
 */
typedef struct {
  location	      first;
  nonnegative	      size;
  dynamic_section_set fan_out;
  string	      name;
} static_section_descriptor;

/*
 * Define heap_auxiliary_descriptor, stack_auxiliary_descriptor and
 * dynamic_section_descriptor types.
 */
typedef struct {
  location hb;
} heap_auxiliary_descriptor;

typedef struct {
  location e0;
  location e;
  location b0;
  location b;
} stack_auxiliary_descriptor;

typedef struct {
  location			       first;
  nonnegative			       size;
  location			       next;
  nonnegative			       margin;
  nonnegative_float		       expansion_factor;
  dynamic_section_set		       fan_out;
#if GC
  nonnegative                          gc_count;
  nonnegative                          gc_bytes;
  nonnegative                          gc_time;
  nonnegative                          ov_count;
  nonnegative                          ov_time;
#endif
  string			       name;
  union {
     heap_auxiliary_descriptor *heap;
    stack_auxiliary_descriptor *stack;
  }				       auxiliary_descriptor;
} dynamic_section_descriptor;

/*
 * Define vector_descriptor type.  WARNING: routine
 * '@ c_vector_descriptor_address_to_prolog_list'/2
 * (library/sources/<CPU>/foreign.cpp) assumes this
 * definition; it does not consult this file.
 */
typedef struct {
  nonnegative	     count;
  union {
    string *strings;
  }		     vector;
} vector_descriptor;

/*
 * Define statistics_type type.
 */
typedef enumeration statistics_type;
#endif

#define	STATS_RUNTIME            0
#define STATS_TOTAL_MEMORY       1
#define STATS_MEMORY             2
#define STATS_GARBAGE_COLLECTION 3
#define STATS_TOTAL_OVERFLOW     4
#define STATS_OVERFLOW           5

