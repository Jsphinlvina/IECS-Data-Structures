#include <stdio.h>
#include <stdlib.h>

/* single linked list: setiap node hanya tahu node sesudahnya (next) */
typedef struct Node
{
   int data;
   struct Node *next;
} Node;

/* satu-satunya pegangan list; lastNode tidak disimpan lagi */
Node *firstNode = NULL;

void insertFront(int x)
{
   Node *newNode = (Node *)malloc(sizeof(Node));
   newNode->data = x;
   newNode->next = firstNode;
   firstNode = newNode;
}

void insertBack(int x)
{
   Node *newNode = (Node *)malloc(sizeof(Node));
   newNode->data = x;
   newNode->next = NULL;

   /* list kosong: node baru menjadi node pertama */
   if (firstNode == NULL)
   {
      firstNode = newNode;
      return;
   }

   /* cari node terakhir dari depan; lastNode hanya ada di dalam for ini */
   for (Node *lastNode = firstNode; lastNode != NULL; lastNode = lastNode->next)
   {
      if (lastNode->next == NULL)
      {
         lastNode->next = newNode;
         break;
      }
   }
}

void removeFrontAndBack()
{
   if (firstNode == NULL)
      return;

   /* hapus node pertama */
   Node *oldFirst = firstNode;
   firstNode = oldFirst->next;
   firstNode = firstNode->next->next;
   free(oldFirst);

   /* sisa list kosong: tadi hanya ada satu node */
   if (firstNode == NULL)
      return;

   /* sisa tepat satu node: node itu juga node terakhir, hapus */
   if (firstNode->next == NULL)
   {
      free(firstNode);
      firstNode = NULL;
      return;
   }

   /* sisa dua node atau lebih: cari node terakhir dan node sebelumnya */
   Node *beforeLast = NULL;
   Node *lastNode = firstNode;
   do
   {
      beforeLast = lastNode;
      lastNode = lastNode->next;
   } while (lastNode->next != NULL);

   /* hapus node terakhir */
   beforeLast->next = NULL;
   free(lastNode);
}

/* cetak dari belakang ke depan: pergi ke ujung dulu, cetak saat kembali */
void printBackward(Node *node, FILE *fout)
{
   if (node == NULL)
      return;
   printBackward(node->next, fout);
   fprintf(fout, "%d->", node->data);
}

int main()
{
   FILE *fin = fopen("input.txt", "r");
   FILE *fout = fopen("output.txt", "w");

   char cmd[5];
   int num;

   while (fscanf(fin, "%s", cmd) != EOF)
   {
      if (cmd[0] == 'B')
      {
         fscanf(fin, "%d", &num);
         insertFront(num);
      }
      else if (cmd[0] == 'E')
      {
         fscanf(fin, "%d", &num);
         insertBack(num);
      }
      else if (cmd[0] == 'R')
      {
         removeFrontAndBack();
      }
   }

   Node *cur = firstNode;
   while (cur != NULL)
   {
      fprintf(fout, "%d->", cur->data);
      cur = cur->next;
   }
   fprintf(fout, "NULL\n");

   printBackward(firstNode, fout);
   fprintf(fout, "NULL\n");

   fclose(fin);
   fclose(fout);

   return 0;
}