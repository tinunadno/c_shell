#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "env/env.h"

[[nodiscard]]

int read_user_input(const env *env_, char **ret);

#ifdef __cplusplus
}
#endif
