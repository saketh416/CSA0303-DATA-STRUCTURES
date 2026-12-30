# Q5 — Task1: 1-D Array Reverse & Swap Count

## Source Code (`q5_task1.c`)

```c
#include <stdio.h>

int main(void) {
    int a[5] = {10, 20, 30, 40, 50}, swaps = 0;
    for (int i = 0, j = 4; i < j; i++, j--) {
        int t = a[i]; a[i] = a[j]; a[j] = t; swaps++;
    }
    printf("Reversed: ");
    for (int i = 0; i < 5; i++) printf("%d ", a[i]);
    printf("\nSwaps: %d\n", swaps);
    return 0;
}
```

## Output

![Q5 Task1 Output](output.png)
