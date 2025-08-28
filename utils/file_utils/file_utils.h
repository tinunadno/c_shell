#pragma once

#include <stddef.h>

struct mapped_file{
    char* data;
    size_t size;
    int fd;
};

[[nodiscard]]int get_fd(const char* file_name, int* dst, int options, int permissions);

void close_file_from_fd(int fd);

[[nodiscard]]int read_file(const char* f_name, struct mapped_file* dst);

[[nodiscard]]int close_file_from_ptr(struct mapped_file* file_data);

[[nodiscard]]int copy_file_to_file(int fd_src, int fd_dst);

[[nodiscard]]int append_file_to_file(int fd_src, const char* fn_dst);

[[nodiscard]]int write_to_file(const char* fn_dst, const char* data, size_t data_size, int append);