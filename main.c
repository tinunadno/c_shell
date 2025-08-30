#include <stdio.h>
#include <malloc.h>
#include "components/command_execution/command_execution.h"
#include "components/command_execution/command_execution_impl/preprocessing/preprocessing.h"

// TODO add docs
// TODO fix *weak strings* (now on stdin and process stdout)
// TODO add null-pointer checks

int main(int argc, char *argv[], char *envp[]) {
//    env env_;
//    (void)initialize_environment((const char**)envp, &env_);

    env env_;
    (void)create_dynamic_array(&env_, 2, sizeof(struct string));
    env_.size = 2;
    const char* a1 = "PATH=ASD";
    const char* a2 = "PWD=VBN";
    create_string_wrapper_from_zero_terminated(a1, (struct string*)env_.data);
    create_string_wrapper_from_zero_terminated(a2, (struct string*)env_.data + 1);
//    const char* cmd = "ls -lR | grep -i cmake > contents.txt; ls -lR | grep shell > contents_new.txt;"
//                      " contents.txt > contents_merged.txt; contents_new.txt >> contents_merged.txt; contents_merged.txt && echo;"
//                      "echo;echo $PATH;echo; contents_merged.txt > grep -i 18";
////    const char* cmd = "cd ..; ls -l";
//    struct string inp;
//    (void)create_string_from_zero_terminated(cmd, &inp);
//    (void)execute_command(&env_, inp.data);
//    destroy_string(&inp);

    const char* inp = "echo $PATH = PWD = ${PWD";
    char* ret;
    (void)perform_env_substitution(&env_, inp, &ret);

//    printf("%s", ret);
//    free(ret);
//    free_dynamic_array_with_destructor(&env_, (void(*)(char*)) destroy_string);
    free_dynamic_array(&env_);

    return 0;
}
