#include <stdio.h>

unsigned long long fact_tail(int n, unsigned long long acc) {
    return (n <= 1) ? acc : fact_tail(n - 1, acc * (unsigned long long)n);
}

int main(void) {
    printf("fact_tail(5, 1) = %llu\n", fact_tail(5, 1));
    return 0;
}
