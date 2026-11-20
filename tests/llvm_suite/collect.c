#include "manager.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
    word regs[AQ_OFFBOARD_SIZE] = {0}, names[1] = {AQ_TINT};
    /* Back-end generated offboard initialization uses tagged zero for this
     * database tree, rather than a null pointer. */
    regs[6] = AQ_TINT;
    aq_initial_tables t = {.offboard = regs, .names = names,
                          .name_count = 1, .ref_count = 16};
    size_t sizes[AQ_DYNAMIC_COUNT] = {64, 64, 64, 64, 64, 64, 64};
    aq_manager m = {0};
    assert(aq_manager_start(&m, sizes, &t, NULL));
    for (size_t round = 0; round < 6; ++round) {
        location h = m.dynamics[AQ_HEAP].first;
        h[0] = aq_integer(111); /* dead */
        h[1] = aq_integer(-9);
        h[2] = AQ_TATM;
        h[3] = aq_integer(222); /* dead */
        regs[AQ_H] = (word)(h + 4);
        regs[AQ_R0] = (word)(h + 1) | AQ_TLST;
        assert(aq_manager_collect(&m, AQ_HEAP, 1));
        location new_h = m.dynamics[AQ_HEAP].first;
        assert(new_h != h);
        assert(regs[AQ_R0] == ((word)new_h | AQ_TLST));
        assert(new_h[0] == aq_integer(-9) && new_h[1] == AQ_TATM);
        assert(regs[AQ_H] == (word)(new_h + 2));
        assert(m.dynamics[AQ_HEAP].gc_count == round + 1);
        assert(((location)regs[AQ_B])[-AQ_CHOICE_H] == (word)new_h);
        for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) sizes[i] += 16;
        assert(aq_manager_grow(&m, sizes, NULL, 0, NULL, 0));
    }
    /* BDA trail compaction removes entries newer than HB and updates marks. */
    location h = m.dynamics[AQ_HEAP].first, tr = m.dynamics[AQ_TRAIL].first;
    tr[0] = (word)h; tr[1] = aq_integer(-2);
    tr[2] = (word)(h + 2); tr[3] = aq_integer(-3);
    regs[AQ_TR] = (word)(tr + 4);
    regs[AQ_HB] = (word)(h + 1);
    assert(aq_manager_collect(&m, AQ_TRAIL, 0));
    assert(regs[AQ_TR] == (word)(tr + 2));
    assert(tr[0] == (word)h && tr[1] == aq_integer(-2));
    regs[AQ_TR] = (word)tr;
    /* SDA address/value pairs are roots even without live argument registers. */
    location queue = m.dynamics[AQ_SDA].first;
    h[0] = aq_integer(-5);
    queue[0] = (word)h;
    queue[1] = aq_integer(-6);
    regs[AQ_SDA_NEXT] = (word)(queue + 2);
    regs[AQ_R0] = aq_integer(0);
    assert(aq_manager_collect(&m, AQ_HEAP, 0));
    assert(queue[0] == (word)m.dynamics[AQ_HEAP].first);
    assert(*(location)queue[0] == aq_integer(-5) && queue[1] == aq_integer(-6));
    assert(regs[AQ_H] == queue[0] + sizeof(word));
    regs[AQ_SDA_NEXT] = (word)queue;
    /* Firm-heap liveness is rooted through the original atom/database graph. */
    location atom = m.dynamics[AQ_SYSTEM].first;
    for (size_t i = 0; i < 6; ++i) atom[i] = AQ_TINT;
    m.dynamics[AQ_ATOMS].first[0] = (word)atom;
    regs[AQ_ATOM_COUNT] = 1;
    regs[AQ_SYSTEM_NEXT] = (word)(atom + 6);
    for (size_t i = 0; i < 3; ++i) {
        location f = m.dynamics[AQ_FIRM].first;
        f[0] = aq_integer(99); f[1] = aq_integer(-42); f[2] = AQ_TATM;
        atom[1] = regs[AQ_R0] = (word)(f + 1) | AQ_TLST;
        regs[AQ_FIRM_NEXT] = (word)(f + 3);
        assert(aq_manager_collect(&m, AQ_FIRM, 1));
        location nf = m.dynamics[AQ_FIRM].first;
        assert(nf != f && nf[0] == aq_integer(-42) && nf[1] == AQ_TATM);
        assert(atom[1] == ((word)nf | AQ_TLST) && atom[1] == regs[AQ_R0]);
        assert(regs[AQ_FIRM_NEXT] == (word)(nf + 2));
    }
    aq_manager_destroy(&m);
    puts("original collectors: live list, dead cells, partition switches, trail and growth passed");
}
