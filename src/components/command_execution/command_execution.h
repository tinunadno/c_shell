#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "env/env.h"

[[nodiscard]]

int execute_command(env *env_, const char *cmd_ref);

#ifdef __cplusplus
}
#endif
