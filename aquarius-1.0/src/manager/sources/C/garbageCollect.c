/*
 * manager/sources/C/garbageCollect.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "types.h"
#include "memory.h"

#if GC
extern static_section_descriptor
  StaticSectionDescriptor[CARD_STATIC_SECTION];
extern dynamic_section_descriptor
  DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];

garbageCollect()
{
  extern nonnegative NumberOfActiveArgumentRegisters;

  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

  suspendOverflowCheck();

  /* Set number of active argument registers for garbage collecting
     the heap. */
  NumberOfActiveArgumentRegisters = 0;

  DynamicSectionDescriptor[HEAP].next =
    (location) *(offboardRegisters+H_OFFSET);
#if SDA
  DynamicSectionDescriptor[SDA_QUEUE].next =
    (location) *(offboardRegisters+SDA_QUEUE_NEXT_OFFSET);
#endif
  DynamicSectionDescriptor[TRAIL].next =
    (location) *(offboardRegisters+TR_OFFSET);

  DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb =
    (location) *(offboardRegisters+HB_OFFSET);
  DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e =
    (location) *(offboardRegisters+E_OFFSET);
  DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b =
    (location) *(offboardRegisters+B_OFFSET);

  gCHeap();

  resumeOverflowCheck();
}
#endif
