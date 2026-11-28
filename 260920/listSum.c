#include <stdio.h>

/* ===== Kode dari gambar ===== */
/* Di gambar tertulis "Int" (I besar), tapi C peka huruf besar-kecil,
   jadi di sini ditulis "int" agar bisa dikompilasi. */
int sum_list(int list[], int n)
{
   /* This algorithm returns the summation of elements in the sublist. */

   if (n > 0)
      return (sum_list(list, n - 1) + list[n - 1]);
   else
      return (0);
}
/* ===== Akhir kode dari gambar ===== */

/* TAMBAHAN (tidak ada di gambar): main untuk mencoba fungsi */
int main(void)
{
   int list[] = {2, 4, 6};

   printf("Jumlah 3 elemen: %d\n", sum_list(list, 3)); /* hasil: 12 */
   printf("Jumlah 2 elemen: %d\n", sum_list(list, 2)); /* hasil: 6 */
   return 0;
}