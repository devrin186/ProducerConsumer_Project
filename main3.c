#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "producer.h"
#include "consumer.h"

pthread_mutex_t lock;
pthread_cond_t cond_nonempty; // Customer waits when queue is e6mpty
pthread_cond_t cond_notfull;  // Producer waits when queue is full
int totalProduced = 0;
int totalConsumed = 0;
int running = 1;

void printHeader()
{
    printf("\n");
    printf("===============================================================================\n");
    printf("                                                                               \n");
    printf("           >>> PRODUCER-CONSUMER TASK SCHEDULING SYSTEM <<<                   \n");
    printf("                   Priority-Based Task Queue Demo                             \n");
    printf("                                                                               \n");
    printf("===============================================================================\n");
    printf("\n");
}

void printSystemInfo(int numProducers, int numConsumers, int queueSize, int duration)
{
    time_t now = time(NULL);
    struct tm *t_info = localtime(&now);
    char timeStr[64];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", t_info);

    printf("+----------------------- SYSTEM CONFIGURATION -----------------------+\n");
    printf("|  Start Time    : %-50s|\n", timeStr);
    printf("|  Producers     : %-50d|\n", numProducers);
    printf("|  Consumers     : %-50d|\n", numConsumers);
    printf("|  Queue Size    : %-50d|\n", queueSize);
    printf("|  Duration      : %-42d seconds|\n", duration);
    printf("+--------------------------------------------------------------------+\n");
    printf("\n");
    printf("========================== ACTIVITY LOG =============================\n");
    printf("\n");
}

void printStatistics(int duration)
{
    time_t now = time(NULL);
    struct tm *t_info = localtime(&now);
    char timeStr[64];
    strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M:%S", t_info);

    printf("\n");
    printf("========================== SIMULATION END ===========================\n");
    printf("\n");
    printf("+----------------------- FINAL STATISTICS -------------------------+\n");
    printf("|  End Time         : %-45s|\n", timeStr);
    printf("|  Total Produced   : %-45d|\n", totalProduced);
    printf("|  Total Consumed   : %-45d|\n", totalConsumed);
    printf("|  Tasks Remaining  : %-45d|\n", totalProduced - totalConsumed);
    printf("|  Runtime          : %-37d seconds|\n", duration);

    if (totalProduced > 0)
    {
        double efficiency = (totalConsumed * 100.0) / totalProduced;
        printf("|  Efficiency       : %-43.2f %%|\n", efficiency);
    }

    printf("+------------------------------------------------------------------+\n");
}

int main()
{
    srand(time(NULL));

    // Cấu hình hệ thống
    int NUM_PRODUCERS = 2;
    int NUM_CONSUMERS = 2;
    int QUEUE_SIZE = 10;
    int DURATION = 20;

    // In header
    printHeader();
    printSystemInfo(NUM_PRODUCERS, NUM_CONSUMERS, QUEUE_SIZE, DURATION);

    TaskQueue queue;
    initQueue(&queue, QUEUE_SIZE);

    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond_nonempty, NULL);
    pthread_cond_init(&cond_notfull, NULL);

    // ====== Tạo Producer ======
    pthread_t producers[NUM_PRODUCERS];
    ProducerArgs pArgs[NUM_PRODUCERS];

    for (int i = 0; i < NUM_PRODUCERS; i++)
    {
        pArgs[i].queue = &queue;
        pArgs[i].producerId = i + 1;
        pthread_create(&producers[i], NULL, producerThread, &pArgs[i]);
    }

    // ====== Tạo Consumer ======
    pthread_t consumers[NUM_CONSUMERS];
    ConsumerArgs cArgs[NUM_CONSUMERS];

    for (int i = 0; i < NUM_CONSUMERS; i++)
    {
        cArgs[i].queue = &queue;
        cArgs[i].consumerId = i + 1;
        cArgs[i].lock = &lock;
        cArgs[i].cond_nonempty = &cond_nonempty;
        pthread_create(&consumers[i], NULL, consumerThread, &cArgs[i]);
    }

    // ====== Chạy hệ thống ======
    sleep(DURATION);

    // Dừng hệ thống
    running = 0;
    pthread_cond_broadcast(&cond_nonempty);
    pthread_cond_broadcast(&cond_notfull);

    // Đợi các threads kết thúc
    for (int i = 0; i < NUM_PRODUCERS; i++)
    {
        pthread_join(producers[i], NULL);
    }
    for (int i = 0; i < NUM_CONSUMERS; i++)
    {
        pthread_join(consumers[i], NULL);
    }

    // In thống kê
    printStatistics(DURATION);

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond_nonempty);
    pthread_cond_destroy(&cond_notfull);
    freeQueue(&queue);
    return 0;
}
