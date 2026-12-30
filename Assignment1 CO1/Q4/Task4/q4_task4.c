#include <stdio.h>

int array_insert(int a[], int *n, int pos, int val) {
    int shifts = 0;
    for (int i = *n; i > pos; i--) { a[i] = a[i - 1]; shifts++; }
    a[pos] = val; (*n)++;
    return shifts;
}

int main(void) {
    int a[20] = {10, 20, 30, 40, 50}, n = 5;
    printf("Front insert shifts  : %d\n", array_insert(a, &n, 0, 5));
    printf("Middle insert shifts : %d\n", array_insert(a, &n, n / 2, 25));
    printf("End insert shifts    : %d\n", array_insert(a, &n, n, 60));
    return 0;
}
