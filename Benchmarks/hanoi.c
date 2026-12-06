/* C version of hanoi benchmark (Appendix F, modernised: prototypes, int main).
 *
 * The original han() had no observable effect, so an optimising compiler may
 * delete the whole recursion. Each call now counts itself in a volatile
 * variable, which forces the 2^21 - 1 calls to happen (one store per call).
 * Like the Prolog version, it prints nothing. */

#include <stdio.h>

static volatile unsigned long calls;

static void han(int n, int a, int b, int c)
{
  int n1;

  calls++;
  if (n <= 0) return;
  n1 = n - 1;
  han(n1, a, c, b);
  han(n1, c, b, a);
}

int main(void)
{
  han(20, 1, 2, 3);
  return calls == (1UL << 21) - 1 ? 0 : 1;
}
