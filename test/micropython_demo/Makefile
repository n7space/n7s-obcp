# This file is part of the MicroPython project, http://micropython.org/
# The MIT License (MIT)
# Copyright (c) 2022-2023 Damien P. George
#
# This is a very simple makefile that demonstrates how to build the embed port.
# All it needs to do is build all *.c files in the micropython_embed directory.
# This makefile would be replaced with your custom build system.

SRC_DIR = ../../src
EMBED_DIR = $(SRC_DIR)/micropython_embed
MOD_DIR = $(SRC_DIR)/obcpmods
MOCKS_DIR = ../mocks
PROG = app.out

.PHONY: test clean

CFLAGS += -I.
CFLAGS += -I$(SRC_DIR)
CFLAGS += -I$(EMBED_DIR)
CFLAGS += -I$(EMBED_DIR)/port
CFLAGS += -Wall -Og -fno-common

SRC += main.c
SRC += $(wildcard $(EMBED_DIR)/*/*.c) \
	$(wildcard $(EMBED_DIR)/*/*/*.c) \
	$(wildcard $(MOD_DIR)/*/*.c) \
	$(wildcard $(MOCKS_DIR)/*.c)

OBJ += $(SRC:.c=.o)

test: $(PROG) 
	./$(PROG)

$(PROG): $(OBJ)
	$(CC) -o $@ $^ -lm

clean:
	/bin/rm -f $(OBJ) $(PROG)
