#pragma once

#include <stddef.h>

struct dynamic_array{
    size_t size;
    size_t capacity;
    char** data;
};

[[nodiscard]] int extend( struct dynamic_array* arr, size_t nu_capacity);

[[nodiscard]] int create_dynamic_array(struct dynamic_array* arr, size_t capacity);

[[nodiscard]] int push(struct dynamic_array* arr, char* data);

[[nodiscard]] int pop(struct dynamic_array* arr);

[[nodiscard]] int get(const struct dynamic_array* arr, size_t index, char** data);

[[nodiscard]] int set(const struct dynamic_array* arr, size_t index, char* data);

void free_dynamic_array(struct dynamic_array* arr, int free_stuff_inside);