/*
 * library/sources/C/foreigns.c is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "cpu.h"
#include "types.h"
#include "terms.h"
#include "memory.h"
#include "utilities.h"
#include <stdio.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>

#define referenceLocation(T) \
	((location) (((T) >> BITS_PER_POINTER_TAG) << BITS_PER_POINTER_TAG))

#define WORK_SPACE_SIZE_IN_BYTES 1024
static byte workSpace[WORK_SPACE_SIZE_IN_BYTES];

#if SYSTEM_MALLOC
#define NUMBER_OF_STREAM_BUFFERS 16
static struct {
  FILE *stream;
  byte buffer[STREAM_BUFFER_SIZE_IN_BYTES];
} streamBufferDescriptor[NUMBER_OF_STREAM_BUFFERS];
#endif

string absoluteFileName(fileName)
string fileName;
{
#if HPUX
  string c1 = workSpace, c2 = workSpace, c3, getenv(), getcwd();
#endif
#if RISCOS | SUNOS | ULTRIX
  string c1 = workSpace, c2 = workSpace, c3, getenv(), getwd();
#endif

  if (*fileName++ == '~')
    if (*fileName == NULL || *fileName == '/') {
      c3 = getenv("HOME");
      while (*c3) *c2++ = *c3++;
      while (*c2++ = *fileName++) ;
    } else
      /* fileName may have the form "~login".  To make an absolute file name
       * of this, we would have to search through /etc/passwd, which is too
       * much work to implement at present, so we give up.
       */
      *c1 = NULL;
  else if (*--fileName == '/')
    c1 = fileName;
  else {
#if HPUX
    getcwd(workSpace, WORK_SPACE_SIZE_IN_BYTES);
#endif
#if RISCOS | SUNOS | ULTRIX
    getwd(workSpace);
#endif
    while (*c2) c2++;
    *c2++ = '/';
    while (*c2++ = *fileName++) ;
  }
  return c1;
}

string atEndOfFile(stream)
FILE *stream;
{
  return (feof(stream) == 0) ? "no" : "yes";
}

string changeDirectory(directory)
string directory;
{
  string getenv();

  if (*directory++ == '~')
    if (*directory == NULL || *directory == '/')
      if (chdir(getenv("HOME")) == -1)
	return "no";
      else
	return (chdir(++directory) == -1) ? "no" : "yes";
    else
      /* directory may have the form "~login".  To make an absolute file name
       * of this, we would have to search through /etc/passwd, which is too
       * much work to implement at present, so we give up.
       */
      return "no";
  else
    return (chdir(--directory) == -1) ? "no" : "yes";
}

clearEndOfFile(stream)
FILE *stream;
{
  clearerr(stream);
}

closeStream(stream)
FILE *stream;
{
#if SYSTEM_MALLOC
  nonnegative i = 0;
#endif

  fclose(stream);
#if SYSTEM_MALLOC
  while (i < NUMBER_OF_STREAM_BUFFERS && 
	 streamBufferDescriptor[i].stream != stream) i++;
  if (i < NUMBER_OF_STREAM_BUFFERS)
    streamBufferDescriptor[i].stream = NULL;
#endif
}

FILE *errorStream()
{
  return stderr;
}

static int status;

string executeShCommand(command)
string command;
{
  int pid = fork();

  if (pid == -1) /* no child process */
    return "no";
  else if (pid == 0) /* child process */ {
#if GC
    stopOverflowCheck(); /* else shell would die */
#endif
    if (*command)
      exit(execl("/bin/sh", "sh", "-c", command, (byte *) NULL));
    else
      exit(execl("/bin/sh", "sh", "-i", (byte *) NULL));
  } else /* parent process */ {
    while (wait(&status) != pid) ;
    return (status != 0) ? "no" : "yes";
  }
}

string executeShellCommand(command)
string command;
{
  int pid = fork();
  string c, name, shell, getenv();

  if (pid == -1) /* no child process */
    return "no";
  else if (pid == 0) /* child process */ {
#if GC
    stopOverflowCheck(); /* else shell would die */
#endif
    c = (name = (shell = getenv("SHELL")));
    while (*c) if (*c++ == '/') name = c;
    if (*command)
      exit(execl(shell, name, "-c", command, (byte *) NULL));
    else
      exit(execl(shell, name, "-i", (byte *) NULL));
  } else /* parent process */ {
    while (wait(&status) != pid) ;
    return (status != 0) ? "no" : "yes";
  }
}

string fileName(directory, name)
string directory, name;
{
  string c1 = workSpace, c2 = workSpace;

  while (*c2 = *directory++) c2++;
  *c2++ = '/';
  while (*c2++ = *name++) ;
  return c1;
}

flushStream(stream)
FILE *stream;
{
  fflush(stream);
}

FILE *inputStream()
{
  return stdin;
}

string isPresent(absoluteFileName)
string absoluteFileName;
{
  return (access(absoluteFileName, 0) == -1) ? "no" : "yes";
}

string isReadable(absoluteFileName)
string absoluteFileName;
{
  return (access(absoluteFileName, 4) == -1) ? "no" : "yes";
}

string isWritable(absoluteFileName)
string absoluteFileName;
{
  return (access(absoluteFileName, 2) == -1) ? "no" : "yes";
}

string nullDeviceName()
{
  return "/dev/null";
}

FILE *openStream(absoluteFileName, mode)
string absoluteFileName, mode;
{
  string type = workSpace;
  FILE *stream;
#if SYSTEM_MALLOC
  nonnegative i = 0;
  struct stat *statp = (struct stat *) workSpace;
#endif

  *type++ = *mode; *type-- = NULL;
  stream = fopen(absoluteFileName, type);
#if SYSTEM_MALLOC
  if (stream != NULL) {
    while (i < NUMBER_OF_STREAM_BUFFERS && 
	   streamBufferDescriptor[i].stream != NULL) i++;
# if HPUX
    if (i < NUMBER_OF_STREAM_BUFFERS) {
      streamBufferDescriptor[i].stream = stream;
      if (*type == 'r')
	setvbuf(stream,
		streamBufferDescriptor[i].buffer,
		_IOFBF,
		STREAM_BUFFER_SIZE_IN_BYTES);
      else {
	fstat(fileno(stream), statp);
	if (S_IFCHR & statp->st_mode)
	  setvbuf(stream,
		  streamBufferDescriptor[i].buffer,
		  _IONBF,
		  STREAM_BUFFER_SIZE_IN_BYTES);
	else
	  setvbuf(stream,
		  streamBufferDescriptor[i].buffer,
		  _IOFBF,
		  STREAM_BUFFER_SIZE_IN_BYTES);
      }
    } else
      setvbuf(stream, NULL, _IONBF, 0);
# endif
# if RISCOS | SUNOS | ULTRIX
    if (i < NUMBER_OF_STREAM_BUFFERS) {
      streamBufferDescriptor[i].stream = stream;
      setbuffer(stream,
		streamBufferDescriptor[i].buffer,
		STREAM_BUFFER_SIZE_IN_BYTES);
      if (*type != 'r') {
	fstat(fileno(stream), statp);
	if (S_IFCHR & statp->st_mode)
	  setlinebuf(stream);
      }
    } else
      setbuffer(stream, NULL, 0);
# endif
  }
#endif
  return stream;
}

FILE *outputStream()
{
  return stdout;
}

static vector_descriptor prologArgsDescriptor;

vector_descriptor *prologArgNames()
{
  extern nonnegative PrologArgCount;
  extern string PrologArgs[];

  prologArgsDescriptor.count	      = PrologArgCount;
  prologArgsDescriptor.vector.strings = PrologArgs;
  return &prologArgsDescriptor;
}

nonnegative clock();

static nonnegative LastClock = 0;
extern total_ov_time;

statistics(stat, section, s1, s2, s3)
int stat, section, *s1, *s2, *s3;
{
  extern static_section_descriptor
    StaticSectionDescriptor[CARD_STATIC_SECTION];
  extern dynamic_section_descriptor
    DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];
  location
    offboardRegisters = StaticSectionDescriptor[OFFBOARD_REGISTERS].first;

  /* Make sure the dynamic descriptors are up to date */

  DynamicSectionDescriptor[FIRM_HEAP].next =
    (location) *(offboardRegisters+FIRM_HEAP_NEXT_OFFSET);
  DynamicSectionDescriptor[SYSTEM_HEAP].next =
    (location) *(offboardRegisters+SYSTEM_HEAP_NEXT_OFFSET);
  DynamicSectionDescriptor[ATOM_TABLE].next =
       (location) *(offboardRegisters+ATOM_TABLE_OFFSET)+
    (nonnegative) *(offboardRegisters+ATOM_COUNT_OFFSET);
  DynamicSectionDescriptor[HEAP].next =
    (location) *(offboardRegisters+H_OFFSET);
#if SDA
  DynamicSectionDescriptor[SDA_QUEUE].next =
    (location) *(offboardRegisters+SDA_QUEUE_NEXT_OFFSET);
#endif
  DynamicSectionDescriptor[TRAIL].next =
    (location) *(offboardRegisters+TR_OFFSET);
  DynamicSectionDescriptor[STACK].next =
    maximum((location) *(offboardRegisters+E_OFFSET),
	    (location) *(offboardRegisters+B_OFFSET));

  /* Initialize the outputs in case we don't use them */
  *s1 = *s2 = *s3 = 0;

  switch (stat)
    {
    case STATS_RUNTIME:
      /*
       * s1 = cpu time used by Prolog
       * s2 = cpu time since last call to statistics/[0,2]
       */
      *s1 = clock();
      *s2 = *s1 - LastClock;
      LastClock = *s1;
      break;
    case STATS_TOTAL_MEMORY:
      /*
       * s1 = total virtual memory
       */
      *s1 = sbrk(0);
      break;
    case STATS_MEMORY:
      /*
       * s1 = bytes in use in Section
       * s2 = free bytes in Section
       */
      *s1 = DynamicSectionDescriptor[section].next -
	    DynamicSectionDescriptor[section].first;
      *s2 = DynamicSectionDescriptor[section].size - *s1;
      *s1 <<= LOG_2_BYTES_PER_WORD;
      *s2 <<= LOG_2_BYTES_PER_WORD;
      break;
    case STATS_GARBAGE_COLLECTION:
      /*
       * s1 = number of garbage collections in Section
       * s2 = freed bytes in Section
       * s3 = time spent collecting garbage in Section
       */
#if GC
      *s1 = DynamicSectionDescriptor[section].gc_count;
      *s2 = DynamicSectionDescriptor[section].gc_bytes << LOG_2_BYTES_PER_WORD;
      *s3 = DynamicSectionDescriptor[section].gc_time;
#endif
      break;
    case STATS_TOTAL_OVERFLOW:
      /*
       * s1 = total time spent handling memory overflows
       */
#if GC
      *s1 = total_ov_time;
#endif
      break;
    case STATS_OVERFLOW:
      /*
       * s1 = # of overflows of Section
       * s2 = time spent shifting Section
       */
#if GC
      *s1 = DynamicSectionDescriptor[section].ov_count;
      *s2 = DynamicSectionDescriptor[section].ov_time;
#endif
      break;
    default:
      break;
    }

}

int terminal(stream)
FILE *stream;
{
  struct stat *statp = (struct stat *) workSpace;

  fstat(fileno(stream), statp);
  return (S_IFCHR & statp->st_mode) ? (int) statp->st_ino : 0;
}

int varNumber(variable)
word variable;
{
  extern dynamic_section_descriptor
    DynamicSectionDescriptor[CARD_DYNAMIC_SECTION];

  return referenceLocation(variable)-DynamicSectionDescriptor[HEAP].first;
}
