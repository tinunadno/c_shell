#include <stdio.h>
#include <malloc.h>
#include <sys/wait.h>
#include "components/env/env.h"
#include "utils/string/string.h"
#include "utils/file_system_api/fs_api.h"
#include "utils/execution_rutins/process_executor.h"
#include "utils/io/io.h"

// TODO add docs

struct string env_data[3] = {
        {"PATH=/usr/bin/",      15},
        {"WORKDIR=/home/yura/", 19},
};

int main(void) {

    env env_ = {
            2, 2, sizeof(struct string), (char *) env_data
    };


    char **ret;

    (void) get_env_as_char_array(&env_, &ret);

    char *path = "/usr/bin/ls";
    char *argv[] = {"ls", ".", NULL};

    struct process_return pr;

    int ret_ = execute_process(path, argv, ret, &pr);

    printf("func_return: %i\n", ret_);

    printf("child_return: %d\n", WEXITSTATUS(pr.process_exit_code));
    printf("child_stdout: %s\n", pr.process_std_out.data);


    return 0;
}
