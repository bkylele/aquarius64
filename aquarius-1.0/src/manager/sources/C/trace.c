/*
 * manager/sources/C/trace.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "memory.h"
#include "types.h"
#include "tags.h"
#include "terms.h"
#if HPUX
#include <sys/times.h>
#include <unistd.h>
#endif
#if RISCOS | SUNOS | ULTRIX
#include <sys/time.h>
#include <sys/resource.h>
#endif

/*
 * Return the total time spent in user mode since program
 * start-up, in milliseconds.
 */

nonnegative clock()
{
#if HPUX
  struct tms buffer;
#endif
#if RISCOS | SUNOS | ULTRIX
  struct rusage rUsage;
#endif

#if HPUX
  times(&buffer);
  return ( buffer.tms_utime * 1000 ) / sysconf(_SC_CLK_TCK);
#endif
#if RISCOS | SUNOS | ULTRIX
  getrusage(RUSAGE_SELF, &rUsage);
  return (rUsage.ru_utime.tv_sec*1000) + (rUsage.ru_utime.tv_usec/1000);
/*	 (rUsage.ru_stime.tv_sec*1000) + (rUsage.ru_stime.tv_usec/1000); */
#endif
}

/* Following is for debugging purposes */

traceProcedure(procedureFunctor)
word procedureFunctor;
{
  extern static_section_descriptor
    StaticSectionDescriptor[CARD_STATIC_SECTION];
  extern dynamic_section_descriptor
    DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];
  extern word InitialAtomTable;
  int i;

  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;
  word procedureAtom, procedureArity;
  char *procedureName;

  /* Split the functor into atom and arity */
  procedureAtom = atom(procedureFunctor);
  procedureArity = arity(procedureFunctor);

  /* Find the atom name */
  procedureName = (char *) * ( ( (location)
			         (&InitialAtomTable) [procedureAtom] ) +
			       ATOM_BLOCK_NAME_OFFSET );

  /* Print the name */

  printf( "Enter: %s", procedureName );
  if (procedureArity == 0)
    printf( "\n" );
  else
    {
      printf( "(" );
      printArg(*(offboardRegisters+R0_OFFSET), 0);
      for (i=1; i<procedureArity; i++)
	{
	  printf( "," );
	  printArg(*(offboardRegisters+R0_OFFSET+i), 0);
	}
      printf( ")\n" );
    }
}

word dereferenceArg(arg, err)
     word arg;
     int *err;
{
  *err = 0;
  if (IS_A_POINTER(arg) && (arg < 0x2000)) /* There must be a better way! */
    *err = 1;
  else if ((arg & POINTER_TAG_MASK) != TVAR)
    return arg;
  else if (*(location)arg == arg)
    return arg;
  else
    return dereferenceArg(*(location) arg, err);
}

printArg(arg, depth)
word arg;
int  depth;
{
  int  err;
  word derefArg = dereferenceArg(arg, &err);
  word functor;
  int  i;
  union {
    word  i;
    float s } float_union;

  if (err)
    {
      printf("???");
      return;
    }
  if (derefArg != arg) printf("*");
  
  switch (derefArg & POINTER_TAG_MASK)
    {
    case TVAR:
#if TVAR != 0
      derefArg -= TVAR;
#endif
      printf("_%x", derefArg);
      break;
    case TLST:
      printf("[");
    print_list:
      derefArg -= TLST;
      printArg(*(location) derefArg, depth+1); /* Print list head */
      arg = *(location) (derefArg + (1<<LOG_2_BYTES_PER_WORD));
      derefArg = dereferenceArg(arg, &err);
      if (err)
	{
	  printf("???");
	  return;
	}
      if (derefArg != arg) printf("*");
      if (derefArg == TATM_NIL)
	printf("]");
      else if ((derefArg & POINTER_TAG_MASK) == TLST)
	{
	  printf(",");
	  if (depth++ > 20)
	    goto default_arg_output;
	  goto print_list;
	}
      else
	{
	  printf("|");
	  printArg(derefArg, depth+1);
	}
      break;
    case TSTR:
      if (depth>20)
	goto default_arg_output;
      derefArg -= TSTR;
      functor = *(location) derefArg;
      if ((functor & DENUMERABLE_TAG_MASK) != TATM || arity(functor) == 0)
	goto default_arg_output;
      printArg(functor & ~SYMBOL_ARITY_MASK, 0);
      printf("(");
      for (i=1; i<= arity(functor); i++)
	{
	  printArg(*(location)(derefArg+(i<<LOG_2_BYTES_PER_WORD)), depth+1);
	  printf(i==arity(functor) ? ")" : ",");
	}
      break;
    default: /* It's atomic */
      switch (derefArg & DENUMERABLE_TAG_MASK)
	{
	case TINT: /* Integer */
	  printf("%d", derefArg>>BITS_PER_DENUMERABLE_TAG);
	  break;
	case TATM: /* Atom */
	  if ((derefArg & SYMBOL_ARITY_MASK) != 0)
	    goto default_arg_output;
	  /* Note: this won't work for added atoms */
	  printf((char *) *( ( (location)
			       (&InitialAtomTable) [atom(derefArg)] ) +
			       ATOM_BLOCK_NAME_OFFSET ));
	  break;
	default: /* Float */
	  float_union.i = derefArg & NOT_FLOAT_TAG_MASK;
	  printf("%f", float_union.s);
	  break;
	}
    }
  return;
default_arg_output:
  printf("0x%08x", derefArg);
}
