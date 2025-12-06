#include "heap.h"

#include <stdlib.h>
#include <stdio.h>

static void heap_swap(void **a, void **b) {
    void *temp = *a;
    *a = *b;
    *b = temp;
}

static void heap_heapifyUp(Heap *heap, int index) {
    if (index == 0) return;
    
    int parent = (index - 1) / 2;
    int cmpResult = heap->cmp(heap->data[index], heap->data[parent]);
    
    boolean needSwap = heap->isMaxHeap ? (cmpResult > 0) : (cmpResult < 0);
    
    if (needSwap) {
        heap_swap(&heap->data[index], &heap->data[parent]);
        heap_heapifyUp(heap, parent);
    }
}

static void heap_heapifyDown(Heap *heap, int index) {
    int left = 2 * index + 1;
    int right = 2 * index + 2;
    int target = index;
    
    if (left < heap->size) {
        int cmpResult = heap->cmp(heap->data[left], heap->data[target]);
        boolean leftBetter = heap->isMaxHeap ? (cmpResult > 0) : (cmpResult < 0);
        if (leftBetter) {
            target = left;
        }
    }
    
    if (right < heap->size) {
        int cmpResult = heap->cmp(heap->data[right], heap->data[target]);
        boolean rightBetter = heap->isMaxHeap ? (cmpResult > 0) : (cmpResult < 0);
        if (rightBetter) {
            target = right;
        }
    }
    
    if (target != index) {
        heap_swap(&heap->data[index], &heap->data[target]);
        heap_heapifyDown(heap, target);
    }
}

Heap *heap_create(int capacity, int (*cmp)(const void*, const void*), boolean isMaxHeap) {
    if (capacity <= 0 || capacity > HEAP_MAX_SIZE || cmp == NULL) {
        return NULL;
    }
    
    Heap *heap = (Heap *)malloc(sizeof(Heap));
    if (heap == NULL) {
        return NULL;
    }
    
    heap->data = (void **)malloc(sizeof(void *) * capacity);
    if (heap->data == NULL) {
        free(heap);
        return NULL;
    }
    
    heap->size = 0;
    heap->capacity = capacity;
    heap->cmp = cmp;
    heap->isMaxHeap = isMaxHeap;
    
    return heap;
}

void heap_delete(Heap *heap) {
    if (heap == NULL) return;
    
    if (heap->data != NULL) {
        free(heap->data);
    }
    free(heap);
}

boolean heap_push(Heap *heap, void *data) {
    if (heap == NULL || data == NULL || heap_isFull(heap)) {
        return false;
    }
    
    heap->data[heap->size] = data;
    heap_heapifyUp(heap, heap->size);
    heap->size++;
    
    return true;
}

void *heap_pop(Heap *heap) {
    if (heap == NULL || heap_isEmpty(heap)) {
        return NULL;
    }
    
    void *root = heap->data[0];
    heap->size--;
    
    if (heap->size > 0) {
        heap->data[0] = heap->data[heap->size];
        heap_heapifyDown(heap, 0);
    }
    
    return root;
}

void *heap_peek(Heap *heap) {
    if (heap == NULL || heap_isEmpty(heap)) {
        return NULL;
    }
    return heap->data[0];
}

boolean heap_isEmpty(Heap *heap) {
    return heap == NULL || heap->size == 0;
}

boolean heap_isFull(Heap *heap) {
    return heap != NULL && heap->size >= heap->capacity;
}
