#include <stdio.h>

int main(void) {
   long long n, m, p;

   while (scanf("%lld %lld", &n, &m) == 2) {
      if (n == 0 && m == 0) break;     // berhenti kalau ketemu 0 0

      scanf("%lld", &p);

      // Hitung J(n): nomor (0-based) yang selamat, hitungan mulai dari 0
      long long res = 0;               // J(1) = 0
      for (long long i = 2; i <= n; i++) {
         res = (res + m) % i;         // J(i) = (J(i-1) + m) mod i
      }

      // Geser sesuai p, lalu ubah ke nomor 1-based
      printf("%lld\n", (res + p - 1) % n + 1);
   }

   return 0;
}