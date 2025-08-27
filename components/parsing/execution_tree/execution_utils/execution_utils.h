#pragma once

#include <stddef.h>

struct mapped_file{
    char* data;
    size_t size;
    int fd;
};

[[nodiscard]]int get_fd(const char* file_name, int* dst);

void close_file_from_fd(int fd);

[[nodiscard]]int read_file(const char* f_name, struct mapped_file* dst);

[[nodiscard]]int close_file_from_ptr(struct mapped_file* file_data);