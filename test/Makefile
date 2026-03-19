# This file is part of N7S CFDP project, https://github.com/n7space/n7s-obcp
# The MIT License (MIT)
# Copyright (c) 2026 N7 Space sp. z o.o.
#
# Top-level test Makefile - runs all tests
# Note: ARM tests require cross-compiler and QEMU

# List of test directories
TEST_DIRS = events datapool packets time control io arm arm-freertos flat

.PHONY: all clean test $(TEST_DIRS)

all: test

clean:
	@for dir in $(TEST_DIRS); do \
		echo "Cleaning $$dir..."; \
		$(MAKE) -C $$dir clean; \
	done

test:
	@for dir in $(TEST_DIRS); do \
		echo "Testing $$dir..."; \
		$(MAKE) -C $$dir test; \
	done
