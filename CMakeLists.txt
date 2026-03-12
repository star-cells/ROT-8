cmake_minimum_required(VERSION 3.10)
project(rot8_project)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic")

add_library(rot8 STATIC
    rot8.c
    rot8_io.c
    rot8_error.c
    rot8_mem.c
)

target_include_directories(rot8 PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(test_rot8
    test.c
)

target_link_libraries(test_rot8 rot8)

enable_testing()
add_test(NAME test_rot8 COMMAND test_rot8)