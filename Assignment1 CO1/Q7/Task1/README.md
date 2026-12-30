# Q7 — Task1: Linear & Binary Search Comparison Counts

## Source Code (`q7_task1.c`)

```c
#include <stdio.h>

long long comps = 0;

int linear_search(const int a[], int n, int key) {
    for (int i = 0; i < n; i++) { comps++; if (a[i] == key) return i; }
    return -1;
}
int binary_search(const int a[], int n, int key) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        comps++;
        if (a[mid] == key) return mid;
        if (a[mid] < key) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

int main(void) {
    int n = 1000, arr[1000];
    for (int i = 0; i < n; i++) arr[i] = i * 2;
    comps = 0; linear_search(arr, n, 1998);
    printf("Linear search comparisons: %lld\n", comps);
    comps = 0; binary_search(arr, n, 1998);
    printf("Binary search comparisons: %lld\n", comps);
    return 0;
}
```

## Output

![Q7 Task1 Output](output.png)
