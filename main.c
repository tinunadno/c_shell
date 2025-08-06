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

int i_cmp(const char* a, const char* b){
    return *(int*)a > *(int*)b;
}

int main(int argc, char *argv[], char *envp[]) {


//    env env_;
//    (void)initialize_environment((const char**)envp, &env_);
//    char * test_data = "ls | grep -i asd 2> echo << .cmake";
//    struct string test;
//    (void)create_string_from_zero_terminated(test_data, &test);
//    char** tokenized;
//    (void)tokenize(&test, &tokenized, ' ');
//
//    struct dynamic_array darray;
//
//    (void)build_execution_tree(&env_, (const char**)tokenized, &darray);
//
//    struct execution_node* e_node = (struct execution_node*)darray.data;
//
//    for(int i = 0; i < darray.size; i++){
//        printf("%s\n", e_node->node_exec.data);
//        struct string* arg = e_node->node_args;
//        if(arg == 0){
//            e_node++;
//            continue;
//        }
//        printf("\t");
//        while(arg->data != 0){
//            printf("%s ", arg->data);
//            arg++;
//        }
//        printf("\n");
//        e_node++;
//    }
//    destroy_string(&test);
//    free(tokenized);
//    free_dynamic_array_with_destructor(&darray, (void(*)(char*)) free_execution_node);
//    free_dynamic_array_with_destructor(&env_, (void(*)(char*))destroy_string);

    int test[10] = {
            0, 423948, 3,  3, 5234, 6, 2, 5, 2, 123
    };
    struct dynamic_array arr;
    (void)create_dynamic_array(&arr, 10, sizeof(int));
    arr.size = 10;
    arr.data = (char*)&test;
    (void)sort_dynamic_array(&arr, i_cmp);

    int* asd = (int*)arr.data;
    for(int i = 0; i < arr.size; i++){
        printf("%i\n", *(asd++));
    }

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
