#include <stdio.h>

int factorial(int n)
{
   if (n == 0)
   {
      return 1;
   }
   else
   {
      return n * factorial(n - 1);
   }
}

// arr[12,5,8]


int main()
{
   int T;
   // Ditanya testcase
   scanf("%d", &T);

   int n[10];

   for (int i = 0; i < T; i++)
   {
      // Mau angka berapa saja
      scanf("%d", &n[i]);
   }
   for (int i = 0; i < T; i++)
   {
      // Setiap angka dimasukkan ke dalam fungsinya
      printf("%d\n", factorial(n[i]));
   }
}