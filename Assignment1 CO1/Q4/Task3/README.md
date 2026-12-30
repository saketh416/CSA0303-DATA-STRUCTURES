# Q4 — Task3: Adjacency Matrix & Parent-Array Tree

## Source Code (`q4_task3.c`)

```c
#include <stdio.h>

int main(void) {
    int adj[4][4] = {{0,1,1,0},{1,0,0,1},{1,0,0,1},{0,1,1,0}};
    int parent[6] = {-1, 0, 0, 1, 1, 2};
    printf("Adjacency Matrix (4x4):\n");
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) printf("%d ", adj[i][j]);
        printf("\n");
    }
    printf("Parent-Array Tree: ");
    for (int i = 0; i < 6; i++) printf("%d ", parent[i]);
    printf("\n");
    return 0;
}
```

## Output

![Q4 Task3 Output](output.png)
