#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include "producer.h"

extern pthread_mutex_t lock;
extern pthread_cond_t cond_nonempty; // Customer waits when queue is empty
extern pthread_cond_t cond_notfull;  // Producer waits when queue is full
extern int totalProduced;
extern int running;

#define ICON_PRODUCER "[P]"

void *producerThread(void *arg)
{
    ProducerArgs *args = (ProducerArgs *)arg;
    TaskQueue *queue = args->queue;
    int id = 1;
    int produced = 0;

    while (running)
    {
        Task t;
        t.id = id++;
        t.priority = rand() % 10 + 1;
        sprintf(t.data, "Task from Producer-%d", args->producerId);

        pthread_mutex_lock(&lock);

        // Wait if queue is full
        while (isFull(queue) && running)
        {
            time_t now = time(NULL);
            struct tm *t_info = localtime(&now);
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%H:%M:%S", t_info);

            printf("[%s] %s Producer-%d | %-8s Queue FULL, waiting for space...\n",
                   timeStr, ICON_PRODUCER, args->producerId, "BLOCKED");

            pthread_cond_wait(&cond_notfull, &lock);
        }

        if (running)
        {
            enqueue(queue, t);
            totalProduced++;
            produced++;

            // Lấy thời gian hiện tại
            time_t now = time(NULL);
            struct tm *t_info = localtime(&now);
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%H:%M:%S", t_info);

            printf("[%s] %s Producer-%d | %-8s Task #%-4d | Priority: %-2d | Queue: %d/%-2d\n",
                   timeStr, ICON_PRODUCER, args->producerId,
                   "CREATED", t.id, t.priority, queue->count, queue->capacity);

            pthread_cond_signal(&cond_nonempty); // Wake up consumers
        }

        pthread_mutex_unlock(&lock);

        sleep(rand() % 2 + 1);
        // sleep(1);
    }

    printf("[+] Producer-%d created %d tasks total\n",
           args->producerId, produced);

    return NULL;
}
