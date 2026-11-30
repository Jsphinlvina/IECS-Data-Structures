#include <stdio.h>
#include <string.h>

int main()
{
   char search[1005];
   char B[1005];
   int n, i, j, k;
   int la, lb;
   int count, max_count;

   scanf("%s", search);
   scanf("%d", &n);

   la = strlen(search);
   max_count = 0;

   for (i = 0; i < n; i++)
   {
      scanf("%s", B);
      lb = strlen(B);
      count = 0;

      for (j = 0; j <= lb - la; j++)
      {
         int match = 1;
         for (k = 0; k < la; k++)
         {
            if (B[j + k] != search[k])
            {
               match = 0;
            }
         }
         if (match == 1)
         {
            count = count + 1;
         }
      }

      if (count > max_count)
      {
         max_count = count;
      }
   }

   printf("%d\n", max_count);

   return 0;
}