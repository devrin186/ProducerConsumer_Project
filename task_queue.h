#ifndef TASK_QUEUE_H
#define TASK_QUEUE_H

#include <stdbool.h>

// Cấu trúc mô tả 1 task
typedef struct
{
    int id;         // ID của task
    int priority;   // Độ ưu tiên (cao -> xử lý trước)
    char data[256]; // Nội dung công việc
} Task;

// Cấu trúc hàng đợi task
typedef struct
{
    Task *tasks;  // Mảng lưu các task
    int capacity; // Sức chứa tối đa
    int count;    // Số task hiện có
} TaskQueue;

// Khai báo các hàm
void initQueue(TaskQueue *q, int capacity);
bool isFull(TaskQueue *q);
bool isEmpty(TaskQueue *q);
void enqueue(TaskQueue *q, Task task);
Task dequeue(TaskQueue *q); // lấy task ưu tiên cao nhất
void freeQueue(TaskQueue *q);

#endif
