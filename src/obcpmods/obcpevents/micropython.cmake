# Create an INTERFACE library for our C module.
add_library(usermod_obcpevents INTERFACE)

# Add our source files to the lib
target_sources(usermod_obcpevents INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/modobcpevents.c
)

# Add the current directory as an include directory.
target_include_directories(usermod_obcpevents INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}
)

# Link our INTERFACE library to the usermod target.
target_link_libraries(usermod INTERFACE usermod_obcpevents)
