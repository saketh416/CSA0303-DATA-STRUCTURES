# Q2 — Task3: Linked-List Queue Implementation

## Source Code (`q2_task3.c`)

```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int data; struct Node *next; } Node;
typedef struct { Node *front, *rear; int size; } LQueue;

void lq_init(LQueue *q) { q->front = q->rear = NULL; q->size = 0; }
int lq_enq(LQueue *q, int x) {
    Node *n = malloc(sizeof(Node));
    if (!n) return 0;
    n->data = x; n->next = NULL;
    if (q->rear) q->rear->next = n; else q->front = n;
    q->rear = n; q->size++;
    return 1;
}
int lq_deq(LQueue *q, int *out) {
    if (!q->front) return 0;
    Node *t = q->front; *out = t->data;
    q->front = t->next;
    if (!q->front) q->rear = NULL;
    free(t); q->size--;
    return 1;
}

int main(void) {
    LQueue q; lq_init(&q); int out;
    for (int t = 101; t <= 106; t++)
        printf("ENQ %d -> %s (size=%d)\n", t, lq_enq(&q, t) ? "OK" : "FAIL", q.size);
    while (lq_deq(&q, &out))
        printf("DEQ -> %d (size=%d)\n", out, q.size);
    return 0;
}
```

## Output

![Q2 Task3 Output](output.png)
