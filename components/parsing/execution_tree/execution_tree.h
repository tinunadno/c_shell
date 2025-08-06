#pragma once

#include "utils/string/string.h"
#include "components/env/env.h"

enum execution_process_manipulation_token{
    OPEN_BRACKET,
    CLOSED_BRACKET
};

enum conditional_token_type{
    STDOUT_TO_STDIN,
    STDERR_TO_STDIN,
    STDOUT_NO_ERR_TO_STD_IN,
    STDOUT_APPEND,
    PIPE,
    STDOUT_TO_STDIN_LEFT,
    STDOUT_TO_STDIN_APPEND_LEFT,
    COND_SUCCESS,
    COND_FAIL,
    COND_INVALID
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