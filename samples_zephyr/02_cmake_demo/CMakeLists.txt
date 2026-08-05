# Minimum CMake version
cmake_minimum_required(VERSION 3.20.0)

# Locate the Zephyr RTOS source
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

# Name the project
project(
    hello_world
    VERSION 1.0
    DESCRIPTION "the classic"
    LANGUAGES C 
)

# Include the library (via directory)
add_subdirectory(lib/say_hello)

# Locate the source code for the application
target_sources(app PRIVATE src/main.c)

# link the library say_hello to the application
target_link_libraries(app PRIVATE hello_lib)