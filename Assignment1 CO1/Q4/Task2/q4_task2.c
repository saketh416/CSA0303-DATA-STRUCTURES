#include <stdio.h>

int main(void) {
    const char *buildings[8] = {"Gate","Admin","CSE","ECE","Library","Hostel","Canteen","Audi"};
    printf("Array / Queue (Forward): ");
    for (int i = 0; i < 8; i++) printf("%s ", buildings[i]);
    printf("\nStack (LIFO Reverse):    ");
    for (int i = 7; i >= 0; i--) printf("%s ", buildings[i]);
    printf("\n");
    return 0;
}
