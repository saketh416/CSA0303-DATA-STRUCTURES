# Q3 — Task4: Makefile Build Target

## Source Code (`Makefile`)

```makefile
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2

editor: main.o stack.o
	$(CC) $(CFLAGS) -o editor main.o stack.o
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c
stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c
clean:
	rm -f *.o editor
```

## Output

![Q3 Task4 Output](output.png)
