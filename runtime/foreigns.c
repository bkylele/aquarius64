/* Adapted from aquarius-1.0/src/library/sources/C/foreigns.c and the
 * clock() of manager/sources/C/trace.c (RISCOS | SUNOS | ULTRIX branch).
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 * Every routine takes and returns words with the arity of its
 * library/sources/Prolog/foreigns.cpp declaration (one word per C argument;
 * the bracketed result is the return value), so '@ call_c'/4 calls each one
 * with its exact function type. Strings and FILE pointers are passed as
 * addresses in words, as on the 32-bit targets. Port notes:
 * - getwd() is getcwd() bounded by the work space; overrunning the
 *   1024-byte work space yields an empty string instead of corruption.
 * - SYSTEM_MALLOC stream buffers use setvbuf (setbuffer's definition).
 * - statistics(STATS_TOTAL_MEMORY) reported sbrk(0); with the approved
 *   malloc-backed arena it reports the bytes of all dynamic sections.
 * - integer outputs are word-sized, matching '@ reserve_c_integer'/1.
 */
#include "include/foreigns.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>

#define WORK_SPACE_SIZE_IN_BYTES 1024
#define STREAM_BUFFER_SIZE_IN_BYTES 8192
#define NUMBER_OF_STREAM_BUFFERS 16
/* include/types.h statistics_type. */
enum { STATS_RUNTIME, STATS_TOTAL_MEMORY, STATS_MEMORY,
       STATS_GARBAGE_COLLECTION, STATS_TOTAL_OVERFLOW, STATS_OVERFLOW };

static char workSpace[WORK_SPACE_SIZE_IN_BYTES];
static struct {
    FILE *stream;
    char buffer[STREAM_BUFFER_SIZE_IN_BYTES];
} streamBufferDescriptor[NUMBER_OF_STREAM_BUFFERS];
static aq_manager *manager;
static int PrologArgCount;
static char **PrologArgs;
static aq_vector_descriptor prologArgsDescriptor;
static word LastClock;
static char no[] = "no", yes[] = "yes", null_device[] = "/dev/null";

#define WORD(p) ((word)(p))
#define STRING(w) ((char *)(w))
#define STREAM(w) ((FILE *)(w))

/* Append s to the work space at *at; false if it does not fit. */
static bool put_string(size_t *at, const char *s) {
    size_t n = strlen(s);
    if (n >= sizeof(workSpace) - *at) return false;
    memcpy(workSpace + *at, s, n + 1);
    *at += n;
    return true;
}

word aq_foreign_absoluteFileName(word f) {
    const char *fileName = STRING(f);
    size_t at = 0;
    workSpace[0] = 0;
    if (*fileName == '~') {
        ++fileName;
        if (*fileName == 0 || *fileName == '/') {
            const char *home = getenv("HOME");
            if (!home || !put_string(&at, home) || !put_string(&at, fileName))
                workSpace[0] = 0;
        }
        /* "~login" is not expanded (original: give up, empty name). */
        return WORD(workSpace);
    }
    if (*fileName == '/') return f;
    if (!getcwd(workSpace, sizeof(workSpace))) return workSpace[0] = 0, WORD(workSpace);
    at = strlen(workSpace);
    if (!put_string(&at, "/") || !put_string(&at, fileName)) workSpace[0] = 0;
    return WORD(workSpace);
}

word aq_foreign_atEndOfFile(word stream) {
    return WORD(feof(STREAM(stream)) == 0 ? no : yes);
}

word aq_foreign_changeDirectory(word d) {
    const char *directory = STRING(d);
    if (*directory == '~') {
        ++directory;
        if (*directory == 0 || *directory == '/') {
            const char *home = getenv("HOME");
            if (!home || chdir(home) == -1) return WORD(no);
            return WORD(*directory && chdir(directory + 1) == -1 ? no : yes);
        }
        return WORD(no);
    }
    return WORD(chdir(directory) == -1 ? no : yes);
}

word aq_foreign_clearEndOfFile(word stream) {
    clearerr(STREAM(stream));
    return 0;
}

word aq_foreign_closeStream(word stream) {
    size_t i = 0;
    fclose(STREAM(stream));
    while (i < NUMBER_OF_STREAM_BUFFERS && streamBufferDescriptor[i].stream != STREAM(stream)) i++;
    if (i < NUMBER_OF_STREAM_BUFFERS) streamBufferDescriptor[i].stream = NULL;
    return 0;
}

word aq_foreign_errorStream(void) { return WORD(stderr); }

static int status;

static word execute(const char *shell, const char *name, const char *command) {
    pid_t pid = fork();
    if (pid == -1) return WORD(no);
    if (pid == 0) {
        if (*command) execl(shell, name, "-c", command, (char *)NULL);
        else execl(shell, name, "-i", (char *)NULL);
        _exit(127);
    }
    while (wait(&status) != pid) ;
    return WORD(status != 0 ? no : yes);
}

word aq_foreign_executeShCommand(word command) {
    return execute("/bin/sh", "sh", STRING(command));
}

word aq_foreign_executeShellCommand(word command) {
    const char *shell = getenv("SHELL"), *name, *c;
    if (!shell) return WORD(no);
    for (name = c = shell; *c; ) if (*c++ == '/') name = c;
    return execute(shell, name, STRING(command));
}

word aq_foreign_fileName(word directory, word name) {
    size_t at = 0;
    workSpace[0] = 0;
    if (!put_string(&at, STRING(directory)) || !put_string(&at, "/") ||
        !put_string(&at, STRING(name))) workSpace[0] = 0;
    return WORD(workSpace);
}

word aq_foreign_flushStream(word stream) {
    fflush(STREAM(stream));
    return 0;
}

word aq_foreign_inputStream(void) { return WORD(stdin); }

word aq_foreign_isPresent(word name) {
    return WORD(access(STRING(name), F_OK) == -1 ? no : yes);
}

word aq_foreign_isReadable(word name) {
    return WORD(access(STRING(name), R_OK) == -1 ? no : yes);
}

word aq_foreign_isWritable(word name) {
    return WORD(access(STRING(name), W_OK) == -1 ? no : yes);
}

word aq_foreign_nullDeviceName(void) { return WORD(null_device); }

word aq_foreign_openStream(word name, word mode) {
    char type[2] = {*STRING(mode), 0};
    FILE *stream = fopen(STRING(name), type);
    size_t i = 0;
    struct stat st;
    if (stream) {
        while (i < NUMBER_OF_STREAM_BUFFERS && streamBufferDescriptor[i].stream) i++;
        if (i < NUMBER_OF_STREAM_BUFFERS) {
            streamBufferDescriptor[i].stream = stream;
            setvbuf(stream, streamBufferDescriptor[i].buffer, _IOFBF,
                    STREAM_BUFFER_SIZE_IN_BYTES);
            if (*type != 'r' && fstat(fileno(stream), &st) == 0 && S_ISCHR(st.st_mode))
                setvbuf(stream, streamBufferDescriptor[i].buffer, _IOLBF,
                        STREAM_BUFFER_SIZE_IN_BYTES);
        } else {
            setvbuf(stream, NULL, _IONBF, 0);
        }
    }
    return WORD(stream);
}

word aq_foreign_outputStream(void) { return WORD(stdout); }

word aq_foreign_prologArgNames(void) {
    prologArgsDescriptor.count = (word)PrologArgCount;
    prologArgsDescriptor.strings = PrologArgs;
    return WORD(&prologArgsDescriptor);
}

/* trace.c clock(): user CPU time in milliseconds. */
static word user_milliseconds(void) {
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return (word)usage.ru_utime.tv_sec * 1000 + (word)usage.ru_utime.tv_usec / 1000;
}

word aq_foreign_statistics(word stat, word section, word a1, word a2, word a3) {
    intptr_t *s1 = (intptr_t *)a1, *s2 = (intptr_t *)a2, *s3 = (intptr_t *)a3;
    aq_dynamic_section *d = manager->dynamics;
    aq_manager_sync(manager); /* make the dynamic descriptors current */
    *s1 = *s2 = *s3 = 0;
    if ((stat == STATS_MEMORY || stat == STATS_GARBAGE_COLLECTION ||
         stat == STATS_OVERFLOW) && section >= AQ_DYNAMIC_COUNT) return 0;
    switch (stat) {
    case STATS_RUNTIME:
        *s1 = (intptr_t)user_milliseconds();
        *s2 = *s1 - (intptr_t)LastClock;
        LastClock = (word)*s1;
        break;
    case STATS_TOTAL_MEMORY:
        for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i)
            *s1 += (intptr_t)(d[i].size * sizeof(word));
        break;
    case STATS_MEMORY:
        *s1 = (intptr_t)((size_t)(d[section].next - d[section].first) * sizeof(word));
        *s2 = (intptr_t)((d[section].size - (size_t)(d[section].next - d[section].first)) * sizeof(word));
        break;
    case STATS_GARBAGE_COLLECTION:
        *s1 = (intptr_t)d[section].gc_count;
        *s2 = (intptr_t)(d[section].gc_bytes * sizeof(word));
        *s3 = (intptr_t)d[section].gc_time;
        break;
    case STATS_TOTAL_OVERFLOW:
        for (size_t i = 0; i < AQ_DYNAMIC_COUNT; ++i) *s1 += (intptr_t)d[i].ov_time;
        break;
    case STATS_OVERFLOW:
        *s1 = (intptr_t)d[section].ov_count;
        *s2 = (intptr_t)d[section].ov_time;
        break;
    default:
        break;
    }
    return 0;
}

word aq_foreign_terminal(word stream) {
    struct stat st;
    if (fstat(fileno(STREAM(stream)), &st) != 0) return 0;
    return S_ISCHR(st.st_mode) ? (word)(intptr_t)(int)st.st_ino : 0;
}

word aq_foreign_varNumber(word variable) {
    location l = (location)(variable & ~(word)AQ_POINTER_MASK);
    return (word)(l - manager->dynamics[AQ_HEAP].first);
}

#define ROUTINE0(n) {WORD(aq_foreign_##n), 0, {.f0 = aq_foreign_##n}}
#define ROUTINE1(n) {WORD(aq_foreign_##n), 1, {.f1 = aq_foreign_##n}}
#define ROUTINE2(n) {WORD(aq_foreign_##n), 2, {.f2 = aq_foreign_##n}}
#define ROUTINE5(n) {WORD(aq_foreign_##n), 5, {.f5 = aq_foreign_##n}}
static const aq_foreign_routine routines[] = {
    ROUTINE1(absoluteFileName), ROUTINE1(atEndOfFile), ROUTINE1(changeDirectory),
    ROUTINE1(clearEndOfFile), ROUTINE1(closeStream), ROUTINE0(errorStream),
    ROUTINE1(executeShCommand), ROUTINE1(executeShellCommand), ROUTINE2(fileName),
    ROUTINE1(flushStream), ROUTINE0(inputStream), ROUTINE1(isPresent),
    ROUTINE1(isReadable), ROUTINE1(isWritable), ROUTINE0(nullDeviceName),
    ROUTINE2(openStream), ROUTINE0(outputStream), ROUTINE0(prologArgNames),
    ROUTINE5(statistics), ROUTINE1(terminal), ROUTINE1(varNumber),
};

const aq_foreign_routine *aq_foreign_lookup(word code) {
    for (size_t i = 0; i < sizeof(routines) / sizeof(routines[0]); ++i)
        if (routines[i].code == code) return &routines[i];
    return NULL;
}

void aq_foreigns_start(aq_manager *m, int argc, char **argv) {
    manager = m;
    PrologArgCount = argc;
    PrologArgs = argv;
}
