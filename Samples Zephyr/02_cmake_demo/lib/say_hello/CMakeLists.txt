add_library(hello_lib STATIC src/say_hello.c)

target_include_directories(
    hello_lib
    PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Required to set zephyr compile options!!
target_link_libraries(hello_lib PRIVATE zephyr_interface)