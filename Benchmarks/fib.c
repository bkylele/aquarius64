/* C version of fib benchmark (Appendix F, modernised: prototypes, int main). */

#include <stdio.h>

static int fib(int x)
{
  if (x <= 1) return 1;
  return fib(x - 1) + fib(x - 2);
}

int main(void)
{
  printf("%d\n", fib(30));
  return 0;
}
