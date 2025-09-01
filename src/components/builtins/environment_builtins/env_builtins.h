#pragma once

#ifdef __cplusplus
extern "C" {
#endif


#include "env/env.h"

[[nodiscard]]

int print_env(env *env_, const char *args);

[[nodiscard]]

int export_env_no_parse(env *env_, const char *name, const char *val, int override);

[[nodiscard]]

int export_env(env *env_, const char *args);

[[nodiscard]]

int unset_env(env *env_, const char *args);

#ifdef __cplusplus
}
#endif
