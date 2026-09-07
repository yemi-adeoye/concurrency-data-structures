#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#include "collections/linked_list.h"
#include "collections/queue.h"
#include "collections/channel.h"

void *channel_producer(void *data) {
	Channel *channel = (Channel *)data;
	int base = 0;
	while (1) {
		int *data_to_produce = malloc(sizeof(int));
		*data_to_produce = base++;
		printf("Produced: %d\n", *data_to_produce);
		channel_put(channel, data_to_produce);
	}
}

void *channel_consumer(void *data) {
	Channel *channel = (Channel *)data;
	while (1) {
        int j = 0;
		do {
			j++;
         }while(j < 1000000);
		int *data = channel_get(channel);
		printf("Consumed: %d\n", *data);
		free(data);
	}

}

int main() {

	Channel *channel = channel_make(30);

	pthread_t producer_thread;
	pthread_t consumer_thread;

	pthread_create(&producer_thread, NULL, channel_producer, channel);
	pthread_create(&consumer_thread, NULL, channel_consumer, channel);

	while (1) {}

}