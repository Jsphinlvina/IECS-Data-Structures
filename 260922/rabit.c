#include <stdio.h>

typedef struct
{
   long long adult;
   long long young;
} Rabbit;

Rabbit rabbit(int gen)
{
   if (gen <= 1)
   {
      Rabbit base = {0, 1};
      return base;
   }

   Rabbit prev = rabbit(gen - 1);

   Rabbit curr;
   curr.adult = prev.adult + prev.young;
   curr.young = prev.adult * 2;

   return curr;
}

int main()
{
   int testCase;
   scanf("%d", &testCase);

   if (testCase < 1 || testCase > 20)
   {
      printf("Error!\n");
      return 0;
   }

   Rabbit result = rabbit(testCase);
   printf("%lld\n", result.adult + result.young);
   return 0;
}