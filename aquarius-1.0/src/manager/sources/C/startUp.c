/*
 * manager/sources/C/startUp.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood.
 */

#include "config.h"
#include "types.h"
#include "terms.h"
#include "memory.h"
#include "allocate.h"
#include "tags.h"
#include "cpu.h"
#include "strings.h"
#include "trace.h"
#include "utilities.h"
#include <signal.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>

static_section_descriptor StaticSectionDescriptor[CARD_STATIC_SECTION] = {
  { NULL,
    OFFBOARD_REGISTERS_SIZE,
    EMPTY_DYNAMIC_SECTION_SET,
    "offboard registers" },
  { NULL,
    NAME_HASH_TABLE_SIZE,
    EMPTY_DYNAMIC_SECTION_SET,
    "name hash table" },
  { NULL,
    REF_ID_HASH_TABLE_SIZE,
    EMPTY_DYNAMIC_SECTION_SET,
    "ref id hash table" }
};

dynamic_section_descriptor DynamicSectionDescriptor[CARD_DYNAMIC_SECTION] = {
  { NULL,
    FIRM_HEAP_DEFAULT_INITIAL_SIZE,
    NULL,
    FIRM_HEAP_DEFAULT_MARGIN,
    FIRM_HEAP_DEFAULT_EXPANSION_FACTOR,
    EMPTY_DYNAMIC_SECTION_SET,
#if GC
    0, 0, 0, 0, 0,
#endif
    "firm heap" },
  { NULL,
    SYSTEM_HEAP_DEFAULT_INITIAL_SIZE,
    NULL,
    SYSTEM_HEAP_DEFAULT_MARGIN,
    SYSTEM_HEAP_DEFAULT_EXPANSION_FACTOR,
    EMPTY_DYNAMIC_SECTION_SET,
#if GC
    0, 0, 0, 0, 0,
#endif
    "system heap" },
  { NULL,
    ATOM_TABLE_DEFAULT_INITIAL_SIZE,
    NULL,
    ATOM_TABLE_DEFAULT_MARGIN,
    ATOM_TABLE_DEFAULT_EXPANSION_FACTOR,
    EMPTY_DYNAMIC_SECTION_SET,
#if GC
    0, 0, 0, 0, 0,
#endif
    "atom table" },
  { NULL,
    HEAP_DEFAULT_INITIAL_SIZE,
    NULL,
    HEAP_DEFAULT_MARGIN,
    HEAP_DEFAULT_EXPANSION_FACTOR,
    EMPTY_DYNAMIC_SECTION_SET,
#if GC
    0, 0, 0, 0, 0,
#endif
    "heap" },
  { NULL,
    TRAIL_DEFAULT_INITIAL_SIZE,
    NULL,
    TRAIL_DEFAULT_MARGIN,
    TRAIL_DEFAULT_EXPANSION_FACTOR,
    EMPTY_DYNAMIC_SECTION_SET,
#if GC
    0, 0, 0, 0, 0,
#endif
    "trail" },
  { NULL,
    STACK_DEFAULT_INITIAL_SIZE,
    NULL,
    STACK_DEFAULT_MARGIN,
    STACK_DEFAULT_EXPANSION_FACTOR,
    EMPTY_DYNAMIC_SECTION_SET,
#if GC
    0, 0, 0, 0, 0,
#endif
    "stack" }
#if SDA
  ,{ NULL,
    SDA_QUEUE_DEFAULT_INITIAL_SIZE,
    NULL,
    SDA_QUEUE_DEFAULT_MARGIN,
    SDA_QUEUE_DEFAULT_EXPANSION_FACTOR,
    EMPTY_DYNAMIC_SECTION_SET,
#if GC
    0, 0, 0, 0, 0,
#endif
    "sda queue" }
#endif
};

#if GC
nonnegative FirmHeapGCMargin = FIRM_HEAP_DEFAULT_GC_MARGIN,
		HeapGCMargin =	    HEAP_DEFAULT_GC_MARGIN,
	       TrailGCMargin =	   TRAIL_DEFAULT_GC_MARGIN;

nonnegative_float OverflowCheckFrequency = DEFAULT_OVERFLOW_CHECK_FREQUENCY;
#endif

#define MAXIMUM_PROLOG_ARG_COUNT 256
nonnegative PrologArgCount = 0;
string PrologArgs[MAXIMUM_PROLOG_ARG_COUNT];

main(argCount, args)
nonnegative argCount;
string args[];
{
  setFanOuts();
  setAuxiliaryDescriptors();
  assignSignalHandlers();
#if SYSTEM_MALLOC
  setStandardStreamBuffering();
#endif
  processArgs(argCount, args);
  adjustSizes();
  allocateSections();
  initializeSections();
  startUp1();
}

static setFanOuts()
{
  /* Offboard registers fan out is
     {FIRM_HEAP, SYSTEM_HEAP, ATOM_TABLE, HEAP, TRAIL, STACK, SDA_QUEUE}. */
  StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out,
			   singletonDynamicSectionSet(FIRM_HEAP));
  StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out,
			   singletonDynamicSectionSet(SYSTEM_HEAP));
  StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out,
			   singletonDynamicSectionSet(ATOM_TABLE));
  StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out,
			   singletonDynamicSectionSet(HEAP));
#if SDA
  StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out,
			   singletonDynamicSectionSet(SDA_QUEUE));
#endif
  StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out,
			   singletonDynamicSectionSet(TRAIL));
  StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[OFFBOARD_REGISTERS].fan_out,
			   singletonDynamicSectionSet(STACK));

  /* Name hash table fan out is {SYSTEM_HEAP}. */
  StaticSectionDescriptor[NAME_HASH_TABLE].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[NAME_HASH_TABLE].fan_out,
			   singletonDynamicSectionSet(SYSTEM_HEAP));

  /* Ref id hash table fan out is {SYSTEM_HEAP}. */
  StaticSectionDescriptor[REF_ID_HASH_TABLE].fan_out =
    dynamicSectionSetUnion(StaticSectionDescriptor[REF_ID_HASH_TABLE].fan_out,
			   singletonDynamicSectionSet(SYSTEM_HEAP));

  /* Firm heap fan out is {FIRM_HEAP}. */
  DynamicSectionDescriptor[FIRM_HEAP].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[FIRM_HEAP].fan_out,
			   singletonDynamicSectionSet(FIRM_HEAP));

  /* System heap fan out is {FIRM_HEAP, SYSTEM_HEAP, STACK}. */
  DynamicSectionDescriptor[SYSTEM_HEAP].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[SYSTEM_HEAP].fan_out,
			   singletonDynamicSectionSet(FIRM_HEAP));
  DynamicSectionDescriptor[SYSTEM_HEAP].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[SYSTEM_HEAP].fan_out,
			   singletonDynamicSectionSet(SYSTEM_HEAP));
  DynamicSectionDescriptor[SYSTEM_HEAP].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[SYSTEM_HEAP].fan_out,
			   singletonDynamicSectionSet(STACK));

  /* Atom table fan out is {SYSTEM_HEAP}. */
  DynamicSectionDescriptor[ATOM_TABLE].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[ATOM_TABLE].fan_out,
			   singletonDynamicSectionSet(SYSTEM_HEAP));

  /* Heap fan out is {FIRM_HEAP, SYSTEM_HEAP, HEAP} (pointers to system heap
     are rare but cannot be excluded). */
  DynamicSectionDescriptor[HEAP].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[HEAP].fan_out,
			   singletonDynamicSectionSet(FIRM_HEAP));
  DynamicSectionDescriptor[HEAP].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[HEAP].fan_out,
			   singletonDynamicSectionSet(SYSTEM_HEAP));
  DynamicSectionDescriptor[HEAP].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[HEAP].fan_out,
			   singletonDynamicSectionSet(HEAP));

#if SDA
  /* SDA queue fan out is {FIRM_HEAP, HEAP}. */
  DynamicSectionDescriptor[SDA_QUEUE].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[SDA_QUEUE].fan_out,
			   singletonDynamicSectionSet(FIRM_HEAP));
  DynamicSectionDescriptor[SDA_QUEUE].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[SDA_QUEUE].fan_out,
			   singletonDynamicSectionSet(HEAP));
#endif

  /* Trail fan out is {FIRM_HEAP, HEAP}. */
  DynamicSectionDescriptor[TRAIL].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[TRAIL].fan_out,
			   singletonDynamicSectionSet(FIRM_HEAP));
  DynamicSectionDescriptor[TRAIL].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[TRAIL].fan_out,
			   singletonDynamicSectionSet(HEAP));

  /* Stack fan out is {FIRM_HEAP, SYSTEM_HEAP, HEAP, SDA_QUEUE, TRAIL,
     STACK}. */
  DynamicSectionDescriptor[STACK].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[STACK].fan_out,
			   singletonDynamicSectionSet(FIRM_HEAP));
  DynamicSectionDescriptor[STACK].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[STACK].fan_out,
			   singletonDynamicSectionSet(SYSTEM_HEAP));
  DynamicSectionDescriptor[STACK].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[STACK].fan_out,
			   singletonDynamicSectionSet(HEAP));
#if SDA
  DynamicSectionDescriptor[STACK].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[STACK].fan_out,
			   singletonDynamicSectionSet(SDA_QUEUE));
#endif
  DynamicSectionDescriptor[STACK].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[STACK].fan_out,
			   singletonDynamicSectionSet(TRAIL));
  DynamicSectionDescriptor[STACK].fan_out =
    dynamicSectionSetUnion(DynamicSectionDescriptor[STACK].fan_out,
			   singletonDynamicSectionSet(STACK));
}

static heap_auxiliary_descriptor heapAuxiliaryDescriptor = {
  { NULL }
};

static stack_auxiliary_descriptor stackAuxiliaryDescriptor = {
  { NULL,
    NULL,
    NULL,
    NULL }
};

static setAuxiliaryDescriptors()
{
  DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap =
    &heapAuxiliaryDescriptor;
  DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack =
    &stackAuxiliaryDescriptor;
}

#if MC68020 | PARISC
# if GC
  extern void checkForOverflows0();
# endif
  extern void handleFatalSignal();
  extern void handleInterrupt();
# endif
#if SPARC | ULTRIX
# if GC
  extern void checkForOverflows();
# endif
  extern void handleFatalSignal();
  extern void handleInterrupt();
#endif
#if RISCOS
# if GC
  extern checkForOverflows();
# endif
  extern handleFatalSignal();
  extern handleInterrupt();
#endif

#if HPUX
static struct sigvec
#if GC
  sigVTAlrmVec = { checkForOverflows0, 0,         SV_ONSTACK },
#endif
  sigFPEVec    = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigBusVec    = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigSegVVec   = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigIntVec    = { handleInterrupt,    SIGVTALRM, SV_ONSTACK };
#endif
#if MC68020 & SUNOS
static struct sigvec
#if GC
  sigVTAlrmVec = { checkForOverflows0, 0,         SV_ONSTACK },
#endif
  sigXCPUVec   = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigXFSzVec   = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigFPEVec    = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigBusVec    = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigSegVVec   = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigIntVec    = { handleInterrupt,    SIGVTALRM, SV_ONSTACK };
#endif
#if SPARC & SUNOS
static struct sigvec
#if GC
  sigVTAlrmVec = { checkForOverflows,  0,         SV_ONSTACK },
#endif
  sigXCPUVec   = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigXFSzVec   = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigFPEVec    = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigBusVec    = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigSegVVec   = { handleFatalSignal,  SIGVTALRM, SV_ONSTACK },
  sigIntVec    = { handleInterrupt,    SIGVTALRM, SV_ONSTACK };
#endif
#if RISCOS | ULTRIX
static struct sigvec
#if GC
  sigVTAlrmVec = { checkForOverflows, 0,         0 },
#endif
  sigXCPUVec   = { handleFatalSignal, SIGVTALRM, 0 },
  sigXFSzVec   = { handleFatalSignal, SIGVTALRM, 0 },
  sigFPEVec    = { handleFatalSignal, SIGVTALRM, 0 },
  sigBusVec    = { handleFatalSignal, SIGVTALRM, 0 },
  sigSegVVec   = { handleFatalSignal, SIGVTALRM, 0 },
  sigIntVec    = { handleInterrupt,   SIGVTALRM, 0 };
#endif

#if MC68020 | PARISC
#define SIGNAL_STACK_SIZE_IN_BYTES 4096
#endif
#if SPARC
#define SIGNAL_STACK_SIZE_IN_BYTES 8192
#endif

#if SUNOS
static byte signalStack[SIGNAL_STACK_SIZE_IN_BYTES];

static struct sigstack
  sigStack = { 0, 0 };
#endif

static assignSignalHandlers()
{
#if HPUX
  sigspace(SIGNAL_STACK_SIZE_IN_BYTES);
#endif
#if SUNOS
  sigStack.ss_sp = (char *)
    ( ( (unsigned) signalStack + SIGNAL_STACK_SIZE_IN_BYTES ) & -8 );
  sigstack(&sigStack, NULL);
#endif

#if HPUX
#if GC
  sigvector(SIGVTALRM, &sigVTAlrmVec, NULL);
#endif
  sigvector(SIGFPE,    &sigFPEVec,    NULL);
  sigvector(SIGBUS,    &sigBusVec,    NULL);
  sigvector(SIGSEGV,   &sigSegVVec,   NULL);
  sigvector(SIGINT,    &sigIntVec,    NULL);
#endif
#if RISCOS | SUNOS | ULTRIX
#if GC
  sigvec(SIGVTALRM, &sigVTAlrmVec, NULL);
#endif
  sigvec(SIGXCPU,   &sigXCPUVec,   NULL);
  sigvec(SIGXFSZ,   &sigXFSzVec,   NULL);
  sigvec(SIGFPE,    &sigFPEVec,    NULL);
  sigvec(SIGBUS,    &sigBusVec,    NULL);
  sigvec(SIGSEGV,   &sigSegVVec,   NULL);
  sigvec(SIGINT,    &sigIntVec,    NULL);
#endif
}

#if SYSTEM_MALLOC
static byte stdInBuffer[STREAM_BUFFER_SIZE_IN_BYTES],
	   stdOutBuffer[STREAM_BUFFER_SIZE_IN_BYTES];

static struct stat fstatBuffer;

setStandardStreamBuffering()
{
#if HPUX
  /* Designate buffers for stdin and stdout.  This prevents allocation of
     buffers using malloc upon the first read or write operation on these
     streams.  Stderr is unbuffered by default, and we do not change this.
     Specify line buffering if stdout is a terminal. */
  setvbuf(stdin, stdInBuffer, _IOFBF, STREAM_BUFFER_SIZE_IN_BYTES);
  fstat(fileno(stdout), &fstatBuffer);
  if (S_IFCHR & fstatBuffer.st_mode)
    setvbuf(stdout, stdOutBuffer, _IOLBF, STREAM_BUFFER_SIZE_IN_BYTES);
  else
    setvbuf(stdout, stdOutBuffer, _IOFBF, STREAM_BUFFER_SIZE_IN_BYTES);
#endif
#if RISCOS | SUNOS | ULTRIX
  /* Designate buffers for stdin and stdout.  This prevents allocation of
     buffers using malloc upon the first read or write operation on these
     streams.  Stderr is unbuffered by default, and we do not change this. */
  setbuffer(stdin,   stdInBuffer, STREAM_BUFFER_SIZE_IN_BYTES);
  setbuffer(stdout, stdOutBuffer, STREAM_BUFFER_SIZE_IN_BYTES);

  /* Specify line buffering if stdout is a terminal. */
  fstat(fileno(stdout), &fstatBuffer);
  if (S_IFCHR & fstatBuffer.st_mode)
    setlinebuf(stdout);
#endif
}
#endif

static struct {
  string initial_size;
  string margin;
  string expansion_factor;
} dynamicSectionOption[CARD_DYNAMIC_SECTION] = {
  { "-aPFHIS=", "-aPFHM=", "-aPFHEF=" },
  { "-aPSHIS=", "-aPSHM=", "-aPSHEF=" },
  { "-aPATIS=", "-aPATM=", "-aPATEF=" },
  { "-aPHIS=",  "-aPHM=",  "-aPHEF="  },
  { "-aPTIS=",  "-aPTM=",  "-aPTEF="  },
  { "-aPSIS=",  "-aPSM=",  "-aPSEF="  }
#if SDA
 ,{ "-aPSQIS=", "-aPSQM=", "-aPSQEF=" }
#endif
};

#if GC
static string firmHeapGCMarginOption = "-aPFHGCM=",
		  heapGCMarginOption = "-aPHGCM=",
		 trailGCMarginOption = "-aPTGCM=";
static string overflowCheckFrequencyOption = "-aPOCF=";
#endif

static processArgs(argCount, args)
nonnegative argCount;
string args[];
{
  nonnegative i = 0;
  string arg, suffix;
  dynamic_section dS;
  float ocf, ef;
  int gcm, m, is;

  processNextArg:
  if (++i < argCount) {
    arg = args[i];
#if GC
    if ((suffix = prefix(overflowCheckFrequencyOption, arg)) != NULL) {
      sscanf(suffix, "%f", &ocf);
      if (ocf >= 0) {
	OverflowCheckFrequency = ocf;
	goto processNextArg;
      } else {
	fprintf(stderr,
	"[DISASTER: overflow check frequency must be nonnegative:\n");
	fprintf(stderr,
	" %s]\n", arg);
	exit(-1);
      }
    }
    if ((suffix = prefix(firmHeapGCMarginOption, arg)) != NULL) {
      sscanf(suffix, "%d", &gcm);
      if (gcm >= 0) {
	FirmHeapGCMargin = gcm;
	goto processNextArg;
      } else {
	fprintf(stderr,
	"[DISASTER: garbage collection margin must be nonnegative:\n");
	fprintf(stderr,
	" %s]\n", arg);
	exit(-1);
      }
    }
    if ((suffix = prefix(heapGCMarginOption, arg)) != NULL) {
      sscanf(suffix, "%d", &gcm);
      if (gcm >= 0) {
	HeapGCMargin = gcm;
	goto processNextArg;
      } else {
	fprintf(stderr,
	"[DISASTER: garbage collection margin must be nonnegative:\n");
	fprintf(stderr,
	" %s]\n", arg);
	exit(-1);
      }
    }
    if ((suffix = prefix(trailGCMarginOption, arg)) != NULL) {
      sscanf(suffix, "%d", &gcm);
      if (gcm >= 0) {
	TrailGCMargin = gcm;
	goto processNextArg;
      } else {
	fprintf(stderr,
	"[DISASTER: garbage collection margin must be nonnegative:\n");
	fprintf(stderr,
	" %s]\n", arg);
	exit(-1);
      }
    }
#endif
    for (dS = 0; dS < CARD_DYNAMIC_SECTION; dS = succ(dS))
#if GC
      if ((suffix = prefix(dynamicSectionOption[dS].expansion_factor, arg)) !=
	  NULL) {
	sscanf(suffix, "%f", &ef);
	if (ef >= 0) {
	  DynamicSectionDescriptor[dS].expansion_factor = ef;
	  goto processNextArg;
	} else {
	  fprintf(stderr,
	  "[DISASTER: expansion factor must be nonnegative:\n");
	  fprintf(stderr,
	  " %s]\n", arg);
	  exit(-1);
	}
      }
      else if ((suffix = prefix(dynamicSectionOption[dS].margin, arg)) !=
	       NULL) {
	sscanf(suffix, "%d", &m);
	if (m >= 0) {
	  DynamicSectionDescriptor[dS].margin = m;
	  goto processNextArg;
	} else {
	  fprintf(stderr,
	  "[DISASTER: margin must be nonnegative:\n");
	  fprintf(stderr,
	  " %s]\n", arg);
	  exit(-1);
	}
      } else
#endif
      if ((suffix = prefix(dynamicSectionOption[dS].initial_size, arg)) !=
	       NULL) {
	sscanf(suffix, "%d", &is);
	if (is >= 0) {
	  DynamicSectionDescriptor[dS].size = align(is);
	  goto processNextArg;
	} else {
	  fprintf(stderr,
	  "[DISASTER: initial size must be nonnegative:\n");
	  fprintf(stderr,
	  " %s]\n", arg);
	  exit(-1);
	}
      }
    /* ...otherwise, arg is not an option, so preserve it for Prolog. */
    PrologArgs[PrologArgCount++] = arg;
    goto processNextArg;
  }
}

static nonnegative_float
    firmHeapAdjustmentFactor =   FIRM_HEAP_ADJUSTMENT_FACTOR,
  systemHeapAdjustmentFactor = SYSTEM_HEAP_ADJUSTMENT_FACTOR,
   atomTableAdjustmentFactor =  ATOM_TABLE_ADJUSTMENT_FACTOR;

static adjustSizes()
{
#if C_STRINGS
  extern char InitialFirmHeap, InitialFirmHeapNext;
#else
  extern word InitialFirmHeap, InitialFirmHeapNext;
#endif
  extern word InitialSystemHeap, InitialSystemHeapNext,
	      InitialAtomTable, InitialAtomTableNext;
#if C_STRINGS
  nonnegative initialFirmHeapSize = (&InitialFirmHeapNext-&InitialFirmHeap) <<
                                    (LOG_2_BYTES_PER_WORD + 1);
#else
  nonnegative initialFirmHeapSize = &InitialFirmHeapNext-
				    &InitialFirmHeap;
#endif
  nonnegative initialSystemHeapSize = &InitialSystemHeapNext-
				      &InitialSystemHeap,
	      initialAtomTableSize = &InitialAtomTableNext-
				     &InitialAtomTable;

  if (initialFirmHeapSize > DynamicSectionDescriptor[FIRM_HEAP].size-
			    DynamicSectionDescriptor[FIRM_HEAP].margin)
    DynamicSectionDescriptor[FIRM_HEAP].size =
      align(initialFirmHeapSize+
      firmHeapAdjustmentFactor*DynamicSectionDescriptor[FIRM_HEAP].margin);
  if (initialSystemHeapSize > DynamicSectionDescriptor[SYSTEM_HEAP].size-
			      DynamicSectionDescriptor[SYSTEM_HEAP].margin)
    DynamicSectionDescriptor[SYSTEM_HEAP].size =
      align(initialSystemHeapSize+
      systemHeapAdjustmentFactor*DynamicSectionDescriptor[SYSTEM_HEAP].margin);
  if (initialAtomTableSize > DynamicSectionDescriptor[ATOM_TABLE].size-
			     DynamicSectionDescriptor[ATOM_TABLE].margin)
    DynamicSectionDescriptor[ATOM_TABLE].size =
      align(initialAtomTableSize+
      atomTableAdjustmentFactor*DynamicSectionDescriptor[ATOM_TABLE].margin);
}

static allocateSections()
{
  extern word OffboardRegisters, NameHashTable;
  dynamic_section dS;

#if SYSTEM_MALLOC
# if RISCOS | SUNOS
  /* "Preallocate" the data segment.  This prevents stdio routines from
     causing trouble by attempting to calloc additional memory; see the
     fopen(3S) man page. */
  f_prealloc();
# endif
#endif

  /* Back-end defines offboard registers and name hash table; it suffices
     to set firsts to these definitions. */
  StaticSectionDescriptor[OFFBOARD_REGISTERS].first =
    &OffboardRegisters;
  StaticSectionDescriptor[NAME_HASH_TABLE].first =
    &NameHashTable;

  /* Allocate ref id hash table. */
  allocateStaticSection(REF_ID_HASH_TABLE);

  /* Allocate dynamic sections. */
  for (dS = 0; dS < CARD_DYNAMIC_SECTION; dS = succ(dS))
    allocateDynamicSection(dS);
}

static allocateStaticSection(sS)
static_section sS;
{
  location l0;

#if TRACE_OTHER
  fprintf(stderr,
	  "allocate('%s',%d).\n",
	  StaticSectionDescriptor[sS].name,
	  StaticSectionDescriptor[sS].size);
#endif
  if ((l0 = allocate(StaticSectionDescriptor[sS].size)) != NULL)
    StaticSectionDescriptor[sS].first = l0;
  else
    handleAllocateError(concatentateStrings(
			  "allocate ", StaticSectionDescriptor[sS].name));
}

static allocateDynamicSection(dS)
dynamic_section dS;
{
  location l0;

  /* Firm heap, heap and trail require special treatment because of
     garbage collection. */
  if (dS == FIRM_HEAP)
    allocateFirmHeap();
  else if (dS == HEAP)
    allocateHeap();
  else if (dS == TRAIL)
    allocateTrail();
  else {
#if TRACE_OTHER
    fprintf(stderr,
	    "allocate('%s',%d).\n",
	    DynamicSectionDescriptor[dS].name,
	    DynamicSectionDescriptor[dS].size);
#endif
    if ((l0 = allocate(DynamicSectionDescriptor[dS].size)) != NULL) {
      DynamicSectionDescriptor[dS].next  =
      DynamicSectionDescriptor[dS].first = l0;

      if (dS == STACK)
	DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e0 =
	DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e  =
	DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b0 =
	DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b  = l0;
    } else
      handleAllocateError(concatentateStrings(
			    "allocate ", DynamicSectionDescriptor[dS].name));
  }
}

static initializeSections()
{
#if !C_STRINGS
  nonnegative firmHeapShift, initializeFirmHeap();
#endif
  nonnegative systemHeapShift, initializeSystemHeap();

  /* Back-end initializes offboard registers and name hash table. */

  /* Initialize ref id hash table. */
  initializeRefIdHashTable();
#if C_STRINGS
  /* Initialize firm heap. */
  initializeFirmHeap();

  /* Initialize system heap. */
  systemHeapShift = initializeSystemHeap();
#else
  /* Initialize firm heap. */
  firmHeapShift = initializeFirmHeap();

  /* Initialize system heap. */
  systemHeapShift = initializeSystemHeap(firmHeapShift);
#endif
  /* Initialize atom table. */
  initializeAtomTable(systemHeapShift);

  /* Heap, sda queue and trail need no initialization. */

  /* Initialize stack. */
  initializeStack();

  /* Update name hash table. */
  updateNameHashTable(systemHeapShift);
}

static initializeRefIdHashTable()
{
  location l0 =    StaticSectionDescriptor[REF_ID_HASH_TABLE].first,
	    l = l0+StaticSectionDescriptor[REF_ID_HASH_TABLE].size;

#if TRACE_OTHER
  fprintf(stderr,
	  "begin_initialize('ref id hash table',%d,%d).\n",
	  l-l0, clock());
#endif
  while (l != l0)
    *--l = tagged_integer(0);
#if TRACE_OTHER
  fprintf(stderr,
	  "end_initialize('ref id hash table',%d).\n",
	  clock());
#endif
}

static nonnegative initializeFirmHeap()
{
#if !C_STRINGS
  extern word InitialFirmHeap, InitialFirmHeapNext;
  nonnegative firmHeapShift = DynamicSectionDescriptor[FIRM_HEAP].first-
			      &InitialFirmHeap;
  location old = &InitialFirmHeapNext, new = old+firmHeapShift;
  word current;

#if TRACE_OTHER
  fprintf(stderr,
	  "begin_initialize('firm heap',%d,%d).\n",
	  old-&InitialFirmHeap, clock());
#endif
#endif
#if C_STRINGS
  DynamicSectionDescriptor[FIRM_HEAP].next =
    DynamicSectionDescriptor[FIRM_HEAP].first;
#else
  DynamicSectionDescriptor[FIRM_HEAP].next = new;
  while (old != &InitialFirmHeap) {
    current = *--old;
    if (isAtomic(current))
      *--new = current;
    else
      *--new = (word) ((location) current+firmHeapShift);
  }
#endif
#if TRACE_OTHER
  fprintf(stderr,
	  "end_initialize('firm heap',%d).\n",
	  clock());
#endif

#if C_STRINGS
  return;
#else
  return firmHeapShift;
#endif
}

#if C_STRINGS
static location addToFirmHeap(Name)
char *Name;
{
  location NewName = DynamicSectionDescriptor[FIRM_HEAP].next;
  location NewNamePtr = NewName;
  word Tail;

  for (;;) {
    *NewNamePtr++ = tagged_integer(*Name++);
    if (*Name != 0) {
      *NewNamePtr++ = ((word) NewNamePtr) + (1<<LOG_2_BYTES_PER_WORD) + TLST;
    } else {
      *NewNamePtr++ = TATM_NIL;
      break;
    }
  }
  DynamicSectionDescriptor[FIRM_HEAP].next = NewNamePtr;
  return (location) ( (word) NewName + TLST );
}
#endif

static nonnegative initializeSystemHeap(firmHeapShift)
nonnegative firmHeapShift;
{
#if C_STRINGS
  extern char InitialFirmHeap, InitialFirmHeapNext;
#else
  extern word InitialFirmHeap, InitialFirmHeapNext;
#endif
  extern word InitialSystemHeap, InitialSystemHeapNext;
  nonnegative systemHeapShift = DynamicSectionDescriptor[SYSTEM_HEAP].first-
				&InitialSystemHeap;
  location old = &InitialSystemHeapNext, new = old+systemHeapShift;
  word current;

#if TRACE_OTHER
  fprintf(stderr,
	  "begin_initialize('system heap',%d,%d).\n",
	  old-&InitialSystemHeap, clock());
#endif
  DynamicSectionDescriptor[SYSTEM_HEAP].next = new;
  while (old != &InitialSystemHeap) {
    current = *--old;
    if (isAtomic(current))
      *--new = current;
    else if ((location) &InitialFirmHeap     <= (location) current &&
	     (location) &InitialFirmHeapNext >  (location) current)
#if C_STRINGS
      *--new = (word) addToFirmHeap(current);
#else
      *--new = (word) ((location) current+firmHeapShift);
#endif
    else if (&InitialSystemHeap     <= (location) current &&
	     &InitialSystemHeapNext >  (location) current)
      *--new = (word) ((location) current+systemHeapShift);
    else
      *--new = current;
  }
#if TRACE_OTHER
  fprintf(stderr,
	  "end_initialize('system heap',%d).\n",
	  clock());
#endif

  return systemHeapShift;
}

static initializeAtomTable(systemHeapShift)
nonnegative systemHeapShift;
{
  extern word InitialAtomTable, InitialAtomTableNext;
  nonnegative atomTableShift = DynamicSectionDescriptor[ATOM_TABLE].first-
			       &InitialAtomTable;
  location old = &InitialAtomTableNext, new = old+atomTableShift;

#if TRACE_OTHER
  fprintf(stderr,
	  "begin_initialize('atom table',%d,%d).\n",
	  old-&InitialAtomTable, clock());
#endif
  DynamicSectionDescriptor[ATOM_TABLE].next = new;
  while (old != &InitialAtomTable)
    *--new = (word) ((location) *--old+systemHeapShift);
#if TRACE_OTHER
  fprintf(stderr,
	  "end_initialize('atom table',%d).\n",
	  clock());
#endif
}

extern globalSuccess0(),
       globalFailure0();

globalSuccess()
{
#if GC
  stopOverflowCheck();
#endif
  fflush(stdout);
  exit(0);
}

globalFailure()
{
#if GC
  stopOverflowCheck();
#endif
  fflush(stdout);
  exit(1);
}

static initializeStack()
{
  location b = DynamicSectionDescriptor[STACK].first;

#if TRACE_OTHER
  fprintf(stderr,
	  "begin_initialize('stack',7,%d).\n",
	  clock());
#endif
  /* Push an initial choice point; it must agree with memory.h definitions. */
#if SDA
  *b++;                                                   /* pad word       */
  *b++ = (word) DynamicSectionDescriptor[SDA_QUEUE].next; /* sda_queue_next */
#endif
  *b++ = (word) DynamicSectionDescriptor[HEAP].next;	  /* h		    */
  *b++ = (word) DynamicSectionDescriptor[TRAIL].next;	  /* tr		    */
  *b++ = (word) DynamicSectionDescriptor[STACK].first;	  /* e		    */
#if SPARC
  *b++ = (word) globalSuccess0-8;		       	  /* cp		    */
#else
  *b++ = (word) globalSuccess0;				  /* cp		    */
#endif
  *b++ = (word) DynamicSectionDescriptor[STACK].first;	  /* b		    */
  *b++ = (word) globalFailure0;				  /* retry address  */

  DynamicSectionDescriptor[STACK].next = b;

  DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b  = b;
#if TRACE_OTHER
  fprintf(stderr,
	  "end_initialize('stack',%d).\n",
	  clock());
#endif
}

static updateNameHashTable(systemHeapShift)
nonnegative systemHeapShift;
{
  location l0 =    StaticSectionDescriptor[NAME_HASH_TABLE].first,
	    l = l0+StaticSectionDescriptor[NAME_HASH_TABLE].size;
  word current;

#if TRACE_OTHER
  fprintf(stderr,
	  "begin_update('name hash table',%d,%d).\n",
	  l-l0, clock());
#endif
  while (l != l0) {
    current = *--l;
    if (current != tagged_integer(0))
      *l = (word) ((location) current+systemHeapShift);
  }
#if TRACE_OTHER
  fprintf(stderr,
	  "end_update('name hash table',%d).\n",
	  clock());
#endif
}

static startUp1()
{
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

  *(offboardRegisters+NAME_HASH_TABLE_OFFSET) =
    (word) StaticSectionDescriptor[NAME_HASH_TABLE].first;
  *(offboardRegisters+ATOM_TABLE_OFFSET) =
    (word) DynamicSectionDescriptor[ATOM_TABLE].first;
  *(offboardRegisters+ATOM_COUNT_OFFSET) =
    (word) (DynamicSectionDescriptor[ATOM_TABLE].next-
	    DynamicSectionDescriptor[ATOM_TABLE].first);
  *(offboardRegisters+SYSTEM_HEAP_NEXT_OFFSET) =
    (word) DynamicSectionDescriptor[SYSTEM_HEAP].next;
  *(offboardRegisters+FIRM_HEAP_NEXT_OFFSET) =
    (word) DynamicSectionDescriptor[FIRM_HEAP].next;
  *(offboardRegisters+REF_ID_HASH_TABLE_OFFSET) =
    (word) StaticSectionDescriptor[REF_ID_HASH_TABLE].first;
  *(offboardRegisters+HB_OFFSET) =
    (word) DynamicSectionDescriptor[HEAP].auxiliary_descriptor.heap->hb;
  *(offboardRegisters+H_OFFSET) =
    (word) DynamicSectionDescriptor[HEAP].next;
#if SDA
  *(offboardRegisters+SDA_QUEUE_OFFSET) =
    (word) DynamicSectionDescriptor[SDA_QUEUE].first;
  *(offboardRegisters+SDA_QUEUE_NEXT_OFFSET) =
    (word) DynamicSectionDescriptor[SDA_QUEUE].next;
#endif
  *(offboardRegisters+TR_OFFSET) =
    (word) DynamicSectionDescriptor[TRAIL].next;
  *(offboardRegisters+E_OFFSET) =
    (word) DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->e;
  *(offboardRegisters+B_OFFSET) =
    (word) DynamicSectionDescriptor[STACK].auxiliary_descriptor.stack->b;
#if SPARC
  *(offboardRegisters+CP_OFFSET) =
    (word) globalSuccess0-8;
#else
  *(offboardRegisters+CP_OFFSET) =
    (word) globalSuccess0;
#endif
#if GC
  /* Make sure the overflow checker knows we aren't in Prolog yet */
  *(offboardRegisters+PROLOG_CONTEXT_OFFSET) = (word) 0;
  *(offboardRegisters+OVERFLOW_OFFSET)       = (word) 0;


  startOverflowCheck();
#endif

  start_up();
}
