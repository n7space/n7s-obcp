MICROPYTHON_TOP = micropython_clone
USER_C_MODULES = obcpmods

# Include the main makefile fragment to build the MicroPython component.
include $(MICROPYTHON_TOP)/ports/embed/embed.mk
