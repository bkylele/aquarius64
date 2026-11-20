/*
 * manager/sources/C/overflowCheck.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "types.h"
#include <sys/time.h>
#include <stdio.h>

#if GC
static struct itimerval iTimerVal0 = { {0, 0}, {0, 0} },
			iTimerVal1 = { {0, 0}, {0, 0} };

startOverflowCheck()
{
  extern nonnegative_float OverflowCheckFrequency;

  if (OverflowCheckFrequency > 0.0) {
    iTimerVal1.it_interval.tv_usec = iTimerVal1.it_value.tv_usec =
      1000000/OverflowCheckFrequency;
    setitimer(ITIMER_VIRTUAL, &iTimerVal1, NULL);
  }
}

static boolean suspended = FALSE;

suspendOverflowCheck()
{
  if (!suspended) {
    setitimer(ITIMER_VIRTUAL, &iTimerVal0, &iTimerVal1);
    suspended = TRUE;
  }
}

resumeOverflowCheck()
{
  if (suspended) {
    setitimer(ITIMER_VIRTUAL, &iTimerVal1, NULL);
    suspended = FALSE;
  }
}
  
stopOverflowCheck()
{
  setitimer(ITIMER_VIRTUAL, &iTimerVal0, NULL);
}

#endif
