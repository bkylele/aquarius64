/*
 * manager/sources/C/overflows.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "types.h"
#include "terms.h"
#include "memory.h"
#include "registers.h"
#include "utilities.h"
#include "allocate.h"
#include "strings.h"
#include "trace.h"
#include <signal.h>
#include <stdio.h>

#if GC
extern static_section_descriptor
  StaticSectionDescriptor[CARD_STATIC_SECTION];
extern dynamic_section_descriptor
  DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];

#if (MC68020 | SPARC) & (HPUX | SUNOS)
location CheckForOverflowsH,
	 CheckForOverflowsTr,
	 CheckForOverflowsE,
	 CheckForOverflowsB;
#endif

#if MC68020
boolean
#endif
checkForOverflows(sig, code, scp)
int sig, code;
struct sigcontext *scp;
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

  *(offboardRegisters+OVERFLOW_OFFSET) = 1; /* It's time to check! */

  if (*(offboardRegisters+PROLOG_CONTEXT_OFFSET) != (word) 0)
    {

#if SPARC
      scp->sc_g1 = 1; /* Let Prolog know also */
#endif

#if MIPS
      scp->sc_regs[OVERFLOW_REGISTER_NUMBER] = 1;
#endif

#if MC68020
      return TRUE;
#endif

    }
#if MC68020
  else return FALSE;
#endif
}

nonnegative NumberOfActiveArgumentRegisters;

handleOverflows(numberOfActiveArgumentRegisters)
nonnegative numberOfActiveArgumentRegisters;
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

#if TRACE_HANDLE_OVERFLOWS
  fprintf(stderr,
	  "begin_handle_overflows(%d).\n",
	  clock());
#endif

  suspendOverflowCheck();

  /* Preserve number of active argument registers for garbage collecting
     the heap. */
  NumberOfActiveArgumentRegisters = numberOfActiveArgumentRegisters;

  DynamicSectionDescriptor[FIRM_HEAP].next =
    (location) *(offboardRegisters+FIRM_HEAP_NEXT_OFFSET);
  DynamicSectionDescriptor[SYSTEM_HEAP].next =
    (location) *(offboardRegisters+SYSTEM_HEAP_NEXT_OFFSET);
  DynamicSectionDescriptor[ATOM_TABLE].next =
       (location) *(offboardRegisters+ATOM_TABLE_OFFSET)+
    (nonnegative) *(offboardRegisters+ATOM_COUNT_OFFSET);
  DynamicSectionDescriptor[HEAP].next =
    (location) *(offboardRegisters+H_OFFSET);
#if SDA
  DynamicSectionDescriptor[SDA_QUEUE].next =
    (location) *(offboardRegisters+SDA_QUEUE_NEXT_OFFSET);
#endif
  DynamicSectionDescriptor[TRAIL].next =
    (location) *(offboardRegisters+TR_OFFSET);
  DynamicSectionDescriptor[STACK].next =
    maximum((location) *(offboardRegisters+E_OFFSET),
	    (location) *(offboardRegisters+B_OFFSET));

  DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb =
    (location) *(offboardRegisters+HB_OFFSET);
  DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e =
    (location) *(offboardRegisters+E_OFFSET);
  DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b =
    (location) *(offboardRegisters+B_OFFSET);

  if (checkForOverflows1())
      correctOverflows1();

  *(offboardRegisters+OVERFLOW_OFFSET) = 0;

  resumeOverflowCheck();

#if TRACE_HANDLE_OVERFLOWS
  fprintf(stderr,
	  "end_handle_overflows(%d).\n",
	  clock());
#endif
}

static boolean checkForOverflows1()
{
  dynamic_section dS;

#if TRACE_CHECK_FOR_OVERFLOWS
  fprintf(stderr,
	  "begin_check_for_overflows(%d).\n",
	  clock());
#endif
  for (dS = pred(CARD_DYNAMIC_SECTION); dS >= 0; dS = pred(dS))
    if (overflow(dS)) {
#if TRACE_CHECK_FOR_OVERFLOWS_1
      fprintf(stderr,
	      "overflow('%s').\n",
	      DynamicSectionDescriptor[dS].name);
#endif
#if TRACE_CHECK_FOR_OVERFLOWS
      fprintf(stderr,
	      "end_check_for_overflows(%d).\n",
	      clock());
#endif
      return TRUE;
    }

#if TRACE_CHECK_FOR_OVERFLOWS
  fprintf(stderr,
	  "end_check_for_overflows(%d).\n",
	  clock());
#endif
  return FALSE;
}

nonnegative total_ov_time = 0;

static correctOverflows1()
{
  dynamic_section dS0, dS1;
  nonnegative shift[CARD_DYNAMIC_SECTION], total_shift = 0,
              expansion, expandDynamicSection(),
              start_time, end_time;
  boolean overflow();
  dynamic_section_set toBeShifted = EMPTY_DYNAMIC_SECTION_SET;
  static_section sS;

  start_time = clock();

  /* (Virtually) expand overflowed sections and accumulate shifts. */
#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "begin_expand_overflowed_sections(%d).\n",
	  start_time);
#endif
  for (dS0 = 0; dS0 < CARD_DYNAMIC_SECTION; dS0 = succ(dS0)) {
    shift[dS0] = total_shift;
    if (overflow(dS0)) {
#if TRACE_HANDLE_OVERFLOWS_2
      fprintf(stderr,
	      "overflow('%s').\n",
	      DynamicSectionDescriptor[dS0].name);
#else
#if TRACE_FIRM_HEAP
      if (dS0 == FIRM_HEAP)
	fprintf(stderr,
		"overflow('firm heap').\n");
#endif
#if TRACE_HEAP
      if (dS0 == HEAP)
	fprintf(stderr,
		"overflow('heap').\n");
#endif
#if TRACE_TRAIL
      if (dS0 == TRAIL)
	fprintf(stderr,
		"overflow('trail').\n");
#endif
#if TRACE_OTHER
      if (dS0 != FIRM_HEAP && dS0 != HEAP && dS0 != TRAIL)
      fprintf(stderr,
	      "overflow('%s').\n",
	      DynamicSectionDescriptor[dS0].name);
#endif
#endif
      expansion = expandDynamicSection(dS0);
      total_shift += expansion;
    }
  }
#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "end_expand_overflowed_sections(%d).\n",
	  clock());
#endif

  /* Build set of sections with non-zero shifts. */
  for (dS0 = pred(CARD_DYNAMIC_SECTION); dS0 >= 0; dS0 = pred(dS0))
    if (shift[dS0] != 0)
      toBeShifted = dynamicSectionSetUnion(toBeShifted,
					   singletonDynamicSectionSet(dS0));

  /* Update from dynamic sections. */
#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "begin_update_from_dynamic_sections(%d).\n",
	  clock());
#endif
  for (dS0 = pred(CARD_DYNAMIC_SECTION); dS0 >= 0; dS0 = pred(dS0))
    if (dynamicSectionSetIntersection(toBeShifted,
				      DynamicSectionDescriptor[dS0].fan_out) !=
	EMPTY_DYNAMIC_SECTION_SET)
      updateFromDynamicSection(dS0, shift);
#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "end_update_from_dynamic_sections(%d).\n",
	  clock());
#endif

  /* Update from static sections. */
#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "begin_update_from_static_sections(%d).\n",
	  clock());
#endif
  for (sS = pred(CARD_STATIC_SECTION); sS >= 0; sS = pred(sS))
    if (dynamicSectionSetIntersection(toBeShifted,
				      StaticSectionDescriptor[sS].fan_out) !=
	EMPTY_DYNAMIC_SECTION_SET)
      updateFromStaticSection(sS, shift);
#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "end_update_from_static_sections(%d).\n",
	  clock());
#endif

  /* Shift sections with non-zero shifts. */
#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "begin_shift_sections(%d).\n",
	  clock());
#endif
  for (dS0 = pred(CARD_DYNAMIC_SECTION); dS0 >= 0; dS0 = pred(dS0))
    if (shift[dS0] != 0)
      shiftDynamicSection(dS0, shift[dS0]);

  end_time = clock();
  total_ov_time += end_time - start_time;

#if TRACE_HANDLE_OVERFLOWS_1
  fprintf(stderr,
	  "end_shift_sections(%d).\n",
	  end_time);
#endif
}

static boolean overflow(dS)
dynamic_section dS;
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;
  nonnegative activeSize = DynamicSectionDescriptor[dS].next-
			   DynamicSectionDescriptor[dS].first+1;
  location e, e0, b, b0;

  if (activeSize <= DynamicSectionDescriptor[dS].size-
		    DynamicSectionDescriptor[dS].margin)
    return FALSE;
  else if (activeSize <= DynamicSectionDescriptor[dS].size)
    return TRUE;
  else {
    fprintf(stderr,
    "[DISASTER: %s hard overflow\n", DynamicSectionDescriptor[dS].name);
    fprintf(stderr,
    " {Use command line options to increase initial size and/or margin.}]\n");
    fprintf(stderr, "cp    = %8x\n", *(offboardRegisters+CP_OFFSET));
    fprintf(stderr, "tcp   = %8x\n", *(offboardRegisters+TCP_OFFSET));
    e0 =
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e0;
    e =
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e;
    b0 =
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b0;
    b =
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b;
    while (e > e0 && b > b0) {
      if (e > b) {
        fprintf(stderr, "cp(e) = %8x\n", *(e-ENVIRONMENT_CP_OFFSET));
        e = (location) *(e-ENVIRONMENT_E_OFFSET);
      }
      else {
        fprintf(stderr, "cp(b) = %8x\n", *(b-CHOICE_POINT_CP_OFFSET));
        fprintf(stderr, " h(b) = %8x\n", *(b-CHOICE_POINT_H_OFFSET));
        b = (location) *(b-CHOICE_POINT_B_OFFSET);
      }
    }
    dumpRegisters(NULL);
    exit(-1);
  }
}

static nonnegative expandDynamicSection(dS)
dynamic_section dS;
{
  extern nonnegative FirmHeapGCMargin, HeapGCMargin, TrailGCMargin;

  nonnegative gCFirmHeap(), gCHeap(), gCTrail(),
	      expandFirmHeap(), expandHeap(), expandTrail(), expansion;

  /* Firm heap, heap and trail require special treatment because of
     garbage collection. */
  if (dS == FIRM_HEAP)
    if (gCFirmHeap() >= FirmHeapGCMargin)
      return 0;
    else
      return expandFirmHeap();
  else if (dS == HEAP)
    if (gCHeap() >= HeapGCMargin)
      return 0;
    else
      return expandHeap();
  else if (dS == TRAIL)
    if (gCTrail() >= TrailGCMargin)
      return 0;
    else
      return expandTrail();
  else {
    expansion = align(DynamicSectionDescriptor[dS].expansion_factor*
		DynamicSectionDescriptor[dS].size);
#if TRACE_OTHER | TRACE_HANDLE_OVERFLOWS_2
    fprintf(stderr,
	    "expand('%s',%d).\n",
	    DynamicSectionDescriptor[dS].name, expansion);
#endif
    if (allocate(expansion) != NULL) {
      DynamicSectionDescriptor[dS].size += expansion;
      return expansion;
    } else
      handleAllocateError(concatentateStrings(
			    "expand ", DynamicSectionDescriptor[dS].name));
  }
}

static updateFromDynamicSection(dS, shift)
dynamic_section dS;
nonnegative shift[CARD_DYNAMIC_SECTION];
{
  location l0 = DynamicSectionDescriptor[dS].first,
	    l = DynamicSectionDescriptor[dS].next;
  word current, updated, update();

#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "begin_update_from('%s',%d,%d).\n",
	  DynamicSectionDescriptor[dS].name, l-l0, clock());
#endif
  while (l != l0) {
    current = *--l;
    if ((updated = update(current, shift)) != current)
      *l = updated;
  }
#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "end_update_from('%s',%d).\n",
	  DynamicSectionDescriptor[dS].name, clock());
#endif
}

static updateFromStaticSection(sS, shift)
static_section sS;
nonnegative shift[CARD_DYNAMIC_SECTION];
{
  location l0 =    StaticSectionDescriptor[sS].first,
	    l = l0+StaticSectionDescriptor[sS].size;
  word current, updated, update();

#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "begin_update_from('%s',%d,%d).\n",
	  StaticSectionDescriptor[sS].name, l-l0, clock());
#endif
  while (l != l0) {
    current = *--l;
    if ((updated = update(current, shift)) != current)
      *l = updated;
  }
#if TRACE_HANDLE_OVERFLOWS_2
  fprintf(stderr,
	  "end_update_from('%s',%d).\n",
	  StaticSectionDescriptor[sS].name, clock());
#endif
}

static word update(current, shift)
word current;
nonnegative shift[CARD_DYNAMIC_SECTION];
{
  dynamic_section dS;

  if (!isAtomic(current))
    for (dS = pred(CARD_DYNAMIC_SECTION); dS >= 0; dS = pred(dS))
      if (DynamicSectionDescriptor[dS].first <= (location) current &&
	  DynamicSectionDescriptor[dS].next  >= (location) current)
	return (word) ((location) current+shift[dS]);

  return current;
}

static shiftDynamicSection(dS, shift)
dynamic_section dS;
nonnegative shift;
{
  location old0, old, new;
  nonnegative start_time, end_time;

  start_time = clock();

  /* Firm heap, heap and trail require special treatment because of
     garbage collection. */
  if (dS == FIRM_HEAP)
    shiftFirmHeap(shift);
  else if (dS == HEAP)
    shiftHeap(shift);
  else if (dS == TRAIL)
    shiftTrail(shift);
  else {
    old0 = DynamicSectionDescriptor[dS].first,
    old = DynamicSectionDescriptor[dS].next,
    new = old+shift;
#if TRACE_HANDLE_OVERFLOWS_2
    fprintf(stderr,
	    "begin_shift('%s',%d,%d).\n",
	    DynamicSectionDescriptor[dS].name, old-old0, start_time);
#endif
    DynamicSectionDescriptor[dS].next = new;
    while (old != old0)
      *--new = *--old;
    DynamicSectionDescriptor[dS].first = new;

    if (dS == STACK) {
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e0 += shift;
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e  += shift;
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b0 += shift;
      DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b  += shift;
    }
    end_time = clock();
    DynamicSectionDescriptor[dS].ov_time += end_time - start_time;
    DynamicSectionDescriptor[dS].ov_count++;
#if TRACE_HANDLE_OVERFLOWS_2
    fprintf(stderr,
	    "end_shift('%s',%d).\n",
	    DynamicSectionDescriptor[dS].name, end_time);
#endif
  }
}
#endif
