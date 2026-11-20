/*
 * manager/sources/C/gCHeap.c is part of Aquarius Prolog.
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

#define IS_HEAP_POINTER(V) ( IS_A_POINTER(V) && \
			     ((word) H0 <= (V)) && ((V) < (word) H) )

#define UPDATE_TERM(V, L) if ( IS_HEAP_POINTER(V) ) updateTerm(V, L)

extern static_section_descriptor
  StaticSectionDescriptor[CARD_STATIC_SECTION];
extern dynamic_section_descriptor
  DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];

static location partitionA, partitionB;

static location markTable, markTableInitializeMinimum;

allocateHeap()
{
#if TRACE_HEAP
  fprintf(stderr,
	  "allocate('heap',%d).\n",
	  DynamicSectionDescriptor[HEAP].size);
#endif
  if (((partitionA = allocate(DynamicSectionDescriptor[HEAP].size)) != NULL) &&
      ((partitionB = allocate(DynamicSectionDescriptor[HEAP].size)) != NULL)) {
    markTable		       =
    markTableInitializeMinimum = partitionA;
    DynamicSectionDescriptor[HEAP].next  =
    DynamicSectionDescriptor[HEAP].first = partitionB;

    DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb = partitionB;
  } else
    handleAllocateError("allocate heap");
}

#if GC
nonnegative expandHeap()
{
  nonnegative expansion =
                 align(DynamicSectionDescriptor[HEAP].expansion_factor*
		       DynamicSectionDescriptor[HEAP].size);

#if TRACE_HEAP | TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "expand('heap',%d).\n",
	  expansion);
#endif
  if ((allocate(expansion) != NULL) &&
      (allocate(expansion) != NULL)) {
    if (DynamicSectionDescriptor[HEAP].first == partitionB) switchPartitions();
    partitionB += expansion;
    markTable += expansion;
    markTableInitializeMinimum =
      maximum(markTable, markTableInitializeMinimum);
    DynamicSectionDescriptor[HEAP].size += expansion;
    return expansion*2;
  } else
    handleAllocateError("expand heap");
}

shiftHeap(shift)
nonnegative shift;
{
  register location old0 = DynamicSectionDescriptor[HEAP].first,
	            old = DynamicSectionDescriptor[HEAP].next,
	            new = old+shift;

#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "begin_shift('heap',%d,%d).\n",
	  old-old0, clock());
#endif
  partitionA += shift;
  partitionB += shift;
  markTable += shift;
  markTableInitializeMinimum =
    maximum(markTable, markTableInitializeMinimum);
  DynamicSectionDescriptor[HEAP].next = new;
  while (old != old0)
    *--new = *--old;
  DynamicSectionDescriptor[HEAP].first = new;

  DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb += shift;
#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "end_shift('heap',%d).\n",
	  clock());
#endif
}

static location H0, H;
static location Hb, Tr0, Tr, E0, E, B0, B,
		ZerothArgumentRegister, LastActiveArgumentRegister;
#if SDA
static location Sda_queue, Sda_queue_next;
#endif

static nonnegative gCTrailCount0 = 0;

nonnegative gCHeap()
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
#if TRACE_HEAP
  fprintf(stderr,
	  "begin_gc('heap',%d,%d).\n",
	  initialActiveSize, start_time);
#endif
  H0 =
    DynamicSectionDescriptor[HEAP].first;
  Hb =
    DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb;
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
#if TRACE_HEAP
  fprintf(stderr,
	  "end_gc('heap',%d,%d).\n",
	  finalActiveSize, end_time);
#endif

  return bytes_freed;
}

static gCHeap1()
{
  location newEnd;

  mark();
  compact(&newEnd);
  update(newEnd);
}

static mark()
{
#if TRACE_HEAP_1
  fprintf(stderr,
	  "begin_mark(%d).\n",
	  clock());
#endif
  initializeMarkTable();
  markFromArgumentRegisters();
  markFromEnvironments();
  markFromChoicePoints();
  markFromTrail();
#if SDA
  markFromSdaQueue();
#endif
#if TRACE_HEAP_1
  fprintf(stderr,
	  "end_mark(%d).\n",
	  clock());
#endif
}

static initializeMarkTable()
{
  register location l, maximumL = markTable+(H-H0)-1;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_initialize_mark_table(%d,%d).\n",
	  maximumL-markTableInitializeMinimum, clock());
#endif
  for (l = markTableInitializeMinimum; l <= maximumL; l++)
    *l = (word) 0;
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_initialize_mark_table(%d).\n",
	  clock());
#endif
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

static markFromArgumentRegisters()
{
  register location l, last=LastActiveArgumentRegister;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_mark_from_argument_registers(%d,%d).\n",
	  NumberOfActiveArgumentRegisters, clock());
#endif
  for (l = ZerothArgumentRegister; l <= last; l++)
    markTerm(*l);
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_mark_from_argument_registers(%d).\n",
	  clock());
#endif
}

static markFromEnvironments()
{
  register location e = E, b = B, E0r=E0, nextE,
                    firstPermanent, lastPermanent, l;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_mark_from_environments(%d,%d).\n",
	  maximum(E, B)-minimum(E0, B0), clock());
#endif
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
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_mark_from_environments(%d).\n",
	  clock());
#endif
}

static markFromChoicePoints()
{
  register location b = B, B0r=B0, nextB, nextE,
                    firstArgument, lastArgument, l;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_mark_from_choice_points(%d,%d).\n",
	  maximum(E, B)-minimum(E0, B0), clock());
#endif
  while (b > B0r) {
    nextB = (location) *(b-CHOICE_POINT_B_OFFSET);
    nextE = (location) *(b-CHOICE_POINT_E_OFFSET);
    firstArgument = maximum(nextB, nextE);
    lastArgument = b-CHOICE_POINT_LAST_ARGUMENT_OFFSET;
    for (l = firstArgument; l <= lastArgument; l++)
      markTerm(*l);
    b = nextB;
  }
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_mark_from_choice_points(%d).\n",
	  clock());
#endif
}

static markFromTrail()
{
  register location l, Tr0r=Tr0;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_mark_from_trail(%d,%d).\n",
	  Tr-Tr0, clock());
#endif

#if BDA
  for (l = Tr-2; l >= Tr0r; l -= 2) {
    markLocation((location) *l);
    markTerm(*(l+1));
  }
#else
  for (l = Tr-1; l >= Tr0r; l--) {
    markLocation((location) *l);
  }
#endif

#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_mark_from_trail(%d).\n",
	  clock());
#endif
}

#if SDA
static markFromSdaQueue()
{
  register location l, last=Sda_queue_next;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_mark_from_sda_queue(%d,%d).\n",
	  Sda_queue_next-Sda_queue, clock());
#endif
  for (l = Sda_queue; l < last; l += 2) {
    markLocation((location) *l);
    markTerm(*(l+1));
  }
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_mark_from_sda_queue(%d).\n",
	  clock());
#endif
}
#endif

static markTerm(t)
word t;
{
  register nonnegative i;
  register word functor;

markNextTerm:
  if (((word) H0 <= t) && (t < (word) H))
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

static compact(newEnd)
  location *newEnd;
{
  register location l, new, Hr=H, H0r=H0, markTable_r=markTable;

#if TRACE_HEAP_1
  fprintf(stderr,
	  "begin_compact(%d).\n",
	  clock());
#endif
  new = (H0r == partitionB) ? partitionA : partitionB;
  for (l = H0r; l < Hr; l++) {
    if (marked_r(l)) {
#if HEAP_ALIGN_2
      /* The following will make sure the new heap entries are even word
	 aligned if they need to be.  But it's overkill.  We really only
	 need to align list heads and structure functors.  Maybe we could
	 mark entries as such, and only align those. */
      if (even(l) && odd(new))
	new++;
#endif
      *new = *l;
      *l = (word) new;
      new++;
    } else
      *l = (word) new;
  }
#if HEAP_ALIGN_2
  if (odd(new))
      new++;
#endif
  *Hr = (word) new;
  *newEnd = new;
#if TRACE_HEAP_1
  fprintf(stderr,
	  "end_compact(%d).\n",
	  clock());
#endif
}

static update(newEnd)
  location newEnd;
{
#if TRACE_HEAP_1
  fprintf(stderr,
	  "begin_update(%d).\n",
	  clock());
#endif
  updateFromArgumentRegisters();
  updateFromEnvironments();
  updateFromChoicePoints();
  updateFromTrail();
#if SDA
  updateFromSdaQueue();
#endif
  updateHeapPointers(newEnd);
#if TRACE_HEAP_1
  fprintf(stderr,
	  "end_update(%d).\n",
	  clock());
#endif
}

static updateFromArgumentRegisters()
{
  register location l, last=LastActiveArgumentRegister;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_update_from_argument_registers(%d,%d).\n",
	  NumberOfActiveArgumentRegisters, clock());
#endif
  for (l = ZerothArgumentRegister; l <= last; l++)
    UPDATE_TERM(*l, l);
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_update_from_argument_registers(%d).\n",
	  clock());
#endif
}

static updateFromEnvironments()
{
  register location e = E, b = B, E0r = E0, nextE,
                    firstPermanent, lastPermanent, l;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_update_from_environments(%d,%d).\n",
	  maximum(E, B)-minimum(E0, B0), clock());
#endif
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
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_update_from_environments(%d).\n",
	  clock());
#endif
}

static updateFromChoicePoints()
{
  register location b = B, B0r=B0, nextB, nextE,
                    firstArgument, lastArgument, l;
  register word newH;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_update_from_choice_points(%d,%d).\n",
	  maximum(E, B)-minimum(E0, B0), clock());
#endif
  while (b > B0r) {
    nextB = (location) *(b-CHOICE_POINT_B_OFFSET);
    nextE = (location) *(b-CHOICE_POINT_E_OFFSET);
    firstArgument = maximum(nextB, nextE);
    lastArgument = b-CHOICE_POINT_LAST_ARGUMENT_OFFSET;
    for (l = firstArgument; l <= lastArgument; l++)
      UPDATE_TERM(*l, l);
    newH = *((location) *(b-CHOICE_POINT_H_OFFSET));
#if HEAP_ALIGN_2
    if (odd(newH)) newH += (1<<LOG_2_BYTES_PER_WORD);
#endif
    *(b-CHOICE_POINT_H_OFFSET) = newH;
    b = nextB;
  }
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_update_from_choice_points(%d).\n",
	  clock());
#endif
}

static updateFromTrail()
{
  register location l, Tr0r=Tr0;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_update_from_trail(%d,%d).\n",
	  Tr-Tr0, clock());
#endif

#if BDA
  for (l = Tr-2; l >= Tr0r; l -= 2) {
    *l = *((location) *l);
    UPDATE_TERM(*(l+1), l+1);
  }
#else
  for (l = Tr-1; l >= Tr0r; l--) {
    *l = *((location) *l);
  }
#endif

#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_update_from_trail(%d).\n",
	  clock());
#endif
}

#if SDA
static updateFromSdaQueue()
{
  register location l, last=Sda_queue_next;

#if TRACE_HEAP_2
  fprintf(stderr,
	  "begin_update_from_sda_queue(%d,%d).\n",
	  Sda_queue_next-Sda_queue, clock());
#endif
  for (l = Sda_queue; l < last; l += 2) {
    *l = *((location) *l);
    UPDATE_TERM(*(l+1), l+1);
  }
#if TRACE_HEAP_2
  fprintf(stderr,
	  "end_update_from_sda_queue(%d).\n",
	  clock());
#endif
}
#endif

static updateTerm(t, l)
word t;
location l;
{
  register location forwardL;
  register nonnegative i;
  register word functor;

updateNextTerm:
    switch (t & POINTER_TAG_MASK) {

      case TVAR:
#if TVAR != 0
        t -= TVAR;
#endif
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

static updateHeapPointers(newEnd)
  location newEnd;
{
  markTable = H0;
  H0 = (H0 == partitionB) ? partitionA : partitionB;
  Hb = (location) *(B-CHOICE_POINT_H_OFFSET);
#if HEAP_ALIGN_2
  if (odd(Hb)) Hb++;
#endif
  markTableInitializeMinimum = H;
  H  = newEnd;
#if HEAP_ALIGN_2
  if( odd(H)  ) fprintf(stderr, "Odd h:  %x\n", H);
#endif
}

static switchPartitions()
{
  extern nonnegative NumberOfActiveArgumentRegisters;

  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

#if TRACE_HEAP | TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "begin_switch_partitions('heap',%d,%d).\n",
	  DynamicSectionDescriptor[HEAP].next-
	  DynamicSectionDescriptor[HEAP].first, clock());
#endif
  H0 =
    DynamicSectionDescriptor[HEAP].first;
  Hb =
    DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb;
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

  switchPartitions1();

  DynamicSectionDescriptor[HEAP].first			       = H0;
  DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb = Hb;
  DynamicSectionDescriptor[HEAP].next			       = H;

  *(offboardRegisters+HB_OFFSET) =
    (word) Hb;
  *(offboardRegisters+H_OFFSET) =
    (word) H;
#if TRACE_HEAP | TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "end_switch_partitions('heap',%d).\n",
	  clock());
#endif
}

static switchPartitions1()
{
  location newEnd;

  copy(&newEnd);
  update(newEnd);
}

static copy(newEnd)
  location *newEnd;
{
  register location l, Hr=H;
  register location new;

#if TRACE_HEAP_1
  fprintf(stderr,
	  "begin_copy(%d).\n",
	  clock());
#endif
  new = (H0 == partitionB) ? partitionA : partitionB;
  for (l = H0; l < Hr; l++) {
    *new = *l;
    *l = (word) new;
    new++;
  }
  *H = (word) new;
  *newEnd = new;
#if TRACE_HEAP_1
  fprintf(stderr,
	  "end_copy(%d).\n",
	  clock());
#endif
}
#endif
