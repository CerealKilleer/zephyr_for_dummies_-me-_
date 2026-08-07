if(CONFIG_SAY_HELLO)
    
    # add your file directory
    zephyr_include_directories(.)
    
    # add the source file
    zephyr_library_sources(say_hello.c)

endif()
    
