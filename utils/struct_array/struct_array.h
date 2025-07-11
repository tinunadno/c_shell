#pragma once

#include <stddef.h>

#define compare_func int(*)(const char*, const char*)

struct array{
    char* data;
    int struct_size;
    size_t array_size;
};

[[nodiscard]]int create_struct_array(size_t array_size, int struct_size, struct array* array);

[[nodiscard]]size_t find_array_match(const struct array* arr, const char* instance, int (*compare)(const char* a, const char* b));

void destroy_struct_array(struct array* array);