#include <stdio.h>
#include <malloc.h>
#include <fcntl.h>
#include "components/command_execution/command_execution_impl/execute_command.h"
#include "components/builtins/environment_builtins/env_builtins.h"
#include "utils/file_utils/file_utils.h"
#include "components/command_execution/command_execution_impl/preprocessing/preprocessing.h"

// TODO add docs
// TODO fix *weak strings* (now on stdin and process stdout)
// TODO add null-pointer checks

int main(int argc, char *argv[], char *envp[]) {
    env env_;
    (void)initialize_environment((const char**)envp, &env_);
    const char* cmd = "echo \"aasddsa_${PWD}_asddsa\"";
    char* ret;
    (void)perform_env_substitution(&env_, cmd, &ret);
//    const char* cmd = "ls -lR | grep -i cmake > contents.txt; ls -lR | grep shell > contents_new.txt;"
//                      " contents.txt > contents_merged.txt; contents_new.txt >> contents_merged.txt; contents_merged.txt && echo;"
//                      "echo;echo $PATH;echo; contents_merged.txt > grep -i 18";
//    struct string inp;
//    (void)create_string_from_zero_terminated(cmd, &inp);
//    (void)execute_command(&env_, inp.data);
//    destroy_string(&inp);
    printf("%s", ret);
    free_dynamic_array_with_destructor(&env_, (void(*)(char*)) destroy_string);
    return 0;
}
