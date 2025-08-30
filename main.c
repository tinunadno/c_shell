#include <stdio.h>
#include <malloc.h>
#include "components/user_input/user_input.h"
#include "start_shell/start_shell.h"

// TODO add docs
// TODO fix *weak strings* (now on stdin and process stdout)
// TODO add null-pointer checks

int main(int argc, char *argv[], char *envp[]) {
    env env_;
    int r_code = initialize_environment((const char**)envp, &env_);
    if(r_code) {return r_code;}
    r_code = start_shell(&env_);
    free_dynamic_array_with_destructor(&env_, (void(*)(char*)) destroy_string);
    return r_code;
}
