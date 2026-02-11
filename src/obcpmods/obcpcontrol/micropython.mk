# Add the module source file to SRC_USERMOD so it gets scanned for QSTR and module registration
SRC_USERMOD += $(USERMOD_DIR)/modobcpcontrol.c

# Add include directory for obcp_interface headers
CFLAGS_USERMOD += -I$(dir $(USERMOD_DIR))
