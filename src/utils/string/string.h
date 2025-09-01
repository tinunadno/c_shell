#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include "dynamic_array/dynamic_array.h"

struct string{
    char* data;
    size_t size;
};

[[nodiscard]] int create_string(size_t size, struct string* str, int zero_terminate);

[[nodiscard]] int create_string_from_zero_terminated(const char* src, struct string* dst);

void create_string_wrapper_from_zero_terminated(char* src, struct string* dst);

[[nodiscard]] int compare_strings(const struct string* a, const struct string* b); // returns 0 or 1 as false or true

int compare_to_sign(const struct string* a, const struct string* b, const char stop_sign, size_t* ret);

[[nodiscard]]int split_string(const struct string* str, char sign, struct dynamic_array* ret);

[[nodiscard]]int concat_string(const struct string* str1, const struct string* str2, struct string* ret);

//! returns amuont of replaced chars
size_t replace_char(struct string* str, char replaced, char replacement);

size_t find_char(const struct string* str, char sign);

size_t sizeof_zero_terminated(const char* str);

[[nodiscard]]int copy_zero_to_zero(const char* a, char** b);

[[nodiscard]]int split_to_non_freed_able(const char* origin, struct dynamic_array* ret, char split_sign);

int is_zero_terminated(const struct string* str);

int compare_zero_terminated(const char* a, const char* b);

int compare_zero_terminated_and_len(const char* a, const char* b, size_t size);

void destroy_string(struct string* str);

void destroy_whole_string(struct string* str);

#ifdef __cplusplus
}
#endif