#include <stdio.h>
#include "execute_builtin.h"
#include "string/string.h"
#include "struct_array/struct_array.h"
#include "builtins/directories_builtins/dirs_builtins.h"
#include "builtins/environment_builtins/env_builtins.h"
#include "error_handling/errors.h"

#define BUILTINS_COUNT 5

static struct string builtins_names_data[BUILTINS_COUNT] = {
        {"penv", 5},
        {"export", 7},
        {"unset", 6},
        {"cd", 3},
        {"dirs", 5},
};

static struct array builtins_names = {
        (char*)&builtins_names_data,
        sizeof(struct string),
        BUILTINS_COUNT
};

static int(*builtin_impl[BUILTINS_COUNT])(env* env_, const char* args)= {
        print_env,
        export_env,
        unset_env,
        change_work_dir,
        show_dirs
};

int is_build_in(const char* exec_name){
    struct string tmp;
    create_string_wrapper_from_zero_terminated((char*)exec_name, &tmp); // it wont be changed
    size_t idx = find_array_match(&builtins_names, (char *)&tmp,
                                  (int (*)(const char *, const char *)) compare_strings);
    if (idx == (size_t)(-1)) {
        return 0;
    }
    return 1;
}

int execute_builtin(const char* exec_name, const char* args, env* env_) {
    struct string tmp;
    create_string_wrapper_from_zero_terminated((char*)exec_name, &tmp); // it wont be changed
    size_t idx = find_array_match(&builtins_names, (char *)&tmp,
                                  (int (*)(const char *, const char *)) compare_strings);
    if (idx == (size_t)(-1)) {
        fprintf(stderr, "can't find builtin with name %s\n", tmp.data);
        return NO_MATCHING_BUILTIN;
    }
    return builtin_impl[idx](env_, args);
}