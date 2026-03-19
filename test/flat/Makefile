# This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
# The MIT License (MIT)
# Copyright (c) 2026 N7 Space sp. z o.o.
#
# Test of compilation with a flattened file structure

include ../Common.mk

CLEAN_BUILD_DIR_NAME = native-build
BUILD_DIR = $(abspath $(CURDIR))/$(CLEAN_BUILD_DIR_NAME)
CFLAGS = $(COMMON_CFLAGS) -I$(FLAT_DIR)

# ============================================================================
# Flattened source, test and mocks
# ============================================================================

SRC = main.c
SRC += $(UNITY_DIR)/unity.c
SRC += $(wildcard $(FLAT_DIR)/*.c)
SRC += $(wildcard $(MOCKS_DIR)/*.c)

# ============================================================================
# Build rules
# ============================================================================

test: $(PROG)
	./$(PROG)

# Generate per-source object rules (centralized in Common.mk)
$(eval $(call GEN_BUILD_FOR_SRC,$(SRC)))

$(PROG): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ -lm

clean:
	rm -rf $(BUILD_DIR)
