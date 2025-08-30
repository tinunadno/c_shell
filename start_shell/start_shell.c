#include <malloc.h>
#include "start_shell.h"
#include "components/user_input/user_input.h"
#include "components/command_execution/command_execution.h"
#include "utils/error_handling/errors.h"

int start_shell(env* env_) {
    char* user_input = "";
    int r_code;
    while(1) {
        r_code = read_user_input(env_, &user_input);
        ASSERT_CRITICAL_D(r_code, return r_code, continue, free(user_input))
        if(compare_zero_terminated("exit", user_input)) {  // im tired, so i'll hardcode it here :D
            free(user_input);
            return 0;
        }
        r_code = execute_command(env_, user_input);
        ASSERT_CRITICAL_D(r_code, return r_code, continue, free(user_input))
        free(user_input);
    }
}