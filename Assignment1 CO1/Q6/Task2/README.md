# Q6 — Task2: Fibonacci (Plain Recursion Call Count)

## Source Code (`q6_task2.c`)

```c
#include <stdio.h>

long long fib_plain(int n, long long *calls) {
    (*calls)++;
    return (n <= 1) ? n : fib_plain(n - 1, calls) + fib_plain(n - 2, calls);
}

int main(void) {
    long long calls = 0;
    printf("fib(10) = %lld | calls = %lld\n", fib_plain(10, &calls), calls);
    return 0;
}
```

## Output

![Q6 Task2 Output](output.png)
