#include <stdio.h>

#define MAX_STACK_SIZE 100

typedef struct
{
   int key;
} element;

element stack[MAX_STACK_SIZE];

int top = -1;

bool IsEmpty(int top)
{
   // TRUE FALSE
   return top < 0;
}

bool IsFull(int top)
{
   // TRUE FALSE
   return top >= MAX_STACK_SIZE - 1;
}

void stack_full(void)
{
   printf("Stack penuh, item tidak ditambahkan\n");
}

element stack_empty(void)
{
   element error;
   error.key = -1;
   printf("Stack kosong, tidak ada yang dihapus\n");
   return error;
}

void add(int *top, element item)
{
   // if (IsFull(top)){
   //    stack_full();
   //    return;
   // }
   
   if (*top >= MAX_STACK_SIZE - 1)
   {
      stack_full();
      return;
   }

   stack[++*top] = item;
}

element delete(int *top)
{
   if (*top == -1)
      return stack_empty();

   return stack[(*top)--];
}

int main(void)
{
   element e;
   int i;

   printf("Tambah 10, 20, 30\n");

   e.key = 10;
   add(&top, e);
   e.key = 20;
   add(&top, e);
   e.key = 30;
   add(&top, e);

   // top = 2, key di puncak, 30
   printf("top = %d, key di puncak = %d\n", top, stack[top].key);

   printf("\nHapus dua kali\n");

   e = delete(&top);
   // Keluar: 15
   printf("keluar: %d\n", e.key);
   e = delete(&top);
   // Keluar: 20
   printf("keluar: %d\n", e.key);
   printf("top = %d, key di puncak = %d\n", top, stack[top].key);

   printf("\nHapus sampai habis, lalu sekali lagi\n");

   e = delete(&top);
   printf("keluar: %d\n", e.key);

   printf("IsEmpty = %d\n", IsEmpty(top));

   e = delete(&top);
   printf("hasil delete pada stack kosong: key = %d\n", e.key);

   printf("\nIsi stack sampai penuh (100 item), lalu tambah satu lagi\n");

   for (i = 1; i <= MAX_STACK_SIZE; i++)
   {
      e.key = i;
      add(&top, e);
   }

   printf("IsFull = %d, top = %d\n", IsFull(top), top);

   e.key = 999;
   add(&top, e);

   return 0;
}
