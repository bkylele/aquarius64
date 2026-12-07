/* Adapted from manager/sources/C/overflows.c: checkForOverflows1,
 * overflow, expandDynamicSection and correctOverflows1.
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Collect specialized sections first, then perform one arena growth transaction.
 */
#include "include/manager.h"

bool aq_manager_check_overflows(aq_manager *m, size_t active) {
    if (active > AQ_OFFBOARD_SIZE - AQ_R0 || !aq_manager_sync(m)) return false;
    size_t sizes[AQ_DYNAMIC_COUNT];
    bool grow = false;
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) {
        aq_dynamic_section *d = &m->dynamics[i];
        size_t used = (size_t)(d->next - d->first);
        if (d->margin >= d->size || used >= d->size) return false; /* hard overflow */
        sizes[i] = d->size;
        if (used + 1 <= d->size - d->margin) continue;
        if (i == AQ_HEAP || i == AQ_FIRM || i == AQ_TRAIL) {
            if (!aq_manager_collect(m, i, active)) return false;
            size_t remaining = (size_t)(d->next - d->first);
            /* Original expandDynamicSection: decide by reclaimed words,
             * not by re-testing the soft-overflow threshold after collection. */
            if (used - remaining >= m->gc_margin[i]) continue;
        }
        /* The initial embedding profile uses the original 0.25 expansion
         * factor. Reject unimplemented configurations instead of silently
         * rounding float sizes or ignoring a caller's setting. */
        {
            if (d->expansion_factor != 0.25f) return false;
            size_t increment = d->size / 4;
            if (!increment) increment = 1;
            if (increment > SIZE_MAX - d->size) return false;
            sizes[i] += increment;
            grow = true;
        }
    }
    if (grow && !aq_manager_grow(m, sizes, NULL, 0, NULL, 0)) return false;
    m->statics[AQ_OFFBOARD_SECTION].first[AQ_OVERFLOW] = 0;
    return true;
}

/* The trigger above is used + 1 > size - margin, i.e. next >= first +
 * size - margin; a hard overflow (used >= size, or margin >= size) is past
 * that limit too, so compiled code reaches this function in every case the
 * unconditional per-entry call did. */
void aq_manager_publish_limits(aq_manager *m) {
    location r = m->statics[AQ_OFFBOARD_SECTION].first;
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) {
        aq_dynamic_section *d = &m->dynamics[i];
        size_t soft = d->margin < d->size ? d->size - d->margin : 0;
        r[AQ_LIMIT_FIRM + i] = i == AQ_ATOMS ? (word)soft : (word)(d->first + soft);
    }
}
