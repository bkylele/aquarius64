/* Compatibility names for the ported 1.0 collector bodies. Layout constants
 * come from the unchanged memory.h; tags/word widths from representation.h. */
#ifndef AQ_GC_INTERNAL_H
#define AQ_GC_INTERNAL_H
#include "manager.h"
#include <time.h>
#define SDA 1
#define GC 1
#include "../../aquarius-1.0/src/include/memory.h"
typedef size_t nonnegative;
typedef char byte;
extern aq_manager *aq_gc_manager;
extern size_t NumberOfActiveArgumentRegisters, GCTrailCount;
#define StaticSectionDescriptor (aq_gc_manager->statics)
#define DynamicSectionDescriptor (aq_gc_manager->dynamics)
#define OFFBOARD_REGISTERS AQ_OFFBOARD_SECTION
#define FIRM_HEAP AQ_FIRM
#define SYSTEM_HEAP AQ_SYSTEM
#define ATOM_TABLE AQ_ATOMS
#define HEAP AQ_HEAP
#define TRAIL AQ_TRAIL
#define STACK AQ_STACK
#define SDA_QUEUE AQ_SDA
#define POINTER_TAG_MASK AQ_POINTER_MASK
#define TVAR AQ_TVAR
#define TLST AQ_TLST
#define TSTR AQ_TSTR
#define isSymbol(v) (((v) & (((word)1 << AQ_ATOMIC_TAG_BITS)-1)) == AQ_TATM)
#define arity(v) (((v) >> AQ_ATOMIC_TAG_BITS) & (((word)1 << AQ_SYMBOL_ARITY_BITS)-1))
#define IS_A_POINTER(v) (((v) & AQ_POINTER_MASK) != AQ_POINTER_MASK)
#define var(p) ((word)(p) | AQ_TVAR)
#define cons(p) ((word)(p) | AQ_TLST)
#define structure(p) ((word)(p) | AQ_TSTR)
#define tagged_integer(v) aq_integer(v)
#define maximum(a,b) ((a) > (b) ? (a) : (b))
#define minimum(a,b) ((a) < (b) ? (a) : (b))
size_t gCHeap(void);
size_t gCFirmHeap(void);
size_t gCTrail(void);
#endif
