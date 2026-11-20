/* Ported from aquarius-1.0/src/manager/sources/C/gCTrail.c.
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Original reversal/segment compaction; BDA enabled. Allocation in startup.c.
 */
#include "include/gc_internal.h"
static void gCTrail1(void);
static void compactSegment(location tr0, location tr, location hb);
nonnegative GCTrailCount = 0;

static location Hb, Tr0, Tr, B0, B;

nonnegative gCTrail(void)
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;
  nonnegative initialActiveSize = DynamicSectionDescriptor[TRAIL].next-
				  DynamicSectionDescriptor[TRAIL].first,
	      finalActiveSize;
  nonnegative start_time, end_time, bytes_freed;

  start_time = clock();
  DynamicSectionDescriptor[TRAIL].gc_count++;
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

  return bytes_freed;
}

static location new;

static void gCTrail1(void)
{
  location b = B, nextBDown = B0, nextBUp = NULL, tr, tr0;

  /* Traverse the choice point stack from top to bottom, reversing saved
     b's. */
  while (b > B0) {
    nextBDown = (location) *(b-CHOICE_POINT_B_OFFSET);
    *(b-CHOICE_POINT_B_OFFSET) = (word) nextBUp;
    nextBUp = b;
    b = nextBDown;
  }

  /* Traverse the choice point stack from bottom to top, reversing saved
     b's (thereby restoring their original values), compacting the trail
     a segment at a time (a segment lies between saved tr's in adjacent
     choice points) and updating saved tr's. */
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
}

static void compactSegment(location tr0, location tr, location hb)
{
  location l, varOrArgL;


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

}
