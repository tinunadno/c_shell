cmake_minimum_required(VERSION 3.28.3)
set(TARGET_NAME shell_utils)
project(${TARGET_NAME} C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

set(CMAKE_C_STANDARD 11)

set(${TARGET_NAME}_INCLUDES
        execution_rutins/process_executor.h
        string/string.h
        struct_array/struct_array.h
        dynamic_array/dynamic_array.h
        file_system_api/fs_api.h
        file_utils/file_utils.h
        error_handling/errors.h
)

set(${TARGET_NAME}_SOURCES
        execution_rutins/process_executor.c
        string/string.c
        struct_array/struct_array.c
        dynamic_array/dynamic_array.c
        file_system_api/fs_api.c
        file_utils/file_utils.c

)

add_library(${TARGET_NAME}
        ${${TARGET_NAME}_SOURCES}
)

target_include_directories(${TARGET_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)
