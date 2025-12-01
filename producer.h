#ifndef PRODUCER_H
#define PRODUCER_H

#include "task_queue.h"

typedef struct
{
    TaskQueue *queue;
    int producerId;
} ProducerArgs;

// Hàm chạy trong mỗi producer thread
void *producerThread(void *arg);

#endif
