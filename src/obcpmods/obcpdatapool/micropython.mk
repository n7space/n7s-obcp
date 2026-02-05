# Add the module source file to SRC_USERMOD so it gets scanned for QSTR and module registration
SRC_USERMOD += $(USERMOD_DIR)/modobcpdatapool.c

# Add include directory for obcp_interface headers (assuming it's at the same level as obcpevents)
CFLAGS_USERMOD += -I$(dir $(USERMOD_DIR))