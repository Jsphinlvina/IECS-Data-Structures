#include <stdio.h>
#include <string.h>

int failure[11];
int i, j;

/* Fungsi dari soal, tidak diubah */
void fail(char *pat)
{
   int n = strlen(pat);
   failure[0] = -1;
   for (j = 1; j < n; j++)
   {
      i = failure[j - 1];
      while ((pat[j] != pat[i + 1]) && (i >= 0))
         i = failure[i];
      if (pat[j] == pat[i + 1])
         failure[j] = i + 1;
      else
         failure[j] = -1;
   }
}

int main(void)
{
   char pat[] = "abaabababba"; /* pola dari soal quiz */
   int k, n = strlen(pat);

   fail(pat);

   printf("i      :");
   for (k = 0; k < n; k++)
      printf("%3d", k);
   printf("\npat    :");
   for (k = 0; k < n; k++)
      printf("%3c", pat[k]);
   printf("\nfailure:");
   for (k = 0; k < n; k++)
      printf("%3d", failure[k]);
   printf("\n");

   return 0;
}