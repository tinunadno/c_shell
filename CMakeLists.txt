cmake_minimum_required(VERSION 3.29)
set(TARGET_NAME shell)
project(${TARGET_NAME} C)

set(CMAKE_C_STANDARD 11)

add_executable(${TARGET_NAME} main.c
        utils/execution_rutins/process_executor.h
        utils/execution_rutins/process_executor.c
        utils/string/string.h
        utils/io/io.h
        utils/io/io.c
        utils/string/string.c
        utils/struct_array/struct_array.h
        utils/struct_array/struct_array.c
        components/env/env.h
        utils/dynamic_array/dynamic_array.h
        utils/dynamic_array/dynamic_array.c
        utils/file_system_api/fs_api.h
        utils/file_system_api/fs_api.c
        components/env/env.c
        components/parsing/tokenize/tokenize.c
        components/parsing/tokenize/tokenize.h
        components/processor/processors_implementation.c
        components/processor/processor.h
        components/builtins/environment_builtins/env_builtins.h
        components/builtins/environment_builtins/env_builtins.c
        components/builtins/directories_builtins/dirs_builtins.c
        components/builtins/directories_builtins/dirs_builtins.h
        components/parsing/execution_tree/execution_tree.h
        components/builtins/execute_builtin.c
        components/builtins/execute_builtin.h
        components/parsing/execution_tree/execution_tree.c
        components/parsing/execution_tree/execution_tree_execution.c
        components/parsing/execution_tree/execution_utils/execution_utils.h
        components/parsing/execution_tree/execution_utils/execution_utils.c
        components/parsing/execution_tree/execution_impl/execution_impl.h
        components/parsing/execution_tree/execution_impl/execution_impl.c)

target_include_directories(${TARGET_NAME} PUBLIC
        ${CMAKE_SOURCE_DIR})
