# Q1 — Task2: Print raw records and compute per-student bills + highest bill

## Source Code (`q1_task2.c`)

```c
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[30];
    char meal;
    int qty;
    float rate;
} MealRecord;

int main(void) {
    MealRecord arr[] = {
        {101, "Rahul", 'L', 2, 45.0f},
        {102, "Priya", 'B', 1, 30.0f},
        {101, "Rahul", 'D', 1, 50.0f},
        {104, "Meera", 'L', 3, 45.0f}
    };
    int n = 4;

    printf("%-6s %-12s %-5s %-5s %-8s\n", "ID", "Name", "Meal", "Qty", "Rate");
    for (int i = 0; i < n; i++) {
        printf("%-6d %-12s %-5c %-5d %-8.2f\n",
               arr[i].id, arr[i].name, arr[i].meal, arr[i].qty, arr[i].rate);
    }

    int ids[100], unique = 0;
    float totals[100] = {0};
    char names[100][30];

    for (int i = 0; i < n; i++) {
        int found = -1;
        for (int j = 0; j < unique; j++) {
            if (ids[j] == arr[i].id) { found = j; break; }
        }
        if (found == -1) {
            found = unique++;
            ids[found] = arr[i].id;
            strcpy(names[found], arr[i].name);
        }
        totals[found] += arr[i].qty * arr[i].rate;
    }

    int max_i = 0;
    printf("\n--- Student Total Bills (Information) ---\n");
    for (int j = 0; j < unique; j++) {
        printf("ID: %d | Name: %-10s | Total: Rs. %.2f\n", ids[j], names[j], totals[j]);
        if (totals[j] > totals[max_i]) max_i = j;
    }
    printf("Highest Bill -> %s (ID %d): Rs. %.2f\n", names[max_i], ids[max_i], totals[max_i]);
    return 0;
}
```

## Output

![Q1 Task2 Output](output.png)
