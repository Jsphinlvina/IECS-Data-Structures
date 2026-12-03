#include <stdio.h>
int main(void) {
    int a = 4, b = 2, c = 2, d = 3, e = 3;
    printf("a/b - c+d*e - a*c      = %d\n", a/b - c+d*e - a*c);
    printf("a/(b-c+d)*(e-a)*c      = %d\n", a/(b-c+d)*(e-a)*c);
    printf("(double)a/(b-c+d)*(e-a)*c = %.4f\n", (double)a/(b-c+d)*(e-a)*c);
    printf("2 + 3 * 4 %% 5          = %d\n", 2 + 3 * 4 % 5);
    printf("10 - 4 - 3             = %d\n", 10 - 4 - 3);
    printf("100 / 10 / 5           = %d\n", 100 / 10 / 5);
    printf("-2 * 3 + 4             = %d\n", -2 * 3 + 4);
    printf("1 + 2 << 3             = %d\n", 1 + 2 << 3);
    printf("5 > 3 == 1             = %d\n", 5 > 3 == 1);
    printf("1 || 0 && 0            = %d\n", 1 || 0 && 0);
    int x, y, z; x = y = z = 7; printf("x = y = z = 7 -> %d %d %d\n", x, y, z);
    int i = 5; int j = i++ + 2; printf("i=5; j = i++ + 2 -> i=%d j=%d\n", i, j);
    int front = 0, rear = 4, MAX = 5;
    printf("((rear+1==front) || ((rear==MAX-1) && !front)) = %d\n", ((rear+1==front) || ((rear==MAX-1) && !front)));
    printf("8 %% 3 * 2 + 1          = %d\n", 8 % 3 * 2 + 1);
    printf("7 / 2 * 2.0            = %.1f\n", 7 / 2 * 2.0);
    return 0;
}
