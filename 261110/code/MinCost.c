#include <stdio.h>
#include <stdlib.h>

typedef struct MinHeap
{
   long long *data;
   int size;
} MinHeap;

MinHeap *createHeap(int capacity)
{
   MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
   heap->data = (long long *)malloc(sizeof(long long) * capacity);
   heap->size = 0;
   return heap;
}

void freeHeap(MinHeap *heap)
{
   free(heap->data);
   free(heap);
}

void swapValue(long long *a, long long *b)
{
   long long temp = *a;
   *a = *b;
   *b = temp;
}

void pushHeap(MinHeap *heap, long long value)
{
   int child = heap->size;
   int parent;

   heap->data[child] = value;
   heap->size++;
   while (child > 0)
   {
      parent = (child - 1) / 2;
      if (heap->data[parent] <= heap->data[child])
         break;
      swapValue(&heap->data[parent], &heap->data[child]);
      child = parent;
   }
}

long long popHeap(MinHeap *heap)
{
   long long top = heap->data[0];
   int parent = 0;
   int child;

   heap->size--;
   heap->data[0] = heap->data[heap->size];
   while (2 * parent + 1 < heap->size)
   {
      child = 2 * parent + 1;
      if (child + 1 < heap->size && heap->data[child + 1] < heap->data[child])
         child++;
      if (heap->data[parent] <= heap->data[child])
         break;
      swapValue(&heap->data[parent], &heap->data[child]);
      parent = child;
   }
   return top;
}

int main()
{
   FILE *fin = fopen("input.txt", "r");
   FILE *fout = fopen("output.txt", "w");
   MinHeap *heap;
   int n;
   int i;
   long long value;
   long long first;
   long long second;
   long long sum;
   long long total;

   while (fscanf(fin, "%d", &n) == 1)
   {
      heap = createHeap(n);
      for (i = 0; i < n; i++)
      {
         fscanf(fin, "%lld", &value);
         pushHeap(heap, value);
      }

      total = 0;
      while (heap->size > 1)
      {
         first = popHeap(heap);
         second = popHeap(heap);
         sum = first + second;
         total += sum;
         pushHeap(heap, sum);
      }

      fprintf(fout, "%lld\n", total);
      freeHeap(heap);
   }

   fclose(fin);
   fclose(fout);
   return 0;
}