#include <stdio.h>

int fibonacci(int n)
{
   if (n == 0)
   {
      return 0;
   }
   if (n == 1)
   {
      return 1;
   }
   else
   {
      return fibonacci(n - 1) + fibonacci(n - 2);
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
      printf("%d\n", fibonacci(n[i]));
   }
}