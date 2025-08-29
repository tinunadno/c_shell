#pragma once

#include "utils/string/string.h"
#include "components/env/env.h"
#include "utils/execution_rutins/process_executor.h"

#define CONDITIONAL_TOKEN_MAP_SIZE 8
#define TOKEN_MAP_SIZE 5
#define PARSING_TABLE_SIZE 25
#define COMMAND_ARGS_SPLIT_CHAR ' '
#define COMMAND_SPLIT_CHAR ';'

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

struct parsing_rule {
    enum conditional_token_type operand;
    enum token_type token_l;
    enum token_type token_r;
    enum data_dest_type data_type;
};

extern const struct conditional_token_match_to_char conditional_token_map[];

extern const struct token_match_to_char token_map[];

extern const struct parsing_rule parsing_rules_table[];

[[nodiscard]]int execute_command(env* env_, char* cmd_ref);