/* C version of quicksort benchmark (Appendix F, modernised: prototypes,
 * int main).
 *
 * Changes from the original besides syntax:
 * - The function is renamed from qsort, which clashes with the C library.
 * - The partition scan `do i++; while (list[i] < v)` relies on a sentinel
 *   after the last element; the original read past the end of the array
 *   (undefined behaviour). list[N] now holds INT_MAX as that sentinel.
 * - The result is printed in the same format as the Prolog version. */

#include <limits.h>
#include <stdio.h>

#define N 50

static const int ilist[N] = {27,74,17,33,94,18,46,83,65, 2,
                             32,53,28,85,99,47,28,82, 6,11,
                             55,29,39,81,90,37,10, 0,66,51,
                              7,21,85,27,31,63,75, 4,95,99,
                             11,28,61,74,18,92,40,53,59, 8};

static int list[N + 1] = {[N] = INT_MAX};

static void quicksort(int l, int r)
{
   int v, t = 0, i, j;

   if (l < r) {
        v = list[l]; i = l; j = r + 1;
        do {
            do i++; while (list[i] < v);
            do j--; while (list[j] > v);
            t = list[j]; list[j] = list[i]; list[i] = t;
        } while (j > i);
        list[i] = list[j]; list[j] = list[l]; list[l] = t;
        quicksort(l, j - 1);
        quicksort(j + 1, r);
   }
}

int main(void)
{
   int i, j;

   for (j = 0; j < 10000; j++) {
       for (i = 0; i < N; i++) list[i] = ilist[i];
       quicksort(0, N - 1);
   }
   printf("[");
   for (i = 0; i < N; i++) printf(i ? ",%d" : "%d", list[i]);
   printf("]\n");
   return 0;
}
