#include <stdio.h>
#include <string.h>

void negabinary(int n, char *result){
   if (n == 0){
      strcpy(result, "0");
      return;
   }

   char number[64];
   int index = 63;
   number[index] = '\0';

   // Rumus negabiner
   // (-2)^0 + (-2)^1 + (-2)^2 + ... + (-2)^n
   
   while (n != 0){
      int sisa = n % -2; // -1 atau 0
      n /= -2;

      // Jika sisa negatif, maka perlu dibuat jadi 1
      if (sisa < 0){
         sisa += 2; 
         n += 1;
      }
      index--;
      // number[index] = (sisa == 0) ? '0' : '1';
      if (sisa == 0){
         number[index] = '0';
      } else {
         number[index] = '1';
      }

      strcpy(result, &number[index]);
   }

}

int main(){
   int testCase;
   scanf("%d", &testCase);   
   
   // Untuk menyimpan angka-angka yang akan dikonversi ke negabiner
   int angka[1000];
   for (int i = 0; i < testCase; i++){
      scanf("%d", &angka[i]);
   }
   
   // Untuk memproses angka-angka yang telah dimasukkan ke dalam array angka
   for (int j = 0; j < testCase; j++){
      char result[64];
      negabinary(angka[j], result);
      printf("Case #%d: %s\n", j + 1, result);
   }
}

