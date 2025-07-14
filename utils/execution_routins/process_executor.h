#pragma once

#include "../string/string.h"

struct process_return{
    int process_exit_code;
    struct string process_std_out;
};

[[nodiscard]] int execute_process(const char* path, char* const argv[], struct process_return* pr_ret);