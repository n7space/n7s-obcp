# This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
# The MIT License (MIT)
# Copyright (c) 2026 N7 Space sp. z o.o.
#
# Datapool test Makefile - x86 native build

include ../Common.mk

# ============================================================================
# Test-specific configuration
# ============================================================================

CLEAN_BUILD_DIR_NAME = native-build
BUILD_DIR = $(abspath $(CURDIR))/$(CLEAN_BUILD_DIR_NAME)
CFLAGS = $(COMMON_CFLAGS)

SRC = main.c
SRC += $(COMMON_SRC)

# Place object files in BUILD_DIR, preserving directory structure (no ".." segments)
OBJ = $(foreach s,$(SRC),$(call objpath,$s))

# ============================================================================
# Build rules
# ============================================================================

test: $(PROG)
	./$(PROG)

# Ensure the generated header is created before compiling main.c
$(call objpath,main.c): test_script.h

# Generate per-source object rules (centralized in Common.mk)
$(eval $(call GEN_BUILD_FOR_SRC,$(SRC)))

$(PROG): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ -lm

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(PROG) test_script.mpy test_script.h
