# Q3 — Task1: Opaque Typedef & Header

## Source Code (`stack.h`)

```c
#ifndef STACK_H
#define STACK_H

typedef struct Stack Stack;
typedef enum { ST_OK = 0, ST_EMPTY = 1, ST_NOMEM = 2 } StStatus;

Stack *st_create(void);
void st_destroy(Stack *s);
StStatus st_push(Stack *s, int action);
StStatus st_pop(Stack *s, int *out);
StStatus st_peek(const Stack *s, int *out);
int st_size(const Stack *s);
int st_is_empty(const Stack *s);

#endif
```

## Output

![Q3 Task1 Output](output.png)
