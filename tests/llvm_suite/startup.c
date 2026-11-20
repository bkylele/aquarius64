#include "manager.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void *fail_allocate(void *context, size_t bytes) {
    (void)context; (void)bytes;
    return NULL;
}
static void fail_release(void *context, void *ptr) {
    (void)context; (void)ptr;
    assert(false);
}

int main(void) {
    word firm[3], system[3], atoms[1], names[2], regs[AQ_OFFBOARD_SIZE] = {0};
    firm[0] = aq_integer(-3);
    firm[1] = (word)firm | AQ_TLST;
    firm[2] = AQ_TATM;
    system[0] = (word)(firm + 1) | AQ_TSTR;
    system[1] = (word)(system + 2);
    system[2] = aq_integer(-5);
    atoms[0] = names[0] = (word)system;
    names[1] = aq_integer(0);
    word firm_before[3], system_before[3];
    memcpy(firm_before, firm, sizeof(firm));
    memcpy(system_before, system, sizeof(system));
    size_t sizes[AQ_DYNAMIC_COUNT] = {16, 16, 16, 16, 16, 16, 16};
    aq_initial_tables t = {firm, system, atoms, 3, 3, 1, regs, names, 2, 16, 0, 0};
    aq_manager m = {0};
    aq_allocator fail = {NULL, fail_allocate, fail_release};
    assert(!aq_manager_start(&m, sizes, &t, &fail));
    assert(!m.arena.storage && names[0] == (word)system && !regs[AQ_B]);
    sizes[AQ_STACK] = AQ_CHOICE_LAST_ARGUMENT - 1;
    assert(!aq_manager_start(&m, sizes, &t, NULL));
    sizes[AQ_STACK] = 16;
    assert(aq_manager_start(&m, sizes, &t, NULL));
    assert(m.arena.regions == m.regions);
    for (size_t i = 1; i < AQ_REGION_COUNT; ++i)
        assert(m.regions[i].first == m.regions[i-1].first + m.regions[i-1].capacity);
    assert(m.firm.mark_table == m.firm.partition_a);
    assert(m.heap.mark_initialize_minimum == m.heap.partition_a);
    assert(m.dynamics[AQ_FIRM].first == m.firm.partition_b);
    assert(m.dynamics[AQ_HEAP].first == m.heap.partition_b);
    assert(m.dynamics[AQ_HEAP].auxiliary_descriptor.heap == &m.heap_aux);
    location f = m.dynamics[AQ_FIRM].first, s = m.dynamics[AQ_SYSTEM].first;
    assert(f[0] == aq_integer(-3) && f[1] == ((word)f | AQ_TLST));
    assert(s[0] == ((word)(f + 1) | AQ_TSTR) && s[1] == (word)(s + 2));
    assert(m.dynamics[AQ_ATOMS].first[0] == (word)s && names[0] == (word)s);
    assert(names[1] == aq_integer(0));
    assert(regs[AQ_FIRM_NEXT] == (word)(f + 3));
    assert(regs[AQ_SYSTEM_NEXT] == (word)(s + 3));
    assert(regs[AQ_ATOM_COUNT] == 1);
    assert(regs[AQ_E] == (word)m.dynamics[AQ_STACK].first);
    location b = (location)regs[AQ_B];
    assert(b == m.dynamics[AQ_STACK].first + AQ_CHOICE_LAST_ARGUMENT);
    assert(b[-AQ_CHOICE_H] == regs[AQ_H]);
    assert(b[-AQ_CHOICE_TR] == regs[AQ_TR]);
    assert(b[-AQ_CHOICE_E] == regs[AQ_E]);
    assert(b[-AQ_CHOICE_B] == regs[AQ_E]);
    assert(b[-AQ_CHOICE_SDA] == regs[AQ_SDA_NEXT]);
    assert(m.regions[AQ_STACK_REGION].used == AQ_CHOICE_LAST_ARGUMENT);
    for (size_t i = 0; i < t.ref_count; ++i)
        assert(m.statics[AQ_REF_SECTION].first[i] == aq_integer(0));
    assert(!memcmp(firm, firm_before, sizeof(firm)));
    assert(!memcmp(system, system_before, sizeof(system)));
    aq_manager_destroy(&m);
    aq_manager_destroy(&m);
    puts("startup: original section order, images, roots and sentinel passed");
}
