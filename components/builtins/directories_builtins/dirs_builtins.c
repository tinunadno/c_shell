#include <unistd.h>
#include <stdio.h>
#include <linux/limits.h>
#include "dirs_builtins.h"
#include "utils/file_system_api/fs_api.h"
#include "utils/error_handling/errors.h"

#define OLD_PWD "OLD_PWD"
#define PWD "PWD"

int change_work_dir(env* env_, const char* args){
    if(args == 0){
        fprintf(stderr, "Got invalid arguments in change_work_dir function\n");
        return INVALID_MAINTAINER;
    }
    if(!chdir(args)){
        char* old_pwd;
        int r_code = find_env_from_raw_char(env_, PWD, &old_pwd);
        ASSERT_R_CODE(r_code)
        r_code = export_env_no_parse(env_, OLD_PWD, old_pwd, 1);
        ASSERT_R_CODE(r_code)
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof(cwd)) == NULL) {
            return BAD_WORK_DIR;
        }
        return export_env_no_parse(env_, PWD, cwd, 1);
    }
    fprintf(stderr, "Failed to change working directory: %s\n", args);
    return FILE_STUFF;
}

int show_dirs(env* env_, const char* args){
    (void)args;
    char* pwd;
    int r_code = find_env_from_raw_char(env_, PWD, &pwd);
    ASSERT_R_CODE(r_code)
    struct string tmp = {
            pwd, 0
    };
    quick_ls(&tmp);
    return 0;
}