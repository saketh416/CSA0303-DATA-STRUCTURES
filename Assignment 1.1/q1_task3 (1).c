#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10000
#define MAX_STUDENTS 1000
#define MAX_LINE 256

int main(void) {
    /* Parallel arrays layout */
    int ids[MAX_RECORDS];
    char names[MAX_RECORDS][30];
    char meals[MAX_RECORDS];
    int qty[MAX_RECORDS];
    double rate[MAX_RECORDS];

    char line[MAX_LINE];
    int line_no = 0;
    int count = 0;

    while (fgets(line, sizeof(line), stdin) != NULL && count < MAX_RECORDS) {
        line_no++;
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }

        int id_tmp, qty_tmp;
        char name_tmp[30], meal_tmp;
        double rate_tmp;

        if (sscanf(line, "%d %29s %c %d %lf",
                   &id_tmp, name_tmp, &meal_tmp, &qty_tmp, &rate_tmp) == 5 &&
            (meal_tmp == 'B' || meal_tmp == 'L' || meal_tmp == 'D') &&
            qty_tmp > 0 && rate_tmp >= 0.0) {
            ids[count] = id_tmp;
            strncpy(names[count], name_tmp, 29);
            names[count][29] = '\0';
            meals[count] = meal_tmp;
            qty[count] = qty_tmp;
            rate[count] = rate_tmp;
            count++;
        } else {
            printf("Skipping malformed line %d\n", line_no);
        }
    }

    /* Parallel arrays for aggregated student bills */
    int bill_ids[MAX_STUDENTS];
    char bill_names[MAX_STUDENTS][30];
    double bill_totals[MAX_STUDENTS];
    int num_students = 0;

    for (int i = 0; i < count; i++) {
        int found = -1;
        for (int j = 0; j < num_students; j++) {
            if (bill_ids[j] == ids[i]) {
                found = j;
                break;
            }
        }
        double cost = qty[i] * rate[i];
        if (found != -1) {
            bill_totals[found] += cost;
        } else if (num_students < MAX_STUDENTS) {
            bill_ids[num_students] = ids[i];
            strncpy(bill_names[num_students], names[i], 29);
            bill_names[num_students][29] = '\0';
            bill_totals[num_students] = cost;
            num_students++;
        }
    }

    printf("\n=== Student Total Bills (Parallel Arrays Layout) ===\n");
    printf("%-6s %-20s %-12s\n", "ID", "Name", "Total Bill");
    printf("----------------------------------------\n");

    int max_idx = 0;
    for (int i = 0; i < num_students; i++) {
        printf("%-6d %-20s %-12.2f\n", bill_ids[i], bill_names[i], bill_totals[i]);
        if (bill_totals[i] > bill_totals[max_idx]) {
            max_idx = i;
        }
    }

    if (num_students > 0) {
        printf("\nHighest Bill Student: %s (ID: %d) -> %.2f\n",
               bill_names[max_idx], bill_ids[max_idx], bill_totals[max_idx]);
    }

    return 0;
}
