# Q5 — Task4: Sparse Matrix Triplet Transpose

## Source Code (`q5_task4.c`)

```c
#include <stdio.h>

typedef struct { int r, c, val; } Triplet;

int main(void) {
    Triplet in[4] = {{3, 4, 3}, {0, 2, 5}, {1, 0, 8}, {2, 3, 9}}, out[4];
    out[0].r = in[0].c; out[0].c = in[0].r; out[0].val = 3;
    int k = 1;
    for (int col = 0; col < in[0].c; col++)
        for (int i = 1; i <= 3; i++)
            if (in[i].c == col) { out[k].r = in[i].c; out[k].c = in[i].r; out[k].val = in[i].val; k++; }
    printf("Transposed Triplets:\n");
    for (int i = 0; i <= 3; i++)
        printf("(%d, %d, %d)\n", out[i].r, out[i].c, out[i].val);
    return 0;
}
```

## Output

![Q5 Task4 Output](output.png)
