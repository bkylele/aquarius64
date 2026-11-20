/*
 * manager/sources/C/trace.h is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

/*
 * Declare functions defined in trace.c.
 */
nonnegative clock();

/*
 * Handle trace flags.
 */
#if TRACE_N
#define TRACE_CHECK_FOR_OVERFLOWS_N 1
#define TRACE_HANDLE_OVERFLOWS_N 1
#define TRACE_ALL_SECTIONS_N 1
#endif
#if TRACE
#define TRACE_CHECK_FOR_OVERFLOWS 1
#define TRACE_HANDLE_OVERFLOWS 1
#define TRACE_ALL_SECTIONS 1
#endif
#if TRACE_CHECK_FOR_OVERFLOWS_N
#define TRACE_CHECK_FOR_OVERFLOWS_1 1
#endif
#if TRACE_CHECK_FOR_OVERFLOWS_1
#define TRACE_CHECK_FOR_OVERFLOWS 1
#endif
#if TRACE_HANDLE_OVERFLOWS_N
#define TRACE_HANDLE_OVERFLOWS_2 1
#endif
#if TRACE_HANDLE_OVERFLOWS_2
#define TRACE_HANDLE_OVERFLOWS_1 1
#endif
#if TRACE_HANDLE_OVERFLOWS_1
#define TRACE_HANDLE_OVERFLOWS 1
#endif
#if TRACE_ALL_SECTIONS_N
#define TRACE_FIRM_HEAP_N 1
#define TRACE_HEAP_N 1
#define TRACE_TRAIL_N 1
#define TRACE_OTHER_N 1
#endif
#if TRACE_ALL_SECTIONS
#define TRACE_FIRM_HEAP 1
#define TRACE_HEAP 1
#define TRACE_TRAIL 1
#define TRACE_OTHER 1
#endif
#if TRACE_FIRM_HEAP_N
#define TRACE_FIRM_HEAP_2 1
#endif
#if TRACE_FIRM_HEAP_2
#define TRACE_FIRM_HEAP_1 1
#endif
#if TRACE_FIRM_HEAP_1
#define TRACE_FIRM_HEAP 1
#endif
#if TRACE_HEAP_N
#define TRACE_HEAP_2 1
#endif
#if TRACE_HEAP_2
#define TRACE_HEAP_1 1
#endif
#if TRACE_HEAP_1
#define TRACE_HEAP 1
#endif
#if TRACE_TRAIL_N
#define TRACE_TRAIL_2 1
#endif
#if TRACE_TRAIL_2
#define TRACE_TRAIL_1 1
#endif
#if TRACE_TRAIL_1
#define TRACE_TRAIL 1
#endif
#if TRACE_OTHER_N
#define TRACE_OTHER 1
#endif
