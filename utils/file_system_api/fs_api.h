#pragma once

#include "utils/string/string.h"
#include "utils/struct_array/struct_array.h"

enum file_right{
    R = 0b1,
    W = 0b10,
    X = 0b100
};

int file_exists(const struct string* path, int print_reason);

int is_directory(const struct string* path);

[[nodiscard]] int get_directory_content(const struct string* path, struct array* arr);

int check_file_exists_in_directory(const struct string* dir_path, const struct string* f_name);

void quick_ls(const struct string* path);

int check_file_rights(const struct string* path);
