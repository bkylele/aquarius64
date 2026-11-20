/* Ported from aquarius-1.0/src/manager/sources/C/gCHeap.c.
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Original collector algorithm; GC/SDA/BDA enabled, alignment-2/tracing off.
 * Allocation/expansion moved to startup.c/growth.c under approved exception.
 * K&R declarations prototyped; widths centralized; reverse loops avoid
 * forming pointers before their arrays. See docs/runtime-allocation.md.
 */
#include "include/gc_internal.h"
#define partitionA (aq_gc_manager->heap.partition_a)
#define partitionB (aq_gc_manager->heap.partition_b)
#define markTable (aq_gc_manager->heap.mark_table)
#define markTableInitializeMinimum (aq_gc_manager->heap.mark_initialize_minimum)

static void gCHeap1(void);
static void mark(void);
static void initializeMarkTable(void);
static void markFromArgumentRegisters(void);
static void markFromEnvironments(void);
static void markFromChoicePoints(void);
static void markFromTrail(void);
static void markFromSdaQueue(void);
static void markTerm(word t);
static void compact(location *newEnd);
static void update(location newEnd);
static void updateFromArgumentRegisters(void);
static void updateFromEnvironments(void);
static void updateFromChoicePoints(void);
static void updateFromTrail(void);
static void updateFromSdaQueue(void);
static void updateTerm(word t, location l);
static void updateHeapPointers(location newEnd);
/*
 * manager/sources/C/gCHeap.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */


#define IS_HEAP_POINTER(V) ( IS_A_POINTER(V) && \
			     ((word) H0 <= (V)) && ((V) < (word) H) )

#define UPDATE_TERM(V, L) if ( IS_HEAP_POINTER(V) ) updateTerm(V, L)




static location H0, H;
static location Hb, Tr0, Tr, E0, E, B0, B,
		ZerothArgumentRegister, LastActiveArgumentRegister;
static location Sda_queue, Sda_queue_next;

static nonnegative gCTrailCount0 = 0;

nonnegative gCHeap(void)
{
  extern nonnegative GCTrailCount, NumberOfActiveArgumentRegisters;

  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;
  nonnegative initialActiveSize = DynamicSectionDescriptor[HEAP].next-
				  DynamicSectionDescriptor[HEAP].first,
	      finalActiveSize;
  nonnegative start_time, end_time, bytes_freed;

  /* If the trail has not been garbage collected since the last time the heap
     was garbage collected, do the trail before doing the heap to reduce the
     root set for the heap. */
  if (GCTrailCount == gCTrailCount0)
    {
      gCTrail();
      gCTrailCount0 = GCTrailCount;
    }

  start_time = clock();
  DynamicSectionDescriptor[HEAP].gc_count++;
  H0 =
    DynamicSectionDescriptor[HEAP].first;
  Hb =
    DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb;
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

  gCHeap1();

  DynamicSectionDescriptor[HEAP].first			       = H0;
  DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb = Hb;
  DynamicSectionDescriptor[HEAP].next			       = H;

  *(offboardRegisters+HB_OFFSET) =
    (word) Hb;
  *(offboardRegisters+H_OFFSET) =
    (word) H;

  finalActiveSize = H-H0;
  bytes_freed = initialActiveSize-finalActiveSize;
  DynamicSectionDescriptor[HEAP].gc_bytes += bytes_freed;
  end_time = clock();
  DynamicSectionDescriptor[HEAP].gc_time += end_time - start_time;

  return bytes_freed;
}

static void gCHeap1(void)
{
  location newEnd;

  mark();
  compact(&newEnd);
  update(newEnd);
}

static void mark(void)
{
  initializeMarkTable();
  markFromArgumentRegisters();
  markFromEnvironments();
  markFromChoicePoints();
  markFromTrail();
  markFromSdaQueue();
}

static void initializeMarkTable(void)
{
  register location l, maximumL = markTable+(H-H0);

  for (l = markTableInitializeMinimum; l < maximumL; l++)
    *l = (word) 0;
}

/* The obvious definitions of marked(L) and markLocation(L) are

   #define marked(L) (*(markTable+((L)-H0)) == (word) 1)

   #define markLocation(L) (*(markTable+((L)-H0)) = (word) 1)

   However, these definitions lead to superfluous multiplications or shifts
   between the subtraction and the addition.  The definitions below contain
   casts to suppress these. */

#define marked(L) \
	(*(location) ((byte *) markTable+((byte *) (L)-(byte *) H0)) \
	 == (word) 1)

#define marked_r(L) \
	(*(location) ((byte *) markTable_r+((byte *) (L)-(byte *) H0r)) \
	 == (word) 1)

#define markLocation(L) \
	(*(location) ((byte *) markTable+((byte *) (L)-(byte *) H0)) \
	 = (word) 1)

static void markFromArgumentRegisters(void)
{
  register location l, last=LastActiveArgumentRegister;

  for (l = ZerothArgumentRegister; l <= last; l++)
    markTerm(*l);
}

static void markFromEnvironments(void)
{
  register location e = E, b = B, E0r=E0, nextE,
                    firstPermanent, lastPermanent, l;

  while (e > E0r) {
    while (e < b) {
      e = (location) *(b-CHOICE_POINT_E_OFFSET);
      b = (location) *(b-CHOICE_POINT_B_OFFSET);
    }
    nextE = (location) *(e-ENVIRONMENT_E_OFFSET);
    firstPermanent = maximum(nextE, b);
    lastPermanent = e-ENVIRONMENT_LAST_PERMANENT_OFFSET;
    for (l = firstPermanent; l <= lastPermanent; l++)
      markTerm(*l);
    e = nextE;
  }
}

static void markFromChoicePoints(void)
{
  register location b = B, B0r=B0, nextB, nextE,
                    firstArgument, lastArgument, l;

  while (b > B0r) {
    nextB = (location) *(b-CHOICE_POINT_B_OFFSET);
    nextE = (location) *(b-CHOICE_POINT_E_OFFSET);
    firstArgument = maximum(nextB, nextE);
    lastArgument = b-CHOICE_POINT_LAST_ARGUMENT_OFFSET;
    for (l = firstArgument; l <= lastArgument; l++)
      markTerm(*l);
    b = nextB;
  }
}

static void markFromTrail(void)
{
  register location l, Tr0r=Tr0;


  for (l = Tr; l > Tr0r;) {
    l -= AQ_TRAIL_ENTRY_WORDS;
    markLocation((location) *l);
    markTerm(*(l+1));
  }

}

static void markFromSdaQueue(void)
{
  register location l, last=Sda_queue_next;

  for (l = Sda_queue; l < last; l += 2) {
    markLocation((location) *l);
    markTerm(*(l+1));
  }
}

static void markTerm(word t)
{
  register nonnegative i;
  register word functor;

markNextTerm:
  if (((word) H0 <= t) && (t < (word) H))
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

static void compact(location *newEnd)
{
  register location l, new, Hr=H, H0r=H0, markTable_r=markTable;

  new = (H0r == partitionB) ? partitionA : partitionB;
  for (l = H0r; l < Hr; l++) {
    if (marked_r(l)) {
      *new = *l;
      *l = (word) new;
      new++;
    } else
      *l = (word) new;
  }
  *Hr = (word) new;
  *newEnd = new;
}

static void update(location newEnd)
{
  updateFromArgumentRegisters();
  updateFromEnvironments();
  updateFromChoicePoints();
  updateFromTrail();
  updateFromSdaQueue();
  updateHeapPointers(newEnd);
}

static void updateFromArgumentRegisters(void)
{
  register location l, last=LastActiveArgumentRegister;

  for (l = ZerothArgumentRegister; l <= last; l++)
    UPDATE_TERM(*l, l);
}

static void updateFromEnvironments(void)
{
  register location e = E, b = B, E0r = E0, nextE,
                    firstPermanent, lastPermanent, l;

  while (e > E0r) {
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
      UPDATE_TERM(*l, l);
    e = nextE;
  }
}

static void updateFromChoicePoints(void)
{
  register location b = B, B0r=B0, nextB, nextE,
                    firstArgument, lastArgument, l;
  register word newH;

  while (b > B0r) {
    nextB = (location) *(b-CHOICE_POINT_B_OFFSET);
    nextE = (location) *(b-CHOICE_POINT_E_OFFSET);
    firstArgument = maximum(nextB, nextE);
    lastArgument = b-CHOICE_POINT_LAST_ARGUMENT_OFFSET;
    for (l = firstArgument; l <= lastArgument; l++)
      UPDATE_TERM(*l, l);
    newH = *((location) *(b-CHOICE_POINT_H_OFFSET));
    *(b-CHOICE_POINT_H_OFFSET) = newH;
    b = nextB;
  }
}

static void updateFromTrail(void)
{
  register location l, Tr0r=Tr0;


  for (l = Tr; l > Tr0r;) {
    l -= AQ_TRAIL_ENTRY_WORDS;
    *l = *((location) *l);
    UPDATE_TERM(*(l+1), l+1);
  }

}

static void updateFromSdaQueue(void)
{
  register location l, last=Sda_queue_next;

  for (l = Sda_queue; l < last; l += 2) {
    *l = *((location) *l);
    UPDATE_TERM(*(l+1), l+1);
  }
}

static void updateTerm(word t, location l)
{
  register location forwardL;
  register nonnegative i;
  register word functor;

updateNextTerm:
    switch (t & POINTER_TAG_MASK) {

      case TVAR:
	forwardL = (location) *(location) t;
	*l = var(forwardL);
	l = forwardL;
	t = *l;
	if ( IS_HEAP_POINTER(t) ) goto updateNextTerm;
	break;

      case TLST:
        t -= TLST;
	forwardL = (location) *(location) t;
	*l = cons(forwardL);
	UPDATE_TERM(*forwardL, forwardL);
	l = forwardL + 1;
	t = *l;
	if ( IS_HEAP_POINTER(t) ) goto updateNextTerm;
	break;

      case TSTR:
        t -= TSTR;
	forwardL = (location) *(location) t;
	*l = structure(forwardL);
	functor = *forwardL;
	if (isSymbol(functor)) {
	  for (i = arity(functor); i > 0; i--) {
	    forwardL++;
	    UPDATE_TERM(*forwardL, forwardL);
	  }
	}
	break;

      default: /* Atomic */
	/* Note: This shouldn't happen any more */
	break;
      }
}

static void updateHeapPointers(location newEnd)
{
  markTable = H0;
  H0 = (H0 == partitionB) ? partitionA : partitionB;
  Hb = (location) *(B-CHOICE_POINT_H_OFFSET);
  markTableInitializeMinimum = H;
  H  = newEnd;
}
