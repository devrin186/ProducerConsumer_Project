#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include "consumer.h"

extern int totalConsumed;
extern int running;
extern pthread_cond_t cond_notfull; // Signal producers when space available

#define ICON_CONSUMER "[C]"
#define ICON_WAIT "[W]"

void *consumerThread(void *arg)
{
    ConsumerArgs *args = (ConsumerArgs *)arg;
    TaskQueue *queue = args->queue;
    int consumed = 0;

    while (running)
    {
        pthread_mutex_lock(args->lock);

        while (isEmpty(queue) && running)
        {
            // Lấy thời gian
            time_t now = time(NULL);
            struct tm *t_info = localtime(&now);
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%H:%M:%S", t_info);

            printf("[%s] %s Consumer-%d | %-8s Waiting for tasks...\n",
                   timeStr, ICON_WAIT, args->consumerId, "IDLE");

            pthread_cond_wait(args->cond_nonempty, args->lock);
        }

        if (!isEmpty(queue))
        {
            Task t = dequeue(queue);
            totalConsumed++;
            consumed++;

            // Lấy thời gian
            time_t now = time(NULL);
            struct tm *t_info = localtime(&now);
            char timeStr[20];
            strftime(timeStr, sizeof(timeStr), "%H:%M:%S", t_info);

            pthread_cond_signal(&cond_notfull); // Wake up blocked producers
            pthread_mutex_unlock(args->lock);

            printf("[%s] %s Consumer-%d | %-8s Task #%-4d | Priority: %-2d | Data: %s\n",
                   timeStr, ICON_CONSUMER, args->consumerId,
                   "PROCESS", t.id, t.priority, t.data);

            sleep(rand() % 3 + 1); // Giả lập thời gian xử lý
            // sleep(1);
        }
        else
        {
            pthread_mutex_unlock(args->lock);
        }
    }

    printf("[+] Consumer-%d processed %d tasks total\n",
           args->consumerId, consumed);

    return NULL;
}
