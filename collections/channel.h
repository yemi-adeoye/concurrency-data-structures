#ifndef CHANNEL_H
#define CHANNEL_H

#include "queue.h"

typedef struct {
    Queue *blocking_queue;
}Channel;


void *channel_get(Channel *channel);

void channel_put(Channel *channel, void *p);

Channel *channel_make(int capacity);

#endif //CHANNEL_H
