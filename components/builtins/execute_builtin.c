#include "execute_builtin.h"
#include "utils/string/string.h"
#include "utils/struct_array/struct_array.h"
#include "directories_builtins/dirs_builtins.h"
#include "environment_builtins/env_builtins.h"

#define ASSERT_R_CODE(r_code) if(r_code) return r_code;
#define BUILTINS_COUNT 5

static const char* builtins_names_data[BUILTINS_COUNT] = {
    "penv",
    "export",
    "unset",
    "cd",
    "dirs"
};

static const struct array builtins_names = {
        (char*)&builtins_names_data,
        sizeof(char*),
        BUILTINS_COUNT
};

static int(*builtin_impl[BUILTINS_COUNT])(env* env_, const char* args)= {
        print_env,
        export_env,
        unset_env,
        change_work_dir,
        show_dirs
};

int is_build_in(const char* exec_name, int* ret){
    size_t idx = find_array_match(&builtins_names, (char *)exec_name,
                                  (int (*)(const char *, const char *)) compare_zero_terminated);
    if (idx == (size_t)(-1)) {
        return 0;
    }
    return 1;
}

//int execute_builtin(const char* exec_name, const char** args, env* env_) {
//    size_t idx = find_array_match(&builtins_names, (char *)exec_name,
//                                  (int (*)(const char *, const char *)) compare_zero_terminated);
//    if (idx == (size_t)(-1)) {
//        return 1; // TODO add error codes
//    }
//    return builtin_impl[idx](env_, args);
//}