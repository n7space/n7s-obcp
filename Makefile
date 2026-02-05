MPY_CROSS_DIR = src/micropython/mpy-cross
SCRIPTS_DIR = scripts
EMBED_DIR = src/micropython_embed

.PHONY: all clean test mpy-cross generate-embed-port

all: test

generate-embed-port:
	@echo "Generating MicroPython embed port with custom modules..."
	@python3 $(SCRIPTS_DIR)/generate_embed_port.py

mpy-cross:
	@echo "Building mpy-cross..."
	$(MAKE) -C $(MPY_CROSS_DIR)

test: generate-embed-port mpy-cross
	make -C test test

clean:
	make -C ${MPY_CROSS_DIR} clean
	make -C test clean

clean-embed:
	rm -rf $(EMBED_DIR)

.PHONY: clean-embed
	make -C test clean