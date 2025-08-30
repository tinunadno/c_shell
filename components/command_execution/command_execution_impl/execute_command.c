// its execution of execution tree :D
#include <stdio.h>
#include <fcntl.h>
#include <malloc.h>
#include <memory.h>
#include <unistd.h>
#include "execute_command.h"
#include "utils/execution_rutins/process_executor.h"
#include "utils/file_utils/file_utils.h"
#include "components/builtins/execute_builtin.h"
#include "components/command_execution/tokenize/tokenize.h"
#include "components/command_execution/command_execution.h"
#include "components/command_execution/command_execution_impl/preprocessing/preprocessing.h"
#include "utils/error_handling/errors.h"

enum conditional_token_type is_conditional_token(const char* token_ref){
    for(int i = 0; i < CONDITIONAL_TOKEN_MAP_SIZE - 1; i++){ // not including COND_INVALID
        if(compare_zero_terminated(token_ref, conditional_token_map[i].token_match)) {
            return conditional_token_map[i].type;
        }
    }
    return COND_INVALID;
}

[[nodiscard]]int define_non_special_token_type(const env* env_, const char* token_ref, struct string* ret, enum token_type* ret_type) {
    ret->data = 0;
    ret->size = 0;
    int r_code;
    int is_built_in = is_build_in(token_ref);
    if(is_built_in){
        r_code = create_string_from_zero_terminated(token_ref, ret);
        ASSERT_R_CODE(r_code)
        *ret_type = BUILTIN;
        return 0;
    }

    r_code = check_file_in_pwd(env_, token_ref, ret);
    ASSERT_R_CODE(r_code)
    if(ret->data){
        *ret_type = EXISTING_FILE;
        return 0;
    }
    r_code = check_if_executable(env_, token_ref, ret);
    ASSERT_R_CODE(r_code)
    if(ret->data){
        *ret_type = EXECUTABLE;
        return 0;
    }
    *ret_type = NON_EXISTING_FILE;
    return create_string_from_zero_terminated(token_ref, ret);
}

struct node_input {
    const char* exec_name;
    const char** args;
    struct data_destination input_data;
    struct data_destination output_data;
    enum token_type tt;
    enum conditional_token_type prev_ctt;
    enum conditional_token_type next_ctt;
    int exit_code;
    env* env_;
};

[[nodiscard]] int resolve_file_node(struct node_input* ni){
    int r_code;
    if(ni->input_data.dd_type == PIPE_DT) { // means we are writing from file 2 file
        int fd_dst;
        r_code = get_fd(ni->exec_name, &fd_dst, O_WRONLY | O_CREAT |
                        ((ni->prev_ctt == STDOUT_FILE_APPEND) ? 0 : O_TRUNC), 0664);
        ASSERT_R_CODE(r_code)
        r_code = copy_file_to_file(ni->input_data.fd, fd_dst, ni->prev_ctt == STDOUT_FILE_APPEND);
        ASSERT_R_CODE(r_code)
    }
    else if (ni->input_data.dd_type == STRING) { // means we're writing from process
        size_t sz = 0;
        for(const char* ptr = ni->input_data.data; *ptr != '\0'; ptr++){sz++;}
        r_code = write_to_file(ni->exec_name, ni->input_data.data, sz, ni->prev_ctt == STDOUT_FILE_APPEND);
        ASSERT_R_CODE(r_code)
    } else if(ni->tt == NON_EXISTING_FILE){
        fprintf(stderr, "No such file or directory!\n");
        return INVALID_USER_INPUT;
    }
    if(ni->output_data.dd_type == PIPE_DT) {
        r_code = get_fd(ni->exec_name, &ni->output_data.fd, O_RDONLY, 0);
        ASSERT_R_CODE(r_code)
        return 0;
    }
    ni->exit_code = 0;
    if(ni->output_data.dd_type == NONE){
        return 0;
    }
    struct mapped_file mf;
    r_code = read_file(ni->exec_name, &mf);
    ASSERT_R_CODE(r_code)
    write(STDOUT_FILENO, mf.data, mf.size);
    return close_file_from_ptr(&mf);
}

[[nodiscard]] int resolve_builtin_node(struct node_input* ni){
    if(ni->input_data.dd_type != NONE){
        return INVALID_USER_INPUT;
    }
    if(ni->output_data.dd_type != EXIT_CODE_FAIL && ni->output_data.dd_type != EXIT_CODE_SUCCESS && ni->output_data.dd_type != NONE){
        return INVALID_USER_INPUT;
    }
    ni->exit_code = 0;
    return execute_builtin(ni->exec_name, *ni->args, ni->env_);
}

[[nodiscard]] int resolve_executable_node(struct node_input* ni) {
    if(ni->input_data.dd_type == STRING) {
        fprintf(stderr, "executable %s doesn't support STRING input type, check nodes before it!\n", ni->exec_name);
        return INVALID_USER_INPUT; // TODO add error codes
    }
    struct process_input pinp;
    if(ni->input_data.dd_type == PIPE_DT) {
        pinp.stdin_fd = ni->input_data.fd;
    } else {
        pinp.stdin_fd = -1;
    }
    if(ni->next_ctt != STDERR_TO_STDIN && ni->next_ctt != STDOUT_NO_ERR_TO_STD_IN){
        pinp.merge_output = 1;
    } else {
        pinp.merge_output = 0;
    }
    pinp.stderr.dd_type = ni->output_data.dd_type;
    pinp.stdout.dd_type = ni->output_data.dd_type;
    int r_code;
    char** envp;
    r_code = get_env_as_char_array(ni->env_, &envp);
    ASSERT_R_CODE(r_code)
    r_code = execute_process(ni->exec_name, (char** const)ni->args, envp, &pinp);
    free(envp);
    ASSERT_R_CODE(r_code)
    int read_stderr = ni->next_ctt == STDOUT_NO_ERR_TO_STD_IN;
    if(ni->output_data.dd_type == STRING){
        if(read_stderr) {
            ni->output_data.data = pinp.stderr.data;
        } else {
            ni->output_data.data = pinp.stdout.data;
        }
        return 0;
    }
    if(ni->output_data.dd_type == PIPE_DT) {
        if(read_stderr) {
            ni->output_data.fd = pinp.stderr.fd;
        } else {
            ni->output_data.fd = pinp.stdout.fd;
        }
        return 0;
    }
    if(ni->output_data.dd_type != NONE) {
        ni->exit_code = pinp.exit_code;
    }
    return 0;
}

struct node_name_and_args{
    const char* name;
    const char** args;
    size_t arg_count;
};

[[nodiscard]]int read_node(const char** input_tokens, struct node_name_and_args* ret){
    ret->name = *input_tokens;
    size_t args_count = 0;
    enum conditional_token_type ctt;
    const char** token = input_tokens + 1;
    while(*token != 0){
        ctt = is_conditional_token(*token);
        if(ctt != COND_INVALID){
            break;
        }
        token++;
        args_count++;
    }
    ret->name = *input_tokens;
    ret->arg_count = args_count;
    ret->args = malloc((args_count + 2) * sizeof(char*));
    if(!ret->args){
        return SHELL_ENOMEM;
    }
    memcpy(ret->args + 1, input_tokens + 1, args_count * sizeof(char*));
    *ret->args = *input_tokens; // setting exec_name
    *(ret->args + args_count + 1) = 0;
    return 0;
}

enum data_dest_type get_nodes_data_type(enum conditional_token_type operand, enum token_type token_l, enum token_type token_r){
    for(size_t i = 0; i < PARSING_TABLE_SIZE; i++){
        const struct parsing_rule* pr = &parsing_rules_table[i];
        if(pr->operand == operand && pr->token_l == token_l && pr->token_r == token_r) {
            return pr->data_type;
        }
    }
    return NONE;
}

[[nodiscard]]int execute_node(struct node_input* ni){
    switch (ni->tt) {
        case EXISTING_FILE:
        case NON_EXISTING_FILE: {
            ni->args++; // removing name from args
            int r_code = resolve_file_node(ni);
            ni->args--;
            return r_code;
        }
        case EXECUTABLE: {
            return resolve_executable_node(ni);
        }
        case BUILTIN: {
            ni->args++; // removing name from args
            int r_code = resolve_builtin_node(ni);
            ni->args--;
            return r_code;
        }
        case INVALID: {
            fprintf(stderr, "Got some unresolvable token\n");
            return INVALID_USER_INPUT;
        }
    }
    fprintf(stderr, "Got some unresolvable token\n");
    return INVALID_USER_INPUT;
}

[[nodiscard]]int execute_command_from_tokenized(env* env_, const char** input_tokens) {
    if(input_tokens == 0 || *input_tokens == 0){
        fprintf(stderr, "Got empty command\n");
        return INVALID_USER_INPUT;
    }
    const char** token = input_tokens;
    struct node_input ni = {
            0, 0,
            {
                    .dd_type = NONE,
                    .data = 0
            },
            {
                    .dd_type = NONE,
                    .data = 0
            },
            INVALID,
            COND_INVALID,
            COND_INVALID,
            0,
            env_
    };
    struct node_name_and_args curr_node;
    struct node_name_and_args next_node;
    const char** current_operator;
    int running = 1;
    int r_code = read_node(token, &curr_node);
    ASSERT_R_CODE(r_code)
    enum token_type cur_type;
    enum token_type next_type;
    struct string cur_executable;
    struct string next_executable;
    r_code = define_non_special_token_type(env_, curr_node.name, &cur_executable, &cur_type);
    ASSERT_R_CODE_D(r_code, free(curr_node.args);)
    while(running){
        current_operator = token + curr_node.arg_count + 1; // including name
        token += curr_node.arg_count + 2;
        enum conditional_token_type ctt = COND_INVALID;
        if(*current_operator != 0) {
            ctt = is_conditional_token(*current_operator);
        }
        enum data_dest_type ddt;
        if(*current_operator != 0) {
            r_code = read_node(token, &next_node);
            ASSERT_R_CODE_D(r_code, free(curr_node.args); free(next_node.args);)
            r_code = define_non_special_token_type(env_, next_node.name, &next_executable, &next_type);
            ASSERT_R_CODE_D(r_code, free(curr_node.args); free(next_node.args); destroy_string(&cur_executable);)
            ddt = get_nodes_data_type(ctt, cur_type, next_type);
            if (ddt == NONE) {
                fprintf(stderr, "operator %s doesn't supported for %s ans %s\n",
                        *current_operator, cur_executable.data, next_executable.data);
                free(curr_node.args);
                free(next_node.args);
                destroy_string(&cur_executable);
                destroy_string(&next_executable);
                return INVALID_USER_INPUT;
            }
        } else {
            ddt = NONE;
        }
        if(ni.input_data.dd_type == PIPE_DT){
            close(ni.input_data.fd);
        }
        if(ni.input_data.dd_type == STRING){
            free(ni.input_data.data);
        }
        ni.input_data.dd_type = ni.output_data.dd_type;
        if(ni.input_data.dd_type == PIPE_DT){
            ni.input_data.fd = ni.output_data.fd;
        }
        if(ni.input_data.dd_type == STRING){
            ni.input_data.data = ni.output_data.data;
        }
        ni.output_data.dd_type = ddt;
        ni.exec_name = cur_executable.data;
        ni.args = curr_node.args;
        ni.tt = cur_type;
        ni.prev_ctt = ni.next_ctt;
        ni.next_ctt = ctt;
        r_code = execute_node(&ni);
        ASSERT_R_CODE_D(r_code, free(curr_node.args); if (*current_operator != 0){free(next_node.args);}
                        destroy_string(&cur_executable);if(*current_operator != 0){destroy_string(&next_executable);})
        free(curr_node.args);
        destroy_string(&cur_executable);
        curr_node.name = next_node.name;
        curr_node.args = next_node.args;
        curr_node.arg_count = next_node.arg_count;
        cur_executable.data = next_executable.data;
        cur_executable.size = next_executable.size;
        cur_type = next_type;
        if(ddt == EXIT_CODE_SUCCESS) {
            running = ni.exit_code == 0;
        }
        if(ddt == EXIT_CODE_FAIL){
            running = ni.exit_code != 0;
        }
        if(*current_operator == 0){
            break;
        }
    }
    if(ni.input_data.dd_type == PIPE_DT){
        close(ni.input_data.fd);
    }
    if(ni.input_data.dd_type == STRING){
        free(ni.input_data.data);
    }
    return 0;
}

int execute_command(env* env_, const char* cmd_ref){
    char* cmd_substituted;
    int r_code = perform_env_substitution(env_, cmd_ref, &cmd_substituted);
    ASSERT_R_CODE(r_code)
    char** tokenized_different_commands;
    struct string total_wrapper;
    create_string_wrapper_from_zero_terminated(cmd_substituted, &total_wrapper);
    r_code = tokenize(&total_wrapper, &tokenized_different_commands, COMMAND_SPLIT_CHAR);
    ASSERT_R_CODE_D(r_code, free(cmd_substituted);)
    for(char** command = tokenized_different_commands; *command != 0; command++) {
        char **tokenized;
        struct string wrapper;
        create_string_wrapper_from_zero_terminated(*command, &wrapper);
        r_code = tokenize(&wrapper, &tokenized, COMMAND_ARGS_SPLIT_CHAR);
        ASSERT_CRITICAL(r_code, return r_code, continue)
        r_code = execute_command_from_tokenized(env_, (const char **) tokenized);
        free(tokenized);
        ASSERT_CRITICAL(r_code, return r_code, continue)
    }
    free(cmd_substituted);
    free(tokenized_different_commands);
    return r_code;
}