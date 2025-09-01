#pragma once

#ifdef __cplusplus
extern "C" {
#endif


#include "string/string.h"
#include "struct_array/struct_array.h"

enum file_right {
    R = 0b1,
    W = 0b10,
    X = 0b100
};

int file_exists(const struct string *path, int print_reason);

[[nodiscard]]

int is_directory(const struct string *path, int *ret);

[[nodiscard]]

int get_directory_content(const struct string *path, struct array *arr);

[[nodiscard]]

int check_file_exists_in_directory(const struct string *dir_path, const struct string *f_name, int *ret,
                                   struct string *path);

void quick_ls(const struct string *path);

int check_file_rights(const struct string *path);


#ifdef __cplusplus
}
#endif
