#pragma once

#include "utils/string/string.h"

enum token_type{
    STDOUT_TO_STDIN,
    STDOUT_APPEND,
    PIPE,
    FILE_TO_STDOUT,
    COND_SUCCESS,
    COND_FAIL,
    FILE,
    EXECUTABLE,
    BUILTIN
};

struct execution_node_pair{
    struct execution_node_pair* left;
    struct execution_node_pair* right;
    struct string node_arguments;
};

[[nodiscard]]int build_execution_tree(const struct string* input_command);