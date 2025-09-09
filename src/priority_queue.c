#include <stdio.h>
#include <stdlib.h>
#include "../include/priority_queue.h"

PriorityQueue* pq_create(int capacity) {
    PriorityQueue* pq = malloc(sizeof(PriorityQueue));
    if (!pq) return NULL;
    
    pq->heap = malloc(capacity * sizeof(Node*));
    if (!pq->heap) {
        free(pq);
        return NULL;
    }
    
    pq->size = 0;
    pq->capacity = capacity;
    
    return pq;
}

void pq_destroy(PriorityQueue* pq) {
    if (!pq) return;
    free(pq->heap);
    free(pq);
}

void pq_heapify_up(PriorityQueue* pq, int index) {
    if (index <= 0) return;
    
    int parent = (index - 1) / 2;
    
    if (pq->heap[index]->f < pq->heap[parent]->f) {
        Node* temp = pq->heap[index];
        pq->heap[index] = pq->heap[parent];
        pq->heap[parent] = temp;
        pq_heapify_up(pq, parent);
    }
}

void pq_heapify_down(PriorityQueue* pq, int index) {
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int smallest = index;
    
    if (left < pq->size && pq->heap[left]->f < pq->heap[smallest]->f) {
        smallest = left;
    }
    
    if (right < pq->size && pq->heap[right]->f < pq->heap[smallest]->f) {
        smallest = right;
    }
    
    if (smallest != index) {
        Node* temp = pq->heap[index];
        pq->heap[index] = pq->heap[smallest];
        pq->heap[smallest] = temp;
        pq_heapify_down(pq, smallest);
    }
}

void pq_push(PriorityQueue* pq, Node* node) {
    if (!pq || !node || pq->size >= pq->capacity) {
        return;
    }
    
    pq->heap[pq->size] = node;
    pq_heapify_up(pq, pq->size);
    pq->size++;
}

Node* pq_pop(PriorityQueue* pq) {
    if (!pq || pq->size <= 0) {
        return NULL;
    }
    
    Node* min = pq->heap[0];
    pq->size--;
    pq->heap[0] = pq->heap[pq->size];
    pq_heapify_down(pq, 0);
    
    return min;
}

int pq_is_empty(PriorityQueue* pq) {
    return !pq || pq->size <= 0;
}