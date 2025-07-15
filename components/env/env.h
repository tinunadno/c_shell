#pragma once

#include "utils/dynamic_array/dynamic_array.h"
#include "utils/string/string.h"

#define env struct dynamic_array

const char* find_env(const env* environment, const struct string* env_name);