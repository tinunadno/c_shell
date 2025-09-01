#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>


struct array{
    char* data;
    int struct_size;
    size_t array_size;
};

[[nodiscard]]int create_struct_array(size_t array_size, int struct_size, struct array* array);

[[nodiscard]]size_t find_array_match(const struct array* arr, const char* instance, int (*compare)(const char* a, const char* b));

void destroy_struct_array(struct array* array);

void destroy_struct_array_with_destructor(struct array* array, void(*destructor)(char*));

void destroy_struct_array_with_destructor_to_size(struct array* array, void(*destructor)(char*), size_t size);

#ifdef __cplusplus
}
#endif