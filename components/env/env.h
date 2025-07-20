#pragma once

#include "utils/dynamic_array/dynamic_array.h"
#include "utils/string/string.h"

#define env struct dynamic_array

[[nodiscard]] int find_env(const env* environment, const struct string* env_name, struct string* ret);

// its a pointer to an array of char* pointers (to char* ret[])
[[nodiscard]]int get_env_as_char_array(const env* environment, char*** ret);