/* C version of hanoi benchmark */

#include <stdio.h>

han(n,a,b,c)
{
   int n1;

   if (n<=0) return;
   n1 = n-1;
   han(n1,a,c,b);
   han(n1,c,b,a);
}

main()
{
  han(20,1,2,3);
}
