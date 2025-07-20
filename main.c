#include <stdio.h>
#include "components/processor/processor.h"
#include "components/env/env.h"

// TODO add docs
// TODO fix *weak strings* (now on stdin and process stdout)

int main(int argc, char *argv[], char *envp[]) {

    env env_;
    (void)initialize_environment((const char**)envp, &env_);
    struct string* current_env = (struct string*)env_.data;
    for(size_t i = 0; i < env_.size; i++){
        printf("%s\n", current_env++->data);
    }

    char* tmp;
    (void)find_env_from_raw_char(&env_, "PATH", &tmp);

    printf("%s", tmp);

    free_dynamic_array_with_destructor(&env_, (void(*)(char*))destroy_string);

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
