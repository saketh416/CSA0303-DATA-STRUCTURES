# Q6 — Task3: Tower of Hanoi (n = 3)

## Source Code (`q6_task3.c`)

```c
#include <stdio.h>

void hanoi(int n, char from, char aux, char to, long long *moves) {
    if (n == 0) return;
    hanoi(n - 1, from, to, aux, moves);
    (*moves)++;
    printf("Move disk %d: %c -> %c\n", n, from, to);
    hanoi(n - 1, aux, from, to, moves);
}

int main(void) {
    long long moves = 0;
    hanoi(3, 'A', 'B', 'C', &moves);
    printf("Total moves = %lld\n", moves);
    return 0;
}
```

## Output

![Q6 Task3 Output](output.png)
