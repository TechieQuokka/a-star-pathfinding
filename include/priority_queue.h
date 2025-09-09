#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "grid.h"

typedef struct PriorityQueue {
    Node** heap;
    int size;
    int capacity;
} PriorityQueue;

PriorityQueue* pq_create(int capacity);
void pq_destroy(PriorityQueue* pq);
void pq_push(PriorityQueue* pq, Node* node);
Node* pq_pop(PriorityQueue* pq);
int pq_is_empty(PriorityQueue* pq);
void pq_heapify_up(PriorityQueue* pq, int index);
void pq_heapify_down(PriorityQueue* pq, int index);

#endif