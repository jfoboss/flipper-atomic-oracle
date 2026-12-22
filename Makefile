CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: test fap clean preview screens

test: build/test_oracle_core build/test_app_rolls
	./build/test_oracle_core
	./build/test_app_rolls

build/test_oracle_core: tests/test_oracle_core.c oracle_core.c oracle_core.h
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ tests/test_oracle_core.c oracle_core.c -lm

# The app's own job_start/process_tick, compiled against the emulator's SDK stubs
build/test_app_rolls: tests/test_app_rolls.c atomic_oracle.c oracle_core.c oracle_core.h art.c art.h $(wildcard tests/emu/include/*.h tests/emu/include/*/*.h)
	mkdir -p build
	$(CC) -std=gnu11 -O2 -Wall -Wextra -Werror -Wno-unused-function -Itests/emu/include -o $@ \
		tests/test_app_rolls.c oracle_core.c art.c -lm -no-pie -Wl,--unresolved-symbols=ignore-all

fap:
	ufbt

clean:
	rm -rf build dist

# Render all dice icons to build/dice.pbm for a quick look on a PC
preview:
	mkdir -p build
	$(CC) -std=c11 -Wall -Wextra -Werror -Itests/preview -o build/preview tests/preview/preview.c art.c -lm
	./build/preview 0 14 > build/dice.pbm

# Screen emulator: renders every screen with the firmware's own u8g2 and fonts
FW_TAG ?= 1.5.1
U8G2 = build/fw/lib/u8g2

$(U8G2)/u8g2.h:
	rm -rf build/fw
	git clone -q --depth 1 --branch $(FW_TAG) --filter=blob:none --sparse \
		https://github.com/flipperdevices/flipperzero-firmware build/fw
	git -C build/fw sparse-checkout set lib/u8g2

screens: $(U8G2)/u8g2.h
	mkdir -p build/screens
	$(CC) -std=gnu11 -O1 -Wall -Wextra -Werror -Wno-unused-function -Itests/emu/include -isystem $(U8G2) -o build/emu_screens tests/emu/emu_main.c \
		tests/emu/emu_canvas.c oracle_core.c art.c $(filter-out %glue.c,$(wildcard $(U8G2)/*.c)) \
		-lm -no-pie -Wl,--unresolved-symbols=ignore-all
	./build/emu_screens build/screens
	python3 tests/emu/render.py build/screens 4
