/* Program entry for linked programs. Adapted from
 * aquarius-1.0/src/manager/sources/C/startUp.c main()/startUp1() and
 * globalSuccess()/globalFailure(). Copyright (C) 1992 Ralph Clarke Haygood,
 * Thomas W. Getzinger.
 * The initial images and the initialize entry come from the program's
 * system-tables module (translator/tables.pl, output.cpp encode_chain).
 * Section sizes are the original MIPS/ULTRIX defaults (include/memory.h),
 * enlarged to hold the initial images as setDefaultSizes() does. The
 * -aP... manager options are not parsed; every argument after the program
 * name is a Prolog argument (processArgs' non-option case).
 */
#include "include/execution.h"
#include "include/foreigns.h"
#include <stdio.h>

extern word aq_name_hash_table[], aq_offboard_registers[];
extern const word aq_initial_atom_table[], aq_initial_system_heap[],
    aq_initial_firm_heap[];
extern const word aq_name_hash_table_count, aq_initial_atom_table_count,
    aq_initial_system_heap_count, aq_initial_firm_heap_count,
    aq_offboard_registers_count, aq_program_entry;

/* FIRM_HEAP, SYSTEM_HEAP, ATOM_TABLE, HEAP, TRAIL, STACK, SDA_QUEUE. */
static const size_t default_size[AQ_DYNAMIC_COUNT] = {
    80000, 30000, 2000, 150000, 40000, 40000, 15000
};

int main(int argc, char **argv) {
    if (aq_name_hash_table_count != AQ_NAME_HASH_TABLE_SIZE ||
        aq_offboard_registers_count != AQ_OFFBOARD_SIZE) {
        fprintf(stderr, "[DISASTER: system tables do not match this runtime]\n");
        return 2;
    }
    const size_t image[AQ_DYNAMIC_COUNT] = {
        aq_initial_firm_heap_count, aq_initial_system_heap_count,
        aq_initial_atom_table_count, 0, 0, 0, 0
    };
    size_t sizes[AQ_DYNAMIC_COUNT];
    /* The embedding manager keeps half of each section as overflow margin. */
    for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i)
        sizes[i] = default_size[i] + 2 * image[i];
    aq_initial_tables tables = {
        .firm = aq_initial_firm_heap, .firm_count = aq_initial_firm_heap_count,
        .system = aq_initial_system_heap, .system_count = aq_initial_system_heap_count,
        .atoms = aq_initial_atom_table, .atom_count = aq_initial_atom_table_count,
        .offboard = aq_offboard_registers, .names = aq_name_hash_table,
        .name_count = AQ_NAME_HASH_TABLE_SIZE, .ref_count = AQ_REF_ID_HASH_TABLE_SIZE,
    };
    aq_manager manager = {0};
    if (!aq_runtime_start(&manager, sizes, &tables, NULL)) {
        fprintf(stderr, "[DISASTER: unable to allocate memory]\n");
        return 2;
    }
    aq_foreigns_start(&manager, argc > 0 ? argc - 1 : 0, argc > 0 ? argv + 1 : argv);
    aq_natives_reset();
    int status = aq_execute(&manager, aq_program_entry);
    fflush(stdout);
    aq_manager_destroy(&manager);
    if (status == 2) fprintf(stderr, "[DISASTER: runtime error]\n");
    return status;
}
