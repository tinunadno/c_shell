#pragma once

#include "components/env/env.h"

[[nodiscard]] int print_env(char** args);

[[nodiscard]] int export_env(char** args);

[[nodiscard]] int unset_env(char** args);