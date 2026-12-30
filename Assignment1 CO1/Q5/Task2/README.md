# Q5 — Task2: Dynamic 2-D Seat Matrix Totals

## Source Code (`q5_task2.c`)

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int R = 2, C = 3;
    int *seats = malloc((size_t)(R * C) * sizeof(int));
    int data[6] = {1, 0, 1, 1, 1, 0};
    for (int i = 0; i < R * C; i++) seats[i] = data[i];
    for (int i = 0; i < R; i++) {
        int sum = 0;
        for (int j = 0; j < C; j++) sum += seats[i * C + j];
        printf("Row %d booked seats: %d\n", i, sum);
    }
    free(seats);
    return 0;
}
```

## Output

![Q5 Task2 Output](output.png)
