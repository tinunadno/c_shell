#include <unistd.h>
#include "dirs_builtins.h"
#include "utils/file_system_api/fs_api.h"

#define OLD_PWD "OLD_PWD"
#define PWD "PWD"
#define ASSERT_R_CODE(r_code) if(r_code) return r_code;

int change_work_dir(char** args){
    env* env_ = (env*)args[0];
    const char* dest_dir = (const char*)args[1];
    if(!chdir(dest_dir)){
        char* old_pwd;
        int r_code = find_env_from_raw_char(env_, PWD, &old_pwd);
        ASSERT_R_CODE(r_code)
        char* export_env_args[3] = {(char*)&env_, OLD_PWD, old_pwd};
        r_code = export_env(export_env_args);
        ASSERT_R_CODE(r_code)
        export_env_args[1] = PWD;
        export_env_args[2] = (char*)dest_dir;
        return export_env(export_env_args);
    }
    return 1;
}

int show_dirs(char** args){
    env* env_ = (env*)args[0];
    char* pwd;
    int r_code = find_env_from_raw_char(env_, PWD, &pwd);
    ASSERT_R_CODE(r_code)
    struct string tmp = {
            pwd, 0
    };
    quick_ls(&tmp);
    return 0;
}