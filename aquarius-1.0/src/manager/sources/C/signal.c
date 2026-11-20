/*
 * manager/sources/C/signal.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include <signal.h>
#include <stdio.h>
#include <ctype.h>
#include "types.h"
#include "terms.h"
#include "memory.h"
#include "registers.h"
#include "utilities.h"

extern static_section_descriptor
  StaticSectionDescriptor[CARD_STATIC_SECTION];
extern dynamic_section_descriptor
  DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];

handleFatalSignal(sig, code, scp)
int sig, code;
struct sigcontext *scp;
{
  switch (sig) {
#if RISCOS | SUNOS | ULTRIX
  case SIGXCPU:
    fprintf(stderr,
    "[DISASTER: cputime soft limit exceeded\n");
    fprintf(stderr,
    " {Use csh limit command to increase cputime soft limit.}]\n");
    dumpRegisters(scp);
    exit(-1);
  case SIGXFSZ:
    fprintf(stderr,
    "[DISASTER: filesize soft limit exceeded\n");
    fprintf(stderr,
    " {Use csh limit command to increase filesize soft limit.}]\n");
    dumpRegisters(scp);
    exit(-1);
#endif
  case SIGFPE:
    fprintf(stderr,
    "[DISASTER: floating-point exception]\n");
    dumpRegisters(scp);
    exit(-1);
  case SIGBUS:
    fprintf(stderr,
    "[DISASTER: bus error]\n");
    dumpRegisters(scp);
    exit(-1);
  case SIGSEGV:
    fprintf(stderr,
    "[DISASTER: segmentation violation]\n");
    dumpRegisters(scp);
    exit(-1);
  }
}

dumpRegisters(scp)
     struct sigcontext *scp;
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

    DynamicSectionDescriptor[FIRM_HEAP].next =
      (location) *(offboardRegisters+FIRM_HEAP_NEXT_OFFSET);
    DynamicSectionDescriptor[SYSTEM_HEAP].next =
      (location) *(offboardRegisters+SYSTEM_HEAP_NEXT_OFFSET);
    DynamicSectionDescriptor[ATOM_TABLE].next =
         (location) *(offboardRegisters+ATOM_TABLE_OFFSET)+
      (nonnegative) *(offboardRegisters+ATOM_COUNT_OFFSET);
#if SDA
    DynamicSectionDescriptor[SDA_QUEUE].next =
      (location) *(offboardRegisters+SDA_QUEUE_NEXT_OFFSET);
#endif
fprintf(stderr,
        "firm heap: first: 16'%x\n",
        DynamicSectionDescriptor[FIRM_HEAP].first);
fprintf(stderr,
        "firm heap: size:  16'%x\n",
        DynamicSectionDescriptor[FIRM_HEAP].size);
fprintf(stderr,
        "firm heap: next:  16'%x\n",
        DynamicSectionDescriptor[FIRM_HEAP].next);
fprintf(stderr,
        "system heap: first: 16'%x\n",
        DynamicSectionDescriptor[SYSTEM_HEAP].first);
fprintf(stderr,
        "system heap: size:  16'%x\n",
        DynamicSectionDescriptor[SYSTEM_HEAP].size);
fprintf(stderr,
        "system heap: next:  16'%x\n",
        DynamicSectionDescriptor[SYSTEM_HEAP].next);
fprintf(stderr,
        "atom table: first: 16'%x\n",
        DynamicSectionDescriptor[ATOM_TABLE].first);
fprintf(stderr,
        "atom table: size:  16'%x\n",
        DynamicSectionDescriptor[ATOM_TABLE].size);
fprintf(stderr,
        "atom table: next:  16'%x\n",
        DynamicSectionDescriptor[ATOM_TABLE].next);
fprintf(stderr,
        "heap: first: 16'%x\n",
        DynamicSectionDescriptor[HEAP].first);
fprintf(stderr,
        "heap: size:  16'%x\n",
        DynamicSectionDescriptor[HEAP].size);
fprintf(stderr,
        "heap: next:  16'%x\n",
        DynamicSectionDescriptor[HEAP].next);
fprintf(stderr,
        "trail: first: 16'%x\n",
        DynamicSectionDescriptor[TRAIL].first);
fprintf(stderr,
        "trail: size:  16'%x\n",
        DynamicSectionDescriptor[TRAIL].size);
fprintf(stderr,
        "trail: next:  16'%x\n",
        DynamicSectionDescriptor[TRAIL].next);
fprintf(stderr,
        "stack: first: 16'%x\n",
        DynamicSectionDescriptor[STACK].first);
fprintf(stderr,
        "stack: size:  16'%x\n",
        DynamicSectionDescriptor[STACK].size);
fprintf(stderr,
        "stack: next:  16'%x\n",
        DynamicSectionDescriptor[STACK].next);
if( scp != NULL )
  fprintf(stderr,
        "pc: 0x%x\n",
#if PARISC
         scp->sc_sl.sl_ss.ss_pcoq_head);
#else
         scp->sc_pc);
#endif
}

handleInterrupt(sig, code, scp)
int sig, code;
struct sigcontext *scp;
{
  char c, x;
  extern abort();

  if (! isatty(fileno(stdin)))
    exit(0);

  fprintf(stderr,
          "\naction (h for help): ");
  clearerr(stdin);

  getAction:
  c = getchar();
  if (c == 10)
    goto displayHelpList;
  else if (isgraph(c)) {
    while ((x = getchar()) != 10)
      if (x == EOF)
	clearerr(stdin);
    switch (c) {
    case 'a':
#if PARISC
      scp->sc_sl.sl_ss.ss_pcoq_head = (int) abort;
#else
      scp->sc_pc = (int) abort;
#endif
#if SPARC
      scp->sc_npc = ( (int) abort ) + 4;
#endif
      return;
    case 'c':
      return;
    case 'e':
      exit(0);
    default:
      goto displayHelpList;
    }
  } else if (c == EOF)
    clearerr(stdin);
  goto getAction;

  displayHelpList:
  fprintf(stderr,
          "a for abort\n");
  fprintf(stderr,
          "c for continue\n");
  fprintf(stderr,
          "e for exit\n");
  fprintf(stderr,
          "action (h for help): ");
  goto getAction;
}
