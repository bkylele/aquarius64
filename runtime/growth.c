/* Adapted from manager/sources/C/overflows.c: handleOverflows descriptor
 * synchronization and correctOverflows1 reference updates/section shifts.
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Approved allocation exception replaces nonnegative shifts by an atomic
 * arena transaction. No collection or overflow policy is implemented here.
 */
#include "include/manager.h"
#include <stdlib.h>

typedef struct { aq_owned_root *items; size_t count, capacity; } root_list;
static bool add(root_list *list, location slot, size_t region) {
    if (list->count == list->capacity) {
        size_t n = list->capacity ? list->capacity * 2 : 64;
        if (n < list->capacity || n > SIZE_MAX / sizeof(*list->items)) return false;
        void *p = realloc(list->items, n * sizeof(*list->items));
        if (!p) return false;
        list->items = p;
        list->capacity = n;
    }
    list->items[list->count++] = (aq_owned_root){slot, region};
    return true;
}

static bool offset(word value, const aq_region *r, size_t *at) {
    word base = (word)r->first;
    if (value < base || value - base > r->capacity * sizeof(word) ||
        (value - base) % sizeof(word)) return false;
    *at = (value - base) / sizeof(word);
    return true;
}

bool aq_manager_grow(aq_manager *m, const size_t sizes[AQ_DYNAMIC_COUNT],
                     const aq_roots *extra, size_t extra_count,
                     const aq_owned_root *extra_owned, size_t extra_owned_count) {
    aq_manager next = *m;
    next.arena.regions = next.regions;
    root_list owned = {0};
    aq_roots *roots = NULL;
    bool ok = false;
    size_t map[AQ_DYNAMIC_COUNT] = {AQ_FIRM_B, AQ_SYSTEM_REGION, AQ_ATOM_REGION,
                                   AQ_HEAP_B, AQ_TRAIL_REGION, AQ_STACK_REGION, AQ_SDA_REGION};
    /* Partition identity follows the collector's active descriptor, not a
     * fixed assumption that B stays active after startup. */
    if (m->dynamics[AQ_FIRM].first == m->firm.partition_a) map[AQ_FIRM] = AQ_FIRM_A;
    else if (m->dynamics[AQ_FIRM].first != m->firm.partition_b) goto done;
    if (m->dynamics[AQ_HEAP].first == m->heap.partition_a) map[AQ_HEAP] = AQ_HEAP_A;
    else if (m->dynamics[AQ_HEAP].first != m->heap.partition_b) goto done;
    location r = m->statics[AQ_OFFBOARD_SECTION].first;
    size_t capacities[AQ_REGION_COUNT];
    for (size_t i = 0; i < AQ_REGION_COUNT; ++i) capacities[i] = m->regions[i].capacity;
    word ends[AQ_DYNAMIC_COUNT] = {r[AQ_FIRM_NEXT], r[AQ_SYSTEM_NEXT], 0,
        r[AQ_H], r[AQ_TR], r[AQ_E] > r[AQ_B] ? r[AQ_E] : r[AQ_B], r[AQ_SDA_NEXT]};
    if (r[AQ_ATOM_TABLE] != (word)m->dynamics[AQ_ATOMS].first ||
        r[AQ_ATOM_COUNT] > m->dynamics[AQ_ATOMS].size) goto done;
    ends[AQ_ATOMS] = (word)(m->dynamics[AQ_ATOMS].first + r[AQ_ATOM_COUNT]);
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) {
        size_t used;
        if (sizes[i] < m->dynamics[i].size ||
            !offset(ends[i], &m->regions[map[i]], &used)) goto done;
        next.dynamics[i].next = (location)ends[i];
        next.dynamics[i].size = capacities[map[i]] = sizes[i];
        next.regions[map[i]].used = used;
        next.regions[map[i]].scan = true;
    }
    capacities[AQ_FIRM_A] = capacities[AQ_FIRM_B] = sizes[AQ_FIRM];
    capacities[AQ_HEAP_A] = capacities[AQ_HEAP_B] = sizes[AQ_HEAP];
    size_t inactive_firm = map[AQ_FIRM] == AQ_FIRM_A ? AQ_FIRM_B : AQ_FIRM_A;
    size_t inactive_heap = map[AQ_HEAP] == AQ_HEAP_A ? AQ_HEAP_B : AQ_HEAP_A;
    /* Preserve raw collector workspace without interpreting its bits as terms. */
    next.regions[inactive_firm].scan = next.regions[inactive_heap].scan = false;
    next.regions[inactive_firm].used = m->regions[inactive_firm].capacity;
    next.regions[inactive_heap].used = m->regions[inactive_heap].capacity;

    /* Stage C pointer fields as word objects: never alias location* as word*. */
    word values[2 * AQ_DYNAMIC_COUNT + 16];
    location *destinations[2 * AQ_DYNAMIC_COUNT + 16];
    size_t fields = 0;
#define SAVE(field, value, region) do { \
    values[fields] = (word)(value); destinations[fields] = &(field); \
    if (!add(&owned, &values[fields], (region))) goto done; ++fields; \
} while (0)
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) {
        SAVE(next.dynamics[i].first, m->dynamics[i].first, map[i]);
        SAVE(next.dynamics[i].next, ends[i], map[i]);
    }
    SAVE(next.heap_aux.hb, r[AQ_HB], map[AQ_HEAP]);
    SAVE(next.stack_aux.e0, m->stack_aux.e0, AQ_STACK_REGION);
    SAVE(next.stack_aux.b0, m->stack_aux.b0, AQ_STACK_REGION);
    SAVE(next.stack_aux.e, r[AQ_E], AQ_STACK_REGION);
    SAVE(next.stack_aux.b, r[AQ_B], AQ_STACK_REGION);
    SAVE(next.firm.partition_a, m->firm.partition_a, AQ_FIRM_A);
    SAVE(next.firm.partition_b, m->firm.partition_b, AQ_FIRM_B);
    SAVE(next.firm.mark_table, m->firm.mark_table, inactive_firm);
    SAVE(next.firm.mark_initialize_minimum, m->firm.mark_initialize_minimum, inactive_firm);
    SAVE(next.heap.partition_a, m->heap.partition_a, AQ_HEAP_A);
    SAVE(next.heap.partition_b, m->heap.partition_b, AQ_HEAP_B);
    SAVE(next.heap.mark_table, m->heap.mark_table, inactive_heap);
    SAVE(next.heap.mark_initialize_minimum, m->heap.mark_initialize_minimum, inactive_heap);
    SAVE(next.statics[AQ_REF_SECTION].first, m->statics[AQ_REF_SECTION].first, AQ_REF_REGION);
#undef SAVE
    const size_t reg_slots[] = {AQ_FIRM_NEXT, AQ_SYSTEM_NEXT, AQ_ATOM_TABLE,
        AQ_H, AQ_HB, AQ_TR, AQ_E, AQ_B, AQ_SDA_QUEUE, AQ_SDA_NEXT, AQ_REF_ID_HASH};
    const size_t reg_regions[] = {map[AQ_FIRM], map[AQ_SYSTEM], map[AQ_ATOMS],
        map[AQ_HEAP], map[AQ_HEAP], AQ_TRAIL_REGION, AQ_STACK_REGION,
        AQ_STACK_REGION, AQ_SDA_REGION, AQ_SDA_REGION, AQ_REF_REGION};
    for (size_t i = 0; i < sizeof(reg_slots) / sizeof(*reg_slots); ++i)
        if (!add(&owned, r + reg_slots[i], reg_regions[i])) goto done;

    /* Saved bounds may equal the following region's base. Walk real frame
     * links to supply their ownership; scanning raw stack words cannot tell. */
    const aq_region *stack = &m->regions[AQ_STACK_REGION];
    size_t b, e, b0, e0;
    if (!offset(r[AQ_B], stack, &b) || !offset(r[AQ_E], stack, &e) ||
        !offset((word)m->stack_aux.b0, stack, &b0) ||
        !offset((word)m->stack_aux.e0, stack, &e0)) goto done;
    while (b > b0) {
        if (b < AQ_CHOICE_LAST_ARGUMENT - 1) goto done;
        location cp = stack->first + b;
        if (!add(&owned, cp - AQ_CHOICE_B, AQ_STACK_REGION) ||
            !add(&owned, cp - AQ_CHOICE_E, AQ_STACK_REGION) ||
            !add(&owned, cp - AQ_CHOICE_H, map[AQ_HEAP]) ||
            !add(&owned, cp - AQ_CHOICE_TR, AQ_TRAIL_REGION) ||
            !add(&owned, cp - AQ_CHOICE_SDA, AQ_SDA_REGION)) goto done;
        size_t previous;
        if (!offset(cp[-AQ_CHOICE_B], stack, &previous) || previous >= b || previous < b0)
            goto done;
        b = previous;
    }
    while (e > e0) {
        if (e < AQ_ENV_E) goto done;
        location env = stack->first + e;
        if (!add(&owned, env - AQ_ENV_E, AQ_STACK_REGION)) goto done;
        size_t previous;
        if (!offset(env[-AQ_ENV_E], stack, &previous) || previous >= e || previous < e0)
            goto done;
        e = previous;
    }
    for (size_t i = 0; i < extra_owned_count; ++i)
        if (!add(&owned, extra_owned[i].slot, extra_owned[i].region)) goto done;
    if (extra_count > SIZE_MAX / sizeof(*roots) - 2) goto done;
    roots = malloc((extra_count + 2) * sizeof(*roots));
    if (!roots) goto done;
    roots[0] = (aq_roots){r, AQ_OFFBOARD_SIZE};
    roots[1] = (aq_roots){m->statics[AQ_NAME_SECTION].first, m->statics[AQ_NAME_SECTION].size};
    for (size_t i = 0; i < extra_count; ++i) roots[i + 2] = extra[i];
    if (!aq_arena_grow(&next.arena, capacities, roots, extra_count + 2,
                       owned.items, owned.count)) goto done;
    for (size_t i = 0; i < fields; ++i) *destinations[i] = (location)values[i];
    *m = next;
    m->arena.regions = m->regions;
    m->dynamics[AQ_HEAP].auxiliary_descriptor.heap = &m->heap_aux;
    m->dynamics[AQ_STACK].auxiliary_descriptor.stack = &m->stack_aux;
    ok = true;
done:
    free(roots);
    free(owned.items);
    return ok;
}
