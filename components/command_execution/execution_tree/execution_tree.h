#pragma once

#include "utils/string/string.h"
#include "components/env/env.h"

#define CONDITIONAL_TOKEN_MAP_SIZE 8
#define TOKEN_MAP_SIZE 5

enum conditional_token_type{
    STDOUT_TO_FILE = 0,
    STDERR_TO_STDIN = 1,
    STDOUT_NO_ERR_TO_STD_IN = 2,
    STDOUT_FILE_APPEND = 3,
    PIPE = 4,
    COND_SUCCESS = 5,
    COND_FAIL = 6,
    COND_INVALID = 7
};

enum token_type{
    EXISTING_FILE = 0,
    EXECUTABLE = 1,
    BUILTIN = 2,
    NON_EXISTING_FILE = 3,
    INVALID = 4
};

struct conditional_token_match_to_char{
    enum conditional_token_type type;
    const char* token_match;
};
struct token_match_to_char {
    enum token_type type;
    const char* token_match;
};

const struct conditional_token_match_to_char conditional_token_map[CONDITIONAL_TOKEN_MAP_SIZE] = {
        {STDOUT_TO_FILE,          ">"}, // to str
        {STDERR_TO_STDIN,         "2>"}, // to pipe (str)
        {STDOUT_NO_ERR_TO_STD_IN, "1>"}, // to pipe (str)
        {STDOUT_FILE_APPEND,      ">>"}, // to str
        {PIPE,                    "|"}, // to pipe
        {COND_SUCCESS,            "&&"}, // cond
        {COND_FAIL,               "||"}, // cond
        {COND_INVALID,               "(none)"} // cond
};

const struct token_match_to_char token_map[TOKEN_MAP_SIZE] = {
        {EXISTING_FILE, "EXISTING_FILE"},
        {EXECUTABLE, "EXECUTABLE"},
        {BUILTIN, "BUILTIN"},
        {NON_EXISTING_FILE, "NON_EXISTING_FILE"},
        {INVALID, "(none)"}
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