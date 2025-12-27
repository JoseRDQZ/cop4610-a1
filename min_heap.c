// Min-Heap  - Implementation file
// See ds_header.h for structure and prototype definitions

#include "ds_header.h"
#include <limits.h>   // I use INT_MIN/INT_MAX

// Helpful macros for heap navigation
#define LEFT(i)   (2 * (i) + 1)
#define RIGHT(i)  (2 * (i) + 2)
#define PARENT(i) (((i) - 1) / 2)

/******************************************************************
 * Student Implementation - I implement all 8 functions here
 * I maintain heap->size and compute capacity from the fixed array
 ******************************************************************/

/* Compute max capacity from the static array in MinHeap */
static int heap_capacity(const MinHeap* h) {
    return (int)(sizeof(h->data) / sizeof(h->data[0]));
}

/* Tiny helper to swap two nodes */
static void swap(HeapNode* a, HeapNode* b) {
    HeapNode t = *a;
    *a = *b;
    *b = t;
}

//------------------------------------------------------------------//

/**
 * insert_element - Insert a new element into the min-heap
 * @param heap: Pointer to the MinHeap structure
 * @param element: The HeapNode to insert
 * @return: Simply return if the Heap is full
 */
void insert_element(MinHeap* heap, HeapNode element) {
    int cap = heap_capacity(heap);
    if (heap->size >= cap) return;

    int i = heap->size++;
    heap->data[i] = element;

    /* Bubble up by priority */
    while (i > 0 && heap->data[PARENT(i)].priority > heap->data[i].priority) {
        swap(&heap->data[i], &heap->data[PARENT(i)]);
        i = PARENT(i);
    }
}

//------------------------------------------------------------------//

/**
 * remove_element - Remove an element at index i from the min-heap
 * @param heap: Pointer to the MinHeap structure
 * @param i: Index of the element to remove
 */
void remove_element(MinHeap* heap, int i) {
    if (i < 0 || i >= heap->size) return;
    /* Decrease to INT_MIN and extract */
    if (decrease_key(heap, i, INT_MIN) == 0) {
        (void)extract_min(heap);
    }
}

//------------------------------------------------------------------//

/**
 * extract_min - Extract and return the element with minimum priority
 * @param heap: Pointer to the MinHeap structure
 * @return: HeapNode with minimum priority, or {-1, INT_MAX} if heap is empty
 */
HeapNode extract_min(MinHeap* heap) {
    if (!heap || heap->size <= 0) return (HeapNode){ -1, INT_MAX };
    if (heap->size == 1) return heap->data[--heap->size];

    HeapNode root = heap->data[0];
    heap->data[0] = heap->data[--heap->size];
    min_heapify(heap, 0);
    return root;
}

//------------------------------------------------------------------//

/**
 * peek_heap - Return the element with the lowest priority without removing it
 * @param heap: Pointer to the MinHeap structure
 * @return: HeapNode at the top of the heap, or dummy node {-1, INT_MAX} if empty
 */
HeapNode peek_heap(MinHeap* heap) {
    if (!heap || heap->size <= 0) return (HeapNode){ -1, INT_MAX };
    return heap->data[0];
}

//------------------------------------------------------------------//

/**
 * decrease_key - Decrease the priority of a node and maintain heap order
 * @param heap: Pointer to the MinHeap structure
 * @param i: Index of the element to update
 * @param new_priority: The new, lower priority value
 */
int decrease_key(MinHeap* heap, int i, int new_priority) {
    if (!heap || i < 0 || i >= heap->size) return -1;
    heap->data[i].priority = new_priority;

    while (i > 0 && heap->data[PARENT(i)].priority > heap->data[i].priority) {
        swap(&heap->data[i], &heap->data[PARENT(i)]);
        i = PARENT(i);
    }
    return 0;
}

//------------------------------------------------------------------//

/**
 * min_heapify - Restore heap property from index i downward
 * @param heap: Pointer to the MinHeap structure
 * @param i: Index from where to start heapifying down
 */
void min_heapify(MinHeap* heap, int i) {
    for (;;) {
        int smallest = i;
        int l = LEFT(i), r = RIGHT(i);

        if (l < heap->size && heap->data[l].priority < heap->data[smallest].priority)
            smallest = l;
        if (r < heap->size && heap->data[r].priority < heap->data[smallest].priority)
            smallest = r;

        if (smallest == i) break;
        swap(&heap->data[i], &heap->data[smallest]);
        i = smallest;
    }
}

//------------------------------------------------------------------//

/**
 * is_heap_empty - Checks if the heap is empty
 * @param heap: Pointer to the MinHeap structure
 * @return: 1 if the heap is empty, 0 otherwise
 */
int is_heap_empty(MinHeap* heap) {
   return (!heap || heap->size == 0) ? 1 : 0;
}

//------------------------------------------------------------------//

/**
 * list_heap_elements - Print heap contents in required format
 * @param heap Pointer to the MinHeap structure
 * @return: -1 if error, 0 if heap is empty, or number of elements
 */
int list_heap_elements(MinHeap* heap) {
    if (!heap) return -1;

    if (heap->size == 0) {
        printf("HEAP: Heap elements (Index[i], Value[v], Priority[p]):\n");
        return 0;
    }

    /* NOTE: exactly one space after the colon, then items */
    printf("HEAP: Heap elements (Index[i], Value[v], Priority[p]): ");
    for (int i = 0; i < heap->size; i++) {
        if (i > 0) printf(" ");
        printf("i->%d v->%d, p->%d;", i,
               heap->data[i].value,
               heap->data[i].priority);
    }
    printf("\n");
    return heap->size;
}

