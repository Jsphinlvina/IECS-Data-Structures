#include <stdio.h>
#include <string.h>

void negabinary(int n, char *result) {
   if (n == 0) {
      strcpy(result, "0");
      return;
   }

   char number[64];
   int index = 63;
   number[index] = '\0';

   while (n != 0){
      int remainder = n % -2;
      n /= -2;

      // Jika yang  tersisah negatif, maka perlu dibuat jadi 1
      if (remainder < 0) {
         // agar menjadi 1, karena binner hanya bisa 0 atau 1
         remainder += 2;
         // n ditambah 1 agar nilai n tetap sesuai (tidak berubah karena reminder ditambah 2)
         n += 1;
      }
      index--;
      number[index] = (remainder == 0) ? '0' : '1';
   }
   strcpy(result, &number[index]);
}

int main(){
   int testCase;
   scanf("%d", &testCase);

   int angka[1000];
   for (int i = 0; i < testCase; i++){
      scanf("%d", &angka[i]);
   }

   for (int j = 0; j < testCase; j++){
      char result[64];
      negabinary(angka[j], result);
      printf("Case #%d: %s\n", j + 1, result);
   }

   return 0;
}