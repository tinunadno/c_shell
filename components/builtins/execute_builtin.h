#pragma once

#include "directories_builtins/dirs_builtins.h"
#include "environment_builtins/env_builtins.h"
#include "utils/string/string.h"

int is_build_in(const char* exec_name, int* ret);
//TODO fix this garbage
[[nodiscard]] int execute_builtin(const char* exec_name, const char* args, env* env_);