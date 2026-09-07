#include "channel.h"
#include "queue.h"
#include <stdlib.h>

Channel *channel_make(int capacity){
    Channel *channel = malloc(sizeof(Channel));
    channel->blocking_queue = queue_init(capacity);
    return channel;
}

void *channel_get(Channel *channel){
	return queue_dequeue(channel->blocking_queue);
}

void channel_put(Channel *channel, void *p){
	queue_enqueue(channel->blocking_queue, p);
}