/* Ported from aquarius-1.0/src/manager/sources/C/gCFirmHeap.c.
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Original collector algorithm; GC/SDA/BDA enabled, alignment-2/tracing off.
 * Allocation/expansion moved to startup.c/growth.c under approved exception.
 * K&R declarations prototyped; widths centralized; reverse loops avoid
 * forming pointers before their arrays. See docs/runtime-allocation.md.
 */
#include "include/gc_internal.h"
#define partitionA (aq_gc_manager->firm.partition_a)
#define partitionB (aq_gc_manager->firm.partition_b)
#define markTable (aq_gc_manager->firm.mark_table)
#define markTableInitializeMinimum (aq_gc_manager->firm.mark_initialize_minimum)

static void gCFirmHeap1(void);
static void mark(void);
static void initializeMarkTable(void);
static void markFromAtomTable(void);
static void markFromIntegerKeyTree(void);
static void markFromAtomBlock(location atomBlock);
static void markFromFunctorBlocks(location functorBlock);
static void markFromDatabasesBlock(location databasesBlock);
static void markFromIntegerKeyBlock(location integerKeyBlock);
static void markFromClausesBlock(location clausesBlock);
static void markFromRecordsBlock(location recordsBlock);
static void markFromClauseBlocks(location clauseBlock);
static void markFromRecordBlocks(location recordBlock);
static void markTerm(word t);
static void compact(void);
static void update(void);
static void updateFromArgumentRegisters(void);
static void updateFromEnvironments(void);
static void updateFromChoicePoints(void);
static void updateFromTrail(void);
static void updateFromSdaQueue(void);
static void updateFromHeap(void);
static void updateFromAtomTable(void);
static void updateFromIntegerKeyTree(void);
static void updateFromAtomBlock(location atomBlock);
static void updateFromFunctorBlocks(location functorBlock);
static void updateFromDatabasesBlock(location databasesBlock);
static void updateFromIntegerKeyBlock(location integerKeyBlock);
static void updateFromClausesBlock(location clausesBlock);
static void updateFromRecordsBlock(location recordsBlock);
static void updateFromClauseBlocks(location clauseBlock);
static void updateFromRecordBlocks(location recordBlock);
static void updateTerm(word t, location l);
static void updateFirmHeapPointers(void);
/*
 * manager/sources/C/gCFirmHeap.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */





static location Firm_heap, Firm_heap_next, Atom_table, Atom_table_next,
		Integer_key_tree, H0, H, Tr0, Tr, E0, E, B0, B,
                ZerothArgumentRegister, LastActiveArgumentRegister;
static location Sda_queue, Sda_queue_next;

nonnegative gCFirmHeap(void)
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
  Sda_queue =
    DynamicSectionDescriptor[SDA_QUEUE].first;
  Sda_queue_next =
    DynamicSectionDescriptor[SDA_QUEUE].next;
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

  return bytes_freed;
}

static void gCFirmHeap1(void)
{
  mark();
  compact();
  update();
}

static void mark(void)
{
  initializeMarkTable();
  markFromAtomTable();
  markFromIntegerKeyTree();
  /* We should mark from the trail, SDA queue, environment, choicepoints, and
     heap, but the only pointers we should find are pointers to the name
     strings, which will already be found when we mark from the atom table */
}

static void initializeMarkTable(void)
{
  location l, maximumL = markTable+(Firm_heap_next-Firm_heap);

  for (l = markTableInitializeMinimum; l < maximumL; l++)
    *l = (word) 0;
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

static void markFromAtomTable(void)
{
  location l;

  for (l = Atom_table; l < Atom_table_next; l++)
    markFromAtomBlock((location) *l);
}

static void markFromIntegerKeyTree(void)
{
  markFromIntegerKeyBlock((location) *Integer_key_tree);
}

static void markFromAtomBlock(location atomBlock)
{
  markTerm(
    *(atomBlock+ATOM_BLOCK_NAME_OFFSET));
  markFromDatabasesBlock((location)
    *(atomBlock+ATOM_BLOCK_DATABASES_OFFSET));
  markFromFunctorBlocks((location)
    *(atomBlock+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET));
}

static void markFromFunctorBlocks(location functorBlock)
{
  while (functorBlock != (location) tagged_integer(0)) {
    markFromDatabasesBlock((location)
      *(functorBlock+FUNCTOR_BLOCK_DATABASES_OFFSET));
    functorBlock = (location)
      *(functorBlock+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET);
  }
}

static void markFromDatabasesBlock(location databasesBlock)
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

static void markFromIntegerKeyBlock(location integerKeyBlock)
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

static void markFromClausesBlock(location clausesBlock)
{
  if (clausesBlock != (location) tagged_integer(0))
    markFromClauseBlocks((location)
      *(clausesBlock+CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET));
}

static void markFromRecordsBlock(location recordsBlock)
{
  if (recordsBlock != (location) tagged_integer(0)) {
    markTerm(
      *(recordsBlock+RECORDS_BLOCK_KEY_OFFSET));
    markFromRecordBlocks((location)
      *(recordsBlock+RECORDS_BLOCK_FIRST_RECORD_OFFSET));
  }
}

static void markFromClauseBlocks(location clauseBlock)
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

static void markFromRecordBlocks(location recordBlock)
{
  while (recordBlock != (location) tagged_integer(0)) {
    markTerm(
      *(recordBlock+RECORD_BLOCK_TERM_OFFSET));
    recordBlock = (location)
      *(recordBlock+RECORD_BLOCK_NEXT_RECORD_OFFSET);
  }
}

static void markTerm(word t)
{
  nonnegative i;
  word functor;

markNextTerm:
  if (((word) Firm_heap <= t) && (t < (word) Firm_heap_next))
    switch (t & POINTER_TAG_MASK) {

      case TVAR:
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
	t += AQ_WORD_BYTES;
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
	    t += AQ_WORD_BYTES;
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

static void compact(void)
{
  location l;

  new = (Firm_heap == partitionB) ? partitionA : partitionB;
  for (l = Firm_heap; l < Firm_heap_next; l++) {
    if (marked(l)) {
      *new = *l;
      *l = (word) new;
      new++;
    } else
      *l = (word) new;
  }
  *Firm_heap_next = (word) new;
}

static void update(void)
{
  updateFromArgumentRegisters();
  updateFromEnvironments();
  updateFromChoicePoints();
  updateFromTrail();
  updateFromSdaQueue();
  updateFromHeap();
  updateFromAtomTable();
  updateFromIntegerKeyTree();
  updateFirmHeapPointers();
}

static void updateFromArgumentRegisters(void)
{
  location l;

  for (l = ZerothArgumentRegister; l <= LastActiveArgumentRegister; l++)
    updateTerm(*l, l);
}

static void updateFromEnvironments(void)
{
  location e = E, b = B, nextE, firstPermanent, lastPermanent, l;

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
}

static void updateFromChoicePoints(void)
{
  location b = B, nextB, nextE, firstArgument, lastArgument, l;

  while (b > B0) {
    nextB = (location) *(b-CHOICE_POINT_B_OFFSET);
    nextE = (location) *(b-CHOICE_POINT_E_OFFSET);
    firstArgument = maximum(nextB, nextE);
    lastArgument = b-CHOICE_POINT_LAST_ARGUMENT_OFFSET;
    for (l = firstArgument; l <= lastArgument; l++)
      updateTerm(*l, l);
    b = nextB;
  }
}

static void updateFromTrail(void)
{
  location l;


  for (l = Tr; l > Tr0;) {
    l -= AQ_TRAIL_ENTRY_WORDS;
    updateTerm(*(l+1), l+1);
  }

}

static void updateFromSdaQueue(void)
{
  location l;

  for (l = Sda_queue; l < Sda_queue_next; l += 2) {
    updateTerm(*(l+1), l+1);
  }
}

static void updateFromHeap(void)
{
  location l;


  for (l = H; l > H0;) {
    --l;
    updateTerm(*l, l);
  }

}

static void updateFromAtomTable(void)
{
  location l;

  for (l = Atom_table; l < Atom_table_next; l++)
    updateFromAtomBlock((location) *l);
}

static void updateFromIntegerKeyTree(void)
{
  updateFromIntegerKeyBlock((location) *Integer_key_tree);
}

static void updateFromAtomBlock(location atomBlock)
{
  updateTerm(
    *(atomBlock+ATOM_BLOCK_NAME_OFFSET),
      atomBlock+ATOM_BLOCK_NAME_OFFSET);
  updateFromDatabasesBlock((location)
    *(atomBlock+ATOM_BLOCK_DATABASES_OFFSET));
  updateFromFunctorBlocks((location)
    *(atomBlock+ATOM_BLOCK_FIRST_FUNCTOR_BLOCK_OFFSET));
}

static void updateFromFunctorBlocks(location functorBlock)
{
  while (functorBlock != (location) tagged_integer(0)) {
    updateFromDatabasesBlock((location)
      *(functorBlock+FUNCTOR_BLOCK_DATABASES_OFFSET));
    functorBlock = (location)
      *(functorBlock+FUNCTOR_BLOCK_NEXT_FUNCTOR_BLOCK_OFFSET);
  }
}

static void updateFromDatabasesBlock(location databasesBlock)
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

static void updateFromIntegerKeyBlock(location integerKeyBlock)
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

static void updateFromClausesBlock(location clausesBlock)
{
  if (clausesBlock != (location) tagged_integer(0))
    updateFromClauseBlocks((location)
      *(clausesBlock+CLAUSES_BLOCK_FIRST_CLAUSE_OFFSET));
}

static void updateFromRecordsBlock(location recordsBlock)
{
  if (recordsBlock != (location) tagged_integer(0)) {
    updateTerm(
      *(recordsBlock+RECORDS_BLOCK_KEY_OFFSET),
	recordsBlock+RECORDS_BLOCK_KEY_OFFSET);
    updateFromRecordBlocks((location)
      *(recordsBlock+RECORDS_BLOCK_FIRST_RECORD_OFFSET));
  }
}

static void updateFromClauseBlocks(location clauseBlock)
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

static void updateFromRecordBlocks(location recordBlock)
{
  while (recordBlock != (location) tagged_integer(0)) {
    updateTerm(
      *(recordBlock+RECORD_BLOCK_TERM_OFFSET),
	recordBlock+RECORD_BLOCK_TERM_OFFSET);
    recordBlock = (location)
      *(recordBlock+RECORD_BLOCK_NEXT_RECORD_OFFSET);
  }
}

static void updateTerm(word t, location l)
{
  location forwardL;
  nonnegative i;
  word functor;

updateNextTerm:
  if (((word) Firm_heap <= t) && (t < (word) Firm_heap_next))
    switch (t & POINTER_TAG_MASK) {

      case TVAR:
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

static void updateFirmHeapPointers(void)
{
  markTable = Firm_heap;
  Firm_heap = (Firm_heap == partitionB) ? partitionA : partitionB;
  markTableInitializeMinimum = Firm_heap_next;
  Firm_heap_next = new;
}
