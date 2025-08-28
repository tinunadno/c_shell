#include <stdio.h>
#include <malloc.h>
#include "components/env/env.h"
#include "utils/execution_rutins/process_executor.h"
#include "components/builtins/execute_builtin.h"
#include "components/parsing/execution_tree/execution_tree.h"
#include "components/parsing/tokenize/tokenize.h"

// TODO add docs
// TODO fix *weak strings* (now on stdin and process stdout)
// TODO add null-pointer checks

int main(int argc, char *argv[], char *envp[]) {


    env env_;
    (void)initialize_environment((const char**)envp, &env_);

    struct dynamic_array e_tree;
    char* input = "ls -lR . | grep -i asd > .ninja_deps";
    char** input_tokens;
    struct string tmp;
    (void)create_string_from_zero_terminated(input, &tmp);
    (void)tokenize(&tmp, &input_tokens, ' ');
    (void)build_execution_tree(&env_, (const char**)input_tokens, &e_tree);
    struct execution_node* e_node = (struct execution_node*)e_tree.data;
    for(size_t i = 0; i < e_tree.size; i++){
        printf("%s\n", e_node->node_exec.data);
        const char** e_args = (const char**)e_node->node_args;
        while(e_args != 0 && *e_args != 0){
            printf("\t%s\n", *e_args);
            e_args++;
        }
        printf("%i\n", e_node->node_type);
        printf("%i\n\n", e_node->condition_type);

        e_node++;
    }
    destroy_string(&tmp);
    free(input_tokens);
    free_dynamic_array_with_destructor(&e_tree, (void(*)(char*))free_execution_node);
    free_dynamic_array_with_destructor(&env_, (void(*)(char*))destroy_string);


//
//    char* path = "/home/yura/Applications/clion/clionProjects/shell/test/test";
//    char* argv_[] = {NULL};
//    struct process_input pinp = {
//            .stdin_fd = -1,
//            .stdout = {
//                    .dd_type = PIPE_DT,
//                    .fd = -1
//            },
//            .stderr = {
//                    .dd_type = NONE,
//                    .fd = -1
//            },
//            .merge_output = 1,
//            .exit_code = 0
//    };
//
//    (void)execute_process(path, argv_, envp, &pinp);
//
//    struct process_input pinp_ = {
//            .stdin_fd = pinp.stdout.fd,
//            .stdout = {
//                    .dd_type = NONE,
//                    .data = 0
//            },
//            .stderr = {
//                    .dd_type = NONE,
//                    .data = 0
//            },
//            .merge_output = 1,
//            .exit_code = 0
//    };
//
//    path = "/home/yura/Applications/clion/clionProjects/shell/test/test_";
//
//    (void)execute_process(path, argv_, envp, &pinp_);
//
//    printf("%i", pinp_.exit_code);

//    printf("%s\n", pinp_.stdout.data);
//    printf("%s\n", pinp_.stderr.data);

//
//
//    (void)export_env(&env_, "AS", "VB");
//
//    (void)export_env(&env_, "PATH", "VB");
//
//    (void) unset_env(&env_, "SHELL");



//    char* cd_args[2] = {
//            (char*)&env_,
//            "/home/yura/Applications"
//    };
//    (void) execute_builtin("cd", cd_args);
//
//    char* penv_args[1] = {
//            (char*)&env_
//    };
//
//    (void)execute_builtin("penv", penv_args);
//
//    struct process_return pr_ret;
//
//    char* const argv_[4] = {"ls", "-la", ".", NULL};
//
//    char** charr;
//
//    (void)get_env_as_char_array(&env_, &charr);
//
//    (void)execute_process("/usr/bin/ls", argv_, charr, &pr_ret);
//
//    printf("\n\n\n%i", pr_ret.process_exit_code);
//    printf("\n%s", pr_ret.process_std_out.data);
//
//    char* dirs_args[1] = {
//            (char*)&env_
//    };
//
//    (void)execute_builtin("dirs", dirs_args);
//
//    free_dynamic_array_with_destructor(&env_, (void(*)(char*))destroy_string);
//    destroy_string(&pr_ret.process_std_out);
//    free(charr);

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
