#include "execution_tree.h"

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