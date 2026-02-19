# This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
# The MIT License (MIT)
# Copyright (c) 2026 N7 Space sp. z o.o.
#
# Common Makefile definitions for test targets.
# File is based on the example from MicroPython embed port
# Original copyright:
# This file is part of the MicroPython project, http://micropython.org/
# The MIT License (MIT)
# Copyright (c) 2022-2023 Damien P. George

# ============================================================================
# Path definitions (relative to each test subdirectory)
# ============================================================================

# This assumes that mpy-cross is already compiled, which is true if tests are
# called from the top-level makefile
MPY_DIR = ../../src/micropython/mpy-cross/build
MPY = $(MPY_DIR)/mpy-cross
SRC_DIR = ../../src
EMBED_DIR = $(SRC_DIR)/micropython_embed
ENGINE_DIR = $(SRC_DIR)/obcp_engine
MOD_DIR = $(SRC_DIR)/obcpmods
MOCKS_DIR = ../mocks
UNITY_DIR = ../unity
FLAT_DIR = $(SRC_DIR)/flat

# Default output program name
PROG ?= app.out

# Generated headers that trigger rebuilds
EMBED_GENHDR = \
	$(EMBED_DIR)/genhdr/qstrdefs.generated.h \
	$(EMBED_DIR)/genhdr/moduledefs.h \
	$(EMBED_DIR)/genhdr/root_pointers.h \
	$(EMBED_DIR)/genhdr/mpversion.h

# If the embedded output directory doesn't exist yet, run the src embed target
# to populate `$(SRC_DIR)/micropython_embed` (this runs the micropython_embed.mk
# logic which generates the genhdr files). This ensures the generated headers
# exist before compiling tests.
$(EMBED_GENHDR):
	$(MAKE) -C $(SRC_DIR) embed

# ============================================================================
# Common CFLAGS (can be extended per-test)
# ============================================================================

COMMON_CFLAGS = -I.
COMMON_CFLAGS += -I$(ENGINE_DIR)
COMMON_CFLAGS += -I$(UNITY_DIR)
COMMON_CFLAGS += -I$(SRC_DIR)
COMMON_CFLAGS += -I$(EMBED_DIR)
COMMON_CFLAGS += -I$(EMBED_DIR)/port
COMMON_CFLAGS += -Wall -Og -fno-common

# Default BUILD_DIR is per-test, absolute, and can be overridden by sub-makefiles.
# Sub-makefiles should set `BUILD_DIR` if they want a custom name (eg. native-build
# or arm-build). If not set, tests will use `build` under the test subdirectory.
BUILD_DIR ?= $(abspath $(CURDIR))/build

# Helper: convert a source path to an object path under BUILD_DIR by removing
# any leading "../" segments (so ../../src/... -> BUILD_DIR/src/...).
# Usage: $(call objpath,relative/path/to/file.c)
define objpath
$(BUILD_DIR)/$(subst ../,,$(patsubst %.c,%.o,$(1)))
endef

# ---------------------------------------------------------------------------
# Generic rule generator
# Call from a sub-makefile after setting `BUILD_DIR` and `SRC` as:
#   $(eval $(call GEN_BUILD_FOR_SRC,$(SRC)))
# This will set `OBJ` and generate per-source object build rules under
# the absolute `$(BUILD_DIR)` for each source in `SRC`.
# ---------------------------------------------------------------------------
define make_obj_rule
$(1): $(2) $(EMBED_GENHDR)
	@mkdir -p $(dir $(1))
	$(CC) $(CFLAGS) -c $(2) -o $(1)
endef

define GEN_BUILD_FOR_SRC
OBJ := $(foreach s,$(1),$(call objpath,$(s)))
$(foreach s,$(1), \
  $(eval o := $(call objpath,$(s))) \
  $(eval $(call make_obj_rule,$(o),$(s))) \
)
endef

# ============================================================================
# Common source files (can be extended per-test)
# ============================================================================

COMMON_SRC = $(UNITY_DIR)/unity.c
COMMON_SRC += $(wildcard $(ENGINE_DIR)/*.c)
COMMON_SRC += $(wildcard $(EMBED_DIR)/*/*.c)
COMMON_SRC += $(wildcard $(EMBED_DIR)/*/*/*.c)
COMMON_SRC += $(wildcard $(MOD_DIR)/*/*.c)
COMMON_SRC += $(wildcard $(MOCKS_DIR)/*.c)

# ============================================================================
# MPY compilation rules
# ============================================================================

test_script.mpy: test_script.py
	$(MPY) test_script.py

test_script.h: test_script.mpy
	xxd -i test_script.mpy > test_script.h

# ============================================================================
# Common phony targets
# ============================================================================

.PHONY: test clean
