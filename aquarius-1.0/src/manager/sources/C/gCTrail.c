/*
 * manager/sources/C/gCTrail.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "types.h"
#include "memory.h"
#include "allocate.h"
#include "trace.h"
#include "utilities.h"
#include <stdio.h>

extern static_section_descriptor
  StaticSectionDescriptor[CARD_STATIC_SECTION];
extern dynamic_section_descriptor
  DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];

allocateTrail()
{
  location l0;

#if TRACE_TRAIL
  fprintf(stderr,
	  "allocate('trail',%d).\n",
	  DynamicSectionDescriptor[TRAIL].size);
#endif
  if ((l0 = allocate(DynamicSectionDescriptor[TRAIL].size)) != NULL)
    DynamicSectionDescriptor[TRAIL].next  =
    DynamicSectionDescriptor[TRAIL].first = l0;
  else
    handleAllocateError("allocate trail");
}

#if GC
nonnegative expandTrail()
{
  nonnegative expansion =
                 align(DynamicSectionDescriptor[TRAIL].expansion_factor*
		       DynamicSectionDescriptor[TRAIL].size);

#if TRACE_TRAIL | TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "expand('trail',%d).\n",
	  expansion);
#endif
  if (allocate(expansion) != NULL) {
    DynamicSectionDescriptor[TRAIL].size += expansion;
    return expansion;
  } else
    handleAllocateError("expand trail");
}

shiftTrail(shift)
nonnegative shift;
{
  location old0 = DynamicSectionDescriptor[TRAIL].first,
	    old = DynamicSectionDescriptor[TRAIL].next,
	    new = old+shift;

#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "begin_shift('trail',%d,%d).\n",
	  old-old0, clock());
#endif
  DynamicSectionDescriptor[TRAIL].next = new;
  while (old != old0)
    *--new = *--old;
  DynamicSectionDescriptor[TRAIL].first = new;
#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "end_shift('trail',%d).\n",
	  clock());
#endif
}

nonnegative GCTrailCount = 0;

static location Hb, Tr0, Tr, B0, B;

nonnegative gCTrail()
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;
  nonnegative initialActiveSize = DynamicSectionDescriptor[TRAIL].next-
				  DynamicSectionDescriptor[TRAIL].first,
	      finalActiveSize;
  nonnegative start_time, end_time, bytes_freed;

  start_time = clock();
  DynamicSectionDescriptor[TRAIL].gc_count++;
#if TRACE_TRAIL
  fprintf(stderr,
	  "begin_gc('trail',%d,%d).\n",
	  initialActiveSize, start_time);
#endif
  Hb  = DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb;
  Tr0 = DynamicSectionDescriptor[TRAIL].first;
  Tr  = DynamicSectionDescriptor[TRAIL].next;
  B0  = DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b0;
  B   = DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b;

  gCTrail1();

  DynamicSectionDescriptor[TRAIL].next = Tr;

  *(offboardRegisters+TR_OFFSET) =
    (word) Tr;

  finalActiveSize = Tr-Tr0;
  bytes_freed = initialActiveSize-finalActiveSize;
  DynamicSectionDescriptor[TRAIL].gc_bytes += bytes_freed;
  end_time = clock();
  DynamicSectionDescriptor[TRAIL].gc_time += end_time - start_time;
#if TRACE_TRAIL
  fprintf(stderr,
	  "end_gc('trail',%d,%d).\n",
	  finalActiveSize, end_time);
#endif

  return bytes_freed;
}

static location new;

static gCTrail1()
{
  location b = B, nextBDown, nextBUp = NULL, tr, tr0;

  /* Traverse the choice point stack from top to bottom, reversing saved
     b's. */
#if TRACE_TRAIL_1
  fprintf(stderr,
	  "begin_reverse_choice_points(%d,%d).\n",
	  DynamicSectionDescriptor[STACK].next-
	  DynamicSectionDescriptor[STACK].first, clock());
#endif
  while (b > B0) {
    nextBDown = (location) *(b-CHOICE_POINT_B_OFFSET);
    *(b-CHOICE_POINT_B_OFFSET) = (word) nextBUp;
    nextBUp = b;
    b = nextBDown;
  }
#if TRACE_TRAIL_1
  fprintf(stderr,
	  "end_reverse_choice_points(%d).\n",
	  clock());
#endif

  /* Traverse the choice point stack from bottom to top, reversing saved
     b's (thereby restoring their original values), compacting the trail
     a segment at a time (a segment lies between saved tr's in adjacent
     choice points) and updating saved tr's. */
#if TRACE_TRAIL_1
  fprintf(stderr,
	  "begin_unreverse_choice_points(%d,%d).\n",
	  DynamicSectionDescriptor[STACK].next-
	  DynamicSectionDescriptor[STACK].first, clock());
#endif
  b = nextBUp;
  nextBUp = (location) *(b-CHOICE_POINT_B_OFFSET);
  *(b-CHOICE_POINT_B_OFFSET) = (word) nextBDown;
  new = tr0 = (location) *(b-CHOICE_POINT_TR_OFFSET);
  while (b < B) {
    nextBDown = b;
    b = nextBUp;
    nextBUp = (location) *(b-CHOICE_POINT_B_OFFSET);
    *(b-CHOICE_POINT_B_OFFSET) = (word) nextBDown;
    tr = (location) *(b-CHOICE_POINT_TR_OFFSET);
    compactSegment(tr0, tr, (location) *(nextBDown-CHOICE_POINT_H_OFFSET));
    *(b-CHOICE_POINT_TR_OFFSET) = (word) new;
    tr0 = tr;
  }

  /* Compact the trail segment which lies above the saved tr in the top-
     most choice point and update Tr. */
  compactSegment(tr0, Tr, Hb);
  Tr = new;
#if TRACE_TRAIL_1
  fprintf(stderr,
	  "end_unreverse_choice_points(%d).\n",
	  clock());
#endif
}

static compactSegment(tr0, tr, hb)
location tr0, tr, hb;
{
#if TRACE_TRAIL_2
  location new0 = new;
#endif
  location l, varOrArgL;

#if TRACE_TRAIL_2
  fprintf(stderr,
	  "begin_compact_segment(%d,%d).\n",
	  tr-tr0, clock());
#endif

#if BDA
  for (l = tr0; l < tr; l += 2) {
    varOrArgL = (location) *l;
    if (varOrArgL < hb) {
      if (l > new) {
	*new = (word) varOrArgL;
	*(new+1) = *(l+1);
      }
      new += 2;
    }
  }
#else
  for (l = tr0; l < tr; l++) {
    varOrArgL = (location) *l;
    if (varOrArgL < hb) {
      if (l > new) {
	*new = (word) varOrArgL;
      }
      new++;
    }
  }
#endif

#if TRACE_TRAIL_2
  fprintf(stderr,
	  "end_compact_segment(%d,%d).\n",
	  new-new0, clock());
#endif
}
#endif
