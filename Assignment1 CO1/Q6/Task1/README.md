# Q6 — Task1: Factorial, Euclid GCD, Power & Binary Search

## Source Code (`q6_task1.c`)

```c
#include <stdio.h>

unsigned long long fact(int n) { return (n <= 1) ? 1 : (unsigned long long)n * fact(n - 1); }
int gcd(int a, int b) { return (b == 0) ? a : gcd(b, a % b); }
double power(double x, int n) {
    if (n == 0) return 1.0;
    double half = power(x, n / 2);
    return (n % 2 == 0) ? half * half : x * half * half;
}
int bsearch_rec(const int a[], int lo, int hi, int key) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    if (a[mid] == key) return mid;
    return (key < a[mid]) ? bsearch_rec(a, lo, mid - 1, key) : bsearch_rec(a, mid + 1, hi, key);
}

int main(void) {
    int a[] = {10, 20, 30, 40, 50};
    printf("fact(5) = %llu\n", fact(5));
    printf("gcd(48, 18) = %d\n", gcd(48, 18));
    printf("power(2.0, 10) = %.2f\n", power(2.0, 10));
    printf("bsearch_rec(30) index = %d\n", bsearch_rec(a, 0, 4, 30));
    return 0;
}
```

## Output

![Q6 Task1 Output](output.png)
