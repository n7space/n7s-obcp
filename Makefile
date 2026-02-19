SRC_DIR = src
MPY_CROSS_DIR = $(SRC_DIR)/micropython/mpy-cross
EMBED_DIR = $(SRC_DIR)/micropython_embed
EMBED_BUILD_DIR = $(SRC_DIR)/build-embed
MODS_DIR = $(SRC_DIR)/modifications
PATCHES_DIR = $(SRC_DIR)/patches
MPY_DIR = $(SRC_DIR)/micropython
MPY_CLONE_DIR = $(SRC_DIR)/micropython_clone
FLAT_DIR = $(SRC_DIR)/flat


.PHONY: all clean test mpy-cross embed patches clone flat

all: test

clone:
	@echo "Cloning MicroPython directory..."
	@rm -rf $(MPY_CLONE_DIR)
	@cp -r $(MPY_DIR) $(MPY_CLONE_DIR)
	@echo "Applying modifications to clone..."
	cp $(MODS_DIR)/py/mpstate.h $(MPY_CLONE_DIR)/py/mpstate.h
	cp $(MODS_DIR)/py/mpstate.c $(MPY_CLONE_DIR)/py/mpstate.c
	cp $(MODS_DIR)/py/gc.c $(MPY_CLONE_DIR)/py/gc.c
	cp $(MODS_DIR)/py/runtime.c $(MPY_CLONE_DIR)/py/runtime.c
	cp $(MODS_DIR)/py/builtin.h $(MPY_CLONE_DIR)/py/builtin.h
	cp $(MODS_DIR)/py/makemoduledefs.py $(MPY_CLONE_DIR)/py/makemoduledefs.py
	cp $(MODS_DIR)/py/objmodule.c $(MPY_CLONE_DIR)/py/objmodule.c

embed: clone
	@echo "Generating MicroPython embed port with custom modules..."
	$(MAKE) -C $(SRC_DIR) embed

patches:
	@echo "Generating patches from modifications..."
	@mkdir -p $(PATCHES_DIR)
	diff -u $(MPY_DIR)/py/mpstate.h $(MODS_DIR)/py/mpstate.h > $(PATCHES_DIR)/mpstate.h.patch || true
	diff -u $(MPY_DIR)/py/mpstate.c $(MODS_DIR)/py/mpstate.c > $(PATCHES_DIR)/mpstate.c.patch || true
	diff -u $(MPY_DIR)/py/gc.c $(MODS_DIR)/py/gc.c > $(PATCHES_DIR)/gc.c.patch || true
	diff -u $(MPY_DIR)/py/runtime.c $(MODS_DIR)/py/runtime.c > $(PATCHES_DIR)/runtime.c.patch || true
	diff -u $(MPY_DIR)/py/builtin.h $(MODS_DIR)/py/builtin.h > $(PATCHES_DIR)/builtin.h.patch || true
	diff -u $(MPY_DIR)/py/makemoduledefs.py $(MODS_DIR)/py/makemoduledefs.py > $(PATCHES_DIR)/makemoduledefs.py.patch || true
	diff -u $(MPY_DIR)/py/objmodule.c $(MODS_DIR)/py/objmodule.c > $(PATCHES_DIR)/objmodule.c.patch || true

flat: embed
	@echo "Creating flat directory structure..."
	@rm -rf $(FLAT_DIR)
	@mkdir -p $(FLAT_DIR)
	@echo "Copying all source files to flat directory..."
	@find $(EMBED_DIR) -type f \( -name "*.c" -o -name "*.h" \) -exec cp {} $(FLAT_DIR)/ \;
	@find $(SRC_DIR)/obcp_engine -type f \( -name "*.c" -o -name "*.h" \) -exec cp {} $(FLAT_DIR)/ \;
	@find $(SRC_DIR)/obcp_interface -type f \( -name "*.c" -o -name "*.h" \) -exec cp {} $(FLAT_DIR)/ \;
	@find $(SRC_DIR)/obcpmods -type f \( -name "*.c" -o -name "*.h" \) -exec cp {} $(FLAT_DIR)/ \;
	@cp $(SRC_DIR)/mpconfigport.h $(FLAT_DIR)/
	@echo "Adjusting includes to remove subdirectory references..."
	@for file in $(FLAT_DIR)/*.c $(FLAT_DIR)/*.h; do \
		sed -i 's|#include\s*[<"]py/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
		sed -i 's|#include\s*[<"]extmod/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
		sed -i 's|#include\s*[<"]shared/runtime/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
		sed -i 's|#include\s*[<"]shared/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
		sed -i 's|#include\s*[<"]port/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
		sed -i 's|#include\s*[<"]genhdr/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
		sed -i 's|#include\s*[<"]obcp_engine/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
		sed -i 's|#include\s*[<"]obcp_interface/\([^>"]*\)[>"]|#include "\1"|g' "$$file"; \
	done
	@echo "Adjusting defines to remove subdirectory references..."
	@for file in $(FLAT_DIR)/*.c $(FLAT_DIR)/*.h; do \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"py/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"extmod/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"shared/runtime/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"shared/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"port/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"genhdr/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"obcp_engine/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
		sed -i 's|#define\s*\([A-Za-z_][A-Za-z0-9_]*\)\s*"obcp_interface/\([^"]*\)"|#define \1 "\2"|g' "$$file"; \
	done
	@echo "Flat directory created successfully at $(FLAT_DIR)"

mpy-cross:
	@echo "Building mpy-cross..."
	$(MAKE) -C $(MPY_CROSS_DIR)

test: embed mpy-cross flat
	@echo "Executing tests..."
	$(MAKE) -C test test

clean:
	@echo "Cleaning..."
	$(MAKE) -C ${MPY_CROSS_DIR} clean
	$(MAKE) -C test clean
	rm -rf $(EMBED_DIR)
	rm -rf $(EMBED_BUILD_DIR)
	rm -rf $(PATCHES_DIR)
	rm -rf $(MPY_CLONE_DIR)
	rm -rf $(FLAT_DIR)

