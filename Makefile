MPY_CROSS_DIR = src/micropython/mpy-cross
SCRIPTS_DIR = scripts

.PHONY: all clean test mpy-cross genhdr

all: test

genhdr:
	@echo "Generating MicroPython headers..."
	@python3 $(SCRIPTS_DIR)/generate_qstrdefs.py

mpy-cross:
	@echo "Building mpy-cross..."
	$(MAKE) -C $(MPY_CROSS_DIR)

test: genhdr mpy-cross
	make -C test test

clean:
	make -C ${MPY_CROSS_DIR} clean
	make -C test clean