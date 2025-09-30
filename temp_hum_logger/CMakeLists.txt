cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr)
project(temp_hum_logger)

target_sources(app PRIVATE src/main.c src/queue.c src/temp_sensor.c src/humidity_sensor.c src/data_logger.c)
target_include_directories(app PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
