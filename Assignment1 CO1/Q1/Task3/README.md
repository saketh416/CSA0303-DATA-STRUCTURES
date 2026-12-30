# Q1 — Task3: Parallel arrays layout and bill computation

## Source Code (`q1_task3.c`)

```c
#include <stdio.h>

int main(void) {
    int ids[] = {101, 102, 101, 104};
    int qty[] = {2, 1, 1, 3};
    float rate[] = {45.0f, 30.0f, 50.0f, 45.0f};
    int n = 4;

    double grand_total = 0.0;
    for (int i = 0; i < n; i++) {
        float item = qty[i] * rate[i];
        grand_total += item;
        printf("ID %d: %d x %.2f = Rs. %.2f\n", ids[i], qty[i], rate[i], item);
    }
    printf("Grand Total (Parallel Arrays): Rs. %.2f\n", grand_total);
    return 0;
}
```

## Output

![Q1 Task3 Output](output.png)
