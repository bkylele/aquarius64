/* Adapted from aquarius-1.0/src/include/types.h and manager/sources/C/startUp.c.
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Word counts/statistics use size_t rather than the original signed int.
 */
#ifndef AQ_MANAGER_H
#define AQ_MANAGER_H
#include "arena.h"

enum { AQ_FIRM, AQ_SYSTEM, AQ_ATOMS, AQ_HEAP, AQ_TRAIL, AQ_STACK, AQ_SDA,
       AQ_DYNAMIC_COUNT };
enum { AQ_OFFBOARD_SECTION, AQ_NAME_SECTION, AQ_REF_SECTION, AQ_STATIC_COUNT };
enum { AQ_REF_REGION, AQ_FIRM_A, AQ_FIRM_B, AQ_SYSTEM_REGION, AQ_ATOM_REGION,
       AQ_HEAP_A, AQ_HEAP_B, AQ_TRAIL_REGION, AQ_STACK_REGION, AQ_SDA_REGION,
       AQ_REGION_COUNT };
typedef struct {
    location first;
    size_t size;
    word fan_out;
    const char *name;
} aq_static_section;
typedef struct { location hb; } aq_heap_aux;
typedef struct { location e0, e, b0, b; } aq_stack_aux;
typedef struct {
    location first;
    size_t size;
    location next;
    size_t margin;
    float expansion_factor;
    word fan_out;
    size_t gc_count, gc_bytes, gc_time, ov_count, ov_time;
    const char *name;
    union { aq_heap_aux *heap; aq_stack_aux *stack; } auxiliary_descriptor;
} aq_dynamic_section;
typedef struct {
    location partition_a, partition_b, mark_table, mark_initialize_minimum;
} aq_heap_partitions;
typedef struct {
    aq_static_section statics[AQ_STATIC_COUNT];
    aq_dynamic_section dynamics[AQ_DYNAMIC_COUNT];
    aq_heap_aux heap_aux;
    aq_stack_aux stack_aux;
    aq_heap_partitions firm, heap;
    aq_region regions[AQ_REGION_COUNT];
    aq_arena arena;
} aq_manager;

/* Supplied word-form initial tables (C_STRINGS disabled), as emitted by the
 * back end. Their storage remains read-only. Hash/register storage is mutable,
 * external and must outlive the manager. Sizes are words, not bytes.
 */
typedef struct {
    const word *firm, *system, *atoms;
    size_t firm_count, system_count, atom_count;
    location offboard, names;
    size_t name_count, ref_count;
    word success, failure;
} aq_initial_tables;

/* Caller supplies a zero-initialized manager. Failure leaves it unchanged.
 * This ports allocation and table/stack initialization, not argv, signals,
 * overflow scheduling or entry/exit into compiled code. */
bool aq_manager_start(aq_manager *, const size_t [AQ_DYNAMIC_COUNT],
                      const aq_initial_tables *, const aq_allocator *);
void aq_manager_destroy(aq_manager *);
#endif
