#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK_SIZE 5      /* di slide: 100 */

typedef struct {
    int key;
    /* other fields */
} element;

element stack[MAX_STACK_SIZE];
int top = -1;                 /* -1 artinya stack kosong */

void stack_full(void) {
    printf("  [stack penuh, item tidak ditambahkan]\n");
}

element stack_empty(void) {
    element err = { -1 };     /* "error key" */
    printf("  [stack kosong, tidak ada yang dihapus]\n");
    return err;
}

void add(int *top, element item) {
    /* add an item to the global stack */
    if (*top >= MAX_STACK_SIZE - 1) {
        stack_full();
        return;
    }
    stack[++*top] = item;
}

element delete(int *top) {
    /* return the top element from the stack */
    if (*top == -1)
        return stack_empty();
    return stack[(*top)--];
}

void show(void) {
    printf("  isi stack (bawah -> atas): ");
    for (int i = 0; i <= top; i++) printf("%c ", stack[i].key);
    printf("  | top = %d\n", top);
}

int main(void) {
    element e;
    printf("Menambah A, B, C, D, E:\n");
    for (char c = 'A'; c <= 'E'; c++) {
        e.key = c;
        add(&top, e);
        printf("add(%c)", c); show();
    }
    printf("Menambah F ke stack yang sudah penuh:\n");
    e.key = 'F';
    add(&top, e);
    printf("Menghapus tiga kali:\n");
    for (int i = 0; i < 3; i++) {
        e = delete(&top);
        printf("delete -> %c", e.key); show();
    }
    printf("Menghapus sampai habis, lalu sekali lagi:\n");
    while (top != -1) {
        e = delete(&top);
        printf("delete -> %c", e.key); show();
    }
    e = delete(&top);
    printf("hasil delete pada stack kosong: key = %d\n", e.key);
    return 0;
}
