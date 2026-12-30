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
