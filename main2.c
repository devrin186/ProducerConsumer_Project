#include <pthread.h>
#include "producer.h"

int main()
{
    TaskQueue queue;
    initQueue(&queue, 10);

    pthread_t p1, p2;
    ProducerArgs args1 = {&queue, 1};
    ProducerArgs args2 = {&queue, 2};

    pthread_create(&p1, NULL, producerThread, &args1);
    pthread_create(&p2, NULL, producerThread, &args2);

    pthread_join(p1, NULL);
    pthread_join(p2, NULL);

    freeQueue(&queue);
    return 0;
}