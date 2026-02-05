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

.PHONY: test clean

# This assumes that mpy-cross is already compiled, which is true if tests are called
# from the top-level makefile
MPY_DIR = ../../src/micropython/mpy-cross/build
MPY = ${MPY_DIR}/mpy-cross
SRC_DIR = ../../src
EMBED_DIR = $(SRC_DIR)/micropython_embed
MOD_DIR = $(SRC_DIR)/obcpmods
MOCKS_DIR = ../mocks
PROG = app.out

CFLAGS += -I.
CFLAGS += -I../unity
CFLAGS += -I$(SRC_DIR)
CFLAGS += -I$(EMBED_DIR)
CFLAGS += -I$(EMBED_DIR)/port
CFLAGS += -Wall -Og -fno-common

SRC += main.c
SRC += ../unity/unity.c
SRC += $(wildcard $(EMBED_DIR)/*/*.c) \
	$(wildcard $(EMBED_DIR)/*/*/*.c) \
	$(wildcard $(MOD_DIR)/*/*.c) \
	$(wildcard $(MOCKS_DIR)/*.c)

OBJ += $(SRC:.c=.o)

test: $(PROG)
	./$(PROG)

# Ensure the generated header is created before compiling main.c (which includes it)
main.o: test_script.h

# Any change in defines requires regeneration of the base library
$(PROG): $(OBJ)
	$(CC) -o $@ $^ -lm

test_script.mpy: test_script.py
	${MPY} test_script.py

test_script.h: test_script.mpy
	xxd -i test_script.mpy > test_script.h

clean:
	rm -f test_script.h
	rm -f test_script.mpy
	rm -f $(OBJ) $(PROG)
