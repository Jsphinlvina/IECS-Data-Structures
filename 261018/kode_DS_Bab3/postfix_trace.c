#include <stdio.h>
#include <string.h>

#define MAX_STACK_SIZE 100
int stack[MAX_STACK_SIZE];
int top = -1;                          /* -1 berarti stack kosong */

void add(int item) { stack[++top] = item; }
int delete(void) { return stack[top--]; }

void show(void) {                      /* cetak isi stack, dasar ke puncak */
    printf("[");
    for (int k = 0; k <= top; k++) printf(k ? " %d" : "%d", stack[k]);
    printf("]\n");
}

int main(int argc, char **argv) {
    const char *expr = argc > 1 ? argv[1] : "123*+43-*";
    printf("Ekspresi: %s\n", expr);
    for (int i = 0; expr[i] != '\0'; i++) {
        char sym = expr[i];
        if (sym >= '0' && sym <= '9') {      /* operand: push */
            add(sym - '0');
            printf("%2d. %c  %-12s", i + 1, sym, "push");
        } else {                             /* operator: pop dua kali */
            int op2 = delete();              /* yang keluar pertama = kanan */
            int op1 = delete();
            int r = 0;
            switch (sym) {
                case '+': r = op1 + op2; break;
                case '-': r = op1 - op2; break;
                case '*': r = op1 * op2; break;
                case '/': r = op1 / op2; break;
                case '%': r = op1 % op2; break;
            }
            add(r);                          /* hasil masuk lagi */
            printf("%2d. %c  %d %c %d = %-4d", i + 1, sym, op1, sym, op2, r);
        }
        show();
    }
    printf("Hasil = %d\n", delete());
    return 0;
}
