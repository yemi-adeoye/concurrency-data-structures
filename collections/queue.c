#include "queue.h"

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Queue *queue_init(const int capacity) {
    Queue *q = malloc(sizeof(Queue));
    q->backing_array = calloc(capacity, sizeof(void*));
    q->front = 0;
    q->size = 0;
    q->capacity = capacity;
    pthread_mutex_init(&q->mutex, NULL);
	pthread_cond_init(&q->not_empty, NULL);
	pthread_cond_init(&q->not_full, NULL);
    return q;
}

int queue_is_full(Queue *q) {
    return q->size == q->capacity;
}

int queue_is_empty(Queue *q) {
    return q->size == 0;
}



void queue_enqueue(Queue *q, void *data) {

    pthread_mutex_lock(&q->mutex);

    while (q->size == q->capacity) {
		pthread_cond_wait(&q->not_full, &q->mutex);
	}

    const int back = (q->front + q->size) % q->capacity;

    q->backing_array[back] = data;

    q->size++;

	pthread_cond_signal(&q->not_empty);


    pthread_mutex_unlock(&q->mutex);

}

void *queue_dequeue(Queue *q) {
    pthread_mutex_lock(&q->mutex);

    while (q->size == 0) {
		pthread_cond_wait(&q->not_empty, &q->mutex);
    }

    void *data = q->backing_array[q->front];

    q->front = (q->front + 1) % q->capacity;
    q->size--;

	pthread_cond_signal(&q->not_full);

    // return a copy, caller frees returned data
    pthread_mutex_unlock(&q->mutex);

    return data;
}

void queue_print(Queue *q, Printer printer) {
	pthread_mutex_lock(&q->mutex);

    int i = 0;

    printf("Queue {");

	while (i < q->size) {
        int index = (q->front + i) % q->capacity;
        printer(q->backing_array[index]);
        i++;
    }

    printf("}\n");

	pthread_mutex_unlock(&q->mutex);
}


