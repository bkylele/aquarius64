/* Foreign routines of library/sources/C/foreigns.c, as linked through the
 * databases blocks of library.x's (foreign, Routine) entries. */
#ifndef AQ_FOREIGNS_H
#define AQ_FOREIGNS_H
#include "manager.h"

/* include/types.h vector_descriptor, read by
 * '@ c_vector_descriptor_address_to_prolog_list'/2. */
typedef struct {
    word count;
    char **strings;
} aq_vector_descriptor;

typedef struct {
    word code, arity;
    union {
        word (*f0)(void);
        word (*f1)(word);
        word (*f2)(word, word);
        word (*f3)(word, word, word);
        word (*f5)(word, word, word, word, word);
    } call;
} aq_foreign_routine;

const aq_foreign_routine *aq_foreign_lookup(word code);
/* Program arguments for prologArgNames and the manager for statistics. */
void aq_foreigns_start(aq_manager *, int argc, char **argv);
#endif
