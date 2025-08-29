// its execution of execution tree :D
#include <stdio.h>
#include <fcntl.h>
#include "execution_tree.h"
#include "utils/execution_rutins/process_executor.h"
#include "utils/file_utils/file_utils.h"

//const struct conditional_token_match_to_char conditional_token_map[CONDITIONAL_TOKEN_MAP_SIZE] = {
//        {STDOUT_TO_FILE,          ">"}, // to str
//        {STDERR_TO_STDIN,         "2>"}, // to pipe (str)
//        {STDOUT_NO_ERR_TO_STD_IN, "1>"}, // to pipe (str)
//        {STDOUT_FILE_APPEND,      ">>"}, // to str
//        {PIPE,                    "|"}, // to pipe
//        {COND_SUCCESS,            "&&"}, // cond
//        {COND_FAIL,               "||"} // cond
//};
#define FULL_CTM_SIZE (CONDITIONAL_TOKEN_MAP_SIZE + 1)

struct condition_token_allowed_output{
    enum conditional_token_type ctt;
    int to_pipe;
    int to_char;
};
struct token_allowed_data_types{
    enum token_type tt;
    int to_pipe;
    int to_char;
};

const struct condition_token_allowed_output condition_allows[FULL_CTM_SIZE] = {
        {STDOUT_TO_FILE,          0, 1},
        {STDERR_TO_STDIN,         1, 1},
        {STDOUT_NO_ERR_TO_STD_IN, 1, 1},
        {STDOUT_FILE_APPEND,      0, 1},
        {PIPE,                    1, 0},
        {COND_SUCCESS,            0, 0},
        {COND_FAIL,               0, 0},
        {COND_INVALID, 0, 0}
};

const struct token_allowed_data_types token_inputs_allows[TOKEN_MAP_SIZE] = {
        {EXISTING_FILE, 1, 1},
        {EXECUTABLE, 1, 0},
        {BUILTIN, 0, 0},
        {NON_EXISTING_FILE, 1, 1},
        {INVALID, 0, 0}
};

const struct token_allowed_data_types token_outputs_allows[TOKEN_MAP_SIZE] = {
        {EXISTING_FILE, 1, 1},
        {EXECUTABLE, 1, 1},
        {BUILTIN, 0, 0},
        {NON_EXISTING_FILE, 0, 0},
        {INVALID, 0, 0}
};

struct execution_output{
    enum data_dest_type ddt;
    int data_fd;
    char* data;
};

[[nodiscard]]int get_node_output_data_type(const struct execution_node* n1, const struct execution_node* n2, enum data_dest_type* ret){
    if(n2 == NULL){
        *ret = NONE;
    }
    const struct token_allowed_data_types* allowed_output = &token_outputs_allows[n1->node_type];
    const struct token_allowed_data_types* allowed_inputs = &token_outputs_allows[n2->node_type];
    const struct condition_token_allowed_output* allowed_pass = &condition_allows[n1->condition_type];
    if(allowed_output->to_pipe && allowed_inputs->to_pipe && allowed_pass->to_pipe){
        *ret = PIPE_DT;
        return 0;
    }
    if(allowed_output->to_char && allowed_inputs->to_char && allowed_pass->to_char){
        *ret = STRING;
        return 0;
    }
    printf("for node of type %s (%s) and %s (%s) condition %s is not allowed!",
           token_map[n1->node_type].token_match, n1->node_exec.data, token_map[n2->node_type].token_match, n2->node_exec.data,
           conditional_token_map[n1->condition_type].token_match);
    return 1; // TODO add error codes
}

[[nodiscard]] int resolve_file_rutins(const struct execution_node* node, const struct execution_output* prev_output,
                                      struct execution_output* next_node){
    if(prev_output->ddt == PIPE_DT){
        if(node->condition_type == STDOUT_FILE_APPEND){
            return append_file_to_file(prev_output->data_fd, node->node_exec.data);
        }
        int fd;
        int r_code = get_fd(node->node_exec.data, &fd, O_RDONLY, 0);
        if(r_code) {return r_code;}
        r_code = copy_file_to_file(prev_output->data_fd, fd);
        if(r_code) {return r_code;}
        return 0;
    }
    if(prev_output->ddt == STRING){
        return write_to_file(node->node_exec.data, prev_output->data,
                             0, (node->condition_type == STDOUT_FILE_APPEND ? 1 : 0));
    }
    if(node->node_type == NON_EXISTING_FILE){
        printf("for node of type %s (%s) condition %s is not allowed!",
               token_map[node->node_type].token_match, node->node_exec.data,
               conditional_token_map[node->condition_type].token_match);
        return 1;
    }
    if(next_node->ddt == PIPE_DT){
        return get_fd(node->node_exec.data, &next_node->data_fd, O_RDONLY, 0);
    }
    printf("for node of type %s (%s) condition %s is not allowed!",
           token_map[node->node_type].token_match, node->node_exec.data,
           conditional_token_map[node->condition_type].token_match);
    return 1; // TODO add error codes
}

[[nodiscard]] int resolve_builtin_rutins(const struct execution_node* node){
    if(node->condition_type != COND_INVALID){
        printf("for node of type %s (%s) condition %s is not allowed!",
               token_map[node->node_type].token_match, node->node_exec.data,
               conditional_token_map[node->condition_type].token_match);
        return 1; // TODO add error codes
    }
    // TODO execute me
    return 0;
}

[[nodiscard]] int resolve_executable_rutins(const struct execution_node* node, const struct execution_output* prev_output,
                                            struct execution_output* next_node) {
    if(prev_output->ddt == STRING){
        printf("for node of type %s (%s) input STRING is not allowed!",
               token_map[node->node_type].token_match, node->node_exec.data);
        return 1;
    }
}

[[nodiscard]] int execute_node(const struct execution_node* node, const struct execution_output* prev_output,
        const struct execution_output* next_node, enum data_dest_type dd_type){
}

int execute_tree(env* env_, const struct dynamic_array* execution_tree){

}