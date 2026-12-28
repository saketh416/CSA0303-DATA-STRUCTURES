#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <time.h>
#include <ctype.h>

#define MAX_NAME 30
#define MAX_LINE 256
#define INITIAL_CAP 16
#define RUNS 10

typedef struct {
    int id;
    char name[MAX_NAME];
    char meal;
    int qty;
    double rate;
} MealRecord;

typedef struct {
    int *ids;
    char (*names)[MAX_NAME];
    char *meals;
    int *qty;
    double *rate;
    size_t count;
} MealParallel;

static int is_valid_meal(char m) { return (m == 'B' || m == 'L' || m == 'D'); }

static int load_aos(const char *filename, MealRecord **out_arr, size_t *out_count, int *out_rejected, int verbose) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return -1;
    size_t cap = INITIAL_CAP, count = 0;
    int rejected = 0, line_no = 0;
    MealRecord *arr = (MealRecord *)malloc(cap * sizeof(MealRecord));
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;
        line[strcspn(line, "\r\n")] = '\0';
        int only_space = 1;
        for (size_t i = 0; line[i]; i++) if (!isspace((unsigned char)line[i])) { only_space = 0; break; }
        if (only_space) continue;
        int id, qty; char raw_name[128], meal, extra; double rate;
        int parsed = sscanf(line, "%d %127s %c %d %lf %c", &id, raw_name, &meal, &qty, &rate, &extra);
        if (parsed != 5) { rejected++; if (verbose) printf("  [REJECTED] Line %d: Malformed/missing field -> \"%s\"\n", line_no, line); continue; }
        if (strlen(raw_name) >= MAX_NAME) { rejected++; if (verbose) printf("  [REJECTED] Line %d: Name exceeds %d chars (len=%zu)\n", line_no, MAX_NAME - 1, strlen(raw_name)); continue; }
        if (!is_valid_meal(meal)) { rejected++; if (verbose) printf("  [REJECTED] Line %d: Invalid meal '%c'\n", line_no, meal); continue; }
        if (qty <= 0) { rejected++; if (verbose) printf("  [REJECTED] Line %d: Quantity must be > 0 (got %d)\n", line_no, qty); continue; }
        if (rate <= 0.0) { rejected++; if (verbose) printf("  [REJECTED] Line %d: Rate must be > 0 (got %.2f)\n", line_no, rate); continue; }
        if (count == cap) { cap *= 2; arr = (MealRecord *)realloc(arr, cap * sizeof(MealRecord)); }
        arr[count].id = id;
        strncpy(arr[count].name, raw_name, MAX_NAME - 1);
        arr[count].name[MAX_NAME - 1] = '\0';
        arr[count].meal = meal;
        arr[count].qty = qty;
        arr[count].rate = rate;
        count++;
    }
    fclose(fp);
    if (verbose && line_no == 0) printf("  [INFO] File '%s' is empty (0 records read).\n", filename);
    *out_arr = arr; *out_count = count; *out_rejected = rejected;
    return 0;
}

static void init_parallel(const MealRecord *arr, size_t n, MealParallel *p) {
    p->count = n;
    p->ids   = (int *)malloc(n * sizeof(int));
    p->names = (char (*)[MAX_NAME])malloc(n * sizeof(*p->names));
    p->meals = (char *)malloc(n * sizeof(char));
    p->qty   = (int *)malloc(n * sizeof(int));
    p->rate  = (double *)malloc(n * sizeof(double));
    for (size_t i = 0; i < n; i++) {
        p->ids[i] = arr[i].id;
        strncpy(p->names[i], arr[i].name, MAX_NAME);
        p->meals[i] = arr[i].meal;
        p->qty[i] = arr[i].qty;
        p->rate[i] = arr[i].rate;
    }
}

static void free_parallel(MealParallel *p) {
    free(p->ids); free(p->names); free(p->meals); free(p->qty); free(p->rate);
}

static volatile double sink = 0.0;

static double sum_aos(const MealRecord *arr, size_t n) {
    double s = 0.0;
    for (size_t i = 0; i < n; i++) s += arr[i].qty * arr[i].rate;
    return s;
}

static double sum_soa(const MealParallel *p) {
    double s = 0.0;
    for (size_t i = 0; i < p->count; i++) s += p->qty[i] * p->rate[i];
    return s;
}

static void gen_file(const char *fn, size_t n) {
    FILE *fp = fopen(fn, "w");
    const char meals[3] = {'B', 'L', 'D'};
    const double rates[3] = {45.0, 80.0, 70.0};
    for (size_t i = 0; i < n; i++) {
        int m = (int)(i % 3);
        fprintf(fp, "%zu Student%zu %c %d %.2f\n", 1000 + (i % 500), i % 500, meals[m], (int)(1 + (i % 3)), rates[m]);
    }
    fclose(fp);
}

int main(void) {
    /* Task 9: 10, 1000, 10000 */
    size_t sizes9[3] = {10, 1000, 10000};
    gen_file("mess_1000.txt", 1000);
    gen_file("mess_10000.txt", 10000);
    const char *files9[3] = {"mess.txt", "mess_1000.txt", "mess_10000.txt"};

    printf("=== TASK 9: RECORD COUNTS & MEMORY ===\n");
    for (int i = 0; i < 3; i++) {
        MealRecord *arr = NULL; size_t cnt = 0; int rej = 0;
        load_aos(files9[i], &arr, &cnt, &rej, 0);
        size_t aos_bytes = cnt * sizeof(MealRecord);
        size_t soa_bytes = cnt * (sizeof(int) + MAX_NAME + sizeof(char) + sizeof(int) + sizeof(double));
        printf("File=%-14s | N=%5zu | Read=%5zu | Rej=%d | AoS=%6zu B | SoA=%6zu B\n",
               files9[i], sizes9[i], cnt, rej, aos_bytes, soa_bytes);
        free(arr);
    }

    /* Task 10: Edge cases */
    printf("\n=== TASK 10: EDGE CASES ===\n");
    const char *tc_files[5] = {"tc_empty.txt", "tc_missing.txt", "tc_qty0.txt", "tc_negrate.txt", "tc_longname.txt"};
    const char *tc_data[5] = {
        "",
        "101 Aarav B 2\n",
        "102 Priya L 0 80.00\n",
        "103 Karthik D 2 -50.00\n",
        "104 ThisIsAVeryLongStudentNameExceedingFortyChars B 1 45.00\n"
    };
    const char *tc_labels[5] = {"Empty file", "Missing field", "Quantity 0", "Negative rate", "40+ char name"};
    for (int i = 0; i < 5; i++) {
        FILE *fp = fopen(tc_files[i], "w");
        fputs(tc_data[i], fp);
        fclose(fp);
        printf("Case %d (%s):\n", i + 1, tc_labels[i]);
        MealRecord *arr = NULL; size_t cnt = 0; int rej = 0;
        load_aos(tc_files[i], &arr, &cnt, &rej, 1);
        printf("  Result -> valid=%zu, rejected=%d\n", cnt, rej);
        free(arr);
    }

    /* Task 11: Timing benchmark (1000, 10000, 100000), averaged over 10 runs */
    printf("\n=== TASK 11: TIMING (clock(), avg over %d runs) ===\n", RUNS);
    size_t sizes11[3] = {1000, 10000, 100000};
    for (int s = 0; s < 3; s++) {
        size_t n = sizes11[s];
        MealRecord *arr = (MealRecord *)malloc(n * sizeof(MealRecord));
        const char meals[3] = {'B', 'L', 'D'};
        const double rates[3] = {45.0, 80.0, 70.0};
        for (size_t i = 0; i < n; i++) {
            arr[i].id = (int)(1000 + (i % 500));
            snprintf(arr[i].name, MAX_NAME, "Student%zu", i % 500);
            arr[i].meal = meals[i % 3];
            arr[i].qty = (int)(1 + (i % 3));
            arr[i].rate = rates[i % 3];
        }
        MealParallel mp;
        init_parallel(arr, n, &mp);

        /* Repeat inner loop 100x per run to get measurable clock() ticks */
        int inner = 100;
        clock_t t0 = clock();
        for (int r = 0; r < RUNS; r++) {
            for (int k = 0; k < inner; k++) sink = sum_aos(arr, n);
        }
        clock_t t1 = clock();
        double aos_ms = ((double)(t1 - t0) / CLOCKS_PER_SEC) * 1000.0 / (RUNS * inner);

        clock_t t2 = clock();
        for (int r = 0; r < RUNS; r++) {
            for (int k = 0; k < inner; k++) sink = sum_soa(&mp);
        }
        clock_t t3 = clock();
        double soa_ms = ((double)(t3 - t2) / CLOCKS_PER_SEC) * 1000.0 / (RUNS * inner);

        printf("N=%6zu | AoS avg = %.5f ms | SoA avg = %.5f ms | Speedup (AoS/SoA) = %.2fx\n",
               n, aos_ms, soa_ms, (soa_ms > 0 ? aos_ms / soa_ms : 1.0));
        free_parallel(&mp);
        free(arr);
    }
    return 0;
}
