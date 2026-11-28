#include <stdio.h>
#include <string.h>

int rabbitCount(int gen)
{
   if (gen == 0)
   {
      return 1; // 第 1 代，只有 1 隻
   }
   if (gen == 1)
   {
      return 1; // 第 2 代，仍只有 1 隻
   }

   return rabbitCount(gen - 1)        // 上一代留下的兔子
          + rabbitCount(gen - 2) * 2; // 兩代前兔子生的 2 隻
}

int main()
{
   char x[30];

   while (scanf("%s", x))
   { // 持續讀取輸入
      if (x[0] == '#')
         break; // # 結束程式

      int num = 0; // 儲存轉換後的整數
      for (int i = 0; i < strlen(x); i++)
      {
         num = num * 10 + (x[i] - '0'); // 字串轉整數
      }

      if (num > 20 || num < 1)
      {                      // 檢查輸入範圍
         printf("Error!\n"); // 輸出錯誤訊息
         continue;           // 讀下一筆
      }

      printf("%d\n", rabbitCount(num - 1)); // 輸出第 num 代答案
   }

   return 0;
}