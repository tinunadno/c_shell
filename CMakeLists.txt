cmake_minimum_required(VERSION 3.29)
set(TARGET_NAME shell)
project(${TARGET_NAME} C)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g")

set(CMAKE_C_STANDARD 11)

add_compile_definitions("_GNU_SOURCE")

add_executable(${TARGET_NAME} main.c
        utils/execution_rutins/process_executor.h
        utils/execution_rutins/process_executor.c
        utils/string/string.h
        utils/string/string.c
        utils/struct_array/struct_array.h
        utils/struct_array/struct_array.c
        components/env/env.h
        utils/dynamic_array/dynamic_array.h
        utils/dynamic_array/dynamic_array.c
        utils/file_system_api/fs_api.h
        utils/file_system_api/fs_api.c
        components/env/env.c
        components/command_execution/tokenize/tokenize.c
        components/command_execution/tokenize/tokenize.h
        components/builtins/environment_builtins/env_builtins.h
        components/builtins/environment_builtins/env_builtins.c
        components/builtins/directories_builtins/dirs_builtins.c
        components/builtins/directories_builtins/dirs_builtins.h
        components/command_execution/command_execution_impl/execute_command.h
        components/builtins/execute_builtin.c
        components/builtins/execute_builtin.h
        components/command_execution/command_execution_impl/execute_command.c
        utils/file_utils/file_utils.h
        utils/file_utils/file_utils.c
        components/command_execution/command_execution_impl/token_maps.c
        components/command_execution/command_execution_impl/preprocessing/preprocessing.h
        components/command_execution/command_execution_impl/preprocessing/preprocessing.c
        components/command_execution/command_execution.h
        components/user_input/user_input.h
        components/user_input/user_input.c
        start_shell/start_shell.h
        start_shell/start_shell.c
        utils/error_handling/errors.h)

target_include_directories(${TARGET_NAME} PUBLIC
        ${CMAKE_SOURCE_DIR})
