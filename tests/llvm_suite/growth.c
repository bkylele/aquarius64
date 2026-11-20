#include "manager.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void *allocate(void *context, size_t bytes) {
    return *(bool *)context ? NULL : malloc(bytes);
}
static void release(void *context, void *p) { (void)context; free(p); }

static void exercise(bool active_a) {
    bool fail = false;
    aq_allocator allocator = {&fail, allocate, release};
    word regs[AQ_OFFBOARD_SIZE] = {0}, names[1] = {AQ_TINT};
    aq_initial_tables t = {.offboard = regs, .names = names,
                          .name_count = 1, .ref_count = 16};
    size_t sizes[AQ_DYNAMIC_COUNT] = {16, 16, 16, 16, 16, 16, 16};
    aq_manager m = {0};
    assert(aq_manager_start(&m, sizes, &t, &allocator));
    if (active_a) {
        m.dynamics[AQ_HEAP].first = m.dynamics[AQ_HEAP].next = m.heap.partition_a;
        m.dynamics[AQ_FIRM].first = m.dynamics[AQ_FIRM].next = m.firm.partition_a;
        m.heap.mark_table = m.heap.mark_initialize_minimum = m.heap.partition_b;
        m.firm.mark_table = m.firm.mark_initialize_minimum = m.firm.partition_b;
        regs[AQ_FIRM_NEXT] = (word)m.firm.partition_a;
        regs[AQ_H] = regs[AQ_HB] = (word)m.heap.partition_a;
        ((location)regs[AQ_B])[-AQ_CHOICE_H] = regs[AQ_H];
    }
    for (size_t round = 0; round < 5; ++round) {
        location h = m.dynamics[AQ_HEAP].first;
        location tr = m.dynamics[AQ_TRAIL].first;
        location sq = m.dynamics[AQ_SDA].first;
        location stack = m.dynamics[AQ_STACK].first;
        size_t old_heap = sizes[AQ_HEAP], old_trail = sizes[AQ_TRAIL];
        h[0] = (word)h;
        h[1] = aq_integer(-9);
        tr[0] = (word)h;
        tr[1] = aq_integer(-7);
        sq[0] = (word)h | AQ_TLST;
        regs[AQ_R0] = (word)(h + 1) | AQ_TSTR;
        regs[AQ_H] = regs[AQ_HB] = (word)(h + old_heap);
        regs[AQ_TR] = (word)(tr + old_trail);
        regs[AQ_SDA_NEXT] = (word)(sq + sizes[AQ_SDA]);
        location b = stack + 16;
        b[-AQ_CHOICE_B] = (word)(stack + AQ_CHOICE_LAST_ARGUMENT);
        b[-AQ_CHOICE_E] = (word)stack;
        b[-AQ_CHOICE_H] = regs[AQ_H];
        b[-AQ_CHOICE_TR] = regs[AQ_TR];
        b[-AQ_CHOICE_SDA] = regs[AQ_SDA_NEXT];
        b[-AQ_CHOICE_CP] = b[-AQ_CHOICE_RETRY] = 0;
        regs[AQ_B] = (word)b;
        /* Raw workspace contains an address-looking bit pattern. */
        m.heap.mark_table[0] = (word)h;
        word raw = m.heap.mark_table[0];
        word foreign = (word)(h + old_heap);
        aq_owned_root owned = {&foreign, active_a ? AQ_HEAP_A : AQ_HEAP_B};
        aq_manager before = m;
        word regs_before[AQ_OFFBOARD_SIZE];
        memcpy(regs_before, regs, sizeof(regs));
        for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) sizes[i] += 16;
        fail = true;
        assert(!aq_manager_grow(&m, sizes, NULL, 0, &owned, 1));
        fail = false;
        assert(!memcmp(&m, &before, sizeof(m)));
        assert(!memcmp(regs, regs_before, sizeof(regs)));
        assert(foreign == (word)(h + old_heap));
        word link = b[-AQ_CHOICE_B];
        b[-AQ_CHOICE_B] = (word)b;
        assert(!aq_manager_grow(&m, sizes, NULL, 0, &owned, 1));
        b[-AQ_CHOICE_B] = link;
        assert(aq_manager_grow(&m, sizes, NULL, 0, &owned, 1));
        h = m.dynamics[AQ_HEAP].first;
        b = (location)regs[AQ_B];
        assert(h[0] == (word)h && h[1] == aq_integer(-9));
        assert(regs[AQ_H] == (word)(h + old_heap));
        assert(foreign == regs[AQ_H] && b[-AQ_CHOICE_H] == foreign);
        assert(b[-AQ_CHOICE_TR] == regs[AQ_TR]);
        assert(b[-AQ_CHOICE_SDA] == regs[AQ_SDA_NEXT]);
        assert(m.dynamics[AQ_HEAP].next == (location)regs[AQ_H]);
        assert(m.heap_aux.hb == (location)regs[AQ_HB]);
        assert(m.stack_aux.b == b);
        assert(m.dynamics[AQ_TRAIL].first[0] == (word)h);
        assert(m.heap.mark_table[0] == raw);
        assert(regs[AQ_R0] == ((word)(h + 1) | AQ_TSTR));
        assert(m.arena.regions == m.regions);
        assert(m.dynamics[AQ_HEAP].auxiliary_descriptor.heap == &m.heap_aux);
    }
    aq_manager_destroy(&m);
}
int main(void) {
    exercise(false);
    exercise(true);
    puts("manager growth: roots, saved bounds, partitions, rollback and chains passed");
}
