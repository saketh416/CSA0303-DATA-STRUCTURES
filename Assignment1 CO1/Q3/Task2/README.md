# Q3 — Task2: Dynamic Array Stack (Doubling Growth)

## Source Code (`stack.c`)

```c
#include "stack.h"
#include <stdlib.h>

struct Stack { int *data; int top; int capacity; };

Stack *st_create(void) {
    Stack *s = malloc(sizeof(Stack));
    if (!s) return NULL;
    s->capacity = 4; s->top = -1;
    s->data = malloc((size_t)s->capacity * sizeof(int));
    if (!s->data) { free(s); return NULL; }
    return s;
}
void st_destroy(Stack *s) { if (s) { free(s->data); free(s); } }
StStatus st_push(Stack *s, int action) {
    if (s->top + 1 == s->capacity) {
        int new_cap = s->capacity * 2;
        int *tmp = realloc(s->data, (size_t)new_cap * sizeof(int));
        if (!tmp) return ST_NOMEM;
        s->data = tmp; s->capacity = new_cap;
    }
    s->data[++s->top] = action;
    return ST_OK;
}
StStatus st_pop(Stack *s, int *out) {
    if (s->top < 0) return ST_EMPTY;
    *out = s->data[s->top--]; return ST_OK;
}
StStatus st_peek(const Stack *s, int *out) {
    if (s->top < 0) return ST_EMPTY;
    *out = s->data[s->top]; return ST_OK;
}
int st_size(const Stack *s) { return s->top + 1; }
int st_is_empty(const Stack *s) { return s->top < 0; }
```

## Output

![Q3 Task2 Output](output.png)
