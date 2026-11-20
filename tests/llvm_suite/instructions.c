/* Instruction-level test boundary only, not the ported Aquarius manager. */
#include "representation.h"
#include <inttypes.h>
#include <stdio.h>

extern void aq_run(word *registers);
int main(void) {
    word registers[AQ_OFFBOARD_SIZE] = {0};
    word heap[1024] = {0};
    registers[AQ_H] = (word)heap;
    registers[AQ_HB] = (word)heap;
    aq_run(registers);
    printf("%" PRIdPTR "\n", aq_integer_value(registers[AQ_R0]));
    return 0;
}
