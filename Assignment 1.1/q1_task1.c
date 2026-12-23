#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 10000
#define MAX_LINE 256

typedef struct {
    int id;
    char name[30];
    char meal;   /* 'B', 'L', or 'D' */
    int qty;
    double rate;
} MealRecord;

int main(void) {
    MealRecord records[MAX_RECORDS];
    char line[MAX_LINE];
    int line_no = 0;
    int count = 0;
    int rejected = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        line_no++;

        /* Skip empty or whitespace-only lines */
        if (strspn(line, " \t\r\n") == strlen(line)) {
            continue;
        }

        MealRecord r;
        int parsed = sscanf(line, "%d %29s %c %d %lf",
                            &r.id, r.name, &r.meal, &r.qty, &r.rate);

        if (parsed != 5) {
            printf("Malformed line %d: %s", line_no, line);
            if (strchr(line, '\n') == NULL) printf("\n");
            rejected++;
            continue;
        }

        if (r.meal != 'B' && r.meal != 'L' && r.meal != 'D') {
            printf("Malformed line %d (invalid meal '%c'): %s", line_no, r.meal, line);
            if (strchr(line, '\n') == NULL) printf("\n");
            rejected++;
            continue;
        }

        if (r.qty <= 0 || r.rate < 0.0) {
            printf("Malformed line %d (invalid qty/rate): %s", line_no, line);
            if (strchr(line, '\n') == NULL) printf("\n");
            rejected++;
            continue;
        }

        if (count < MAX_RECORDS) {
            records[count++] = r;
        } else {
            printf("Array limit (%d) reached at line %d.\n", MAX_RECORDS, line_no);
            break;
        }
    }

    printf("\n--- Summary (Task 1) ---\n");
    printf("Valid records read : %d\n", count);
    printf("Malformed lines    : %d\n", rejected);

    return 0;
}
