/* Adapted from aquarius-1.0/src/manager/sources/C/startUp.c:
 * setFanOuts, setAuxiliaryDescriptors, allocateSections, initializeSections,
 * initialize{RefIdHashTable,FirmHeap,SystemHeap,AtomTable,Stack},
 * updateNameHashTable and register initialization in startUp1.
 * Partition allocation follows gCHeap.c/allocateHeap and
 * gCFirmHeap.c/allocateFirmHeap (active B, mark table A).
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Approved allocation exception uses the arena instead of sbrk and explicit
 * image mappings instead of subtracting unrelated C pointers.
 */
#include "include/manager.h"
#include <string.h>

static const size_t region_for[AQ_DYNAMIC_COUNT] = {
    AQ_FIRM_B, AQ_SYSTEM_REGION, AQ_ATOM_REGION, AQ_HEAP_B,
    AQ_TRAIL_REGION, AQ_STACK_REGION, AQ_SDA_REGION
};
static const char *const names[AQ_DYNAMIC_COUNT] = {
    "firm heap", "system heap", "atom table", "heap", "trail", "stack", "sda queue"
};
#define SECTION(s) ((word)1 << (s))

static void setFanOuts(aq_manager *m) {
    m->statics[AQ_OFFBOARD_SECTION].fan_out = SECTION(AQ_DYNAMIC_COUNT) - 1;
    m->statics[AQ_NAME_SECTION].fan_out = SECTION(AQ_SYSTEM);
    m->statics[AQ_REF_SECTION].fan_out = SECTION(AQ_SYSTEM);
    m->dynamics[AQ_FIRM].fan_out = SECTION(AQ_FIRM);
    m->dynamics[AQ_SYSTEM].fan_out = SECTION(AQ_FIRM) | SECTION(AQ_SYSTEM) | SECTION(AQ_STACK);
    m->dynamics[AQ_ATOMS].fan_out = SECTION(AQ_SYSTEM);
    m->dynamics[AQ_HEAP].fan_out = SECTION(AQ_FIRM) | SECTION(AQ_SYSTEM) | SECTION(AQ_HEAP);
    m->dynamics[AQ_TRAIL].fan_out = SECTION(AQ_FIRM) | SECTION(AQ_HEAP);
    m->dynamics[AQ_STACK].fan_out = SECTION(AQ_FIRM) | SECTION(AQ_SYSTEM) |
        SECTION(AQ_HEAP) | SECTION(AQ_SDA) | SECTION(AQ_TRAIL) | SECTION(AQ_STACK);
    m->dynamics[AQ_SDA].fan_out = SECTION(AQ_FIRM) | SECTION(AQ_HEAP);
}

static word imageReference(word value, const word *old, size_t count, location new) {
    if ((value & AQ_POINTER_MASK) == AQ_POINTER_MASK || !count) return value;
    word address = value & ~AQ_POINTER_MASK, base = (word)old;
    if (address < base || address - base >= count * sizeof(word)) return value;
    word bytes = address - base;
    /* Tags occupy fewer bits than word alignment. Preserve byte offsets too. */
    return ((word)new + bytes) | (value & AQ_POINTER_MASK);
}

static void initializeSections(aq_manager *m, const aq_initial_tables *t) {
    aq_dynamic_section *d = m->dynamics;
    for (size_t i = t->ref_count; i-- > 0;)
        m->statics[AQ_REF_SECTION].first[i] = aq_integer(0);
    for (size_t i = t->firm_count; i-- > 0;)
        d[AQ_FIRM].first[i] = imageReference(t->firm[i], t->firm, t->firm_count,
                                            d[AQ_FIRM].first);
    for (size_t i = t->system_count; i-- > 0;) {
        word v = t->system[i];
        word f = imageReference(v, t->firm, t->firm_count, d[AQ_FIRM].first);
        d[AQ_SYSTEM].first[i] = f != v ? f :
            imageReference(v, t->system, t->system_count, d[AQ_SYSTEM].first);
    }
    for (size_t i = t->atom_count; i-- > 0;)
        d[AQ_ATOMS].first[i] = imageReference(t->atoms[i], t->system,
                                             t->system_count, d[AQ_SYSTEM].first);
    for (size_t i = t->name_count; i-- > 0;)
        t->names[i] = imageReference(t->names[i], t->system, t->system_count,
                                     d[AQ_SYSTEM].first);
    d[AQ_FIRM].next += t->firm_count;
    d[AQ_SYSTEM].next += t->system_count;
    d[AQ_ATOMS].next += t->atom_count;
    /* SDA-enabled original initial choicepoint includes a leading pad word. */
    location b = d[AQ_STACK].first + AQ_CHOICE_LAST_ARGUMENT;
    b[-AQ_CHOICE_SDA] = (word)d[AQ_SDA].next;
    b[-AQ_CHOICE_H] = (word)d[AQ_HEAP].next;
    b[-AQ_CHOICE_TR] = (word)d[AQ_TRAIL].next;
    b[-AQ_CHOICE_E] = (word)d[AQ_STACK].first;
    b[-AQ_CHOICE_CP] = t->success;
    b[-AQ_CHOICE_B] = (word)d[AQ_STACK].first;
    b[-AQ_CHOICE_RETRY] = t->failure;
    d[AQ_STACK].next = m->stack_aux.b = b;
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i)
        m->regions[region_for[i]].used = (size_t)(d[i].next - d[i].first);
}

static void initializeRegisters(aq_manager *m, const aq_initial_tables *t) {
    location r = t->offboard;
    aq_dynamic_section *d = m->dynamics;
    r[AQ_NAME_HASH] = (word)t->names;
    r[AQ_ATOM_TABLE] = (word)d[AQ_ATOMS].first;
    r[AQ_ATOM_COUNT] = t->atom_count;
    r[AQ_SYSTEM_NEXT] = (word)d[AQ_SYSTEM].next;
    r[AQ_FIRM_NEXT] = (word)d[AQ_FIRM].next;
    r[AQ_REF_ID_HASH] = (word)m->statics[AQ_REF_SECTION].first;
    r[AQ_HB] = (word)m->heap_aux.hb;
    r[AQ_H] = (word)d[AQ_HEAP].next;
    r[AQ_SDA_QUEUE] = (word)d[AQ_SDA].first;
    r[AQ_SDA_NEXT] = (word)d[AQ_SDA].next;
    r[AQ_TR] = (word)d[AQ_TRAIL].next;
    r[AQ_E] = (word)m->stack_aux.e;
    r[AQ_B] = (word)m->stack_aux.b;
    r[AQ_CP] = t->success;
    r[AQ_PROLOG_CONTEXT] = r[AQ_OVERFLOW] = 0;
}

bool aq_manager_start(aq_manager *m, const size_t sizes[AQ_DYNAMIC_COUNT],
                      const aq_initial_tables *t, const aq_allocator *allocator) {
    if (!t->offboard || !t->names || !t->name_count || !t->ref_count ||
        (t->firm_count && !t->firm) || (t->system_count && !t->system) ||
        (t->atom_count && !t->atoms) || t->firm_count > sizes[AQ_FIRM] ||
        t->system_count > sizes[AQ_SYSTEM] || t->atom_count > sizes[AQ_ATOMS] ||
        sizes[AQ_STACK] < AQ_CHOICE_LAST_ARGUMENT) return false;
    /* Prepare allocation without mutating the caller or its external tables. */
    aq_manager initial = {0};
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) {
        initial.dynamics[i].size = sizes[i];
        initial.dynamics[i].name = names[i];
        /* Explicit-capacity embedding profile: retain headroom even for tiny
         * test arenas. Original command-line defaults are not installed here. */
        initial.dynamics[i].margin = sizes[i] / 2;
        initial.dynamics[i].expansion_factor = 0.25f;
        initial.gc_margin[i] = sizes[i] / 4;
        initial.regions[region_for[i]] = (aq_region){NULL, sizes[i], 0, true};
    }
    initial.regions[AQ_REF_REGION] = (aq_region){NULL, t->ref_count, t->ref_count, true};
    initial.regions[AQ_FIRM_A] = (aq_region){NULL, sizes[AQ_FIRM], 0, false};
    initial.regions[AQ_HEAP_A] = (aq_region){NULL, sizes[AQ_HEAP], 0, false};
    if (!aq_arena_init(&initial.arena, initial.regions, AQ_REGION_COUNT, allocator))
        return false;
    *m = initial;
    m->arena.regions = m->regions; /* repair pointer into temporary descriptor */
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i)
        m->dynamics[i].first = m->dynamics[i].next = m->regions[region_for[i]].first;
    m->heap_aux.hb = m->dynamics[AQ_HEAP].first;
    m->stack_aux = (aq_stack_aux){m->dynamics[AQ_STACK].first,
        m->dynamics[AQ_STACK].first, m->dynamics[AQ_STACK].first, m->dynamics[AQ_STACK].first};
    m->dynamics[AQ_HEAP].auxiliary_descriptor.heap = &m->heap_aux;
    m->dynamics[AQ_STACK].auxiliary_descriptor.stack = &m->stack_aux;
    location fa = m->regions[AQ_FIRM_A].first, ha = m->regions[AQ_HEAP_A].first;
    m->firm = (aq_heap_partitions){fa, m->regions[AQ_FIRM_B].first, fa, fa};
    m->heap = (aq_heap_partitions){ha, m->regions[AQ_HEAP_B].first, ha, ha};
    m->statics[AQ_OFFBOARD_SECTION] = (aq_static_section){t->offboard, AQ_OFFBOARD_SIZE, 0, "offboard registers"};
    m->statics[AQ_NAME_SECTION] = (aq_static_section){t->names, t->name_count, 0, "name hash table"};
    m->statics[AQ_REF_SECTION] = (aq_static_section){m->regions[AQ_REF_REGION].first, t->ref_count, 0, "ref id hash table"};
    setFanOuts(m);
    initializeSections(m, t);
    initializeRegisters(m, t);
    return true;
}

void aq_manager_destroy(aq_manager *m) {
    aq_arena_destroy(&m->arena);
    memset(m, 0, sizeof(*m));
}
