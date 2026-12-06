/* C version of tak benchmark (Appendix F, modernised: prototypes, int main). */

#include <stdio.h>

static int tak(int x, int y, int z)
{
  int a1, a2, a3;
  if (x <= y) return z;
  a1 = tak(x - 1, y, z);
  a2 = tak(y - 1, z, x);
  a3 = tak(z - 1, x, y);
  return tak(a1, a2, a3);
}

int main(void)
{
  printf("%d\n", tak(24, 16, 8));
  return 0;
}
