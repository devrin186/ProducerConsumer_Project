#ifndef CONSUMER_H
#define CONSUMER_H

#include "task_queue.h"
#include <pthread.h>

typedef struct
{
    TaskQueue *queue;
    int consumerId;
    pthread_mutex_t *lock;
    pthread_cond_t *cond_nonempty;
} ConsumerArgs;

void *consumerThread(void *arg);

#endif
