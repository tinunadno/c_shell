#pragma once

#include "components/builtins/environment_builtins/env_builtins.h"

[[nodiscard]] int change_work_dir(env* env_, const char* dest_dir);

[[nodiscard]]int show_dirs(env* env_);