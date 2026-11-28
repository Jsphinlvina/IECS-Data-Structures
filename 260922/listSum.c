#include <stdio.h>

int listsum(int arr[], int n) // 4
{
   if (n == 0)
   {
      return 0;
   } else {
      return arr[n-1] + listsum(arr, n-1);
            // arr[4] + listsum(arr, 4)  => arr[3] + listsum(arr,3)  => arr[2] + listsum(arr,2) 
               // 1   +                        9                       +  2 
   }
}

// arr[3 7 2 9 1]
// arr[10 -5 3 -2]
// arr[100]

int main()
{
   int t;
   int n[100]; 
   int arr[100][100];
   scanf("%d", &t);
   
   // Prose input
   for (int i = 0; i < t; i++)
   {
      scanf("%d", &n[i]);
      
      // proses input array
      for (int j = 0; j < n[i]; j++)
      {
         scanf("%d", &arr[i][j]); 
         // arr[[3 7 2 9 1],[10 -5 3 -2],[100]]
      }
   }
   
   // proses penjumlahan listnya
   for (int k = 0; k < t; k++){
      // akses satu satu array[i] + berapa panjangnya
      printf("%d \n", listsum(arr[k], n[k]));
   }

}