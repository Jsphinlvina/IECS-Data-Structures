#include <stdio.h>
#include <stdlib.h>

#define MAX_STACK_SIZE 100
#define TRUE 1
#define FALSE 0

#ifdef SMALL
#define ROWS 6
#define COLS 6
#define EXIT_ROW 4
#define EXIT_COL 4
int maze[ROWS][COLS] = {
    {1,1,1,1,1,1},
    {1,0,1,0,0,1},
    {1,1,0,1,1,1},
    {1,1,0,0,0,1},
    {1,0,1,0,0,1},
    {1,1,1,1,1,1}
};
#else
#define ROWS 13
#define COLS 17
#define EXIT_ROW 11
#define EXIT_COL 15
int maze[ROWS][COLS] = {
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
    {1,0,1,0,0,0,1,1,0,0,0,1,1,1,1,1,1},
    {1,1,0,0,0,1,1,0,1,1,1,0,0,1,1,1,1},
    {1,0,1,1,0,0,0,0,1,1,1,1,0,0,1,1,1},
    {1,1,1,0,1,1,1,1,0,1,1,0,1,1,0,0,1},
    {1,1,1,0,1,0,0,1,0,1,1,1,1,1,1,1,1},
    {1,0,0,1,1,0,1,1,1,0,1,0,0,1,0,1,1},
    {1,0,1,1,1,1,0,0,1,1,1,1,1,1,1,1,1},
    {1,0,0,1,1,0,1,1,0,1,1,1,1,1,0,1,1},
    {1,1,1,0,0,0,1,1,0,1,1,0,0,0,0,0,1},
    {1,0,0,1,1,1,1,1,0,0,0,1,1,1,1,0,1},
    {1,0,1,0,0,1,1,1,1,1,0,1,1,1,1,0,1},
    {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};
#endif
int mark[ROWS][COLS];

typedef struct {
    short int vert;
    short int horiz;
} offsets;

/*            N      NE     E      SE     S      SW     W      NW   */
offsets move[8] = { {-1,0}, {-1,1}, {0,1}, {1,1}, {1,0}, {1,-1}, {0,-1}, {-1,-1} };
const char *dirname[8] = { "N", "NE", "E", "SE", "S", "SW", "W", "NW" };

typedef struct {
    short int row;
    short int col;
    short int dir;
} element;

element stack[MAX_STACK_SIZE];
int top;
int trace = 0;
int steps = 0;       /* jumlah langkah maju */
int maxtop = 0;      /* kedalaman stack terbesar */

void stack_full(void) { printf("stack penuh\n"); exit(1); }
element stack_empty(void) { element e = { -1, -1, -1 }; return e; }

void add(int *top, element item) {
    if (*top >= MAX_STACK_SIZE - 1) { stack_full(); return; }
    stack[++*top] = item;
}

element delete(int *top) {
    if (*top == -1) return stack_empty();
    return stack[(*top)--];
}

/* ---- alat bantu untuk mencetak jejak (tidak ikut dalam algoritma) ---- */
void tr_stack(void) {
    printf("      stack:");
    for (int i = 0; i <= top; i++)
        printf(" (%d,%d,%d)", stack[i].row, stack[i].col, stack[i].dir);
    printf("\n");
}
void tr_pop(int r, int c, int d) {
    printf("POP  (%d,%d), lanjut dari arah %d (%s)\n", r, c, d, d < 8 ? dirname[d] : "-");
}
void tr_push(int dused, int nr, int nc, int r, int c, int dsaved) {
    printf("  arah %s -> (%d,%d) kosong & belum dikunjungi: PUSH (%d,%d,%d), pindah\n",
           dirname[dused], nr, nc, r, c, dsaved);
    tr_stack();
}
void tr_skip(int d, int nr, int nc) {
    printf("  arah %s -> (%d,%d) %s\n", dirname[d], nr, nc,
           maze[nr][nc] ? "tembok" : "sudah pernah dikunjungi");
}
void tr_exit(int d, int nr, int nc) {
    printf("  arah %s -> (%d,%d) adalah PINTU KELUAR: found = TRUE\n", dirname[d], nr, nc);
}
void note_push(void) { steps++; if (top > maxtop) maxtop = top; }
/* --------------------------------------------------------------------- */

void path(void) {
    /* output a path through the maze if such a path exists */
    int i, row, col, next_row, next_col, dir, found = FALSE;
    element position;
    mark[1][1] = 1; top = 0;
    stack[0].row = 1; stack[0].col = 1; stack[0].dir = 1;
    while (top > -1 && !found) {
        position = delete(&top);
        row = position.row; col = position.col;
        dir = position.dir;
        if (trace) tr_pop(row, col, dir);
        while (dir < 8 && !found) {
            /* move in direction dir */
            next_row = row + move[dir].vert;
            next_col = col + move[dir].horiz;
            if (next_row == EXIT_ROW && next_col == EXIT_COL) {
                if (trace) tr_exit(dir, next_row, next_col);
                found = TRUE;
            }
            else if (!maze[next_row][next_col] &&
                     !mark[next_row][next_col]) {
                mark[next_row][next_col] = 1;
                position.row = row; position.col = col;
                position.dir = ++dir;
                add(&top, position);
                if (trace) tr_push(dir - 1, next_row, next_col, row, col, dir);
                note_push();
                row = next_row; col = next_col; dir = 0;
            }
            else {
                if (trace) tr_skip(dir, next_row, next_col);
                ++dir;
            }
        }
    }
    if (found) {
        printf("The path is:\n");
        printf("row  col\n");
        for (i = 0; i <= top; i++)
            printf("%2d%5d\n", stack[i].row, stack[i].col);
        printf("%2d%5d\n", row, col);
        printf("%2d%5d\n", EXIT_ROW, EXIT_COL);
    }
    else printf("The maze does not have a path\n");
}

int main(int argc, char **argv) {
    (void)argv;
    if (argc > 1) trace = 1;
    path();
    if (!trace) printf("langkah maju = %d, stack terdalam = %d\n", steps, maxtop + 1);
    return 0;
}
