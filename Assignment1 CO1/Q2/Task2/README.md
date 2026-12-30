# Q2 — Task2: Circular Array Queue (Capacity N = 5)

## Source Code (`q2_task2.c`)

```c
#include <stdio.h>

#define CAP 5
typedef struct { int arr[CAP]; int front, rear, size; } CQueue;

void cq_init(CQueue *q) { q->front = 0; q->rear = -1; q->size = 0; }
int cq_enq(CQueue *q, int x) {
    if (q->size == CAP) return 0;
    q->rear = (q->rear + 1) % CAP;
    q->arr[q->rear] = x;
    q->size++;
    return 1;
}
int cq_deq(CQueue *q, int *out) {
    if (q->size == 0) return 0;
    *out = q->arr[q->front];
    q->front = (q->front + 1) % CAP;
    q->size--;
    return 1;
}

int main(void) {
    CQueue q; cq_init(&q); int out;
    for (int t = 101; t <= 106; t++)
        printf("ENQ %d -> %s (size=%d)\n", t, cq_enq(&q, t) ? "OK" : "FULL", q.size);
    for (int i = 0; i < 2; i++)
        if (cq_deq(&q, &out)) printf("DEQ -> %d (size=%d)\n", out, q.size);
    printf("ENQ 106 -> %s (front=%d rear=%d size=%d)\n",
           cq_enq(&q, 106) ? "OK" : "FULL", q.front, q.rear, q.size);
    return 0;
}
```

## Output

![Q2 Task2 Output](output.png)
