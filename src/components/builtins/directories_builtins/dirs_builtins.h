#pragma once

#ifdef __cplusplus
extern "C" {
#endif


#include "builtins/environment_builtins/env_builtins.h"

[[nodiscard]]

int change_work_dir(env *env_, const char *args);

[[nodiscard]]

int show_dirs(env *env_, const char *args);


#ifdef __cplusplus
}
#endif
