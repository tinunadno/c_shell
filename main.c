#include <stdio.h>
#include <malloc.h>
#include "components/env/env.h"
#include "components/builtins/environment_builtins/env_builtins.h"
#include "utils/execution_rutins/process_executor.h"
#include "components/builtins/directories_builtins/dirs_builtins.h"

// TODO add docs
// TODO fix *weak strings* (now on stdin and process stdout)

int main(int argc, char *argv[], char *envp[]) {

    env env_;
    (void)initialize_environment((const char**)envp, &env_);
//
//
//    (void)export_env(&env_, "AS", "VB");
//
//    (void)export_env(&env_, "PATH", "VB");
//
//    (void) unset_env(&env_, "SHELL");




    (void)change_work_dir(&env_, "/home/yura/Applications");

    print_env(&env_);

    struct process_return pr_ret;

    char* const argv_[4] = {"ls", "-la", ".", NULL};

    char** charr;

    (void)get_env_as_char_array(&env_, &charr);

    (void)execute_process("/usr/bin/ls", argv_, charr, &pr_ret);

    printf("\n\n\n%i", pr_ret.process_exit_code);
    printf("\n%s", pr_ret.process_std_out.data);

    (void)show_dirs(&env_);

    free_dynamic_array_with_destructor(&env_, (void(*)(char*))destroy_string);
    destroy_string(&pr_ret.process_std_out);
    free(charr);

//    struct processors_implementation pc_data[4] = {
//            read_processor,
//            tokenize_processor,
//            execute_processor,
//            result_print_processor,
//    };
//
//    struct array processor_chain = {
//            (char*)&pc_data,
//            sizeof(struct processors_implementation),
//                    4
//    };
//
//    int r_code = execute_processor_chain(&processor_chain);
//
//    printf("shell exited with code %d: ", r_code);

    return 0;
}
