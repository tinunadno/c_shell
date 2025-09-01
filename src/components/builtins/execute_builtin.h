#pragma once

#ifdef __cplusplus
extern "C" {
#endif


#include "builtins/directories_builtins/dirs_builtins.h"
#include "builtins/environment_builtins/env_builtins.h"
#include "string/string.h"

int is_build_in(const char *exec_name);

[[nodiscard]]

int execute_builtin(const char *exec_name, const char *args, env *env_);

#ifdef __cplusplus
}
#endif
