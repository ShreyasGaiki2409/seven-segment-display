CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Wconversion -Werror

test: test_seg7
	./test_seg7

test_seg7: src/seg7.c src/seg7.h tests/test_seg7.c
	$(CC) $(CFLAGS) src/seg7.c tests/test_seg7.c -o $@

.PHONY: test
