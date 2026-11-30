#include <stdio.h>
#include <stdlib.h>

#define max_row 40
#define max_col 20
#define min_row 2
#define min_col 2
#define max_iter_count 50000

/*
功能：
執行完整的隨機漫步（random walk）。蟲子從指定起點出發，
每次隨機選擇八個方向之一移動；若超出地圖邊界，則重新選擇方向。
函式會持續移動，直到所有格子皆至少被走訪一次，或迭代次數達到
max_iter_count 為止。

輸入：
m、n       - 地圖的列數與欄數。
ibug、jbug - 蟲子的起始座標。
seed       - 亂數種子，用於初始化亂數序列。
map        - max_row × max_col 的二維陣列；呼叫前使用的 m × n 區域
            必須先初始化為 0。

輸出：
回傳更新後的 map 二維陣列指標。
map[i][j] 的值代表蟲子走訪座標 (i, j) 的次數。
*/
int (*move(int m, int n, int ibug, int jbug, unsigned int seed,
         int map[max_row][max_col])) [max_col]
{
   // todo: implement in here
   int imove[8] = { -1, -1, -1, 0, 0, 1, 1, 1 };
   int jmove[8] = { -1, 0, 1, -1, 1, -1, 0, 1 };

   srand(seed);
   map[ibug][jbug] = 1;

   int visited = 1;
   int iter = 0;

   while (visited < m * n && iter < max_iter_count){
      int arah = rand() % 8;
      int newrow = ibug + imove[arah];
      int newcol = jbug + jmove[arah];

      if (newrow < 0 || newrow >= m || newcol < 0 || newcol >= n) {
         continue; 
      }

      ibug = newrow;
      jbug = newcol;

      if (map[ibug][jbug] == 0) {
         visited++;
      }

      map[ibug][jbug]++;
      iter++;
   }

   return map;

}

/*
   功能：
   計算 m × n 範圍內所有 map 元素的總和。

   輸入：
   m、n - 地圖的列數與欄數。
   map  - 記錄每個格子走訪次數的二維陣列。

   輸出：
   回傳所有走訪次數的總和。
*/
int countTotalMoves(int m, int n, const int map[max_row][max_col])
{
   // todo: implement in here
   int total = 0;
   for (int i = 0; i < m; i++){
      for (int j = 0; j < n; j++){
         total += map[i][j];
      }
   }
   return total;
}

// argc = argument count
// argv = array dari string

int main(int argc, char **argv)
{
   int i, j;
   int m, n;
   int ibug, jbug;
   unsigned int seed;
   int totalMoves;
   int map[max_row][max_col];
   int (*resultMap)[max_col];

   if (scanf("%d %d %d %d %u", &m, &n, &ibug, &jbug, &seed) != 5)
      return 0;

   // starting check and  initialize
   // todo: implement in here
   if (m < min_row || m > max_row || n < min_row || n > max_col){
      printf("Error: invalid map size!\n");
      return 0;
   }

   if (ibug < 0 || ibug >= m || jbug < 0 || jbug >= n){
      printf("Error invalid bug position!\n");
   }

   for (i=0; i < m; i++){
      for (j =0; j < n; j++)
         map[i][j] = 0;
   }

   resultMap = move(m, n, ibug, jbug, seed, map);
   totalMoves = countTotalMoves(m, n, resultMap);

   printf("Total number of legal moves: %d\n", totalMoves);

   // output map matrix
   // todo: implement in here
   for (i = 0; i < m; i++){
      for (j = 0; j < n; j++){
         printf("%5d", resultMap[i][j]);
      }
      printf("\n");
   }

   return 0;
}