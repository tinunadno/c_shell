#include <stdio.h>
#include <malloc.h>
#include <memory.h>
#include "execution_tree.h"
#include "components/builtins/execute_builtin.h"

#define ASSERT_R_CODE(r_code) if(r_code) return r_code;
#define ASSERT_R_CODE_D(r_code, destructor) if(r_code){ destructor; return r_code;}

#define TOKEN_MAP_SIZE 9

struct token_match{
    enum conditional_token_type type;
    const char* token_match;
};

const struct token_match token_map[TOKEN_MAP_SIZE] = {
        {STDOUT_TO_STDIN,              ">"},
        {STDERR_TO_STDIN,              "2>"},
        {STDOUT_NO_ERR_TO_STD_IN,      "1>"},
        {STDOUT_APPEND,                ">>"},
        {PIPE,                         "|"},
        {COND_SUCCESS,                 "&&"},
        {COND_FAIL,                    "||"}
};

enum conditional_token_type is_conditional_token(const char* token_ref){
    for(int i = 0; i < TOKEN_MAP_SIZE; i++){
        if(compare_zero_terminated(token_ref, token_map[i].token_match)) {
            return token_map[i].type;
        }
    }
    return COND_INVALID;
}

[[nodiscard]]int define_non_special_token_type(const env* env_, const char* token_ref, struct string* ret, enum token_type* ret_type) {
    ret->data = 0;
    ret->size = 0;
    int is_built_in = 0;
    int r_code = is_build_in(token_ref, &is_built_in);
    ASSERT_R_CODE(r_code)
    if(is_built_in){
        r_code = create_string_from_zero_terminated(token_ref, ret);
        ASSERT_R_CODE(r_code)
        *ret_type = BUILTIN;
        return 0;
    }

    r_code = check_file_in_pwd(env_, token_ref, ret);
    ASSERT_R_CODE(r_code)
    if(ret->data){
        *ret_type = FILE_;
        return 0;
    }
    r_code = check_if_executable(env_, token_ref, ret);
    ASSERT_R_CODE(r_code)
    if(ret->data){
        *ret_type = EXECUTABLE;
        return 0;
    }
    *ret_type = INVALID;
    return 0;
}

void free_execution_node(struct execution_node* e_node) {
    destroy_string(&e_node->node_exec);
    free(e_node->node_args);
}

struct conditional_token_pos{
    enum conditional_token_type type;
    const char** token_pos;
};

int exec_node_cmp(const char* a, const char* b){
    struct conditional_token_pos* a_ = (struct conditional_token_pos*)a;
    struct conditional_token_pos* b_ = (struct conditional_token_pos*)b;
    int is_a_left = a_->type == STDOUT_TO_STDIN_LEFT || a_->type == STDOUT_TO_STDIN_APPEND_LEFT;
    int is_b_left = b_->type == STDOUT_TO_STDIN_LEFT || b_->type == STDOUT_TO_STDIN_APPEND_LEFT;
    if (is_a_left && !is_b_left){
        return 0;
    } else if (!is_a_left && is_b_left){
        return 1;
    } else {
        if(is_a_left){
            return a_->token_pos < b_->token_pos;
        }
        return a_->token_pos > b_->token_pos;
    }
}

int build_execution_tree(env* env_, const char** input_tokens, struct dynamic_array* execution_tree){
    int r_code = create_dynamic_array(execution_tree, 15, sizeof(struct execution_node));
    ASSERT_R_CODE_D(r_code, free_dynamic_array_with_destructor(execution_tree, (void(*)(char*)) free_execution_node);)
    size_t token_counter = 0;
    enum conditional_token_type c_token_type = COND_INVALID;
    enum token_type current_token_type;
    struct string ex_path;
    const char** token = input_tokens;
    while( *token != 0 ){
        r_code = define_non_special_token_type(env_, *token, &ex_path, &current_token_type);
        ASSERT_R_CODE_D(r_code, free_dynamic_array_with_destructor(execution_tree, (void(*)(char*)) free_execution_node);)
        if(current_token_type == INVALID){
            printf("invalid command, some special token stands before its args\n");
            return 2; // TODO add error codes
        }
        while(c_token_type == COND_INVALID){
            token++;
            token_counter++;
            if(*token == 0){
                break;
            }
            c_token_type = is_conditional_token(*token);
        }
        token_counter--; // it includes command itself
        struct execution_node e_node;
        if(token_counter != 0) {
            e_node.node_args = malloc(sizeof(struct string) * (token_counter + 1));
            if (!e_node.node_args) {
                free_dynamic_array_with_destructor(execution_tree, (void (*)(char *)) free_execution_node);
                return 2; // TODO add error codes
            }
            memcpy(e_node.node_args, token - token_counter, token_counter * sizeof(struct string));
            e_node.node_args[token_counter].data = 0;
            e_node.node_args[token_counter].size = 0;
        }else{
            e_node.node_args = 0;
        }
        e_node.condition_type = c_token_type;
        e_node.node_type = current_token_type;
        e_node.node_exec = ex_path;
        r_code = push_to_dynamic_array(execution_tree, (char*)&e_node);
        ASSERT_R_CODE_D(r_code, free_dynamic_array_with_destructor(execution_tree, (void(*)(char*)) free_execution_node);)
        token_counter = 0;
        c_token_type = COND_INVALID;
        if(*token == 0){
            break;
        }
        token++;
    }
    return 0;
}
