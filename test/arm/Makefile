# This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
# The MIT License (MIT)
# Copyright (c) 2026 N7 Space sp. z o.o.
#
# ARM embedded test Makefile - cross-compilation with QEMU

include ../Common.mk

# ============================================================================
# ARM-specific configuration
# ============================================================================

CLEAN_BUILD_DIR_NAME = arm-build
BUILD_DIR = $(abspath $(CURDIR))/$(CLEAN_BUILD_DIR_NAME)
ACC = arm-none-eabi-gcc

# Use the ARM cross-compiler for implicit/centralized rules
CC = $(ACC)

# ARM-specific CFLAGS (override common flags)
CFLAGS = -I.
CFLAGS += -I$(UNITY_DIR)
CFLAGS += -I$(SRC_DIR)
CFLAGS += -I$(EMBED_DIR)
CFLAGS += -I$(EMBED_DIR)/port
CFLAGS += -Wall -Og -mcpu=cortex-m3 -mthumb

# ARM-specific sources
SRC = startup.c main.c syscalls.c
SRC += $(UNITY_DIR)/unity.c
SRC += $(wildcard $(EMBED_DIR)/*/*.c)
SRC += $(wildcard $(EMBED_DIR)/*/*/*.c)
SRC += $(wildcard $(MOD_DIR)/*/*.c)
SRC += $(wildcard $(MOCKS_DIR)/*.c)

# Place object files in BUILD_DIR, preserving directory structure (no ".." segments)
OBJ = $(foreach s,$(SRC),$(call objpath,$s))

# ============================================================================
# Build rules
# ============================================================================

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
	&& cat log.txt \
	&& cat log.txt | grep "0 Failures"


# Ensure the generated header is created before compiling main.c
$(call objpath,main.c): test_script.h

# Generate per-source object rules (centralized in Common.mk)
$(eval $(call GEN_BUILD_FOR_SRC,$(SRC)))

$(PROG): $(OBJ)
	$(ACC) $(CFLAGS) -o $@ $^ -lm -lc -lgcc -T link.ld

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(PROG) test_script.mpy test_script.h
