
#ifndef CONCURRENCY_101_QUEUE_H
#define CONCURRENCY_101_QUEUE_H
#include <pthread.h>

typedef struct Queue {
    int size;
    int capacity;
    void **backing_array;
    int front;
    pthread_mutex_t mutex;
    pthread_cond_t queue_not_full;
    pthread_cond_t queue_not_empty;
    
}Queue;

typedef void (*Printer)( void *);

Queue *queue_init(int capacity);

int queue_enqueue(Queue *q, void *data);

int queue_is_empty(Queue *q);

int queue_is_full(Queue *q);

void *queue_dequeue(Queue *q);

void queue_print(Queue *q, Printer printer);

#endif //CONCURRENCY_101_QUEUE_H
