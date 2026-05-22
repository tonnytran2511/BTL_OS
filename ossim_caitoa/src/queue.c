#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

int empty(struct queue_t *q)
{
        if (q == NULL)
                return 1;
        return (q->size == 0);
}

void enqueue(struct queue_t *q, struct pcb_t *proc)
{
        /* TODO: put a new process to queue [q] */
        if (q == NULL || proc == NULL || q->size >= MAX_QUEUE_SIZE) {
                return;
        }
        q->proc[q->size] = proc;
        q->size++;
}

struct pcb_t *dequeue(struct queue_t *q)
{
        /* TODO: return a pcb whose priority is the highest
         * in the queue [q] and remember to remove it from q
         * */
        if (empty(q)) return NULL;

        int highest_idx = 0;
        for (int i = 1; i < q->size; i++) {
                // Ưu tiên số càng nhỏ thì độ ưu tiên càng cao
#ifdef MLQ_SCHED
                if (q->proc[i]->prio < q->proc[highest_idx]->prio)
#else
                if (q->proc[i]->priority < q->proc[highest_idx]->priority)
#endif
                {
                        highest_idx = i;
                }
        }

        struct pcb_t *proc = q->proc[highest_idx];
        
        // Dịch các phần tử để lấp chỗ trống
        for (int i = highest_idx; i < q->size - 1; i++) {
                q->proc[i] = q->proc[i + 1];
        }
        q->size--;
        
        return proc;
}

struct pcb_t *purgequeue(struct queue_t *q, struct pcb_t *proc)
{
        /* TODO: remove a specific item from queue
         * */
        if (empty(q) || proc == NULL) return NULL;

        for (int i = 0; i < q->size; i++) {
                if (q->proc[i] == proc) { // Tìm thấy tiến trình cần xóa
                        struct pcb_t *found = q->proc[i];
                        // Dịch các phần tử phía sau lên
                        for (int j = i; j < q->size - 1; j++) {
                                q->proc[j] = q->proc[j + 1];
                        }
                        q->size--;
                        return found;
                }
        }
        return NULL;
}