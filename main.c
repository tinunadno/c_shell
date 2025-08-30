#include "components/command_execution/command_execution.h"

// TODO add docs
// TODO fix *weak strings* (now on stdin and process stdout)
// TODO add null-pointer checks

int main(int argc, char *argv[], char *envp[]) {
    env env_;
    (void)initialize_environment((const char**)envp, &env_);
    const char* cmd = "ls -lR | grep -i cmake > contents.txt; ls -lR | grep shell > contents_new.txt;"
                      " contents.txt > contents_merged.txt; contents_new.txt >> contents_merged.txt; contents_merged.txt && echo;"
                      "echo;echo $PATH;echo; contents_merged.txt > grep -i 18";
//    const char* cmd = "cd ..; ls -l";
    struct string inp;
    (void)create_string_from_zero_terminated(cmd, &inp);
    (void)execute_command(&env_, inp.data);
    destroy_string(&inp);
    free_dynamic_array_with_destructor(&env_, (void(*)(char*)) destroy_string);
    return 0;
}
