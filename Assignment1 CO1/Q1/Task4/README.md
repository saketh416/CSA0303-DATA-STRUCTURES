# Q1 — Task4: Print sizeof and offsetof

## Source Code (`q1_task4.c`)

```c
#include <stdio.h>
#include <stddef.h>

typedef struct {
    int id;
    char name[30];
    char meal;
    int qty;
    float rate;
} MealRecord;

int main(void) {
    printf("sizeof(char)       = %zu\n", sizeof(char));
    printf("sizeof(int)        = %zu\n", sizeof(int));
    printf("sizeof(float)      = %zu\n", sizeof(float));
    printf("sizeof(double)     = %zu\n", sizeof(double));
    printf("sizeof(MealRecord) = %zu\n", sizeof(MealRecord));
    printf("offsetof(id)       = %zu\n", offsetof(MealRecord, id));
    printf("offsetof(name)     = %zu\n", offsetof(MealRecord, name));
    printf("offsetof(meal)     = %zu\n", offsetof(MealRecord, meal));
    printf("offsetof(qty)      = %zu\n", offsetof(MealRecord, qty));
    printf("offsetof(rate)     = %zu\n", offsetof(MealRecord, rate));
    return 0;
}
```

## Output

![Q1 Task4 Output](output.png)
