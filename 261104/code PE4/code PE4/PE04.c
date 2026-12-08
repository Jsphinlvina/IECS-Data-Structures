#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODE 50

typedef struct BTNode
{
   char info;
   struct BTNode *right;
   struct BTNode *left;
} BTNode;

typedef struct BinaryTree
{
   BTNode *root;
} BinaryTree;

static char pre[MAX_NODE + 2];
static char in[MAX_NODE + 2];

// Untuk mencari posisi akar dalam inorder dari preorder
static int findInorder(char ch, int in_left, int in_right)
{
   int i;
   for (i = in_left; i <= in_right; i++)
   {
      if (in[i] == ch)
         return i;
   }
   return -1;
}

// Untuk mengembalikan memori semua node pohon ke sistem setelah pohonnya tidak dibutuhkan lagi.
// Alasan fungsi ini dibuat karena node dibuat dengan malloc, jadi dibebaskan dengan free supaya tidak ada memory leak.
static void freeTree(BTNode *cur)
{
   if (cur)
   {
      freeTree(cur->left);
      freeTree(cur->right);
      free(cur);
   }
}

static BTNode *buildTree(int in_left, int in_right, int *pre_idx, int *valid)
{
   BTNode *node;
   int pos;

   // Kalau batas kiri lebih besar dari batas kanan, berarti pohon tersebut tidak ada anak
   // Untuk menghentikan rekursi, kita juga harus memeriksa apakah valid masih 1, karena kalau valid sudah 0, maka kita tidak perlu melanjutkan membangun pohon lagi.
   if (in_left > in_right || !*valid)
      return NULL;

   // cari akar di inOrder
   pos = findInorder(pre[*pre_idx], in_left, in_right);
   // kalau hasil -1 berarti preorder dan inorder tidak valid, misal preorder ada karakter yang tidak ada di inorder
   if (pos == -1)
   {
      *valid = 0;
      return NULL;
   }

   // Meminta memori satu node
   node = malloc(sizeof(*node));
   // Kalau memory tidak cukup, maka node akan NULL, dan kita set valid = 0 supaya program tahu kalau ada error
   if (!node)
   {
      *valid = 0;
      return NULL;
   }

   node->info = pre[*pre_idx];
   node->left = NULL;
   node->right = NULL;
   (*pre_idx)++;

   // Membangun anak kiri dan kanan secara rekursif
   // Dimulai kiri dulu karena PreOrder adalah Root-Left-Right, jadi kalau kita membangun pohon dari preorder, kita harus membangun anak kiri dulu baru anak kanan.
   node->left = buildTree(in_left, pos - 1, pre_idx, valid);
   node->right = buildTree(pos + 1, in_right, pre_idx, valid);

   // Kalau valid sudah 0, berarti ada error, maka kita harus membebaskan memori node yang sudah dibuat supaya tidak ada memory leak.
   if (!*valid)
   {
      freeTree(node);
      return NULL;
   }
   return node;
}

static void printPostorder(FILE *fout, const BTNode *cur)
{
   if (cur)
   {
      printPostorder(fout, cur->left);
      printPostorder(fout, cur->right);
      fputc(cur->info, fout);
   }
}

static int validTraversals(int n)
{
   int i, j;

   if ((int)strlen(pre) != n || (int)strlen(in) != n)
      return 0;

   for (i = 0; i < n; i++)
   {
      for (j = i + 1; j < n; j++)
      {
         if (pre[i] == pre[j] || in[i] == in[j])
            return 0;
      }

      for (j = 0; j < n; j++)
      {
         if (pre[i] == in[j])
            break;
      }
      if (j == n)
         return 0;
   }
   return 1;
}

int main(void)
{
   FILE *fin, *fout;
   int n, pre_idx = 0, valid = 1;
   BinaryTree tree;

   tree.root = NULL;
   fin = fopen("input.txt", "r");
   if (!fin)
   {
      perror("Gagal membuka input.txt");
      return EXIT_FAILURE;
   }

   if (fscanf(fin, "%d", &n) != 1 ||
      n < 1 || n > MAX_NODE ||
      fscanf(fin, "%51s %51s", pre, in) != 2)
   {
      // fprint digunakan untuk menulis ke tujuan yang dipilih, dalam hal ini stderr (layar terminal untuk error). Ini digunakan untuk menampilkan pesan error ke pengguna.
      fprintf(stderr, "Format input.txt tidak valid.\n");
      fclose(fin);
      // program akan langsung berhenti jika error, jadi kita return EXIT_FAILURE untuk menandakan bahwa program gagal dijalankan.
      return EXIT_FAILURE;
   }
   fclose(fin);

   if (!validTraversals(n))
   {
      fprintf(stderr, "Traversal preorder/inorder tidak valid.\n");
      return EXIT_FAILURE;
   }

   tree.root = buildTree(0, n - 1, &pre_idx, &valid);
   if (!valid || pre_idx != n)
   {
      fprintf(stderr, "Traversal preorder/inorder tidak dapat membentuk pohon.\n");
      freeTree(tree.root);
      return EXIT_FAILURE;
   }

   fout = fopen("output.txt", "w");
   if (!fout)
   {
      perror("Gagal membuka output.txt");
      freeTree(tree.root);
      return EXIT_FAILURE;
   }

   printPostorder(fout, tree.root);
   if (fclose(fout) != 0)
   {
      perror("Gagal menulis output.txt");
      freeTree(tree.root);
      return EXIT_FAILURE;
   }

   freeTree(tree.root);
   return EXIT_SUCCESS;
}
