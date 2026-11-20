/* Allocation/relocation adaptation of Aquarius 1.0
 * manager/sources/C/allocate.c and overflows.c: updateFromDynamicSection,
 * updateFromStaticSection, update, correctOverflows1, shiftDynamicSection.
 * Original copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Approved malloc-arena exception: allocate/copy/update/commit, never sbrk.
 * This is the allocation layer, not a replacement garbage collector.
 */
#include "include/arena.h"
#include <stdlib.h>
#include <string.h>

static void *system_allocate(void *context, size_t bytes) {
    (void)context;
    return malloc(bytes);
}
static void system_release(void *context, void *storage) {
    (void)context;
    free(storage);
}

static bool layout(const aq_region *regions, const size_t *sizes,
                   size_t count, size_t *total) {
    *total = 0;
    for (size_t i = 0; i < count; ++i) {
        size_t n = sizes ? sizes[i] : regions[i].capacity;
        if (!n || n < regions[i].capacity || regions[i].used > regions[i].capacity ||
            n > SIZE_MAX / sizeof(word) - *total)
            return false;
        *total += n;
    }
    return count != 0;
}

bool aq_arena_init(aq_arena *arena, aq_region *regions, size_t count,
                   const aq_allocator *allocator) {
    size_t total;
    aq_allocator alloc = allocator ? *allocator :
        (aq_allocator){NULL, system_allocate, system_release};
    if (!alloc.allocate || !alloc.release || !layout(regions, NULL, count, &total))
        return false;
    location storage = alloc.allocate(alloc.context, total * sizeof(word));
    if (!storage) return false;
    memset(storage, 0, total * sizeof(word));
    size_t offset = 0;
    for (size_t i = 0; i < count; ++i) {
        regions[i].first = storage + offset;
        offset += regions[i].capacity;
    }
    *arena = (aq_arena){storage, regions, count, alloc};
    return true;
}

/* Integer address differences avoid subtraction/comparison of unrelated C
 * pointers. Bounds are checked before constructing any new C pointer. */
static bool offset_in(word address, const aq_region *r, bool endpoint,
                      size_t *offset) {
    word base = (word)r->first;
    if (address < base) return false;
    word bytes = address - base;
    size_t limit = r->capacity * sizeof(word);
    if (bytes > limit || (!endpoint && bytes == limit) || bytes % sizeof(word))
        return false;
    *offset = bytes / sizeof(word);
    return true;
}

static word relocate(word value, const aq_arena *arena, const aq_region *next) {
    word tag = value & AQ_POINTER_MASK;
    if (tag == AQ_POINTER_MASK) return value; /* include/tags.h: isAtomic */
    word address = value & ~AQ_POINTER_MASK;
    for (size_t i = arena->count; i-- > 0;) {
        size_t offset;
        if (offset_in(address, &arena->regions[i], false, &offset))
            return (word)(next[i].first + offset) | tag;
    }
    return value; /* code addresses and other external references */
}

static location relocated_slot(location slot, const aq_arena *arena,
                               const aq_region *next) {
    return (location)relocate((word)slot, arena, next);
}

bool aq_arena_grow(aq_arena *arena, const size_t *sizes,
                   const aq_roots *roots, size_t root_count,
                   const aq_owned_root *owned, size_t owned_count) {
    size_t total;
    if (!sizes || !layout(arena->regions, sizes, arena->count, &total) ||
        arena->count > SIZE_MAX / sizeof(aq_region)) return false;
    /* Validate explicit ownership before any allocation or mutation. */
    for (size_t j = 0; j < owned_count; ++j) {
        size_t offset;
        if (owned[j].region >= arena->count ||
            (*owned[j].slot & AQ_POINTER_MASK) == AQ_POINTER_MASK ||
            !offset_in(*owned[j].slot & ~AQ_POINTER_MASK,
                       &arena->regions[owned[j].region], true, &offset)) return false;
    }
    aq_region *next = malloc(arena->count * sizeof(*next));
    if (!next) return false;
    location storage = arena->allocator.allocate(arena->allocator.context,
                                                 total * sizeof(word));
    if (!storage) { free(next); return false; }
    memset(storage, 0, total * sizeof(word));
    size_t offset = 0;
    for (size_t i = 0; i < arena->count; ++i) {
        next[i] = arena->regions[i];
        next[i].first = storage + offset;
        next[i].capacity = sizes[i];
        offset += sizes[i];
        memcpy(next[i].first, arena->regions[i].first,
               next[i].used * sizeof(word));
    }
    /* Original descending traversal, now into the replacement allocation.
     * Scan every declared live region/root: a base move invalidates fan-out
     * shortcuts that assumed only later sections shifted. */
    for (size_t i = arena->count; i-- > 0;)
        if (next[i].scan)
            for (size_t j = next[i].used; j-- > 0;)
                next[i].first[j] = relocate(next[i].first[j], arena, next);
    /* All validation/allocation is complete. The remaining commit cannot fail.
     * External root spans must be disjoint and outside the arena. */
    for (size_t i = 0; i < root_count; ++i)
        for (size_t j = roots[i].count; j-- > 0;) {
            location slot = roots[i].first + j;
            bool explicit_owner = false;
            for (size_t k = 0; k < owned_count; ++k)
                if (owned[k].slot == slot) { explicit_owner = true; break; }
            if (!explicit_owner) *slot = relocate(*slot, arena, next);
        }
    for (size_t j = 0; j < owned_count; ++j) {
        size_t i = owned[j].region, at = 0;
        word value = *owned[j].slot;
        (void)offset_in(value & ~AQ_POINTER_MASK, &arena->regions[i], true, &at);
        *relocated_slot(owned[j].slot, arena, next) =
            (word)(next[i].first + at) | (value & AQ_POINTER_MASK);
    }
    location old = arena->storage;
    arena->storage = storage;
    memcpy(arena->regions, next, arena->count * sizeof(*next));
    free(next);
    arena->allocator.release(arena->allocator.context, old);
    return true;
}

void aq_arena_destroy(aq_arena *arena) {
    if (!arena->storage) return;
    arena->allocator.release(arena->allocator.context, arena->storage);
    for (size_t i = 0; i < arena->count; ++i) arena->regions[i].first = NULL;
    arena->storage = NULL;
}
