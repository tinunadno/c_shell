#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "dynamic_array/dynamic_array.h"
#include "string/string.h"

#define ENV_SPLIT '='
#define ENV_CONTENT_SPLIT ':'
#define OVERRIDE_SIGN '~'
#define PATH_NAME "PATH"
#define PWD_NAME "PWD"
static struct string pwd_as_str = {PWD_NAME, 4}; // hehe
#define env struct dynamic_array

[[nodiscard]]

int find_env(const env *environment, const struct string *env_name, struct string *ret);

[[nodiscard]]

int find_env_as_raw_char(const env *environment, const struct string *env_name, char **ret);

[[nodiscard]]

int find_env_from_raw_char(const env *environment, const char *env_name, char **ret);

[[nodiscard]]

int find_env_index(const env *environment, const char *env_name, size_t *ret);

[[nodiscard]]

int initialize_environment(const char *envp[], env *environment);

[[nodiscard]]

int check_if_executable(const env *environment, const char *exec_name, struct string *ret);

[[nodiscard]]

int check_file_in_pwd(const env *environment, const char *exec_name, struct string *ret);

// its a pointer to an array of char* pointers (to char* ret[])
[[nodiscard]]

int get_env_as_char_array(const env *environment, char ***ret);

#ifdef __cplusplus
}
#endif
