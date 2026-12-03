#include <stdio.h>

#define MAX_QUEUE_SIZE 4      /* di slide: 100 */

typedef struct {
    int key;
} element;

element queue[MAX_QUEUE_SIZE];
int rear = -1;
int front = -1;

void queue_full(void) {
    printf("  [queue_full: rear sudah di ujung kanan array]\n");
}

element queue_empty(void) {
    element err = { -1 };
    printf("  [queue kosong]\n");
    return err;
}

void addq(int *rear, element item) {
    /* add an item to the queue */
    if (*rear == MAX_QUEUE_SIZE - 1) {
        queue_full();
        return;
    }
    queue[++*rear] = item;
}

element deleteq(int *front, int rear) {
    /* remove element at the front of the queue */
    if (*front == rear)
        return queue_empty();
    return queue[++*front];
}

void show(const char *note) {
    printf("%5d %5d  ", front, rear);
    for (int i = 0; i < MAX_QUEUE_SIZE; i++) {
        if (i > front && i <= rear) printf("J%d  ", queue[i].key);
        else printf(" .  ");
    }
    printf(" %s\n", note);
}

int main(void) {
    element e;
    printf("front  rear  Q[0] Q[1] Q[2] Q[3]\n");
    show("queue kosong");
    for (int j = 1; j <= 3; j++) {
        e.key = j; addq(&rear, e);
        char note[40]; sprintf(note, "Job %d ditambah", j); show(note);
    }
    for (int j = 1; j <= 2; j++) {
        e = deleteq(&front, rear);
        char note[40]; sprintf(note, "Job %d dihapus", e.key); show(note);
    }
    e.key = 4; addq(&rear, e); show("Job 4 ditambah");
    e.key = 5; addq(&rear, e); show("Job 5 mau ditambah, padahal Q[0] dan Q[1] kosong");
    return 0;
}
