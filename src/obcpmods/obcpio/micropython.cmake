# Create an INTERFACE library for our C module.
add_library(usermod_obcpio INTERFACE)

# Add our source files to the lib
target_sources(usermod_obcpio INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/modobcpio.c
)

# Add the current directory as an include directory.
target_include_directories(usermod_obcpio INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}
)

# Link our INTERFACE library to the usermod target.
target_link_libraries(usermod INTERFACE usermod_obcpio)
