#include <stdio.h>

#define MAX_QUEUE_SIZE 6

typedef struct {
    int key;
} element;

element queue[MAX_QUEUE_SIZE];
int rear = 0;
int front = 0;

void queue_full(int *rear) {
    /* kembalikan rear ke posisi semula, lalu laporkan error */
    *rear = (*rear + MAX_QUEUE_SIZE - 1) % MAX_QUEUE_SIZE;
    printf("  [queue penuh, item ditolak]\n");
}

element queue_empty(void) {
    element err = { -1 };
    printf("  [queue kosong]\n");
    return err;
}

void addq(int front, int *rear, element item) {
    /* add an item to the queue */
    *rear = (*rear + 1) % MAX_QUEUE_SIZE;
    if (front == *rear) {
        queue_full(rear);
        return;
    }
    queue[*rear] = item;
}

element deleteq(int *front, int rear) {
    /* remove front element from the queue and put it in item */
    if (*front == rear)
        return queue_empty();
    *front = (*front + 1) % MAX_QUEUE_SIZE;
    return queue[*front];
}

void show(const char *note) {
    printf("front=%d rear=%d  [", front, rear);
    for (int k = 0; k < MAX_QUEUE_SIZE; k++) {
        int used = 0;
        for (int i = (front + 1) % MAX_QUEUE_SIZE; front != rear; i = (i + 1) % MAX_QUEUE_SIZE) {
            if (i == k) used = 1;
            if (i == rear) break;
        }
        if (used) printf(" J%-2d", queue[k].key); else printf("  . ");
    }
    printf(" ]  %s\n", note);
}

int main(void) {
    element e;
    char note[64];
    printf("indeks                [ [0]  [1]  [2]  [3]  [4]  [5] ]\n");
    show("kosong");
    for (int j = 1; j <= 5; j++) {
        e.key = j; addq(front, &rear, e);
        sprintf(note, "tambah J%d", j); show(note);
    }
    e.key = 6; addq(front, &rear, e); show("tambah J6 (ditolak)");
    for (int j = 1; j <= 4; j++) {
        e = deleteq(&front, rear);
        sprintf(note, "hapus J%d", e.key); show(note);
    }
    for (int j = 6; j <= 9; j++) {
        e.key = j; addq(front, &rear, e);
        sprintf(note, "tambah J%d", j); show(note);
    }
    e.key = 10; addq(front, &rear, e); show("tambah J10 (ditolak)");
    return 0;
}
