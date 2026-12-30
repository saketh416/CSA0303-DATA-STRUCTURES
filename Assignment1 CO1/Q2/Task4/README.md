# Q2 — Task4: Driver with Interface Switch (#ifdef USE_LINKED)

## Source Code (`q2_task4.c`)

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef USE_LINKED
typedef struct Node { int data; struct Node *next; } Node;
typedef struct { Node *front, *rear; int size; } Queue;
void q_init(Queue *q) { q->front = q->rear = NULL; q->size = 0; }
int q_enq(Queue *q, int x) {
    Node *n = malloc(sizeof(Node)); if (!n) return 0;
    n->data = x; n->next = NULL;
    if (q->rear) q->rear->next = n; else q->front = n;
    q->rear = n; q->size++; return 1;
}
int q_deq(Queue *q, int *out) {
    if (!q->front) return 0;
    Node *t = q->front; *out = t->data; q->front = t->next;
    if (!q->front) q->rear = NULL; free(t); q->size--; return 1;
}
#else
#define CAP 5
typedef struct { int arr[CAP]; int front, rear, size; } Queue;
void q_init(Queue *q) { q->front = 0; q->rear = -1; q->size = 0; }
int q_enq(Queue *q, int x) {
    if (q->size == CAP) return 0;
    q->rear = (q->rear + 1) % CAP; q->arr[q->rear] = x; q->size++; return 1;
}
int q_deq(Queue *q, int *out) {
    if (q->size == 0) return 0;
    *out = q->arr[q->front]; q->front = (q->front + 1) % CAP; q->size--; return 1;
}
#endif

int main(void) {
    Queue q; q_init(&q); int val;
    printf("ENQ 101 -> %d\n", q_enq(&q, 101));
    printf("ENQ 102 -> %d\n", q_enq(&q, 102));
    printf("SIZE    -> %d\n", q.size);
    if (q_deq(&q, &val)) printf("DEQ     -> %d\n", val);
    return 0;
}
```

## Output

![Q2 Task4 Output](output.png)
