# Q3 — Task3: Driver (Pop/Undo) & bad.c Opaque-Type Error

## Source Code (`main.c`)

```c
#include <stdio.h>
#include "stack.h"

int main(void) {
    Stack *s = st_create();
    int val;
    for (int i = 1; i <= 6; i++) {
        st_push(s, i * 10);
        printf("PUSH %d -> size=%d\n", i * 10, st_size(s));
    }
    while (st_pop(s, &val) == ST_OK)
        printf("POP  -> %d (size=%d)\n", val, st_size(s));
    st_destroy(s);
    return 0;
}
```

## Output

![Q3 Task3 Output](output.png)
