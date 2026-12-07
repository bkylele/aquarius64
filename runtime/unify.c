/* C replacement of manager/sources/Assembly/support.cpp general_unify and
 * arg_general_unify (MIPS): dereference arguments, bind younger variables to
 * older ones, trail against HB, compare list/structure components. An explicit
 * work vector replaces assembly's temporary BAM frames, not C recursion.
 */
#include "include/manager.h"
#include <stdlib.h>
#include <string.h>
typedef struct { word left, right; } pair;
static word dereference(word v) {
    while ((v & AQ_POINTER_MASK) == AQ_TVAR) {
        word next = *(location)v;
        if (next == v) break;
        v = next;
    }
    return v;
}
int aq_unify_terms(aq_manager *m, word left, word right) {
    /* Most unifications fit the on-stack vector; larger ones move to malloc. */
    pair local[32], *work = local;
    size_t capacity = sizeof(local) / sizeof(*local), count = 1;
    work[0] = (pair){left,right};
    location regs = m->statics[AQ_OFFBOARD_SECTION].first;
    int result = 0;
    while (count) {
        pair p = work[--count];
        word a = dereference(p.left), b = dereference(p.right);
        if (a == b) continue;
        word ta = a & AQ_POINTER_MASK, tb = b & AQ_POINTER_MASK;
        if (ta == AQ_TVAR || tb == AQ_TVAR) {
            word variable, value;
            if (ta == AQ_TVAR && (tb != AQ_TVAR || a > b)) { variable=a; value=b; }
            else { variable=b; value=a; }
            if (variable < regs[AQ_HB]) {
                location tr = (location)regs[AQ_TR];
                aq_dynamic_section *trail = &m->dynamics[AQ_TRAIL];
                if (trail->size < AQ_TRAIL_ENTRY_WORDS || (word)tr < (word)trail->first ||
                    (word)tr - (word)trail->first >
                    (trail->size - AQ_TRAIL_ENTRY_WORDS) * sizeof(word)) { result=2; break; }
                tr[0] = tr[1] = variable;
                regs[AQ_TR] = (word)(tr + AQ_TRAIL_ENTRY_WORDS);
            }
            *(location)variable = value;
            continue;
        }
        if (ta != tb || (ta != AQ_TLST && ta != AQ_TSTR)) { result=1; break; }
        location x = (location)(a & ~AQ_POINTER_MASK), y = (location)(b & ~AQ_POINTER_MASK);
        size_t n;
        if (ta == AQ_TLST) n = 2;
        else {
            if (*x != *y) { result=1; break; }
            n = (*x >> AQ_ATOMIC_TAG_BITS) & (((word)1 << AQ_SYMBOL_ARITY_BITS)-1);
            ++x; ++y;
        }
        if (n > SIZE_MAX / sizeof(*work) - count) { result=2; break; }
        if (count + n > capacity) {
            size_t needed = count + n;
            pair *larger = work == local ? malloc(needed * sizeof(*work))
                                         : realloc(work, needed * sizeof(*work));
            if (!larger) { result=2; break; }
            if (work == local) memcpy(larger, local, count * sizeof(*work));
            work=larger; capacity=needed;
        }
        /* Lists: head first. Structures in the original MIPS code traverse
         * last argument first; preserve that binding/trailing order. */
        if (ta == AQ_TLST) for (size_t i = n; i-- > 0;) work[count++] = (pair){x[i],y[i]};
        else for (size_t i = 0; i < n; ++i) work[count++] = (pair){x[i],y[i]};
    }
    if (work != local) free(work);
    return result;
}
