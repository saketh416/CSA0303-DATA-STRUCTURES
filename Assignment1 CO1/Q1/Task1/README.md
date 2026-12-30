# Q1 — Task1: Define struct MealRecord and read mess.txt with validation

## Source Code (`q1_task1.c`)

```c
#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 100

typedef struct {
    int id;
    char name[30];
    char meal;
    int qty;
    float rate;
} MealRecord;

int main(void) {
    FILE *fp = fopen("mess.txt", "r");
    if (!fp) {
        printf("Error opening mess.txt\n");
        return 1;
    }
    MealRecord arr[MAX_RECORDS];
    char line[128], temp_name[64];
    int count = 0, rejected = 0, line_no = 0;

    while (fgets(line, sizeof(line), fp) && count < MAX_RECORDS) {
        line_no++;
        MealRecord r;
        if (sscanf(line, "%d %63s %c %d %f", &r.id, temp_name, &r.meal, &r.qty, &r.rate) != 5) {
            printf("Line %d rejected: missing or invalid fields.\n", line_no);
            rejected++;
            continue;
        }
        if (r.qty <= 0 || r.rate < 0.0f) {
            printf("Line %d rejected: qty must be > 0 and rate >= 0.\n", line_no);
            rejected++;
            continue;
        }
        strncpy(r.name, temp_name, 29);
        r.name[29] = '\0';
        arr[count++] = r;
    }
    fclose(fp);
    printf("Records read: %d | Lines rejected: %d\n", count, rejected);
    return 0;
}
```

## Output

![Q1 Task1 Output](output.png)
