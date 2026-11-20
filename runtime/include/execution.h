/* Entry/exit adaptation of manager startUp.c and Assembly/start_up.cpp. */
#ifndef AQ_EXECUTION_H
#define AQ_EXECUTION_H
#include "manager.h"
bool aq_runtime_start(aq_manager *, const size_t [AQ_DYNAMIC_COUNT],
                      const aq_initial_tables *, const aq_allocator *);
/* Entry is the address of a tailcc void(ptr offboard) LLVM function. */
int aq_execute(aq_manager *, word entry);
#endif
