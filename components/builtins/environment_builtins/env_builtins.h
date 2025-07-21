#pragma once

#include "components/env/env.h"

void print_env(const env* env_);

[[nodiscard]] int export_env(env* env_, const char* name, const char* value);

[[nodiscard]] int unset_env(env* env_, const char* name);