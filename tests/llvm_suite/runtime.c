#include "execution.h"
#include <inttypes.h>
#include <stdio.h>
extern void aq_74_65_73_74_2f_30_(void); /* entry_symbol(test/0) */
int main(void) {
    word regs[AQ_OFFBOARD_SIZE] = {0}, names[1] = {AQ_TINT};
    regs[6] = AQ_TINT;
    aq_initial_tables tables = {.offboard = regs, .names = names,
                               .name_count = 1, .ref_count = 16};
    size_t sizes[AQ_DYNAMIC_COUNT] = {1024,1024,1024,1024,1024,9000016,1024};
    aq_manager manager = {0};
    if (!aq_runtime_start(&manager, sizes, &tables, NULL)) return 2;
    int rc = aq_execute(&manager, (word)aq_74_65_73_74_2f_30_);
    printf("%d %" PRIdPTR "\n", rc, aq_integer_value(regs[AQ_R0]));
    aq_manager_destroy(&manager);
    return 0;
}
