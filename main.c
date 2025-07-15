#include <stdio.h>
#include <stdlib.h>
#include "components/env/env.h"
#include "utils/string/string.h"
#include "utils/file_system_api/fs_api.h"
#include "utils/execution_rutins/process_executor.h"
#include "utils/io/io.h"

// TODO add docs

struct string env_data[1] = {
        {"PATH$/usr/bin/", 15},
};

struct string path_name = {
        "PATH", 4
};

env env_ = {
        1, 1, sizeof(struct string), (char*)&env_data
};

//[[nodiscard]] int execute_process(const char* path, char* const argv[], struct process_return* pr_ret);

void interpret_command(const struct string* inp){
    struct dynamic_array arr;
    (void)split_string(inp, ' ', &arr);
    struct string path_content;
    (void)find_env(&env_, &path_name, &path_content);
    char* argv[arr.size + 1];
    for(size_t i = 0; i < arr.size; i++){
        argv[i] = ((struct string*)arr.data + i)->data;
    }

    argv[arr.size] = 0;

    struct string exec_path;
    (void)concat_string(&path_content, (struct string*)arr.data, &exec_path);

    int ret = file_exists(&exec_path, 0);

    if(!ret){
        printf("No such file or directory!\n");
    }

    struct process_return pr;

    (void)execute_process(exec_path.data, argv, &pr);

    destroy_string(&path_content);
    destroy_string(&exec_path);
    free_dynamic_array_with_destructor(&arr, (void(*)(char*))destroy_string);
}

int main(void) {

    struct string inp;

    (void)create_string(100, &inp, 0);

    struct string exit_cmd;

    (void)create_string_from_zero_terminated("exit", &exit_cmd);

    (void) read_std_in_line(&inp, 1);

    while(!compare_strings(&inp, &exit_cmd)) {

        (void)interpret_command(&inp);

        (void) read_std_in_line(&inp, 1);

    }

    destroy_string(&inp);
    destroy_string(&exit_cmd);

    return 0;
}
