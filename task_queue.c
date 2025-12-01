#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "task_queue.h"

void initQueue(TaskQueue *q, int capacity)
{
    q->tasks = (Task *)malloc(sizeof(Task) * capacity);
    q->capacity = capacity;
    q->count = 0;
}

bool isFull(TaskQueue *q)
{
    return q->count == q->capacity;
}

bool isEmpty(TaskQueue *q)
{
    return q->count == 0;
}

void enqueue(TaskQueue *q, Task task)
{
    if (isFull(q))
    {
        printf("Queue full, cannot enqueue!\n");
        return;
    }
    q->tasks[q->count] = task;
    q->count++;
}

// Lấy ra task có độ ưu tiên cao nhất (priority queue)
Task dequeue(TaskQueue *q)
{
    Task temp = {0, 0, ""};

    if (isEmpty(q))
    {
        printf("Queue empty, cannot dequeue!\n");
        return temp;
    }

    // Tìm vị trí có độ ưu tiên cao nhất
    int maxIndex = 0;
    for (int i = 1; i < q->count; i++)
    {
        if (q->tasks[i].priority > q->tasks[maxIndex].priority)
        {
            maxIndex = i;
        }
    }

    // Lưu task được chọn
    temp = q->tasks[maxIndex];

    // Dịch các phần tử phía sau lên để lấp chỗ trống
    for (int i = maxIndex; i < q->count - 1; i++)
    {
        q->tasks[i] = q->tasks[i + 1];
    }

    q->count--;
    return temp;
}

// Giải phóng bộ nhớ
void freeQueue(TaskQueue *q)
{
    free(q->tasks);
}
