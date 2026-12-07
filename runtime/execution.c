/* Replaces manager Assembly/start_up.cpp and startUp.c globalSuccess/Failure.
 * The embedding caller, rather than exit(3), receives status on the single
 * runtime exit path. This leaves resource ownership with the C caller.
 */
#include "include/execution.h"
#include "include/natives.h"
extern void aq_enter(location, void *);
extern void aq_success(void), aq_failure(void);
static aq_manager *running;
static int exit_status;
extern int aq_unify_terms(aq_manager *, word, word);

bool aq_runtime_start(aq_manager *m, const size_t sizes[AQ_DYNAMIC_COUNT],
                      const aq_initial_tables *tables, const aq_allocator *a) {
    aq_initial_tables t = *tables;
    t.success = (word)aq_success;
    t.failure = (word)aq_failure;
    return aq_manager_start(m, sizes, &t, a);
}

int aq_execute(aq_manager *m, word entry) {
    if (running || !entry) return 2;
    running = m;
    exit_status = 2; /* falling out without the exit path is an error */
    location regs = m->statics[AQ_OFFBOARD_SECTION].first;
    regs[AQ_PROLOG_CONTEXT] = 1;
    aq_manager_publish_limits(m);
    aq_enter(regs, (void *)entry);
    regs[AQ_PROLOG_CONTEXT] = 0;
    running = NULL;
    return exit_status;
}

void aq_runtime_exit(location regs, int status) {
    if (running && regs == running->statics[AQ_OFFBOARD_SECTION].first) {
        regs[AQ_PROLOG_CONTEXT] = 0;
        exit_status = status;
    }
}

/* Sole compiled-to-C service gateway. The emitter stores every changed BAM
 * register immediately; this helper receives only the authoritative offboard
 * state. Native ABI saving handles C machine registers, not hidden BAM roots.
 */
static int service(location regs, size_t active, int action);

/* Every return to compiled code republishes the soft overflow limits, since
 * collection, growth and natives may move or resize sections. General
 * unification (action 4) only binds and trails, so it moves nothing. */
int aq_runtime_service(location regs, size_t active, int action) {
    int result = service(regs, active, action);
    if (action != 4 && running && regs == running->statics[AQ_OFFBOARD_SECTION].first)
        aq_manager_publish_limits(running);
    return result;
}

static int service(location regs, size_t active, int action) {
    if (!running || regs != running->statics[AQ_OFFBOARD_SECTION].first) return 2;
    regs[AQ_PROLOG_CONTEXT] = 0;
    if (action == 5) {
        aq_runtime_exit(regs, active <= 2 ? (int)active : 2);
        return 0;
    }
    if (action == AQ_SERVICE_NATIVE) {
        int result = aq_native(running, regs, active);
        if (result != AQ_NATIVE_EXIT) regs[AQ_PROLOG_CONTEXT] = 1;
        return result;
    }
    if (action == 4) {
        int result = aq_unify_terms(running, active, regs[AQ_U0]);
        regs[AQ_PROLOG_CONTEXT] = 1;
        return result;
    }
    size_t section = action == 0 ? AQ_HEAP : action == 1 ? AQ_FIRM : AQ_TRAIL;
    bool ok = action == 3 ? aq_manager_check_overflows(running, active) :
        action >= 0 && action <= 2 && aq_manager_collect(running, section, active);
    regs[AQ_PROLOG_CONTEXT] = 1;
    return ok ? 0 : 2;
}
