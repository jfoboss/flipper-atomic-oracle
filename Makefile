CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: test fap clean

test: build/test_oracle_core
	./build/test_oracle_core

build/test_oracle_core: tests/test_oracle_core.c oracle_core.c oracle_core.h
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ tests/test_oracle_core.c oracle_core.c -lm

fap:
	ufbt

clean:
	rm -rf build dist
