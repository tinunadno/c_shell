#pragma once

#include "utils/string/string.h"
#include "components/env/env.h"

enum conditional_token_type{
    STDOUT_TO_STDIN = 0,
    STDERR_TO_STDIN = 1,
    STDOUT_NO_ERR_TO_STD_IN = 2,
    STDOUT_APPEND = 3,
    PIPE = 4,
    STDOUT_TO_STDIN_LEFT = 5,
    STDOUT_TO_STDIN_APPEND_LEFT = 6,
    COND_SUCCESS = 7,
    COND_FAIL = 8,
    COND_INVALID = 9
};

enum token_type{
    FILE_,
    EXECUTABLE,
    BUILTIN,
    INVALID
};

struct execution_node{
    struct string node_exec;
    struct string* node_args;
    enum token_type node_type;
    enum conditional_token_type condition_type;
};

void free_execution_node(struct execution_node* e_node);

[[nodiscard]]int build_execution_tree(env* env_, const char** input_tokens, struct dynamic_array* execution_tree);

[[nodiscard]]int execute_tree(env* env_, const struct dynamic_array* execution_tree);