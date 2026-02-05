SRC_DIR = src
MPY_CROSS_DIR = $(SRC_DIR)/micropython/mpy-cross
EMBED_DIR = $(SRC_DIR)/micropython_embed
EMBED_BUILD_DIR = $(SRC_DIR)/build-embed


.PHONY: all clean test mpy-cross embed

all: test

embed:
	@echo "Generating MicroPython embed port with custom modules..."
	$(MAKE) -C $(SRC_DIR) embed

mpy-cross:
	@echo "Building mpy-cross..."
	$(MAKE) -C $(MPY_CROSS_DIR)

test: embed mpy-cross
	@echo "Executing tests..."
	$(MAKE) -C test test

clean:
	@echo "Cleaning..."
	$(MAKE) -C ${MPY_CROSS_DIR} clean
	$(MAKE) -C test clean
	rm -rf $(EMBED_DIR)
	rm -rf $(EMBED_BUILD_DIR)

