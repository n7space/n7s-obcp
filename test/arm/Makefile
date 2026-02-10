# This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
# The MIT License (MIT)
# Copyright (c) 2026 N7 Space sp. z o.o.
#
# Original copyright:
# This file is part of the MicroPython project, http://micropython.org/
# The MIT License (MIT)
# Copyright (c) 2022-2023 Damien P. George
#
# This is a very simple makefile that demonstrates how to build the embed port.
# All it needs to do is build all *.c files in the micropython_embed directory.
# This makefile would be replaced with your custom build system.

.PHONY: test clean arm-sources

# This assumes that mpy-cross is already compiled, which is true if tests are called
# from the top-level makefile
MPY_DIR = ../../src/micropython/mpy-cross/build
MPY = ${MPY_DIR}/mpy-cross
SRC_DIR = ../../src
EMBED_DIR = $(SRC_DIR)/micropython_embed
MOD_DIR = $(SRC_DIR)/obcpmods
MOCKS_DIR = ../mocks
PROG = app.out
EMBED_GENHDR = \
	$(EMBED_DIR)/genhdr/qstrdefs.generated.h \
	$(EMBED_DIR)/genhdr/moduledefs.h \
	$(EMBED_DIR)/genhdr/root_pointers.h \
	$(EMBED_DIR)/genhdr/mpversion.h

BUILD_DIR = arm-build

ACC = arm-none-eabi-gcc

# Ensure we start from clean CFLAGS
CFLAGS = -I.
CFLAGS += -I../unity
CFLAGS += -I../../src
CFLAGS += -I$(EMBED_DIR)
CFLAGS += -I$(EMBED_DIR)/port
CFLAGS += -Wall \
	-Og \
	-mcpu=cortex-m3 \
	-mthumb

# Ensure we start from clean SRC
SRC = startup.c main.c syscalls.c
SRC += ../unity/unity.c
SRC += $(wildcard $(EMBED_DIR)/*/*.c) \
	$(wildcard $(EMBED_DIR)/*/*/*.c) \
	$(wildcard $(MOD_DIR)/*/*.c) \
	$(wildcard $(MOCKS_DIR)/*.c)

# Place object files in BUILD_DIR, preserving directory structure
OBJ = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRC))

# Test using QEMU
# Save output to log.txt for inspection
# || true is used to mask QEMU exit code due to internal program execution halt
test: $(PROG)
	rm -f log.txt \
		&& qemu-system-arm \
		-M netduino2 \
		-nographic \
		-semihosting \
		-kernel $(PROG) \
		> log.txt 2>&1 || true \
		&& cat log.txt

# Pattern rule for compiling .c files to .o files in BUILD_DIR
$(BUILD_DIR)/%.o: %.c $(EMBED_GENHDR)
	@mkdir -p $(dir $@)
	$(ACC) $(CFLAGS) -c $< -o $@

# Ensure the generated header is created before compiling main.c (which includes it)
$(BUILD_DIR)/main.o: test_script.h

# Any change in defines requires regeneration of the base library
$(PROG): $(OBJ)
	$(ACC) $(CFLAGS) -o $@ $^ -lm -lc -lgcc -T link.ld

test_script.mpy: test_script.py
	${MPY} test_script.py

test_script.h: test_script.mpy
	xxd -i test_script.mpy > test_script.h

clean:
	rm -f $(PROG) test_script.mpy test_script.h
	rm -rf $(BUILD_DIR)
