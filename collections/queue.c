#include "queue.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Queue *queue_init(const int capacity) {
    Queue *q = malloc(sizeof(Queue));
    q->backing_array = calloc(capacity, sizeof(void*));
    q->front = 0;
    q->capacity = capacity;
    pthread_mutex_init(&q->mutex, NULL);
    return q;
}

int queue_is_full(Queue *q) {
    return q->size == q->capacity;
}

int queue_is_empty(Queue *q) {
    return q->size == 0;
}



int queue_enqueue(Queue *q, void *data) {
    int ret_vrn = -1;

    pthread_mutex_lock(&q->mutex);

    if (q->size < q->capacity) {
        const int back = (q->front + q->size) % q->capacity;

        q->backing_array[back] = data;

        q->size++;

        ret_vrn = 0;

    }

    pthread_mutex_unlock(&q->mutex);

    return ret_vrn;
}

void *queue_dequeue(Queue *q) {
    pthread_mutex_lock(&q->mutex);
    if (queue_is_empty(q)) {
        return NULL;
    }

    void *data = q->backing_array[q->front];

    q->front = (q->front + 1) % q->capacity;
    q->size--;

    // return a copy, caller frees returned data
    pthread_mutex_unlock(&q->mutex);

    return data;
}

void queue_print(Queue *q, Printer printer) {
    int i = 0;
    printf("Queue {");
    while (i < q->size) {
        int index = (q->front + i) % q->capacity;
        printer(q->backing_array[index]);
        i++;
    }
    printf("}\n");
}


