#pragma once

#include "utils/dynamic_array/dynamic_array.h"
#include "utils/string/string.h"

#define ENV_SPLIT '='
#define env struct dynamic_array

[[nodiscard]] int find_env(const env* environment, const struct string* env_name, struct string* ret);

[[nodiscard]] int find_env_as_raw_char(const env* environment, const struct string* env_name, char** ret);

[[nodiscard]] int find_env_from_raw_char(const env* environment, const char* env_name, char** ret);

[[nodiscard]] int find_env_index(const env* environment, const char* env_name, size_t* ret);

[[nodiscard]] int initialize_environment(const char* envp[], env* environment);


// its a pointer to an array of char* pointers (to char* ret[])
[[nodiscard]]int get_env_as_char_array(const env* environment, char*** ret);