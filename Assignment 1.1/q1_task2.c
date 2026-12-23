#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10000
#define MAX_STUDENTS 1000
#define MAX_LINE 256

typedef struct {
    int id;
    char name[30];
    char meal;
    int qty;
    double rate;
} MealRecord;

typedef struct {
    int id;
    char name[30];
    double total;
} StudentBill;

int read_records(MealRecord records[], int max_cap) {
    char line[MAX_LINE];
    int line_no = 0;
    int count = 0;

    while (fgets(line, sizeof(line), stdin) != NULL && count < max_cap) {
        line_no++;
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }

        MealRecord r;
        if (sscanf(line, "%d %29s %c %d %lf",
                   &r.id, r.name, &r.meal, &r.qty, &r.rate) == 5 &&
            (r.meal == 'B' || r.meal == 'L' || r.meal == 'D') &&
            r.qty > 0 && r.rate >= 0.0) {
            records[count++] = r;
        } else {
            printf("Skipping malformed line %d\n", line_no);
        }
    }

    return count;
}

void print_raw_records(const MealRecord records[], int count) {
    printf("\n=== Raw Meal Records (Data) ===\n");
    printf("%-6s %-20s %-6s %-6s %-10s %-10s\n",
           "ID", "Name", "Meal", "Qty", "Rate", "Amount");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        double amount = records[i].qty * records[i].rate;
        printf("%-6d %-20s %-6c %-6d %-10.2f %-10.2f\n",
               records[i].id, records[i].name, records[i].meal,
               records[i].qty, records[i].rate, amount);
    }
}

void compute_and_print_bills(const MealRecord records[], int count) {
    StudentBill bills[MAX_STUDENTS];
    int num_students = 0;

    for (int i = 0; i < count; i++) {
        int found = -1;
        for (int j = 0; j < num_students; j++) {
            if (bills[j].id == records[i].id) {
                found = j;
                break;
            }
        }
        double cost = records[i].qty * records[i].rate;
        if (found != -1) {
            bills[found].total += cost;
        } else if (num_students < MAX_STUDENTS) {
            bills[num_students].id = records[i].id;
            strncpy(bills[num_students].name, records[i].name, 29);
            bills[num_students].name[29] = '\0';
            bills[num_students].total = cost;
            num_students++;
        }
    }

    printf("\n=== Student Total Bills (Information) ===\n");
    printf("%-6s %-20s %-12s\n", "ID", "Name", "Total Bill");
    printf("----------------------------------------\n");

    int max_idx = 0;
    for (int i = 0; i < num_students; i++) {
        printf("%-6d %-20s %-12.2f\n", bills[i].id, bills[i].name, bills[i].total);
        if (bills[i].total > bills[max_idx].total) {
            max_idx = i;
        }
    }

    if (num_students > 0) {
        printf("\nHighest Bill Student: %s (ID: %d) -> %.2f\n",
               bills[max_idx].name, bills[max_idx].id, bills[max_idx].total);
    }
}

int main(void) {
    MealRecord records[MAX_RECORDS];
    int count = read_records(records, MAX_RECORDS);

    print_raw_records(records, count);
    compute_and_print_bills(records, count);
    return 0;
}
