/* Instruction-level test boundary only, not the ported Aquarius manager. */
#include "representation.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef AQ_TEST_STACK_WORDS
#define AQ_TEST_STACK_WORDS 1024
#endif

extern void aq_run(word *registers);
int main(void) {
    word registers[AQ_OFFBOARD_SIZE] = {0};
    word heap[1024] = {0};
    word trail[1024] = {0};
    word *stack = calloc(AQ_TEST_STACK_WORDS, sizeof(word));
    if (stack == NULL) { perror("calloc"); return 1; }
    registers[AQ_H] = (word)heap;
    registers[AQ_HB] = (word)heap;
    word *sentinel = stack + AQ_CHOICE_LAST_ARGUMENT - 1;
    sentinel[-AQ_CHOICE_H] = (word)heap;
    sentinel[-AQ_CHOICE_TR] = (word)trail;
    registers[AQ_TR] = (word)trail;
    registers[AQ_E] = (word)sentinel;
    registers[AQ_B] = (word)sentinel;
    aq_run(registers);
    printf("%" PRIdPTR "\n", aq_integer_value(registers[AQ_R0]));
    free(stack);
    return 0;
}
