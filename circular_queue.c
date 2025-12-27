// Circular Queue (FIFO) - Implementation
// See ds_header.h for structure and prototype definitions

#include "ds_header.h"
#include <stdio.h>

/******************************************************************
  STUDENT IMPLEMENTATION
  - I keep front, rear, and count; wrap-around uses modulo capacity.
******************************************************************/

//------------------------------------------------------------------//

/**
 * init_queue - Initialize a new circular queue
 * @param queue: Pointer to the CircularQueue structure to initialize
 */
void init_queue(CircularQueue* queue) {
    // Empty state: front = 0, rear = -1, count = 0
    queue->front = 0;
    queue->rear  = -1;
    queue->count = 0;
}

//------------------------------------------------------------------//

/**
 * is_queue_empty - Check if the queue is empty
 * @param queue: Pointer to the queue
 * @return: 1 if empty, 0 otherwise
 */
int is_queue_empty(CircularQueue* queue) {
    return (queue->count == 0) ? 1 : 0;
}

//------------------------------------------------------------------//

/**
 * is_queue_full - Check if the queue is full
 * @param queue: Pointer to the queue
 * @return: 1 if full, 0 otherwise
 */
int is_queue_full(CircularQueue* queue) {
    int cap = (int)(sizeof(queue->data) / sizeof(queue->data[0]));
    return (queue->count >= cap) ? 1 : 0;
}

//------------------------------------------------------------------//

/**
 * enqueue - Add an element to the rear of the queue
 * @param queue: Pointer to the queue
 * @param element: Element to add
 * @return: 0 on success, -1 if queue is full
 */
int enqueue(CircularQueue* queue, int element) {
    if (is_queue_full(queue)) return -1;

    int cap = (int)(sizeof(queue->data) / sizeof(queue->data[0]));
    queue->rear = (queue->rear + 1) % cap;
    queue->data[queue->rear] = element;
    queue->count++;
    return 0;
}

//------------------------------------------------------------------//

/**
 * dequeue - Remove and return the front element of the queue
 * @param queue: Pointer to the queue
 * @return: front element on success, -1 if queue is empty
 */
int dequeue(CircularQueue* queue) {
    if (is_queue_empty(queue)) return -1;

    int cap = (int)(sizeof(queue->data) / sizeof(queue->data[0]));
    int val = queue->data[queue->front];
    queue->front = (queue->front + 1) % cap;
    queue->count--;
    return val;
}

//------------------------------------------------------------------//

/**
 * peek_queue - Return the front element without removing it
 * @param queue: Pointer to the queue
 * @return: Front element if not empty, -1 if queue is empty
 */
int peek_queue(CircularQueue* queue) {
    if (is_queue_empty(queue)) return -1;
    return queue->data[queue->front];
}

//------------------------------------------------------------------//

/**
 * queue_size - Return the number of elements in the queue
 * @param queue: Pointer to the queue
 * @return: Number of elements in queue
 */
int queue_size(CircularQueue* queue) {
    return queue->count;
}

//------------------------------------------------------------------//

/**
 * list_queue_elements - Prints all elements in the queue from front to rear
 * @param queue: Pointer to the Queue
 * @return: -1 if queue is empty, 0 otherwise after listing elements
 */
int list_queue_elements(CircularQueue* queue) {
    if (is_queue_empty(queue)) return -1;

    int cap = (int)(sizeof(queue->data) / sizeof(queue->data[0]));
    for (int i = 0; i < queue->count; ++i) {
        int idx = (queue->front + i) % cap;
        printf("%d", queue->data[idx]);
        if (i + 1 < queue->count) printf(" ");
    }
    printf("\n");
    return 0;
}

//------------------------------------------------------------------//

