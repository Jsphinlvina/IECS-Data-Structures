#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
} Node;

Node *firstNode = NULL;
Node *lastNode = NULL;

void insertFront(int x) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = x;
    newNode->next = firstNode;
    newNode->prev = NULL;
    
    if (firstNode != NULL) {
        firstNode->prev = newNode;
    }
    firstNode = newNode;
    
    if (lastNode == NULL) {
        lastNode = newNode;
    }
}

void insertBack(int x) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = x;
    newNode->next = NULL;
    newNode->prev = lastNode;
    
    if (lastNode != NULL) {
        lastNode->next = newNode;
    }
    lastNode = newNode;
    
    if (firstNode == NULL) {
        firstNode = newNode;
    }
}

void removeFrontAndBack() {
    if (firstNode == NULL) return;

    Node *oldFirst = firstNode;
    Node *oldLast = lastNode;

    if (oldFirst == oldLast || oldFirst->next == oldLast) {
        if (oldFirst != oldLast) free(oldLast);
        free(oldFirst);
        firstNode = NULL;
        lastNode = NULL;
        return;
    }

    
    firstNode = oldFirst->next;
    lastNode = oldLast->prev;
    firstNode->prev = NULL;
    lastNode->next = NULL;
    free(oldFirst);
    free(oldLast);
}

int main() {
    FILE *fin = fopen("input.txt", "r");
    FILE *fout = fopen("output.txt", "w");
    
    char cmd[5];
    int num;
    
    while (fscanf(fin, "%s", cmd) != EOF) {
        if (cmd[0] == 'B') {
            fscanf(fin, "%d", &num);
            insertFront(num);
        } else if (cmd[0] == 'E') {
            fscanf(fin, "%d", &num);
            insertBack(num);
        } else if (cmd[0] == 'R') {
            removeFrontAndBack();
        }
    }
    
    Node *cur = firstNode;
    while (cur != NULL) {
        fprintf(fout, "%d->", cur->data);
        cur = cur->next;
    }
    fprintf(fout, "NULL\n");
    
    cur = lastNode;
    while (cur != NULL) {
        fprintf(fout, "%d->", cur->data);
        cur = cur->prev;
    }
    fprintf(fout, "NULL\n");
    
    fclose(fin);
    fclose(fout);
    
    return 0;
}