# Q5 — Task3: loc_row() and loc_col() Address Calculators

## Source Code (`q5_task3.c`)

```c
#include <stdio.h>

size_t loc_row(size_t base, int i, int j, int lr, int lc, int uc, size_t w) {
    return base + ((size_t)(i - lr) * (uc - lc + 1) + (j - lc)) * w;
}
size_t loc_col(size_t base, int i, int j, int lr, int ur, int lc, size_t w) {
    return base + ((size_t)(j - lc) * (ur - lr + 1) + (i - lr)) * w;
}

int main(void) {
    printf("Row-major Loc(A[2][7]) = %zu\n", loc_row(1000, 2, 7, -5, 3, 20, 4));
    printf("Col-major Loc(A[2][7]) = %zu\n", loc_col(1000, 2, 7, -5, 10, 3, 4));
    return 0;
}
```

## Output

![Q5 Task3 Output](output.png)
