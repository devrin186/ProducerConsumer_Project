#include <stdio.h>
#include "task_queue.h"

int main()
{
    TaskQueue queue;
    initQueue(&queue, 5); // Tạo queue có tối đa 5 task

    // Tạo các task mẫu
    Task t1 = {1, 2, "Download file"};
    Task t2 = {2, 5, "Process data"};
    Task t3 = {3, 1, "Send email"};
    Task t4 = {4, 4, "Compress video"};

    printf("=== ENQUEUE TASKS ===\n");
    enqueue(&queue, t1);
    enqueue(&queue, t2);
    enqueue(&queue, t3);
    enqueue(&queue, t4);

    printf("\n=== DEQUEUE (ưu tiên cao nhất trước) ===\n");
    while (!isEmpty(&queue))
    {
        Task t = dequeue(&queue);
        printf("Task %d (Priority %d): %s\n", t.id, t.priority, t.data);
    }

    freeQueue(&queue);
    return 0;
}
