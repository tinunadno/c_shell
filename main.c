#include <stdio.h>
#include <malloc.h>
#include <sys/wait.h>
#include "components/env/env.h"
#include "utils/string/string.h"
#include "utils/file_system_api/fs_api.h"
#include "utils/execution_rutins/process_executor.h"
#include "utils/io/io.h"
#include "components/tokenize/tokenize.h"

// TODO add docs

struct string env_data[4] = {
        {"PWD=/home/yura",      15},
        {"LOGNAME=yura", 19},
        {"HOME=/home/yura", 19},
        {"USERNAME=yura", 19},
};

int main(void) {

//    env env_ = {
//            2, 2, sizeof(struct string), (char *) env_data
//    };
//
//    struct string std_in;
//    (void)create_string(4096, &std_in, 0); //! free me
//
//    (void)read_std_in_line(&std_in, 1);

    struct string str;
    (void)create_string_from_zero_terminated("  ls  -l   .   ", &str);
    char** tmp;
    (void)tokenize(&str, &tmp, ' ');

    char** dp = tmp;
    for(;*dp != NULL; dp++){
        printf("%s\n", *dp);
    }

//    char **ret;
//
//    (void) get_env_as_char_array(&env_, &ret);
//
//    char *path = "/usr/bin/ls";
//    char *argv[] = {"ls", ".", NULL};
//
//    struct process_return pr;
//
//    int ret_ = execute_process(path, argv, ret, &pr);
//
//    printf("func_return: %i\n", ret_);
//
//    printf("child_return: %d\n", WEXITSTATUS(pr.process_exit_code));
//    printf("child_stdout: %s\n", pr.process_std_out.data);


    return 0;
}
