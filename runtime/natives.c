/* Native runtime routines replacing the MIPS intermediate code of
 * aquarius-1.0/src/library/sources/Assembly/{choice_points,control,foreign,
 * garbage_collect,input_output}.cpp. Copyright (C) 1992 Ralph Clarke
 * Haygood, Thomas W. Getzinger.
 * Each routine operates on the offboard registers, where generated code has
 * already stored every BAM register (call_c/1 in runtime/bam/support.b).
 * Representation follows representation.h. Fixed-size MIPS work spaces keep
 * their sizes but are bounds-checked: overrunning one is a runtime error exit
 * instead of silent corruption.
 */
#include "include/execution.h"
#include "include/natives.h"
#include "include/foreigns.h"
#include <stdio.h>

#define R(n) regs[AQ_R0 + (n)]
#define POINTER(w) ((location)((w) & ~(word)AQ_POINTER_MASK))
#define ATOMIC_TAG_MASK (((word)1 << AQ_ATOMIC_TAG_BITS) - 1)
#define NIL ((word)AQ_TATM) /* atom ordinal 0 is [] (library.x) */

/* foreign.cpp FOREIGN_WORK_SPACE_SIZE bytes; input_output.cpp
 * input_work_space (1024 bytes, one word per pushed-back character). */
#define FOREIGN_WORK_SPACE_SIZE 1024
#define INPUT_WORK_SPACE_WORDS 256
static _Alignas(word) unsigned char foreign_work_space[FOREIGN_WORK_SPACE_SIZE];
static size_t foreign_work_space_next;
static word input_work_space[INPUT_WORK_SPACE_WORDS];
static size_t input_work_space_next;

void aq_natives_reset(void) {
    foreign_work_space_next = 0;
    input_work_space_next = 0;
}

static word char_count_increment(void) { return aq_integer(1) - AQ_TINT; }

/* Stream blocks hold the FILE address as a Prolog address (word 0) and the
 * position counters block (word 4): characters, lines, line position. */
static FILE *stream_file(word block) {
    return (FILE *)(POINTER(block)[0] - AQ_TINT);
}
static void count_character(word block, word character) {
    location counts = POINTER(POINTER(block)[4]);
    counts[2] += char_count_increment();
    if (character == aq_integer('\n')) {
        counts[3] += char_count_increment();
        counts[4] = aq_integer(0);
    } else {
        counts[4] += char_count_increment();
    }
}

/* foreign.cpp '@ call_c'/4: up to five word arguments, typed by the
 * foreign routine's declared arity. Only registered routines are callable,
 * so every call uses the routine's exact function type. */
static bool call_foreign(word code, location args, word count, word *result) {
    const aq_foreign_routine *f = aq_foreign_lookup(code);
    if (!f || f->arity != count) return false;
    switch (count) {
    case 0: *result = f->call.f0(); break;
    case 1: *result = f->call.f1(args[0]); break;
    case 2: *result = f->call.f2(args[0], args[1]); break;
    case 3: *result = f->call.f3(args[0], args[1], args[2]); break;
    case 5: *result = f->call.f5(args[0], args[1], args[2], args[3], args[4]); break;
    default: return false;
    }
    return true;
}

int aq_native(aq_manager *m, location regs, size_t id) {
    switch (id) {
    case AQ_NATIVE_GET_RETRY_ADDRESS:
        R(1) = POINTER(R(0))[-AQ_CHOICE_RETRY];
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_HALT:
        fflush(stdout);
        aq_runtime_exit(regs, 0);
        return AQ_NATIVE_EXIT;
    case AQ_NATIVE_GLOBAL_FAILURE:
        fflush(stdout);
        aq_runtime_exit(regs, 1);
        return AQ_NATIVE_EXIT;
    case AQ_NATIVE_ABORT_RESTORE: {
        location b = POINTER(regs[AQ_B]);
        regs[AQ_TR] = b[-AQ_CHOICE_TR];
        regs[AQ_E] = b[-AQ_CHOICE_E];
        regs[AQ_SDA_NEXT] = b[-AQ_CHOICE_SDA];
        regs[AQ_H] = regs[AQ_HB] = b[-AQ_CHOICE_H];
        regs[AQ_OVERFLOW] = 0;
        return AQ_NATIVE_CONTINUE;
    }
    case AQ_NATIVE_ABORT_RESUME: {
        location b = POINTER(regs[AQ_B]);
        regs[AQ_CP] = b[-AQ_CHOICE_CP];
        regs[AQ_U0] = b[-AQ_CHOICE_RETRY];
        return AQ_NATIVE_CONTINUE;
    }
    case AQ_NATIVE_GARBAGE_COLLECT:
        /* garbageCollect.c: no active argument registers. */
        if (aq_manager_collect(m, AQ_HEAP, 0)) return AQ_NATIVE_CONTINUE;
        break;
    case AQ_NATIVE_GET0:
        if (input_work_space_next) {
            R(0) = input_work_space[--input_work_space_next];
        } else {
            word block = regs[AQ_CURRENT_INPUT_STREAM];
            R(0) = aq_integer(fgetc(stream_file(block)));
            count_character(block, R(0));
        }
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_UNGET:
        if (input_work_space_next == INPUT_WORK_SPACE_WORDS) break;
        input_work_space[input_work_space_next++] = R(0);
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_PUT: {
        word block = regs[AQ_CURRENT_OUTPUT_STREAM];
        fputc((int)aq_integer_value(R(0)), stream_file(block));
        count_character(block, R(0));
        return AQ_NATIVE_CONTINUE;
    }
    case AQ_NATIVE_PROLOG_ADDRESS_TO_C_ADDRESS:
        R(1) = R(0) - AQ_TINT;
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_PROLOG_INTEGER_TO_C_INTEGER:
        /* MIPS srl: a logical shift of the tagged word. */
        R(1) = R(0) >> AQ_ATOMIC_TAG_BITS;
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_PROLOG_NAME_TO_C_STRING: {
        unsigned char *start = foreign_work_space + foreign_work_space_next, *c = start;
        unsigned char *end = foreign_work_space + FOREIGN_WORK_SPACE_SIZE;
        for (word l = R(0); l != NIL; l = POINTER(l)[1]) {
            if (c == end) return aq_runtime_exit(regs, 2), AQ_NATIVE_EXIT;
            *c++ = (unsigned char)(POINTER(l)[0] >> AQ_ATOMIC_TAG_BITS);
        }
        if (c == end) break;
        *c++ = 0;
        foreign_work_space_next = (size_t)(c - foreign_work_space);
        R(1) = (word)start;
        return AQ_NATIVE_CONTINUE;
    }
    case AQ_NATIVE_RESERVE_C_INTEGER: {
        size_t at = (foreign_work_space_next + sizeof(word) - 1) / sizeof(word) * sizeof(word);
        if (at > FOREIGN_WORK_SPACE_SIZE - sizeof(word)) break;
        R(0) = (word)(foreign_work_space + at);
        *(word *)R(0) = 0;
        foreign_work_space_next = at + sizeof(word);
        return AQ_NATIVE_CONTINUE;
    }
    case AQ_NATIVE_CALL_C: {
        word args[5], count = R(2) >> AQ_ATOMIC_TAG_BITS, l = R(1), result;
        for (word i = 0; i < count; ++i, l = POINTER(l)[1]) {
            if (i == 5 || l == NIL) return aq_runtime_exit(regs, 2), AQ_NATIVE_EXIT;
            args[i] = POINTER(l)[0];
        }
        if (!call_foreign(R(0), args, count, &result)) break;
        R(3) = result;
        foreign_work_space_next = 0;
        return AQ_NATIVE_CONTINUE;
    }
    case AQ_NATIVE_C_ADDRESS_TO_PROLOG_ADDRESS:
        /* A Prolog address is the C address with an integer tag added;
         * the address must leave the atomic tag bits clear. */
        if (R(0) & ATOMIC_TAG_MASK) break;
        R(1) = R(0) + AQ_TINT;
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_C_INTEGER_TO_PROLOG_INTEGER:
        R(1) = aq_integer((intptr_t)R(0));
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_C_INTEGER_OUTPUT_TO_PROLOG_INTEGER:
        R(1) = aq_integer(*(const intptr_t *)R(0));
        return AQ_NATIVE_CONTINUE;
    case AQ_NATIVE_C_VECTOR_DESCRIPTOR_ADDRESS_TO_PROLOG_LIST: {
        const aq_vector_descriptor *v = (const aq_vector_descriptor *)R(0);
        location h = (location)regs[AQ_H];
        if (!v->count) { R(1) = NIL; return AQ_NATIVE_CONTINUE; }
        R(1) = (word)h | AQ_TLST;
        for (size_t i = 0; i < v->count; ++i) {
            h[0] = (word)v->strings[i];
            h[1] = i + 1 < v->count ? (word)(h + 2) | AQ_TLST : NIL;
            h += 2;
        }
        regs[AQ_H] = (word)h;
        return AQ_NATIVE_CONTINUE;
    }
    case AQ_NATIVE_C_STRING_TO_PROLOG_NAME: {
        const unsigned char *s = (const unsigned char *)R(0);
        location h = (location)regs[AQ_H];
        if (!*s) { R(1) = NIL; return AQ_NATIVE_CONTINUE; }
        R(1) = (word)h | AQ_TLST;
        for (; *s; ++s) {
            h[0] = aq_integer(*s);
            h[1] = s[1] ? (word)(h + 2) | AQ_TLST : NIL;
            h += 2;
        }
        regs[AQ_H] = (word)h;
        return AQ_NATIVE_CONTINUE;
    }
    default:
        break;
    }
    aq_runtime_exit(regs, 2);
    return AQ_NATIVE_EXIT;
}
