/*
 * include/memory.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

/*
 * Define static section (word) sizes.  WARNING: the back-end assumes offboard
 * registers and name hash table sizes; it does not consult this file.
 */
#define	OFFBOARD_REGISTERS_SIZE		   320 /* 2^5 + 2^5 + 2^8 */
#define	   NAME_HASH_TABLE_SIZE		  1024 /* 2^10            */
#define	   NAME_HASH_TABLE_SIZE_MINUS_1	  1023 /* for hashing	*/
#define	 REF_ID_HASH_TABLE_SIZE		   256 /* 2^8             */
#define  REF_ID_HASH_TABLE_SIZE_MINUS_1    255 /* for hashing	*/
#define             C_HEAP_SIZE         100000

/*
 * Define default dynamic section (word) initial sizes.  Definitions for
 * RISC/os are adjusted by offsets of 2^11 to take maximum advantage of
 * the 2^16 byte direct-mapped data cache of an M/2000-8 at Berkeley.
 * The numbers are rather ad hoc.
 */
#if MC68020 | SPARC | ULTRIX | PARISC
#define   FIRM_HEAP_DEFAULT_INITIAL_SIZE  80000
#define SYSTEM_HEAP_DEFAULT_INITIAL_SIZE  30000
#define  ATOM_TABLE_DEFAULT_INITIAL_SIZE   2000
#define        HEAP_DEFAULT_INITIAL_SIZE 150000
#if SDA
#define   SDA_QUEUE_DEFAULT_INITIAL_SIZE  15000
#endif
#define       TRAIL_DEFAULT_INITIAL_SIZE  40000
#define       STACK_DEFAULT_INITIAL_SIZE  40000
#endif

#if RISCOS
#define   FIRM_HEAP_DEFAULT_INITIAL_SIZE  264192 /* 2^18 + 2^11 */
#define SYSTEM_HEAP_DEFAULT_INITIAL_SIZE  264192 /* 2^18 + 2^11 */
#define  ATOM_TABLE_DEFAULT_INITIAL_SIZE   67584 /* 2^16 + 2^11 */
#define        HEAP_DEFAULT_INITIAL_SIZE 2099200 /* 2^21 + 2^12 */
#if SDA
#define   SDA_QUEUE_DEFAULT_INITIAL_SIZE   34816 /* 2^15 + 2^11 */
#endif
#define       TRAIL_DEFAULT_INITIAL_SIZE  526336 /* 2^19 + 2^11 */
#define       STACK_DEFAULT_INITIAL_SIZE  262144 /* 2^18        */
#endif

/*
 * Define default dynamic section (word) margins.  These numbers too are
 * rather ad hoc.
 */
#if MC68020 | SPARC | ULTRIX | PARISC
#define   FIRM_HEAP_DEFAULT_MARGIN  40000
#define SYSTEM_HEAP_DEFAULT_MARGIN  10000
#define  ATOM_TABLE_DEFAULT_MARGIN    500
#define        HEAP_DEFAULT_MARGIN  75000
#if SDA
#define   SDA_QUEUE_DEFAULT_MARGIN   5000
#endif
#define       TRAIL_DEFAULT_MARGIN  20000
#define       STACK_DEFAULT_MARGIN  20000
#endif

#if RISCOS
#define   FIRM_HEAP_DEFAULT_MARGIN  65536 /* 2^16 */
#define SYSTEM_HEAP_DEFAULT_MARGIN  65536 /* 2^16 */
#define  ATOM_TABLE_DEFAULT_MARGIN   8192 /* 2^13 */
#define        HEAP_DEFAULT_MARGIN 262144 /* 2^18 */
#if SDA
#define   SDA_QUEUE_DEFAULT_MARGIN   8192 /* 2^13 */
#endif
#define       TRAIL_DEFAULT_MARGIN  65536 /* 2^16 */
#define       STACK_DEFAULT_MARGIN  65536 /* 2^16 */
#endif

/*
 * Define default dynamic section expansion_factors.  These numbers are
 * yet more ad hoc.
 */
#define	  FIRM_HEAP_DEFAULT_EXPANSION_FACTOR 0.25
#define	SYSTEM_HEAP_DEFAULT_EXPANSION_FACTOR 0.25
#define	 ATOM_TABLE_DEFAULT_EXPANSION_FACTOR 0.25
#define	       HEAP_DEFAULT_EXPANSION_FACTOR 0.25
#if SDA
#define	  SDA_QUEUE_DEFAULT_EXPANSION_FACTOR 0.25
#endif
#define	      TRAIL_DEFAULT_EXPANSION_FACTOR 0.25
#define	      STACK_DEFAULT_EXPANSION_FACTOR 0.25

/*
 * Define default (word) garbage collection margins.  Failure to reclaim
 * at least this many words makes the overflow handler expand the section.
 */
#if MC68020 | SPARC | ULTRIX | PARISC
#define FIRM_HEAP_DEFAULT_GC_MARGIN  20000
#define      HEAP_DEFAULT_GC_MARGIN 100000
#define     TRAIL_DEFAULT_GC_MARGIN  20000
#endif

#if RISCOS
#define	FIRM_HEAP_DEFAULT_GC_MARGIN  65536 /* 2^16 */
#define	     HEAP_DEFAULT_GC_MARGIN 524288 /* 2^19 */
#define	    TRAIL_DEFAULT_GC_MARGIN 131072 /* 2^17 */
#endif

/*
 * Define adjustment factors.  When the size of the (back-end) initial
 * firm heap, system heap or atom table exceeds the size minus margin
 * of the firm heap, system heap or atom table, by default or command
 * line argument, the section size is reset to the (back-end) initial
 * section size plus this factor times the section margin.
 */
#define	  FIRM_HEAP_ADJUSTMENT_FACTOR 2
#define	SYSTEM_HEAP_ADJUSTMENT_FACTOR 2
#define	 ATOM_TABLE_ADJUSTMENT_FACTOR 2

/*
 * Define default overflow check frequency.  Nominal units are (checks) per
 * (process-time) second.  Values greater than 100 are probably unrealistic
 * because system clock ticks are too coarse.
 */
#define	DEFAULT_OVERFLOW_CHECK_FREQUENCY 100

/*
 * Define input and output stream buffer size.
 */
#define STREAM_BUFFER_SIZE_IN_BYTES 8192

/*
 * Define offboard register (word) offsets.
 */
#define	       NAME_HASH_TABLE_OFFSET  0
#define		    ATOM_TABLE_OFFSET  1
#define		    ATOM_COUNT_OFFSET  2
#define	      SYSTEM_HEAP_NEXT_OFFSET  3
#define		FIRM_HEAP_NEXT_OFFSET  4
#define	     REF_ID_HASH_TABLE_OFFSET  5
#define	      INTEGER_KEY_TREE_OFFSET  6
#define		   STREAM_LIST_OFFSET  7
#define		 TERMINAL_LIST_OFFSET  8
#define	  CURRENT_INPUT_STREAM_OFFSET  9
#define	 CURRENT_OUTPUT_STREAM_OFFSET 10
#define			 CLOCK_OFFSET 11
#define	       CALL_BLOCK_FREE_OFFSET 12
#define	REF_ID_HASH_BLOCK_FREE_OFFSET 13
#define	     CLAUSE_BLOCK_FREE_OFFSET 14
#define	     RECORD_BLOCK_FREE_OFFSET 15
#define	     STREAM_BLOCK_FREE_OFFSET 16
#define	      STATE_BLOCK_FREE_OFFSET 17
#define	   TERMINAL_BLOCK_FREE_OFFSET 18
#define		   TOP_LEVEL_B_OFFSET 19
#define			    U0_OFFSET 28
#define			    U1_OFFSET 29
#define			    U2_OFFSET 30
#define			    U3_OFFSET 31
#define			    HB_OFFSET 32
#define			     H_OFFSET 33
#define			    TR_OFFSET 34
#define			     E_OFFSET 35
#define			     B_OFFSET 36
#define			    CP_OFFSET 37
#define                    TCP_OFFSET 38
#if GC
#define		PROLOG_CONTEXT_OFFSET 39
#endif
#define	 INITIAL_STACK_POINTER_OFFSET 40
#if SDA
#define		     SDA_QUEUE_OFFSET 41
#define		SDA_QUEUE_NEXT_OFFSET 42
#endif
#define               OVERFLOW_OFFSET 43
/* Some space is left for expansion? */
#define			    R0_OFFSET 64

/*
 * Define environment (word) offsets.  WARNING: the back-end assumes
 * environment structure; it does not (always) use these offsets.
 */
#define	ENVIRONMENT_CP_OFFSET		  1
#define	ENVIRONMENT_E_OFFSET		  2
#define	ENVIRONMENT_LAST_PERMANENT_OFFSET 3

/*
 * Define choice point (word) offsets.  WARNING: the back-end assumes
 * choice point structure; it does not (always) use these offsets.
 */
#define	CHOICE_POINT_RETRY_ADDRESS_OFFSET  1
#define	CHOICE_POINT_B_OFFSET		   2
#define	CHOICE_POINT_CP_OFFSET		   3
#define	CHOICE_POINT_E_OFFSET		   4
#define	CHOICE_POINT_TR_OFFSET		   5
#define	CHOICE_POINT_H_OFFSET		   6
#if SDA
#define	CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET 7
#define	CHOICE_POINT_LAST_ARGUMENT_OFFSET  8
#else
#define CHOICE_POINT_LAST_ARGUMENT_OFFSET  7
#endif

/*
 * Define atom block (word) size and offsets.  WARNING: the back-end
 * assumes atom block size and offsets; it does not consult this file.
 */
#define ATOM_BLOCK_SIZE			      6
#define ATOM_BLOCK_ATOM_OFFSET		      0
#define ATOM_BLOCK_NAME_OFFSET		      1
#define ATOM_BLOCK_DATABASES_OFFSET	      2
#define ATOM_BLOCK_OPS_OFFSET		      3
#define ATOM_BLOCK_NEXT_ATOM_BLOCK_OFFSET     4
#define ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET 5

/*
 * Define functor block (word) size and offsets.  WARNING: the back-end
 * assumes functor block size and offsets; it does not consult this file.
 */
#define FUNCTOR_BLOCK_SIZE			3
#define FUNCTOR_BLOCK_ARITY_OFFSET		0
#define FUNCTOR_BLOCK_DATABASES_OFFSET		1
#define FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET 2

/*
 * Define databases block (word) size and offsets.  WARNING: the back-end
 * assumes databases block size and offsets; it does not consult this file.
 */
#define DATABASES_BLOCK_SIZE		   3
#define	DATABASES_BLOCK_CODE_STATUS_OFFSET 0
#define	DATABASES_BLOCK_CODE_OFFSET	   1
#define	DATABASES_BLOCK_RECORDS_OFFSET	   2

/*
 * Define code status constants.
 */
#define	CODE_STATUS_UNDEFINED 0
#define	CODE_STATUS_DYNAMIC   1
#define	CODE_STATUS_COMPILED  2
#define	CODE_STATUS_FOREIGN   3

/*
 * Define clauses block (word) size and offsets.
 */
#define CLAUSES_BLOCK_SIZE			 7
#define CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET	 0
#define CLAUSES_BLOCK_LAST_CLAUSE_OFFSET	 1
#define CLAUSES_BLOCK_ARG_HASH_TABLE_OFFSET	 2
#define CLAUSES_BLOCK_VAR_ARG_BUCKET_OFFSET	 3
#define CLAUSES_BLOCK_FIRST_CLAUSE_NUMBER_OFFSET 4
#define CLAUSES_BLOCK_LAST_CLAUSE_NUMBER_OFFSET	 5
#define CLAUSES_BLOCK_FIRST_CALL_OFFSET		 6

/*
 * Define clause block (word) size and offsets.
 */
#define CLAUSE_BLOCK_SIZE			13
#define CLAUSE_BLOCK_HEAD_OFFSET		 0
#define CLAUSE_BLOCK_BODY_OFFSET		 1
#define CLAUSE_BLOCK_REF_ID_OFFSET		 2
#define CLAUSE_BLOCK_BIRTH_TIME_OFFSET		 3
#define CLAUSE_BLOCK_DEATH_TIME_OFFSET		 4
#define CLAUSE_BLOCK_REF_ID_HASH_BLOCK_OFFSET	 5
#define CLAUSE_BLOCK_CLAUSE_NUMBER_OFFSET	 6
#define CLAUSE_BLOCK_CLAUSES_OFFSET		 7
#define CLAUSE_BLOCK_PRECEDING_CLAUSE_OFFSET	 8
#define CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET		 9
#define CLAUSE_BLOCK_BUCKET_OFFSET		10
#define CLAUSE_BLOCK_PRECEDING_IN_BUCKET_OFFSET	11
#define CLAUSE_BLOCK_NEXT_IN_BUCKET_OFFSET	12

/*
 * Define arg hash table block (word) size.
 */
#define ARG_HASH_TABLE_BLOCK_SIZE	  64 /* 2^6	    */
#define ARG_HASH_TABLE_BLOCK_SIZE_MINUS_1 63 /* for hashing */

/*
 * Define arg hash bucket block (word) size and offsets.
 */
#define ARG_HASH_BUCKET_BLOCK_SIZE		     2
#define ARG_HASH_BUCKET_BLOCK_FIRST_IN_BUCKET_OFFSET 0
#define ARG_HASH_BUCKET_BLOCK_LAST_IN_BUCKET_OFFSET  1

/*
 * Define records block (word) size and offsets.
 */
#define RECORDS_BLOCK_SIZE			 6
#define RECORDS_BLOCK_KEY_OFFSET		 0
#define RECORDS_BLOCK_FIRST_RECORD_OFFSET	 1
#define RECORDS_BLOCK_LAST_RECORD_OFFSET	 2
#define RECORDS_BLOCK_FIRST_RECORD_NUMBER_OFFSET 3
#define RECORDS_BLOCK_LAST_RECORD_NUMBER_OFFSET  4
#define RECORDS_BLOCK_FIRST_CALL_OFFSET		 5

/*
 * Define record block (word) size and offsets.
 */
#define RECORD_BLOCK_SIZE		      9
#define RECORD_BLOCK_TERM_OFFSET	      0
#define RECORD_BLOCK_REF_ID_OFFSET	      1
#define RECORD_BLOCK_BIRTH_TIME_OFFSET	      2
#define RECORD_BLOCK_DEATH_TIME_OFFSET	      3
#define RECORD_BLOCK_REF_ID_HASH_BLOCK_OFFSET 4
#define RECORD_BLOCK_RECORD_NUMBER_OFFSET     5
#define RECORD_BLOCK_RECORDS_OFFSET	      6
#define RECORD_BLOCK_PRECEDING_RECORD_OFFSET  7
#define RECORD_BLOCK_NEXT_RECORD_OFFSET	      8

/*
 * Define call block (word) size and offsets.
 */
#define CALL_BLOCK_SIZE			 7
#define CALL_BLOCK_CALL_TIME_OFFSET	 0
#define CALL_BLOCK_CHOICE_POINT_OFFSET	 1
#define CALL_BLOCK_RETRY_ADDRESS_OFFSET	 2
#define CALL_BLOCK_ITEM_NUMBER_OFFSET	 3
#define CALL_BLOCK_NEXT_ITEM_OFFSET	 4
#define CALL_BLOCK_PRECEDING_CALL_OFFSET 5
#define CALL_BLOCK_NEXT_CALL_OFFSET	 6

/*
 * Define integer key block (word) size and offsets.
 */
#define INTEGER_KEY_BLOCK_SIZE			   4
#define INTEGER_KEY_BLOCK_INTEGER_OFFSET	   0
#define INTEGER_KEY_BLOCK_RECORDS_OFFSET	   1
#define INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET  2
#define INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET 3

/*
 * Define ref id hash block (word) size and offsets.
 */
#define REF_ID_HASH_BLOCK_SIZE			     5
#define REF_ID_HASH_BLOCK_REF_ID_OFFSET		     0
#define REF_ID_HASH_BLOCK_ITEM_OFFSET		     1
#define REF_ID_HASH_BLOCK_BUCKET_NUMBER_OFFSET	     2
#define REF_ID_HASH_BLOCK_PRECEDING_IN_BUCKET_OFFSET 3
#define REF_ID_HASH_BLOCK_NEXT_IN_BUCKET_OFFSET	     4

/*
 * Define ops block (word) size and offsets.
 */
#define OPS_BLOCK_SIZE			    6
#define OPS_BLOCK_PREFIX_OFFSET		    0
#define OPS_BLOCK_PREFIX_TYPE_OFFSET	    0
#define OPS_BLOCK_PREFIX_PRECEDENCE_OFFSET  1
#define OPS_BLOCK_INFIX_OFFSET		    2
#define OPS_BLOCK_INFIX_TYPE_OFFSET	    2
#define OPS_BLOCK_INFIX_PRECEDENCE_OFFSET   3
#define OPS_BLOCK_POSTFIX_OFFSET	    4
#define OPS_BLOCK_POSTFIX_TYPE_OFFSET	    4
#define OPS_BLOCK_POSTFIX_PRECEDENCE_OFFSET 5

/*
 * Define stream block (word) size and offsets.
 */
#define STREAM_BLOCK_SIZE			   7
#define STREAM_BLOCK_FILE_OFFSET		   0
#define STREAM_BLOCK_ABSOLUTE_FILE_NAME_OFFSET	   1
#define STREAM_BLOCK_MODE_OFFSET		   2
#define STREAM_BLOCK_STREAM_ID_OFFSET		   3
#define STREAM_BLOCK_STATE_BLOCK_OFFSET		   4
#define STREAM_BLOCK_PRECEDING_STREAM_BLOCK_OFFSET 5
#define STREAM_BLOCK_NEXT_STREAM_BLOCK_OFFSET      6

/*
 * Define state block (word) size and offsets.
 */
#define STATE_BLOCK_SIZE		   5
#define STATE_BLOCK_REFERENCE_COUNT_OFFSET 0
#define STATE_BLOCK_TERMINAL_BLOCK_OFFSET  1
#define STATE_BLOCK_CHARACTER_COUNT_OFFSET 2
#define STATE_BLOCK_LINE_COUNT_OFFSET	   3
#define STATE_BLOCK_LINE_POSITION_OFFSET   4

/*
 * Define terminal block (word) size and offsets.
 */
#define TERMINAL_BLOCK_SIZE			       4
#define TERMINAL_BLOCK_TERMINAL_OFFSET		       0
#define TERMINAL_BLOCK_STATE_BLOCK_OFFSET	       1
#define TERMINAL_BLOCK_PRECEDING_TERMINAL_BLOCK_OFFSET 2
#define TERMINAL_BLOCK_NEXT_TERMINAL_BLOCK_OFFSET      3
