/* Allocation adaptation of manager/sources/C/{allocate,overflows}.c.
 * See docs/runtime-allocation.md for the approved exception and integration.
 */
#ifndef AQ_ARENA_H
#define AQ_ARENA_H
#include "representation.h"
#include <stdbool.h>
#include <stddef.h>

typedef struct {
    location first;
    size_t capacity, used;
    bool scan;                 /* false for raw collector metadata */
} aq_region;

typedef struct {
    void *context;
    void *(*allocate)(void *, size_t);
    void (*release)(void *, void *);
} aq_allocator;

typedef struct {
    location storage;
    aq_region *regions;         /* caller-owned, outside the arena */
    size_t count;
    aq_allocator allocator;
} aq_arena;

/* Disjoint external spans. Explicitly owned slots may also occur in spans;
 * their ownership mapping takes precedence over the generic traversal. */
typedef struct { location first; size_t count; } aq_roots;

/* Explicitly owned pointers, including one-past bounds and collector scratch
 * pointers. Slots may be external or within used arena storage. Register saved
 * H/TR/E/B fields as well as current offboard bounds when they can be one-past.
 * Each slot must occur only once here. Values are tagged words, not location
 * objects cast to word*: that would violate C's aliasing rules.
 */
typedef struct { location slot; size_t region; } aq_owned_root;

/* Default allocator is libc malloc/free. Custom allocators must provide fresh,
 * disjoint, word-aligned storage; intended for deterministic failure/move tests.
 * Capacities must be nonzero. No shrink; all sizes are words.
 */
bool aq_arena_init(aq_arena *, aq_region *, size_t, const aq_allocator *);
bool aq_arena_grow(aq_arena *, const size_t *, const aq_roots *, size_t,
                   const aq_owned_root *, size_t);
void aq_arena_destroy(aq_arena *);
#endif
