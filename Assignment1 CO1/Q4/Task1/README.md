# Q4 — Task1: Primitive Limits & Unsigned Wrap-Around

## Source Code (`q4_task1.c`)

```c
#include <stdio.h>
#include <limits.h>
#include <float.h>

int main(void) {
    printf("char   : size=%zu min=%d max=%d\n", sizeof(char), CHAR_MIN, CHAR_MAX);
    printf("int    : size=%zu min=%d max=%d\n", sizeof(int), INT_MIN, INT_MAX);
    printf("double : size=%zu min=%e max=%e\n", sizeof(double), DBL_MIN, DBL_MAX);
    unsigned char uc = 255; uc++;
    unsigned int ui = UINT_MAX; ui++;
    printf("unsigned char wrap : %u\n", uc);
    printf("unsigned int wrap  : %u\n", ui);
    printf("0.1 + 0.2 == 0.3   : %d\n", (0.1 + 0.2 == 0.3));
    return 0;
}
```

## Output

![Q4 Task1 Output](output.png)
