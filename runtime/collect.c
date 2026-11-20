/* Adapted from manager/sources/C/{overflows,garbageCollect}.c: synchronize
 * offboard state and dispatch the unchanged 1.0 collection algorithms.
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */
#include "include/gc_internal.h"

aq_manager *aq_gc_manager;
size_t NumberOfActiveArgumentRegisters;

static bool valid_end(location first, size_t size, word value) {
    return value >= (word)first && value - (word)first <= size * sizeof(word) &&
        (value - (word)first) % sizeof(word) == 0;
}

bool aq_manager_sync(aq_manager *m) {
    location r = m->statics[AQ_OFFBOARD_SECTION].first;
    aq_dynamic_section *d = m->dynamics;
    if (r[AQ_ATOM_TABLE] != (word)d[AQ_ATOMS].first ||
        r[AQ_ATOM_COUNT] > d[AQ_ATOMS].size) return false;
    word ends[AQ_DYNAMIC_COUNT] = {r[AQ_FIRM_NEXT], r[AQ_SYSTEM_NEXT],
        (word)(d[AQ_ATOMS].first + r[AQ_ATOM_COUNT]), r[AQ_H], r[AQ_TR],
        r[AQ_E] > r[AQ_B] ? r[AQ_E] : r[AQ_B], r[AQ_SDA_NEXT]};
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i)
        if (!valid_end(d[i].first, d[i].size, ends[i])) return false;
    if (!valid_end(d[AQ_HEAP].first, d[AQ_HEAP].size, r[AQ_HB]) ||
        !valid_end(d[AQ_STACK].first, d[AQ_STACK].size, r[AQ_E]) ||
        !valid_end(d[AQ_STACK].first, d[AQ_STACK].size, r[AQ_B])) return false;
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) d[i].next = (location)ends[i];
    m->heap_aux.hb = (location)r[AQ_HB];
    m->stack_aux.e = (location)r[AQ_E];
    m->stack_aux.b = (location)r[AQ_B];
    return true;
}

bool aq_manager_collect(aq_manager *m, size_t section, size_t active_arguments) {
    if (aq_gc_manager || active_arguments > AQ_OFFBOARD_SIZE - AQ_R0 ||
        (section != AQ_HEAP && section != AQ_FIRM && section != AQ_TRAIL)) return false;
    if (!aq_manager_sync(m)) return false;
    aq_dynamic_section *d = m->dynamics;
    /* The original compact() writes a forwarding pointer at H/firm_heap_next.
     * Its overflow policy reserves that cell; do not collect a hard-full heap.
     * A sentinel choicepoint must exist for trail reversal and HB restoration. */
    if (d[section].next == d[section].first + d[section].size ||
        m->stack_aux.b <= m->stack_aux.b0 ||
        (size_t)(d[AQ_TRAIL].next - d[AQ_TRAIL].first) % AQ_TRAIL_ENTRY_WORDS ||
        (size_t)(d[AQ_SDA].next - d[AQ_SDA].first) % AQ_TRAIL_ENTRY_WORDS) return false;
    aq_gc_manager = m;
    NumberOfActiveArgumentRegisters = active_arguments;
    if (section == AQ_HEAP) gCHeap();
    else if (section == AQ_FIRM) gCFirmHeap();
    else gCTrail();
    aq_gc_manager = NULL;
    return true;
}
