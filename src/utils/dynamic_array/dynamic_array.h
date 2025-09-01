#pragma once

#ifdef __cplusplus
extern "C" {
#endif


#include <stddef.h>
#include "struct_array/struct_array.h"

struct dynamic_array {
    size_t size;
    size_t capacity;
    int struct_size;
    char *data;
};

[[nodiscard]] int extend_dynamic_array(struct dynamic_array *arr, size_t nu_capacity);

[[nodiscard]] int create_dynamic_array(struct dynamic_array *arr, size_t capacity, int struct_size);

[[nodiscard]] int push_to_dynamic_array(struct dynamic_array *arr, char *data);

[[nodiscard]] int pop_from_dynamic_array(struct dynamic_array *arr);

[[nodiscard]] int cast_dynamic_to_struct_array(struct dynamic_array *src_arr, struct array *dest_arr);

[[nodiscard]] int sort_dynamic_array(struct dynamic_array *arr, int(*is_bigger)(const char *a, const char *b));

void free_dynamic_array(struct dynamic_array *arr);

void free_dynamic_array_with_destructor(struct dynamic_array *arr, void(*destructor)(char *));

#ifdef __cplusplus
}
#endif
