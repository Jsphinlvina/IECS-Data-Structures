#include <stdio.h>

long long rabbit(int n) {
   long long adult =0;
   long long young = 1;

   for (int gen = 2; gen <= n; gen++){
      long long new_adult = adult + young;
      long long new_young = adult * 2;

      adult = new_adult;
      young = new_young;
   }
   return adult + young;
}

int main(){
   int testCase;
   scanf("%d", &testCase);

   if (testCase < 1 || testCase > 20){
      printf("Error!\n");
      return 0;
   }
   
   printf("%lld\n", rabbit(testCase));
   return 0;
}