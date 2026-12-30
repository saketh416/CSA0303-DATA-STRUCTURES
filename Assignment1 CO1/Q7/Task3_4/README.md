# Q7 — Task3_4: Timing Harness & Auxiliary Space

## Source Code (`q7_task3_4.c`)

```c
#include <stdio.h>
#include <time.h>

int binary_search(const int a[], int n, int key) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int main(void) {
    int n = 1000, arr[1000];
    for (int i = 0; i < n; i++) arr[i] = i * 2;
    clock_t start = clock();
    for (int r = 0; r < 100000; r++) binary_search(arr, n, 1998);
    clock_t end = clock();
    printf("100,000 binary searches took %.4f ms\n",
           ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0);
    printf("Iterative binary search auxiliary space: O(1) (3 ints = 12 bytes)\n");
    return 0;
}
```

## Output

![Q7 Task3_4 Output](output.png)
