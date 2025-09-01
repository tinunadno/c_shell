#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "builtins/environment_builtins/env_builtins.h"

#define ENV_SPECIAL_CHAR '$'
#define ENV_RANGED_BRACKET_OPEN '{'
#define ENV_RANGED_BRACKET_CLOSE '}'
#define COMMAND_ARGS_SPLIT_CHAR ' '
#define COMMAND_SPLIT_CHAR ';'

[[nodiscard]]

int perform_env_substitution(env *env_, const char *cmd, char **ret);

#ifdef __cplusplus
}
#endif
