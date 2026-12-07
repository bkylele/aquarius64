/* Adapted from aquarius-1.0/src/include/{types,tags,memory}.h.
 * Canonical representation parameters, also read by translator/config.pl.
 * Changing word size requires a matching process ABI, not pointer truncation.
 */
#ifndef AQ_REPRESENTATION_H
#define AQ_REPRESENTATION_H
#include <stdint.h>
#include <limits.h>
#include <float.h>

#define AQ_WORD_BITS 64
#define AQ_BYTE_BITS 8
#define AQ_POINTER_TAG_BITS 2
#define AQ_FLOAT_TAG_BITS 3
#define AQ_FLOAT_EXPONENT_BITS 11
#define AQ_FLOAT_FRACTION_BITS 52
#define AQ_ATOMIC_TAG_BITS 4
#define AQ_SYMBOL_ARITY_BITS 8
#define AQ_TVAR 0
#define AQ_TLST 1
#define AQ_TSTR 2
#define AQ_TFLT 3
#define AQ_TINT 7
#define AQ_TATM 15
#define AQ_OFFBOARD_SIZE 320
#define AQ_R0 64
#define AQ_U0 28
#define AQ_NAME_HASH 0
#define AQ_ATOM_TABLE 1
#define AQ_ATOM_COUNT 2
#define AQ_SYSTEM_NEXT 3
#define AQ_FIRM_NEXT 4
#define AQ_REF_ID_HASH 5
#define AQ_INTEGER_KEY_TREE 6
#define AQ_STREAM_LIST 7
#define AQ_TERMINAL_LIST 8
#define AQ_CURRENT_INPUT_STREAM 9
#define AQ_CURRENT_OUTPUT_STREAM 10
#define AQ_CLOCK 11
#define AQ_CALL_BLOCK_FREE 12
#define AQ_REF_ID_HASH_BLOCK_FREE 13
#define AQ_CLAUSE_BLOCK_FREE 14
#define AQ_RECORD_BLOCK_FREE 15
#define AQ_STREAM_BLOCK_FREE 16
#define AQ_STATE_BLOCK_FREE 17
#define AQ_TERMINAL_BLOCK_FREE 18
#define AQ_TOP_LEVEL_B 19
#define AQ_PROLOG_CONTEXT 39
#define AQ_SDA_QUEUE 41
#define AQ_OVERFLOW 43
/* Soft overflow limits, one per dynamic section in manager.h order, in the
 * offboard expansion space (1.0 memory.h leaves 44..63 free). Each is the
 * end value at which aq_manager_check_overflows has work to do: a pointer,
 * except for the atom section, whose end is AQ_ATOM_COUNT. Compiled entry
 * code compares against them and calls the runtime only when one is reached;
 * aq_manager_publish_limits rewrites them whenever sections change. */
#define AQ_LIMIT_FIRM 48
#define AQ_LIMIT_SYSTEM 49
#define AQ_LIMIT_ATOMS 50
#define AQ_LIMIT_HEAP 51
#define AQ_LIMIT_TRAIL 52
#define AQ_LIMIT_STACK 53
#define AQ_LIMIT_SDA 54
#define AQ_HB 32
#define AQ_H 33
#define AQ_TR 34
#define AQ_E 35
#define AQ_B 36
#define AQ_CP 37
#define AQ_TCP 38
#define AQ_ENV_CP 1
#define AQ_ENV_E 2
#define AQ_ENV_LAST_PERMANENT 3
/* 1.0 configuration with SDA and BDA enabled; memory.h choicepoint offsets. */
#define AQ_SDA_NEXT 42
#define AQ_CHOICE_RETRY 1
#define AQ_CHOICE_B 2
#define AQ_CHOICE_CP 3
#define AQ_CHOICE_E 4
#define AQ_CHOICE_TR 5
#define AQ_CHOICE_H 6
#define AQ_CHOICE_SDA 7
#define AQ_CHOICE_LAST_ARGUMENT 8
#define AQ_TRAIL_ENTRY_WORDS 2
/* include/memory.h static table sizes and databases-block code status. */
#define AQ_NAME_HASH_TABLE_SIZE 1024
#define AQ_REF_ID_HASH_TABLE_SIZE 256
#define AQ_CODE_STATUS_COMPILED 2
#define AQ_CODE_STATUS_FOREIGN 3
/* memory.h block sizes; the back end's encode_chain assumes these layouts. */
#define AQ_ATOM_BLOCK_SIZE 6
#define AQ_FUNCTOR_BLOCK_SIZE 3
#define AQ_DATABASES_BLOCK_SIZE 3
#define AQ_SDA_ENTRY_WORDS 2

typedef uintptr_t word;
typedef word *location;
_Static_assert(sizeof(word) * CHAR_BIT == AQ_WORD_BITS, "word must match process ABI");
_Static_assert(CHAR_BIT == AQ_BYTE_BITS, "byte width must match representation");
_Static_assert(AQ_FLOAT_EXPONENT_BITS + AQ_FLOAT_FRACTION_BITS + 1 == AQ_WORD_BITS,
               "float layout must fit an immediate word");
#if AQ_WORD_BITS == 64
_Static_assert(DBL_MANT_DIG == AQ_FLOAT_FRACTION_BITS + 1, "IEEE double required");
#else
_Static_assert(FLT_MANT_DIG == AQ_FLOAT_FRACTION_BITS + 1, "IEEE single required");
#endif
#define AQ_WORD_BYTES (AQ_WORD_BITS / CHAR_BIT)
#define AQ_INTEGER_BITS (AQ_WORD_BITS - AQ_ATOMIC_TAG_BITS)
#define AQ_POINTER_MASK (((word)1 << AQ_POINTER_TAG_BITS) - 1)

static inline word aq_integer(intptr_t value) {
    return ((word)value << AQ_ATOMIC_TAG_BITS) | AQ_TINT;
}
/* Avoid implementation-defined signed right shifts and unsigned-to-signed
 * conversions outside the signed range when observing test results. */
static inline intptr_t aq_integer_value(word value) {
    word payload = value >> AQ_ATOMIC_TAG_BITS;
    word sign = (word)1 << (AQ_INTEGER_BITS - 1);
    return (intptr_t)(payload & (sign - 1)) - (intptr_t)(payload & sign);
}
#endif
