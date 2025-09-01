cmake_minimum_required(VERSION 3.28.3)
set(TARGET_NAME ysh)
project(${TARGET_NAME} C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

set(CMAKE_C_STANDARD 11)

add_compile_definitions("_GNU_SOURCE")

add_subdirectory(utils)
add_subdirectory(components)

add_executable(${TARGET_NAME} main.c
        start_shell/start_shell.h
        start_shell/start_shell.c
)

target_link_libraries(${TARGET_NAME} PRIVATE
        shell_utils
        shell_components
)

target_include_directories(${TARGET_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
