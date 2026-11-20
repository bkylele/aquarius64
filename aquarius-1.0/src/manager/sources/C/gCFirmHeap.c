/*
 * manager/sources/C/gCFirmHeap.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "types.h"
#include "terms.h"
#include "memory.h"
#include "cpu.h"
#include "utilities.h"
#include "allocate.h"
#include "trace.h"
#include <stdio.h>

extern static_section_descriptor
  StaticSectionDescriptor[CARD_STATIC_SECTION];
extern dynamic_section_descriptor
  DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];

static location partitionA, partitionB;

static location markTable, markTableInitializeMinimum;

allocateFirmHeap()
{
#if TRACE_FIRM_HEAP
  fprintf(stderr,
	  "allocate('firm heap',%d).\n",
	  DynamicSectionDescriptor[FIRM_HEAP].size);
#endif
  if (((partitionA = allocate(DynamicSectionDescriptor[FIRM_HEAP].size)) !=
       NULL) &&
      ((partitionB = allocate(DynamicSectionDescriptor[FIRM_HEAP].size)) !=
       NULL)) {
    markTable		       =
    markTableInitializeMinimum = partitionA;
    DynamicSectionDescriptor[FIRM_HEAP].next  =
    DynamicSectionDescriptor[FIRM_HEAP].first = partitionB;
  } else
    handleAllocateError("allocate firm heap");
}

#if GC
nonnegative expandFirmHeap()
{
  nonnegative expansion =
                  align(DynamicSectionDescriptor[FIRM_HEAP].expansion_factor*
		        DynamicSectionDescriptor[FIRM_HEAP].size);

#if TRACE_FIRM_HEAP | TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "expand('firm heap',%d).\n",
	  expansion);
#endif
  if ((allocate(expansion) != NULL) &&
      (allocate(expansion) != NULL)) {
    if (DynamicSectionDescriptor[FIRM_HEAP].first == partitionB)
      switchPartitions();
    partitionB += expansion;
    markTable += expansion;
    markTableInitializeMinimum =
      maximum(markTable, markTableInitializeMinimum);
    DynamicSectionDescriptor[FIRM_HEAP].size += expansion;
    return expansion*2;
  } else
    handleAllocateError("expand firm heap");
}

shiftFirmHeap(shift)
nonnegative shift;
{
  location old0 = DynamicSectionDescriptor[FIRM_HEAP].first,
	    old = DynamicSectionDescriptor[FIRM_HEAP].next,
	    new = old+shift;

#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "begin_shift('firm heap',%d,%d).\n",
	  old-old0, clock());
#endif
  partitionA += shift;
  partitionB += shift;
  markTable += shift;
  markTableInitializeMinimum =
    maximum(markTable, markTableInitializeMinimum);
  DynamicSectionDescriptor[FIRM_HEAP].next = new;
  while (old != old0)
    *--new = *--old;
  DynamicSectionDescriptor[FIRM_HEAP].first = new;
#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "end_shift('firm heap',%d).\n",
	  clock());
#endif
}

static location Firm_heap, Firm_heap_next, Atom_table, Atom_table_next,
		Integer_key_tree, H0, H, Tr0, Tr, E0, E, B0, B,
                ZerothArgumentRegister, LastActiveArgumentRegister;
#if SDA
static location Sda_queue, Sda_queue_next;
#endif

nonnegative gCFirmHeap()
{
  extern nonnegative NumberOfActiveArgumentRegisters;

  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;
  nonnegative initialActiveSize = DynamicSectionDescriptor[FIRM_HEAP].next-
				  DynamicSectionDescriptor[FIRM_HEAP].first,
	      finalActiveSize;
  nonnegative start_time, end_time, bytes_freed;

  start_time = clock();
  DynamicSectionDescriptor[FIRM_HEAP].gc_count++;
#if TRACE_FIRM_HEAP
  fprintf(stderr,
	  "begin_gc('firm heap',%d,%d).\n",
	  initialActiveSize, start_time);
#endif
  Firm_heap =
    DynamicSectionDescriptor[FIRM_HEAP].first;
  Firm_heap_next =
    DynamicSectionDescriptor[FIRM_HEAP].next;
  Atom_table =
    DynamicSectionDescriptor[ATOM_TABLE].first;
  Atom_table_next =
    DynamicSectionDescriptor[ATOM_TABLE].next;
  Integer_key_tree =
    offboardRegisters+INTEGER_KEY_TREE_OFFSET;
  H0 =
    DynamicSectionDescriptor[HEAP].first;
  H =
    DynamicSectionDescriptor[HEAP].next;
#if SDA
  Sda_queue =
    DynamicSectionDescriptor[SDA_QUEUE].first;
  Sda_queue_next =
    DynamicSectionDescriptor[SDA_QUEUE].next;
#endif
  Tr0 =
    DynamicSectionDescriptor[TRAIL].first;
  Tr =
    DynamicSectionDescriptor[TRAIL].next;
  E0 =
    DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e0;
  E =
    DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e;
  B0 =
    DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b0;
  B =
    DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b;
  ZerothArgumentRegister =
    offboardRegisters+R0_OFFSET;
  LastActiveArgumentRegister =
    offboardRegisters+R0_OFFSET-1+NumberOfActiveArgumentRegisters;

  gCFirmHeap1();

  DynamicSectionDescriptor[FIRM_HEAP].first = Firm_heap;
  DynamicSectionDescriptor[FIRM_HEAP].next  = Firm_heap_next;

  *(offboardRegisters+FIRM_HEAP_NEXT_OFFSET) =
    (word) Firm_heap_next;

  finalActiveSize = Firm_heap_next-Firm_heap;
  bytes_freed = initialActiveSize-finalActiveSize;
  DynamicSectionDescriptor[FIRM_HEAP].gc_bytes += bytes_freed;
  end_time = clock();
  DynamicSectionDescriptor[FIRM_HEAP].gc_time += end_time - start_time;
#if TRACE_FIRM_HEAP
  fprintf(stderr,
	  "end_gc('firm heap',%d,%d).\n",
	  finalActiveSize, end_time);
#endif

  return bytes_freed;
}

static gCFirmHeap1()
{
  mark();
  compact();
  update();
}

static mark()
{
#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "begin_mark(%d).\n",
	  clock());
#endif
  initializeMarkTable();
  markFromAtomTable();
  markFromIntegerKeyTree();
  /* We should mark from the trail, SDA queue, environment, choicepoints, and
     heap, but the only pointers we should find are pointers to the name
     strings, which will already be found when we mark from the atom table */
#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "end_mark(%d).\n",
	  clock());
#endif
}

static initializeMarkTable()
{
  location l, maximumL = markTable+(Firm_heap_next-Firm_heap)-1;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_initialize_mark_table(%d,%d).\n",
	  maximumL-markTableInitializeMinimum, clock());
#endif
  for (l = markTableInitializeMinimum; l <= maximumL; l++)
    *l = (word) 0;
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_initialize_mark_table(%d).\n",
	  clock());
#endif
}

/* The obvious definitions of marked(L) and markLocation(L) are

   #define marked(L) (*(markTable+((L)-Firm_heap)) == (word) 1)

   #define markLocation(L) (*(markTable+((L)-Firm_heap)) = (word) 1)

   However, these definitions lead to superfluous multiplications or shifts
   between the subtraction and the addition.  The definitions below contain
   casts to suppress these. */

#define marked(L) \
	(*(location) ((byte *) markTable+((byte *) (L)-(byte *) Firm_heap)) \
	 == (word) 1)

#define markLocation(L) \
	(*(location) ((byte *) markTable+((byte *) (L)-(byte *) Firm_heap)) \
	 = (word) 1)

static markFromAtomTable()
{
  location l;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_mark_from_atom_table(%d,%d).\n",
	  Atom_table_next-Atom_table, clock());
#endif
  for (l = Atom_table; l < Atom_table_next; l++)
    markFromAtomBlock((location) *l);
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_mark_from_atom_table(%d).\n",
	  clock());
#endif
}

static markFromIntegerKeyTree()
{
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_mark_from_integer_key_tree(%d).\n",
	  clock());
#endif
  markFromIntegerKeyBlock((location) *Integer_key_tree);
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_mark_from_integer_key_tree(%d).\n",
	  clock());
#endif
}

static markFromAtomBlock(atomBlock)
location atomBlock;
{
  markTerm(
    *(atomBlock+ATOM_BLOCK_NAME_OFFSET));
  markFromDatabasesBlock((location)
    *(atomBlock+ATOM_BLOCK_DATABASES_OFFSET));
  markFromFunctorBlocks((location)
    *(atomBlock+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET));
}

static markFromFunctorBlocks(functorBlock)
location functorBlock;
{
  while (functorBlock != (location) tagged_integer(0)) {
    markFromDatabasesBlock((location)
      *(functorBlock+FUNCTOR_BLOCK_DATABASES_OFFSET));
    functorBlock = (location)
      *(functorBlock+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET);
  }
}

static markFromDatabasesBlock(databasesBlock)
location databasesBlock;
{
  if (databasesBlock != (location) tagged_integer(0)) {
    if (*(databasesBlock+DATABASES_BLOCK_CODE_STATUS_OFFSET) ==
	tagged_integer(CODE_STATUS_DYNAMIC))
      markFromClausesBlock((location)
	*(databasesBlock+DATABASES_BLOCK_CODE_OFFSET));
    markFromRecordsBlock((location)
      *(databasesBlock+DATABASES_BLOCK_RECORDS_OFFSET));
  }
}

static markFromIntegerKeyBlock(integerKeyBlock)
location integerKeyBlock;
{
  if (integerKeyBlock != (location) tagged_integer(0)) {
    markFromIntegerKeyBlock((location)
      *(integerKeyBlock+INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET));
    markFromRecordsBlock((location)
      *(integerKeyBlock+INTEGER_KEY_BLOCK_RECORDS_OFFSET));
    markFromIntegerKeyBlock((location)
      *(integerKeyBlock+INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET));
  }
}

static markFromClausesBlock(clausesBlock)
location clausesBlock;
{
  if (clausesBlock != (location) tagged_integer(0))
    markFromClauseBlocks((location)
      *(clausesBlock+CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET));
}

static markFromRecordsBlock(recordsBlock)
location recordsBlock;
{
  if (recordsBlock != (location) tagged_integer(0)) {
    markTerm(
      *(recordsBlock+RECORDS_BLOCK_KEY_OFFSET));
    markFromRecordBlocks((location)
      *(recordsBlock+RECORDS_BLOCK_FIRST_RECORD_OFFSET));
  }
}

static markFromClauseBlocks(clauseBlock)
location clauseBlock;
{
  while (clauseBlock != (location) tagged_integer(0)) {
    markTerm(
      *(clauseBlock+CLAUSE_BLOCK_HEAD_OFFSET));
    markTerm(
      *(clauseBlock+CLAUSE_BLOCK_BODY_OFFSET));
    clauseBlock = (location)
      *(clauseBlock+CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET);
  }
}

static markFromRecordBlocks(recordBlock)
location recordBlock;
{
  while (recordBlock != (location) tagged_integer(0)) {
    markTerm(
      *(recordBlock+RECORD_BLOCK_TERM_OFFSET));
    recordBlock = (location)
      *(recordBlock+RECORD_BLOCK_NEXT_RECORD_OFFSET);
  }
}

static markTerm(t)
word t;
{
  nonnegative i;
  word functor;

markNextTerm:
  if (((word) Firm_heap <= t) && (t < (word) Firm_heap_next))
    switch (t & POINTER_TAG_MASK) {

      case TVAR:
#if TVAR != 0
        t -= TVAR;
#endif
	if (!marked(t)) {
          markLocation(t);
	  t = *(location) t;
          goto markNextTerm;
	}
	break;

      case TLST:
	t -= TLST;
	if (!marked(t)) {
	  markLocation(t);
	  markTerm( *(location) t );
	}
	t += 1<<LOG_2_BYTES_PER_WORD;
	if (!marked(t)) {
	  markLocation(t);
	  t = *(location) t;
	  goto markNextTerm;
	}
	break;

      case TSTR:
	t -= TSTR;
	functor = *(location) t;
	if (isSymbol(functor)) {
	  /* I don't think we need to mark everything if we already marked
	     the functor.  But let's do it just to be safe. */
	  markLocation(t);
	  for (i = arity(functor); i > 0; i--) {
	    t += 1<<LOG_2_BYTES_PER_WORD;
	    if (!marked(t)) {
	      markLocation(t);
	      markTerm( *(location) t );
	    }
	  }
	}
	break;

      default: /* It's atomic */
	break;
      }
}

static location new;

static compact()
{
  location l;

#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "begin_compact(%d).\n",
	  clock());
#endif
  new = (Firm_heap == partitionB) ? partitionA : partitionB;
  for (l = Firm_heap; l < Firm_heap_next; l++) {
    if (marked(l)) {
#if FIRM_HEAP_ALIGN_2
      if (even(l) && odd(new))
	new++;
#endif
      *new = *l;
      *l = (word) new;
      new++;
    } else
      *l = (word) new;
  }
#if FIRM_HEAP_ALIGN_2
  if (even(Firm_heap_next) && odd(new))
      new++;
#endif
  *Firm_heap_next = (word) new;
#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "end_compact(%d).\n",
	  clock());
#endif
}

static update()
{
#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "begin_update(%d).\n",
	  clock());
#endif
  updateFromArgumentRegisters();
  updateFromEnvironments();
  updateFromChoicePoints();
#if BDA
  updateFromTrail();
#endif
#if SDA
  updateFromSdaQueue();
#endif
  updateFromHeap();
  updateFromAtomTable();
  updateFromIntegerKeyTree();
  updateFirmHeapPointers();
#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "end_update(%d).\n",
	  clock());
#endif
}

static updateFromArgumentRegisters()
{
  location l;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_argument_registers(%d,%d).\n",
	  NumberOfActiveArgumentRegisters, clock());
#endif
  for (l = ZerothArgumentRegister; l <= LastActiveArgumentRegister; l++)
    updateTerm(*l, l);
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_argument_registers(%d).\n",
	  clock());
#endif
}

static updateFromEnvironments()
{
  location e = E, b = B, nextE, firstPermanent, lastPermanent, l;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_environments(%d,%d).\n",
	  maximum(E, B)-minimum(E0, B0), clock());
#endif
  while (e > E0) {
    while (e < b) {
      e = (location) *(b-CHOICE_POINT_E_OFFSET);
      b = (location) *(b-CHOICE_POINT_B_OFFSET);
    }
    nextE = (location) *(e-ENVIRONMENT_E_OFFSET);
    while (e < b)
      b = (location) *(b-CHOICE_POINT_B_OFFSET);
    firstPermanent = maximum(nextE, b);
    lastPermanent = e-ENVIRONMENT_LAST_PERMANENT_OFFSET;
    for (l = firstPermanent; l <= lastPermanent; l++)
      updateTerm(*l, l);
    e = nextE;
  }
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_environments(%d).\n",
	  clock());
#endif
}

static updateFromChoicePoints()
{
  location b = B, nextB, nextE, firstArgument, lastArgument, l;
  word newH;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_choice_points(%d,%d).\n",
	  maximum(E, B)-minimum(E0, B0), clock());
#endif
  while (b > B0) {
    nextB = (location) *(b-CHOICE_POINT_B_OFFSET);
    nextE = (location) *(b-CHOICE_POINT_E_OFFSET);
    firstArgument = maximum(nextB, nextE);
    lastArgument = b-CHOICE_POINT_LAST_ARGUMENT_OFFSET;
    for (l = firstArgument; l <= lastArgument; l++)
      updateTerm(*l, l);
    b = nextB;
  }
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_choice_points(%d).\n",
	  clock());
#endif
}

#if BDA
static updateFromTrail()
{
  location l;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_trail(%d,%d).\n",
	  Tr-Tr0, clock());
#endif

  for (l = Tr-2; l >= Tr0; l -= 2) {
    updateTerm(*(l+1), l+1);
  }

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_trail(%d).\n",
	  clock());
#endif
}
#endif

#if SDA
static updateFromSdaQueue()
{
  location l;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_sda_queue(%d,%d).\n",
	  Sda_queue_next-Sda_queue, clock());
#endif
  for (l = Sda_queue; l < Sda_queue_next; l += 2) {
    updateTerm(*(l+1), l+1);
  }
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_sda_queue(%d).\n",
	  clock());
#endif
}
#endif

static updateFromHeap()
{
  location l;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_heap(%d,%d).\n",
	  H-H0, clock());
#endif

  for (l = H-1; l >= H0; l--)
    updateTerm(*l, l);

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_heap(%d).\n",
	  clock());
#endif
}

static updateFromAtomTable()
{
  location l;

#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_atom_table(%d,%d).\n",
	  Atom_table_next-Atom_table, clock());
#endif
  for (l = Atom_table; l < Atom_table_next; l++)
    updateFromAtomBlock((location) *l);
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_atom_table(%d).\n",
	  clock());
#endif
}

static updateFromIntegerKeyTree()
{
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "begin_update_from_integer_key_tree(%d).\n",
	  clock());
#endif
  updateFromIntegerKeyBlock((location) *Integer_key_tree);
#if TRACE_FIRM_HEAP_2
  fprintf(stderr,
	  "end_update_from_integer_key_tree(%d).\n",
	  clock());
#endif
}

static updateFromAtomBlock(atomBlock)
location atomBlock;
{
  updateTerm(
    *(atomBlock+ATOM_BLOCK_NAME_OFFSET),
      atomBlock+ATOM_BLOCK_NAME_OFFSET);
  updateFromDatabasesBlock((location)
    *(atomBlock+ATOM_BLOCK_DATABASES_OFFSET));
  updateFromFunctorBlocks((location)
    *(atomBlock+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET));
}

static updateFromFunctorBlocks(functorBlock)
location functorBlock;
{
  while (functorBlock != (location) tagged_integer(0)) {
    updateFromDatabasesBlock((location)
      *(functorBlock+FUNCTOR_BLOCK_DATABASES_OFFSET));
    functorBlock = (location)
      *(functorBlock+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET);
  }
}

static updateFromDatabasesBlock(databasesBlock)
location databasesBlock;
{
  if (databasesBlock != (location) tagged_integer(0)) {
    if (*(databasesBlock+DATABASES_BLOCK_CODE_STATUS_OFFSET) ==
	tagged_integer(CODE_STATUS_DYNAMIC))
      updateFromClausesBlock((location)
	*(databasesBlock+DATABASES_BLOCK_CODE_OFFSET));
    updateFromRecordsBlock((location)
      *(databasesBlock+DATABASES_BLOCK_RECORDS_OFFSET));
  }
}

static updateFromIntegerKeyBlock(integerKeyBlock)
location integerKeyBlock;
{
  if (integerKeyBlock != (location) tagged_integer(0)) {
    updateFromIntegerKeyBlock((location)
      *(integerKeyBlock+INTEGER_KEY_BLOCK_LEFT_INTEGER_KEY_OFFSET));
    updateFromRecordsBlock((location)
      *(integerKeyBlock+INTEGER_KEY_BLOCK_RECORDS_OFFSET));
    updateFromIntegerKeyBlock((location)
      *(integerKeyBlock+INTEGER_KEY_BLOCK_RIGHT_INTEGER_KEY_OFFSET));
  }
}

static updateFromClausesBlock(clausesBlock)
location clausesBlock;
{
  if (clausesBlock != (location) tagged_integer(0))
    updateFromClauseBlocks((location)
      *(clausesBlock+CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET));
}

static updateFromRecordsBlock(recordsBlock)
location recordsBlock;
{
  if (recordsBlock != (location) tagged_integer(0)) {
    updateTerm(
      *(recordsBlock+RECORDS_BLOCK_KEY_OFFSET),
	recordsBlock+RECORDS_BLOCK_KEY_OFFSET);
    updateFromRecordBlocks((location)
      *(recordsBlock+RECORDS_BLOCK_FIRST_RECORD_OFFSET));
  }
}

static updateFromClauseBlocks(clauseBlock)
location clauseBlock;
{
  while (clauseBlock != (location) tagged_integer(0)) {
    updateTerm(
      *(clauseBlock+CLAUSE_BLOCK_HEAD_OFFSET),
	clauseBlock+CLAUSE_BLOCK_HEAD_OFFSET);
    updateTerm(
      *(clauseBlock+CLAUSE_BLOCK_BODY_OFFSET),
	clauseBlock+CLAUSE_BLOCK_BODY_OFFSET);
    clauseBlock = (location)
      *(clauseBlock+CLAUSE_BLOCK_NEXT_CLAUSE_OFFSET);
  }
}

static updateFromRecordBlocks(recordBlock)
location recordBlock;
{
  while (recordBlock != (location) tagged_integer(0)) {
    updateTerm(
      *(recordBlock+RECORD_BLOCK_TERM_OFFSET),
	recordBlock+RECORD_BLOCK_TERM_OFFSET);
    recordBlock = (location)
      *(recordBlock+RECORD_BLOCK_NEXT_RECORD_OFFSET);
  }
}

static updateTerm(t, l)
word t;
location l;
{
  location forwardL;
  nonnegative i;
  word functor;

updateNextTerm:
  if (((word) Firm_heap <= t) && (t < (word) Firm_heap_next))
    switch (t & POINTER_TAG_MASK) {

      case TVAR:
#if TVAR != 0
        t -= TVAR;
#endif
	forwardL = (location) *(location) t;
	*l = var(forwardL);
	l = forwardL;
	t = *l;
	goto updateNextTerm;

      case TLST:
        t -= TLST;
	forwardL = (location) *(location) t;
	*l = cons(forwardL);
	updateTerm(*forwardL, forwardL);
	l = forwardL + 1;
	t = *l;
	goto updateNextTerm;
	break;

      case TSTR:
        t -= TSTR;
	forwardL = (location) *(location) t;
	*l = structure(forwardL);
	functor = *forwardL;
	if (isSymbol(functor)) {
	  for (i = arity(functor); i > 0; i--) {
	    forwardL++;
	    updateTerm(*forwardL, forwardL);
	  }
	}
	break;

      default:
	break;
      }
}

static updateFirmHeapPointers()
{
  markTable = Firm_heap;
  Firm_heap = (Firm_heap == partitionB) ? partitionA : partitionB;
  markTableInitializeMinimum = Firm_heap_next;
  Firm_heap_next = new;
}

static switchPartitions()
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

#if TRACE_FIRM_HEAP | TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "begin_switch_partitions('firm heap',%d,%d).\n",
	  DynamicSectionDescriptor[FIRM_HEAP].next-
	  DynamicSectionDescriptor[FIRM_HEAP].first, clock());
#endif
  Firm_heap =
    DynamicSectionDescriptor[FIRM_HEAP].first;
  Firm_heap_next =
    DynamicSectionDescriptor[FIRM_HEAP].next;
  Atom_table =
    DynamicSectionDescriptor[ATOM_TABLE].first;
  Atom_table_next =
    DynamicSectionDescriptor[ATOM_TABLE].next;

  switchPartitions1();

  DynamicSectionDescriptor[FIRM_HEAP].first = Firm_heap;
  DynamicSectionDescriptor[FIRM_HEAP].next  = Firm_heap_next;

  *(offboardRegisters+FIRM_HEAP_NEXT_OFFSET) =
    (word) Firm_heap_next;
#if TRACE_FIRM_HEAP | TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "end_switch_partitions('firm heap',%d).\n",
	  clock());
#endif
}

static switchPartitions1()
{
  copy();
  update();
}

static copy()
{
  location l;

#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "begin_copy(%d).\n",
	  clock());
#endif
  new = (Firm_heap == partitionB) ? partitionA : partitionB;
  for (l = Firm_heap; l < Firm_heap_next; l++) {
    *new = *l;
    *l = (word) new;
    new++;
  }
  *Firm_heap_next = (word) new;
#if TRACE_FIRM_HEAP_1
  fprintf(stderr,
	  "end_copy(%d).\n",
	  clock());
#endif
}
#endif
