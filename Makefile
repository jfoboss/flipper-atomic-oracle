CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: test fap clean preview

test: build/test_oracle_core
	./build/test_oracle_core

build/test_oracle_core: tests/test_oracle_core.c oracle_core.c oracle_core.h
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ tests/test_oracle_core.c oracle_core.c -lm

fap:
	ufbt

clean:
	rm -rf build dist

# Render all dice icons to build/dice.pbm for a quick look on a PC
preview:
	mkdir -p build
	$(CC) -std=c11 -Wall -Wextra -Werror -Itests/preview -o build/preview tests/preview/preview.c art.c -lm
	./build/preview 0 14 > build/dice.pbm
