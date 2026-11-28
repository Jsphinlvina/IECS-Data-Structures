#include <stdio.h>

/* TAMBAHAN (tidak ada di gambar): definisi makro COMPARE */
#define COMPARE(x, y) (((x) < (y)) ? -1 : ((x) == (y)) ? 0 : 1)

/* ===== Kode dari gambar ===== */
int binsearch(int list[], int searchnum, int left, int right)
{
   /* search list[0] <= list[1] <= . . . <= list[n-1] for
   searchnum. Return its position if found. Otherwise
   return -1 */
   int middle;
   if (left <= right)
   {
      middle = (left + right) / 2;
      switch (COMPARE(list[middle], searchnum))
      {
      case -1:
         return binsearch(list, searchnum, middle + 1, right);
      case 0:
         return middle;
      case 1:
         return binsearch(list, searchnum, left, middle - 1);
      }
   }
   return -1;
}
/* ===== Akhir kode dari gambar ===== */

/* TAMBAHAN (tidak ada di gambar): main untuk mencoba fungsi */
int main(void)
{
   int list[] = {1, 3, 5, 7, 9, 11, 13};
   int n = 7;

   printf("Cari 7 : %d\n", binsearch(list, 7, 0, n - 1)); /* hasil: 5 */
   printf("Cari 4  : %d\n", binsearch(list, 4, 0, n - 1));  /* hasil: -1 */
   return 0;
}