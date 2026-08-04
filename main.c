#include <stdio.h>
#include <pthread.h>

#include "collections/linked_list.h"
#include "collections//queue.h"

void printer(void *data) {

    printf(" %d ", *(int*)data);
}

int compare(void *a, void *b) {
    return *(int *)a- *(int*)b;
}

void destroy(void *node) {
    Node *to_free = (Node *)node;

    int *data_to_free = to_free->data;

    free(data_to_free);

    free(to_free);
}

void *producer(void *data) {
    int i = 1;
    while (1) {
        Queue *q = (Queue *)data;

        while (!queue_is_full(q)) {
            int *data_to_produce = malloc(sizeof(int));
            *data_to_produce = i++;

            queue_enqueue(q, data_to_produce);
            printf("Producer %d is enqueued\n", *data_to_produce);
        }
        // printf("is this the resource waste\n");
    }
}

void *consumer(void *data) {
    while (1) {
        Queue *q = (Queue *)data;
        while (!queue_is_empty(q)) {
            const int *data_to_consume = queue_dequeue(q);
            printf("Consumer %d is dequeued\n", *data_to_consume);
        }
    }
}

int main(void) {
   Queue *q = queue_init(10);
    pthread_t consumer_thread;
    pthread_t producer_thread;

    // create producer and consumer threads
    pthread_create(&producer_thread, NULL, &producer, q);
    pthread_create(&consumer_thread, NULL, &consumer, q);

    while (1) {}
}
