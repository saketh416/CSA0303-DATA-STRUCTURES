# Q2 — Task1: Queue ADT Specification (queue_spec.txt)

## Source Code (`q2_task1.c`)

```c
#include <stdio.h>

int main(void) {
    const char *spec =
        "Queue ADT Specification\n"
        "-----------------------\n"
        "Create()     : Pre: none.        Post: returns empty queue with Size()==0.\n"
        "Enqueue(q,x) : Pre: !IsFull(q).  Post: x added at rear; Size increases by 1.\n"
        "Dequeue(q)   : Pre: !IsEmpty(q). Post: front element removed & returned.\n"
        "Front(q)     : Pre: !IsEmpty(q). Post: returns front without removing.\n"
        "IsEmpty(q)   : Pre: none.        Post: returns true iff Size(q)==0.\n"
        "IsFull(q)    : Pre: none.        Post: returns true iff Size(q)==capacity.\n"
        "Size(q)      : Pre: none.        Post: returns current number of items.\n";

    FILE *fp = fopen("queue_spec.txt", "w");
    if (fp) { fputs(spec, fp); fclose(fp); }
    printf("%s", spec);
    return 0;
}
```

## Output

![Q2 Task1 Output](output.png)
