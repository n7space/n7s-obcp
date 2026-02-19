# This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
# The MIT License (MIT)
# Copyright (c) 2026 N7 Space sp. z o.o.
#
# ARM-FREERTOS embedded test Makefile - cross-compilation with QEMU

include ../Common.mk

# ============================================================================
# ARM-specific configuration
# ============================================================================

CLEAN_BUILD_DIR_NAME = arm-build
BUILD_DIR = $(abspath $(CURDIR))/$(CLEAN_BUILD_DIR_NAME)
ACC = arm-none-eabi-gcc

FREERTOS_DIR = ../FreeRTOS-Kernel

FREERTOS_SOURCES = \
$(FREERTOS_DIR)/tasks.c \
$(FREERTOS_DIR)/queue.c \
$(FREERTOS_DIR)/list.c \
$(FREERTOS_DIR)/timers.c \
$(FREERTOS_DIR)/portable/GCC/ARM_CM3/port.c \
$(FREERTOS_DIR)/portable/MemMang/heap_4.c

# Use the ARM cross-compiler for implicit/centralized rules
CC = $(ACC)

# ARM-specific CFLAGS (override common flags)
CFLAGS = -I.
CFLAGS += -I$(FREERTOS_DIR)/include
CFLAGS += -I$(FREERTOS_DIR)/portable/GCC/ARM_CM3
CFLAGS += -I$(UNITY_DIR)
CFLAGS += -I$(SRC_DIR)
CFLAGS += -I$(ENGINE_DIR)
CFLAGS += -I$(EMBED_DIR)
CFLAGS += -I$(EMBED_DIR)/port
CFLAGS += -DOBCP_ENABLE_CONCURRENT_OBCPS
CFLAGS += -Wall -Og -mcpu=cortex-m3 -mthumb -fdata-sections -ffunction-sections

# ARM-specific sources
SRC = main.c
SRC += $(wildcard $(ENGINE_DIR)/*.c)
SRC += $(wildcard $(EMBED_DIR)/*/*.c)
SRC += $(wildcard $(EMBED_DIR)/*/*/*.c)
SRC += $(wildcard $(MOD_DIR)/*/*.c)
SRC += $(wildcard $(MOCKS_DIR)/*.c)
SRC += $(FREERTOS_SOURCES)

# ASM sources
ASM_SOURCES = startup.s

# Helper for ASM object paths
define asmobjpath
$(BUILD_DIR)/$(patsubst %.s,%.o,$(1))
endef

# ASM object files (tracked separately since GEN_BUILD_FOR_SRC rewrites OBJ)
ASM_OBJ = $(foreach s,$(ASM_SOURCES),$(call asmobjpath,$s))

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
	&& cat log.txt | grep "SUCCESS: All values processed correctly!"


# Generate per-source object rules (centralized in Common.mk)
$(eval $(call GEN_BUILD_FOR_SRC,$(SRC)))

# Assembly compilation rule
$(BUILD_DIR)/%.o: %.s $(EMBED_GENHDR)
	@mkdir -p $(dir $@)
	$(ACC) -x assembler-with-cpp $(CFLAGS) -c $< -o $@

$(PROG): $(OBJ) $(ASM_OBJ)
	$(ACC) $(CFLAGS) -o $@ $^ -lm -lc -specs=nano.specs -specs=rdimon.specs -T link.ld -Wl,--gc-sections -lrdimon

clean:
	rm -rf $(BUILD_DIR)
	rm -f $(PROG)
