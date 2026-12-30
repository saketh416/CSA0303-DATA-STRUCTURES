# Q7 — Task2: Four Loop Fragments with Frequency Counters

## Source Code (`q7_task2.c`)

```c
#include <stdio.h>

int main(void) {
    int n = 100;
    long long c1 = 0, c2 = 0, c3 = 0, c4 = 0;
    for (int i = 0; i < n; i++) c1++;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) c2++;
    for (int i = 1; i <= n; i *= 2) c3++;
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) c4++;
    printf("(a) Single loop    : %lld\n", c1);
    printf("(b) Nested n x n   : %lld\n", c2);
    printf("(c) i *= 2 loop    : %lld\n", c3);
    printf("(d) Triangular j<i : %lld\n", c4);
    return 0;
}
```

## Output

![Q7 Task2 Output](output.png)
