/* Entry/exit adaptation of manager startUp.c and Assembly/start_up.cpp. */
#ifndef AQ_EXECUTION_H
#define AQ_EXECUTION_H
#include "manager.h"
bool aq_runtime_start(aq_manager *, const size_t [AQ_DYNAMIC_COUNT],
                      const aq_initial_tables *, const aq_allocator *);
/* Entry is the address of a tailcc void(ptr offboard) LLVM function. */
int aq_execute(aq_manager *, word entry);
/* Record the exit status of the running program (0 success, 1 failure,
 * 2 runtime error); compiled code then returns to aq_execute. */
void aq_runtime_exit(location regs, int status);
/* Native routine id from natives.h; returns an AQ_NATIVE_* code. */
int aq_native(aq_manager *, location regs, size_t id);
void aq_natives_reset(void);
#endif
