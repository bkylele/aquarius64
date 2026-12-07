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
    size_t gc_margin[AQ_DYNAMIC_COUNT];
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
/* Quiescent allocation transaction, not the overflow policy/collector. Reads
 * current offboard bounds; caller has spilled all BAM state and supplies any
 * additional live foreign roots. Rejects invalid bounds/chains without mutation.
 * Capacities are per dynamic section, with both heap partitions grown equally.
 */
bool aq_manager_grow(aq_manager *, const size_t [AQ_DYNAMIC_COUNT],
                     const aq_roots *, size_t, const aq_owned_root *, size_t);
bool aq_manager_sync(aq_manager *);
/* Collector section is AQ_HEAP, AQ_FIRM or AQ_TRAIL; active argument count
 * follows the original manager contract. Not reentrant or signal-safe. */
bool aq_manager_collect(aq_manager *, size_t section, size_t active_arguments);
bool aq_manager_check_overflows(aq_manager *, size_t active_arguments);
/* Write the soft overflow limits (AQ_LIMIT_*) into the offboard registers.
 * Call before control returns to compiled code after anything that may move,
 * resize or re-margin a dynamic section. */
void aq_manager_publish_limits(aq_manager *);
_Static_assert(AQ_LIMIT_SYSTEM - AQ_LIMIT_FIRM == AQ_SYSTEM &&
               AQ_LIMIT_ATOMS - AQ_LIMIT_FIRM == AQ_ATOMS &&
               AQ_LIMIT_HEAP - AQ_LIMIT_FIRM == AQ_HEAP &&
               AQ_LIMIT_TRAIL - AQ_LIMIT_FIRM == AQ_TRAIL &&
               AQ_LIMIT_STACK - AQ_LIMIT_FIRM == AQ_STACK &&
               AQ_LIMIT_SDA - AQ_LIMIT_FIRM == AQ_SDA &&
               AQ_LIMIT_FIRM + AQ_DYNAMIC_COUNT <= AQ_R0,
               "limit slots follow the dynamic section order");
#endif
