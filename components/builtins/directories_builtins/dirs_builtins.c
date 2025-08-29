#include <unistd.h>
#include "dirs_builtins.h"
#include "utils/file_system_api/fs_api.h"

#define OLD_PWD "OLD_PWD"
#define PWD "PWD"
#define ASSERT_R_CODE(r_code) if(r_code) return r_code;

int change_work_dir(env* env_, const char* args){
    if(args == 0){
        return 1; // TODO add error codes
    }
    if(!chdir(args)){
        char* old_pwd;
        int r_code = find_env_from_raw_char(env_, PWD, &old_pwd);
        ASSERT_R_CODE(r_code)
        r_code = export_env_no_parse(env_, OLD_PWD, old_pwd, 1);
        ASSERT_R_CODE(r_code)
        return export_env_no_parse(env_, PWD, args, 1);
    }
    return 1;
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