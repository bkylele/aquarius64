/*
 * manager/sources/C/allocate.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "types.h"
#include "cpu.h"
#if HPUX
#include <ulimit.h>
#endif
#if RISCOS | SUNOS | ULTRIX
#include <sys/time.h>
#include <sys/resource.h>
#endif
#include <stdio.h>

#if HPUX
#define DISASTER_MAXIMUM_BREAK		 1
#define DISASTER_SWAP_SPACE_INSUFFICIENT 2 
#endif
#if RISCOS | SUNOS | ULTRIX
#define DISASTER_DATASIZE_HARD_LIMIT	 1
#define DISASTER_DATASIZE_SOFT_LIMIT	 2
#define DISASTER_SWAP_SPACE_INSUFFICIENT 3
#endif

static int errno;

location allocate(size)
nonnegative size;
{
  nonnegative sizeInBytes = size << LOG_2_BYTES_PER_WORD, dataSizeInBytes;
  location l = (location) sbrk(sizeInBytes);
#if RISCOS | SUNOS | ULTRIX
  struct rlimit rLimit;
#endif
  
  if (l != (location) -1)
    return l;
  else {
#if HPUX
    extern _etext;

    dataSizeInBytes = (byte *) sbrk(0)-(byte *) &_etext;
#endif
#if RISCOS
#include <syms.h>

    dataSizeInBytes = (byte *) sbrk(0)-(byte *) _ETEXT;
#endif
#if SUNOS | ULTRIX
    extern etext;

    dataSizeInBytes = (byte *) sbrk(0)-(byte *) etext;
#endif
#if HPUX
    if ((dataSizeInBytes+sizeInBytes) > ulimit(UL_GETMAXBRK))
      errno = DISASTER_MAXIMUM_BREAK;
    else
      errno = DISASTER_SWAP_SPACE_INSUFFICIENT;
#endif
#if RISCOS | SUNOS | ULTRIX
    getrlimit(RLIMIT_DATA, &rLimit);
    if ((dataSizeInBytes+sizeInBytes) > rLimit.rlim_max)
      errno = DISASTER_DATASIZE_HARD_LIMIT;
    else if ((dataSizeInBytes+sizeInBytes) > rLimit.rlim_cur)
      errno = DISASTER_DATASIZE_SOFT_LIMIT;
    else
      errno = DISASTER_SWAP_SPACE_INSUFFICIENT;
#endif
    return NULL;
  }
}

handleAllocateError(goal)
string goal;
{
#if HPUX
  if (errno == DISASTER_MAXIMUM_BREAK) {
    fprintf(stderr,
    "[DISASTER: maximum break exceeded:\n");
    fprintf(stderr,
    " %s]\n", goal);
    dumpRegisters(NULL);
    exit(-1);
  } else if (errno == DISASTER_SWAP_SPACE_INSUFFICIENT) {
    fprintf(stderr,
    "[DISASTER: swap space insufficient:\n");
    fprintf(stderr,
    " %s]\n", goal);
    dumpRegisters(NULL);
    exit(-1);
  }
#endif
#if RISCOS | SUNOS | ULTRIX
  if (errno == DISASTER_DATASIZE_HARD_LIMIT) {
    fprintf(stderr,
    "[DISASTER: datasize hard limit exceeded:\n");
    fprintf(stderr,
    " %s]\n", goal);
    dumpRegisters(NULL);
    exit(-1);
  } else if (errno == DISASTER_DATASIZE_SOFT_LIMIT) {
    fprintf(stderr,
    "[DISASTER: datasize soft limit exceeded:\n");
    fprintf(stderr,
    " %s\n", goal);
    fprintf(stderr,
    " {Use csh limit command to increase datasize soft limit.}]\n");
    dumpRegisters(NULL);
    exit(-1);
  } else if (errno == DISASTER_SWAP_SPACE_INSUFFICIENT) {
    fprintf(stderr,
    "[DISASTER: swap space insufficient:\n");
    fprintf(stderr,
    " %s]\n", goal);
    dumpRegisters(NULL);
    exit(-1);
  }
#endif
}
