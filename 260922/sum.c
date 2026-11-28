#include <stdio.h>

int sum(int n)
{
   if (n <= 0)
   {
      return 0;
   }
   else
   {
      return n + sum(n - 1);
   }
}

int main()
{
   int t;
   scanf("%d", &t);

   int n[100];

   for (int i = 0; i < t; i++)
   {
      scanf("%d", &n[i]);
   }
   for (int i = 0; i < t; i++)
   {
      printf("%d\n", sum(n[i]));
   }
}