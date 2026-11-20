/*
 * manager/sources/C/strings.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "types.h"
#include <stdio.h>

string prefix(s1, s2)
string s1, s2;
{
  while (*s1) if (*s1++ != *s2++) return NULL;
  return s2;
}

/*
 * The following functions create results in a static work space and do not
 * alter their arguments.  Thus it is unnecessary to call malloc to use them
 * conveniently, which makes them preferable to the functions of <string.h>
 * for the Aquarius Prolog memory management software, which excludes calls
 * to malloc.  However, we must be careful to use them in a way consistent
 * with the fact that each call overwrites the result of the previous call.
 */

#define WORK_SPACE_SIZE_IN_BYTES 1024
static byte workSpace[WORK_SPACE_SIZE_IN_BYTES];

string concatentateStrings(s1, s2)
string s1, s2;
{
  string t = workSpace;

  while (*s1) *t++ = *s1++; while (*t++ = *s2++) ;
  return workSpace;
}
