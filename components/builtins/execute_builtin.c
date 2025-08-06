#include "execute_builtin.h"
#include "utils/string/string.h"
#include "utils/struct_array/struct_array.h"
#include "directories_builtins/dirs_builtins.h"
#include "environment_builtins/env_builtins.h"

#define ASSERT_R_CODE(r_code) if(r_code) return r_code;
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

int (*builtins_executables[BUILTINS_COUNT])(char**)= {
        print_env,
        export_env,
        unset_env,
        change_work_dir,
        show_dirs
};

int is_build_in(const char* exec_name, int* ret) {
    struct string temp;
    int r_code = create_string_from_zero_terminated(exec_name, &temp);
    ASSERT_R_CODE(r_code)
    size_t idx = find_array_match(&builtins_names, (char*)&temp, (int (*)(const char*, const char*))compare_strings);
    if(idx != (size_t)(-1)){
        *ret = 1;
        destroy_string(&temp);
        return 0;
    }
    destroy_string(&temp);
    return 0;
}

//! first argument must be env pointer
int execute_builtin(const char* exec_name, char** args) {
    struct string temp;
    int r_code = create_string_from_zero_terminated(exec_name, &temp);
    ASSERT_R_CODE(r_code)
    size_t idx = find_array_match(&builtins_names, (char *) &temp,
                                  (int (*)(const char *, const char *)) compare_strings);
    if (idx == (size_t)(-1)) {
        return 1; // TODO add error codes
    }
    for (int i = 0; i < BUILTINS_COUNT; i++){
        if (compare_strings(&temp, &builtins_names_data[i])) {
            return builtins_executables[i](args);
        }
    }
    return -1; // TODO add error codes
}