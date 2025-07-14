#pragma once

#include <stddef.h>

struct string{
    char* data;
    size_t size;
};

[[nodiscard]] int create_string(size_t size, struct string* str, int zero_terminate);

[[nodiscard]] int create_string_from_zero_terminated(const char* src, struct string* dst);

[[nodiscard]] int compare_strings(const struct string* a, const struct string* b); // returns 0 or 1 as false or true

[[nodiscard]] int compare_to_sign(const struct string* a, const struct string* b, char stop_sign);


void destroy_string(struct string* str);