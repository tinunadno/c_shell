#pragma once

#include "utils/string/string.h"
#include "components/env/env.h"

enum conditional_token_type{
    STDOUT_TO_STDIN = 1,
    STDERR_TO_STDIN = 2,
    STDOUT_NO_ERR_TO_STD_IN = 3,
    STDOUT_APPEND = 4,
    PIPE = 5,
    COND_SUCCESS = 6,
    COND_FAIL = 7,
    COND_INVALID = 8
};

enum token_type{
    EXISTING_FILE = 1,
    EXECUTABLE = 2,
    BUILTIN = 3,
    NON_EXISTING_FILE = 4,
    INVALID = 5
};

struct execution_node{
    struct string node_exec;
    char** node_args;
    enum token_type node_type;
    enum conditional_token_type condition_type;
};

void free_execution_node(struct execution_node* e_node);

[[nodiscard]]int build_execution_tree(env* env_, const char** input_tokens, struct dynamic_array* execution_tree);;

[[nodiscard]]int execute_tree(env* env_, const struct dynamic_array* execution_tree);