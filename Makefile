CC=gcc
CFLAGS=-g -Wno-unused-variable -Wno-unused-but-set-variable
LDFLAGS=-Wl,-rpath=.

all: compute

compute: compute.c
	$(CC) $(CFLAGS) $(LDFLAGS) compute.c -o compute

clean:
	rm -f compute

.PHONY: all clean

