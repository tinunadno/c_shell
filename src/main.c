#include "start_shell/start_shell.h"
#include "error_handling/errors.h"
#include "env/env.h"

// TODO add docs
// TODO add null-pointer checks
// TODO remove fprintf

int main(int argc, char *argv[], char *envp[]) {
    env env_;
    int r_code = initialize_environment((const char**)envp, &env_);
    if(r_code) {return r_code;}
    r_code = start_shell(&env_);
    free_dynamic_array_with_destructor(&env_, (void(*)(char*)) destroy_string);
    return r_code;
}
