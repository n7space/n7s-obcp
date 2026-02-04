MPY_CROSS_DIR = src/micropython/mpy-cross

.PHONY: all clean test mpy-cross

all: test

mpy-cross:
	@echo "Building mpy-cross..."
	$(MAKE) -C $(MPY_CROSS_DIR)

test: mpy-cross
	make -C test test

clean:
	make -C ${MPY_CROSS_DIR} clean
	make -C test clean