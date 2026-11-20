/*
 * Copyright (C) 1992, Michael Schroeder.
 * All rights reserved.
 *
 * This software may be freely copied, modified, and redistributed
 * provided that this copyright notice is preserved on all copies.
 *
 * You may not distribute this software, in whole or in part, as part of
 * any commercial product without the express consent of the author.
 *
 * There is no warranty or other guarantee of fitness of this software
 * for any purpose.  It is provided solely "as is".
 */

#include <stdio.h>
#include <sys/types.h>
#include "cpu.h"
#include "memory.h"
#include "types.h"

#ifdef SYSV
#define bzero(a,b) memset((a),0,(b))
#define bcopy(a,b,c) memcpy((b),(a),(c))
#endif

#undef NOASSERT
#undef DEBUG

#ifndef NOASSERT
# define ASSERT(x) {if (!(x)) {fflush(stdout);fprintf(stderr, "ASSERT(x)ion failed: file %s, line %d.\n", __FILE__, __LINE__); abort();}}
#else
# define ASSERT(x)
#endif


struct link
  {
    struct link *next;
    struct link *prev;
  };

struct head
  {
    long len;
    union
      {
	struct link link;
	char data[sizeof(struct link)];
      } h_u;
  };

struct tail
  {
    long len;
  };
    
#define DATAOFF ((int)  ((struct head *)0)->h_u.data)
#define LINKOFF ((int) &((struct head *)0)->h_u.link)

#define MINFREELEN (sizeof(struct head) + sizeof(struct tail))

#define MINSLOT 4	/* 1<<MINSLOT must be <= MINFREELEN */

#define LOGMAXSIZE 31	/* can manage up to (1<<LOGMAXSIZE) bytes */
			/* must be <= 8*sizeof(long)-1 */

#define SETCHUNK(mem, l) { \
  ((struct head *)(mem))->len = \
  ((struct tail *)((mem)+(l)-sizeof(struct tail)))->len = -1;}

#define SETFREE(mem, l) { \
  ((struct head *)(mem))->len = \
  ((struct tail *)((mem)+(l)-sizeof(struct tail)))->len = (l);}

#define SETALLOC(mem, l) { \
  ((struct head *)(mem))->len = \
  ((struct tail *)((mem)+(l)-sizeof(struct tail)))->len = -(l);}

#define UNLINK(mem) { \
  next = ((struct head *)(mem))->h_u.link.next; \
  prev = ((struct head *)(mem))->h_u.link.prev; \
  if (prev->next = next) \
    next->prev = prev; }

void free(), cfree();
caddr_t malloc(), realloc(), calloc();

static int  malloc_initialized = 0;
static word c_heap[C_HEAP_SIZE];

static struct link slots[LOGMAXSIZE - MINSLOT];

static unsigned char logtab[256] = {
  0,
  0,
  1, 1,
  2, 2, 2, 2,
  3, 3, 3, 3, 3, 3, 3, 3,

  4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
  5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
  5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
  6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
  6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
  6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
  6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
  7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7
};

/* to+const in every expr to make the compiler evaluate it */
#define ADDLOG2(to, val) \
  (val > 65535 ? \
    (val > 16777215 ? to+24+logtab[val>>24] : to+16+logtab[val>>16]) : \
    (val > 255      ? to+ 8+logtab[val>> 8] : to+   logtab[val]))


static void
makefree(mem, len)
caddr_t mem;
long len;
{
  register struct link *link, *link2, *slotp;

#ifdef DEBUG
  printf("Makefree(0x%x, %d)\n", mem, len);
#endif
  ASSERT(len >= MINFREELEN);

  SETFREE(mem, len);
  slotp = ADDLOG2(slots - MINSLOT, len);
  ASSERT(slotp >= slots);

  /* Insert at head of chain */
  link2 = slotp->next;
  slotp->next = link = &((struct head *)mem)->h_u.link;
  link->prev = slotp;
  if (link->next = link2)
    link2->prev = link; 
}


void
initmalloc(mem, l)
caddr_t mem;
int l;
{
  SETCHUNK(mem, l);
  mem += DATAOFF;
  l -= DATAOFF + sizeof(struct tail);
  makefree(mem, l);
}

caddr_t
malloc(len)
int len;
{
  register int num;
  register struct link *slotp, *link, *link2;
  register caddr_t mem;
  register long l;

  if (!malloc_initialized)
    {
      initmalloc(c_heap, C_HEAP_SIZE << LOG_2_BYTES_PER_WORD);
      malloc_initialized++;
    }

  ASSERT(len >= 0);
#ifdef sun	/* SunOS localtime bug (fixed in 4.1.2) */
  len++;
#endif
  len = (len + 3 ) & ~3;	/* multiple of 4 */
  len += DATAOFF + sizeof(struct tail);
  if (len < MINFREELEN)
    len = MINFREELEN;

  /* round up! */
  num = len - 1;
  slotp = ADDLOG2(slots-MINSLOT+1, num);
  ASSERT(slotp >= slots);

  for (; slotp < slots + LOGMAXSIZE - MINSLOT; slotp++)
    if (link = slotp->next)
      break;
  if (link == 0)
    return 0;

  /* remove from chain */
  if (slotp->next = link2 = link->next)
    link2->prev = slotp;

  mem = ((caddr_t)link - LINKOFF);
  l = ((struct head *)mem)->len - len;
  ASSERT(l >= 0);
  if (l >= MINFREELEN)
    {
      SETALLOC(mem, len);
      makefree(mem + len, l);
      return(mem + DATAOFF);
    }
  SETALLOC(mem, l + len);
  return(mem + DATAOFF);
}


void
free(fmem)
caddr_t fmem;
{
  register caddr_t mem, rmem;
  register struct link *prev, *next;
  register long l2;
  register long l;

  ASSERT(fmem);
  mem = fmem - DATAOFF;
  l = -((struct head *)mem)->len;
  ASSERT(l >= MINFREELEN);
  ASSERT(l == -((struct tail *)(mem+l-sizeof(struct tail)))->len);
  /* look left */
  if ((l2 = ((struct tail *)(mem - sizeof(struct tail)))->len) > 0)
    {
      mem -= l2;
      UNLINK(mem)
      l += l2;
    }
  /* look right */
  rmem = mem + l;
  if ((l2 = ((struct head *)rmem)->len) > 0)
    {
      UNLINK(rmem);
      l += l2;
    }
  makefree(mem, l);
}

#if REALLOC
caddr_t
realloc(fmem, len)
caddr_t fmem;
int len;
{
  register long dlen;
  register caddr_t mem, rmem;
  register long olen, llen, rlen;
  register struct link *prev, *next;
  register caddr_t newmem;
  
  ASSERT(fmem);
  len = (len + 3 ) & ~3;	/* Multiple of 4 */
  len += DATAOFF + sizeof(struct tail);
  if (len < MINFREELEN)
    len = MINFREELEN;
  mem = fmem - DATAOFF;
  olen = -((struct head *)mem)->len;
  ASSERT(olen >= MINFREELEN);
  ASSERT(olen == -((struct tail *)(mem+olen-sizeof(struct tail)))->len);
  if ((dlen = olen - len) == 0)
    return fmem;
  rmem = mem + olen;
  if ((rlen = ((struct head *)rmem)->len) > 0)
    {
      dlen += rlen;
      UNLINK(rmem);
    }
  if (dlen >= 0)
    {
#ifdef DEBUG
      printf("Using right side\n");
#endif
      if (dlen < MINFREELEN)
	{
	  SETALLOC(mem, len + dlen);
	  return fmem;
	}
      SETALLOC(mem, len);
      makefree(mem + len, dlen);
      return fmem;
    }
  ASSERT(len > olen);	/* Expanding */
  if ((llen = ((struct tail *)(mem - sizeof(struct tail)))->len) > 0)
    {
      dlen += llen;
      mem -= llen;
      UNLINK(mem);
      if (dlen >= 0)
	{
#ifdef DEBUG
	  printf("Using left side\n");
#endif
	  bcopy(fmem, mem + DATAOFF, olen - (DATAOFF + sizeof(struct tail)));
	  if (dlen < MINFREELEN)
	    {
	      SETALLOC(mem, len + dlen)
	      return(mem + DATAOFF);
	    }
	  SETALLOC(mem, len);
	  makefree(mem + len, dlen);
	  return(mem + DATAOFF);
	}
    }
#ifdef DEBUG
  printf("Using new memory chunk\n");
#endif
  if ((newmem = malloc(len)) == 0)
    {
      if (rlen > 0)
	makefree(rmem, rlen);
      if (llen > 0)
	makefree(mem, llen);
      return 0;
    }
  bcopy(fmem, newmem, olen - (DATAOFF + sizeof(struct tail)));
  makefree(mem, dlen + len);
  return(newmem);
}
#endif

#if CALLOC
caddr_t
calloc(i, j)
int i, j;
{
  register caddr_t mem;

  i *= j;
  if ((mem = malloc(i)) == 0)
    return 0;
  bzero(mem, i);
  return mem;
}

void
cfree(mem)
caddr_t mem;
{
  free(mem);
}
#endif

#ifdef DEBUG
void
showmalloc()
{
  int t,i, fl, size;
  struct link *link;
  caddr_t last, laste;

  printf("========   Statistics   =========\n");
  for(t = 0; t < LOGMAXSIZE - MINSLOT; t++)
    {
      size = 1 << (t + MINSLOT);
      link = slots[t].next;
      for(i = 0; link; i++, link = link->next)
	{
	  ASSERT(((struct head *)((caddr_t)link-LINKOFF))->len > size);
	  fl = ((struct head *)((caddr_t)link-LINKOFF))->len;
	  last = (caddr_t)link - LINKOFF;
          laste = last + fl;
	}
      if (i)
        printf("Slot: 0x%08x - free %2d (last 0x%x: 0x%x - 0x%x)\n", size, i, laste - last, last, laste);
      else
        printf("Slot: 0x%08x - free %2d\n", size, i);
    }
  printf("=================================\n");
  fflush(stdout);
}
#endif
