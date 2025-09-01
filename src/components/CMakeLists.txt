cmake_minimum_required(VERSION 3.28.3)
set(TARGET_NAME shell_components)
project(${TARGET_NAME} C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

set(CMAKE_C_STANDARD 11)

set(${TARGET_NAME}_INCLUDES
        env/env.h
        command_execution/tokenize/tokenize.h
        builtins/environment_builtins/env_builtins.h
        builtins/directories_builtins/dirs_builtins.h
        command_execution/command_execution_impl/execute_command.h
        builtins/execute_builtin.h
        command_execution/command_execution_impl/preprocessing/preprocessing.h
        command_execution/command_execution.h
        user_input/user_input.h
)

set(${TARGET_NAME}_SOURCES
        env/env.c
        command_execution/tokenize/tokenize.c
        builtins/environment_builtins/env_builtins.c
        builtins/directories_builtins/dirs_builtins.c
        builtins/execute_builtin.c
        command_execution/command_execution_impl/execute_command.c
        command_execution/command_execution_impl/token_maps.c
        command_execution/command_execution_impl/preprocessing/preprocessing.c
        user_input/user_input.c
)

add_library(${TARGET_NAME}
        ${${TARGET_NAME}_SOURCES}
)

target_link_libraries(${TARGET_NAME} PRIVATE
        shell_utils
)

target_include_directories(${TARGET_NAME} PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        shell_utils_INCLUDES
)
