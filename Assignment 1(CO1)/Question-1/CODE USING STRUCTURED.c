#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <time.h>
#include <ctype.h>

#define MAX_NAME 30
#define MAX_LINE 256
#define INITIAL_CAP 16

/* Task 1: Definition of MealRecord structure */
typedef struct {
    int id;
    char name[MAX_NAME];
    char meal;          /* 'B', 'L', or 'D' */
    int qty;
    double rate;
} MealRecord;

/* Task 3: Parallel arrays (Struct of Arrays - SoA) container */
typedef struct {
    int *ids;
    char (*names)[MAX_NAME];
    char *meals;
    int *qty;
    double *rate;
    size_t count;
    size_t capacity;
} MealParallel;

/* Helper: validate meal character */
static int is_valid_meal(char m) {
    return (m == 'B' || m == 'L' || m == 'D');
}

/* Task 1: Load records from file into Array of Structures with strict validation */
static int load_aos(const char *filename, MealRecord **out_arr, size_t *out_count, int *out_rejected, int verbose) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, "Error: Cannot open file '%s'\n", filename);
        return -1;
    }

    size_t cap = INITIAL_CAP;
    size_t count = 0;
    int rejected = 0;
    MealRecord *arr = (MealRecord *)malloc(cap * sizeof(MealRecord));
    if (!arr) {
        fclose(fp);
        return -1;
    }

    char line[MAX_LINE];
    int line_no = 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;
        /* Remove trailing newline */
        line[strcspn(line, "\r\n")] = '\0';

        /* Skip completely empty / whitespace-only lines */
        int only_space = 1;
        for (size_t i = 0; line[i] != '\0'; i++) {
            if (!isspace((unsigned char)line[i])) { only_space = 0; break; }
        }
        if (only_space) continue;

        int id, qty;
        char raw_name[128];
        char meal;
        double rate;
        char extra;

        int parsed = sscanf(line, "%d %127s %c %d %lf %c", &id, raw_name, &meal, &qty, &rate, &extra);
        if (parsed != 5) {
            rejected++;
            if (verbose)
                printf("  [REJECTED] Line %d: Malformed or missing field -> \"%s\"\n", line_no, line);
            continue;
        }
        if (strlen(raw_name) >= MAX_NAME) {
            rejected++;
            if (verbose)
                printf("  [REJECTED] Line %d: Name exceeds %d characters (len=%zu) -> \"%s\"\n",
                       line_no, MAX_NAME - 1, strlen(raw_name), raw_name);
            continue;
        }
        if (!is_valid_meal(meal)) {
            rejected++;
            if (verbose)
                printf("  [REJECTED] Line %d: Invalid meal type '%c' (expected B, L, or D)\n", line_no, meal);
            continue;
        }
        if (qty <= 0) {
            rejected++;
            if (verbose)
                printf("  [REJECTED] Line %d: Quantity must be positive (got %d)\n", line_no, qty);
            continue;
        }
        if (rate <= 0.0) {
            rejected++;
            if (verbose)
                printf("  [REJECTED] Line %d: Rate must be positive (got %.2f)\n", line_no, rate);
            continue;
        }

        if (count == cap) {
            cap *= 2;
            MealRecord *tmp = (MealRecord *)realloc(arr, cap * sizeof(MealRecord));
            if (!tmp) { free(arr); fclose(fp); return -1; }
            arr = tmp;
        }

        arr[count].id = id;
        strncpy(arr[count].name, raw_name, MAX_NAME - 1);
        arr[count].name[MAX_NAME - 1] = '\0';
        arr[count].meal = meal;
        arr[count].qty = qty;
        arr[count].rate = rate;
        count++;
    }

    fclose(fp);
    if (verbose && line_no == 0) {
        printf("  [INFO] File '%s' is empty (0 records read).\n", filename);
    }

    *out_arr = arr;
    *out_count = count;
    *out_rejected = rejected;
    return 0;
}

/* Task 2a: Print raw records (DATA) */
static void print_raw_records(const MealRecord *arr, size_t n) {
    printf("\n+------+----------------------+------+-----+----------+\n");
    printf("| %-4s | %-20s | %-4s | %-3s | %-8s |\n", "ID", "Name", "Meal", "Qty", "Rate");
    printf("+------+----------------------+------+-----+----------+\n");
    for (size_t i = 0; i < n; i++) {
        printf("| %-4d | %-20s |  %c   | %-3d | %8.2f |\n",
               arr[i].id, arr[i].name, arr[i].meal, arr[i].qty, arr[i].rate);
    }
    printf("+------+----------------------+------+-----+----------+\n");
}

/* Task 2b: Compute per-student total bills and highest-bill student (INFORMATION) */
static double compute_bills_aos(const MealRecord *arr, size_t n, int print_summary) {
    if (n == 0) return 0.0;

    int *uniq_ids = (int *)malloc(n * sizeof(int));
    char (*uniq_names)[MAX_NAME] = (char (*)[MAX_NAME])malloc(n * sizeof(*uniq_names));
    double *totals = (double *)calloc(n, sizeof(double));
    size_t uniq_count = 0;
    double grand_total = 0.0;

    for (size_t i = 0; i < n; i++) {
        double line_cost = arr[i].qty * arr[i].rate;
        grand_total += line_cost;

        size_t found = uniq_count;
        for (size_t j = 0; j < uniq_count; j++) {
            if (uniq_ids[j] == arr[i].id) { found = j; break; }
        }
        if (found == uniq_count) {
            uniq_ids[uniq_count] = arr[i].id;
            strncpy(uniq_names[uniq_count], arr[i].name, MAX_NAME);
            totals[uniq_count] = line_cost;
            uniq_count++;
        } else {
            totals[found] += line_cost;
        }
    }

    if (print_summary && uniq_count > 0) {
        size_t max_idx = 0;
        printf("\nStudent Total Bills (Array of Structures):\n");
        printf("+------+----------------------+------------+\n");
        printf("| %-4s | %-20s | %-10s |\n", "ID", "Name", "Total Bill");
        printf("+------+----------------------+------------+\n");
        for (size_t i = 0; i < uniq_count; i++) {
            printf("| %-4d | %-20s | %10.2f |\n", uniq_ids[i], uniq_names[i], totals[i]);
            if (totals[i] > totals[max_idx]) max_idx = i;
        }
        printf("+------+----------------------+------------+\n");
        printf("Highest Bill Student: %s (ID %d) -> Rs. %.2f\n",
               uniq_names[max_idx], uniq_ids[max_idx], totals[max_idx]);
    }

    free(uniq_ids);
    free(uniq_names);
    free(totals);
    return grand_total;
}

/* Task 3: Allocate and copy into Parallel Arrays */
static int init_parallel_from_aos(const MealRecord *arr, size_t n, MealParallel *p) {
    p->count = n;
    p->capacity = n;
    p->ids   = (int *)malloc(n * sizeof(int));
    p->names = (char (*)[MAX_NAME])malloc(n * sizeof(*p->names));
    p->meals = (char *)malloc(n * sizeof(char));
    p->qty   = (int *)malloc(n * sizeof(int));
    p->rate  = (double *)malloc(n * sizeof(double));
    if (!p->ids || !p->names || !p->meals || !p->qty || !p->rate) return -1;

    for (size_t i = 0; i < n; i++) {
        p->ids[i] = arr[i].id;
        strncpy(p->names[i], arr[i].name, MAX_NAME);
        p->meals[i] = arr[i].meal;
        p->qty[i] = arr[i].qty;
        p->rate[i] = arr[i].rate;
    }
    return 0;
}

static void free_parallel(MealParallel *p) {
    free(p->ids);
    free(p->names);
    free(p->meals);
    free(p->qty);
    free(p->rate);
    p->count = p->capacity = 0;
}

/* Task 3: Bill computation on Parallel Arrays (ids[], qty[], rate[]) */
static double compute_bills_parallel(const MealParallel *p) {
    double grand_total = 0.0;
    for (size_t i = 0; i < p->count; i++) {
        grand_total += p->qty[i] * p->rate[i];
    }
    return grand_total;
}

/* Fast bill computation on AoS (pure sum for fair Task 11 benchmark) */
static double compute_sum_aos(const MealRecord *arr, size_t n) {
    double grand_total = 0.0;
    for (size_t i = 0; i < n; i++) {
        grand_total += arr[i].qty * arr[i].rate;
    }
    return grand_total;
}

/* Task 12: Three different member orderings of MealRecord */
struct MealOrder1_Orig {
    int id;
    char name[MAX_NAME];
    char meal;
    int qty;
    double rate;
};

struct MealOrder2_Desc {
    double rate;
    int id;
    int qty;
    char name[MAX_NAME];
    char meal;
};

struct MealOrder3_Asc {
    char meal;
    char name[MAX_NAME];
    int id;
    int qty;
    double rate;
};

int main(void) {
    printf("=== TASK 4: sizeof AND offsetof ===\n");
    printf("sizeof(char)       = %zu bytes\n", sizeof(char));
    printf("sizeof(int)        = %zu bytes\n", sizeof(int));
    printf("sizeof(float)      = %zu bytes\n", sizeof(float));
    printf("sizeof(double)     = %zu bytes\n", sizeof(double));
    printf("sizeof(MealRecord) = %zu bytes\n", sizeof(MealRecord));
    printf("offsetof(id)       = %zu\n", offsetof(MealRecord, id));
    printf("offsetof(name)     = %zu\n", offsetof(MealRecord, name));
    printf("offsetof(meal)     = %zu\n", offsetof(MealRecord, meal));
    printf("offsetof(qty)      = %zu\n", offsetof(MealRecord, qty));
    printf("offsetof(rate)     = %zu\n", offsetof(MealRecord, rate));

    printf("\n=== TASK 1 & TASK 2: mess.txt ===\n");
    MealRecord *records = NULL;
    size_t n = 0;
    int rejected = 0;
    if (load_aos("mess.txt", &records, &n, &rejected, 1) == 0) {
        printf("Loaded %zu valid records (%d rejected).\n", n, rejected);
        print_raw_records(records, n);
        double gt_aos = compute_bills_aos(records, n, 1);

        MealParallel mp;
        init_parallel_from_aos(records, n, &mp);
        double gt_soa = compute_bills_parallel(&mp);
        printf("Grand Total (AoS): Rs. %.2f | Grand Total (Parallel Arrays): Rs. %.2f\n", gt_aos, gt_soa);

        free_parallel(&mp);
        free(records);
    }

    printf("\n=== TASK 12: STRUCT REORDERING ===\n");
    printf("Order 1 (Original: id, name[30], meal, qty, rate): sizeof = %zu bytes\n", sizeof(struct MealOrder1_Orig));
    printf("Order 2 (Desc: rate, id, qty, name[30], meal):     sizeof = %zu bytes\n", sizeof(struct MealOrder2_Desc));
    printf("Order 3 (Asc: meal, name[30], id, qty, rate):      sizeof = %zu bytes\n", sizeof(struct MealOrder3_Asc));

    return 0;
}
