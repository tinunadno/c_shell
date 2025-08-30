#include <unistd.h>
#include <stdio.h>
#include <malloc.h>
#include "user_input.h"
#include "utils/dynamic_array/dynamic_array.h"
#include "utils/error_handling/errors.h"

#define UP '\x1b[A'
#define DOWN '\x1b[B'
#define RIGHT '\x1b{C'
#define LEFT '\x1b{D'
#define BACKSPACE '\x7f'
#define DELETE '\x1b[3~'
#define HOME '\x1b[H'
#define END '\x1b[F'
#define USER_INPUT_END '\n'
#define PWD "PWD"
#define PWD_SIZE_IN_ENV sizeof(PWD)
#define DEFAULT_INPUT_STR_END "$>"

int read_user_input(const env* env_, char** ret){
    size_t idx;
    int r_code = find_env_index(env_, PWD, &idx);
    ASSERT_R_CODE(r_code)
    const struct string* pwd_content = (const struct string*)env_->data + idx;
    write(STDOUT_FILENO, pwd_content->data + PWD_SIZE_IN_ENV, pwd_content->size - 1 - PWD_SIZE_IN_ENV);
    write(STDOUT_FILENO, DEFAULT_INPUT_STR_END, sizeof(DEFAULT_INPUT_STR_END) - 1);
    struct dynamic_array output;
    r_code = create_dynamic_array(&output, 4096, sizeof(char));
    ASSERT_R_CODE(r_code)
    while(1) {
        char c;
        if (read(STDIN_FILENO, &c, 1) != 1) break;
        if(c == USER_INPUT_END) {
            break;
        }
        r_code = push_to_dynamic_array(&output, &c);
        ASSERT_R_CODE_D(r_code, free_dynamic_array(&output))
    }
    char z_term = '\0';
    r_code = push_to_dynamic_array(&output, &z_term);
    ASSERT_R_CODE_D(r_code, free_dynamic_array(&output))
    *ret = output.data;
    return 0;
}