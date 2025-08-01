#include <malloc.h>
#include <memory.h>
#include "processor.h"
#include "utils/string/string.h"
#include "utils/io/io.h"
#include "components/parsing/tokenize/tokenize.h"
#include "utils/execution_rutins/process_executor.h"
#include "utils/file_system_api/fs_api.h"

#define ASSERT_R_CODE(r_code) if(r_code) return r_code;
#define ASSERT_PROC_CODE(actual_code, expected_code) if(actual_code != expected_code) return 5; // TODO add error codes
#define FREE_PROCESSOR_DATA_UNIT(pdu) if(pdu.destructor) pdu.destructor(pdu.proc_data)

int read_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du){
    ASSERT_PROC_CODE(input_du->data_unit_special_code, CHAIN_BEGIN_CODE)
    struct string* std_in = malloc(sizeof(struct string));
    if(!std_in){
        return 1; // TODO add error codes
    }
    int r_code = create_string(4096, std_in, 0);
    ASSERT_R_CODE(r_code)
    r_code = read_std_in_line(std_in, 1);
    ASSERT_R_CODE(r_code)
    output_du->data_unit_special_code = TOKENIZE_CODE;
    output_du->destructor = (void(*)(char*)) destroy_whole_string; // hehe
    output_du->proc_data = (char*)std_in;
    return 0;
}

void free_tokenized_string(char** data){
    free(*data);
    free(data);
}

int tokenize_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du){
    ASSERT_PROC_CODE(input_du->data_unit_special_code, TOKENIZE_CODE)
    char** tokens;
    // here temp stores stdin string copy, then it's tokenized and we get pointer to stdin copy data pointer,
    // and in free_tokenized_string the actual data is freed and then pointer array is freed
    struct string temp;
    int r_code = create_string_from_zero_terminated(((struct string*)input_du->proc_data)->data, &temp);
    ASSERT_R_CODE(r_code)
    r_code = tokenize(&temp, &tokens, ' ');
    ASSERT_R_CODE(r_code)
    output_du->data_unit_special_code = EXECUTOR_CODE;
    output_du->proc_data = (char*)tokens;
    output_du->destructor = (void(*)(char*)) free_tokenized_string;
    return 0;
}

// TODO add environment and all that stuff
struct string path = {
        "/usr/bin/", 10 // i'll just hardcode it 4 till now
};
char* env_data[4] = {
        "PWD=/home/yura",
        "LOGNAME=yura",
        "HOME=/home/yura",
        "USERNAME=yura",
};

int execute_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du){
    ASSERT_PROC_CODE(input_du->data_unit_special_code, EXECUTOR_CODE)
    struct string exec_path;
    struct string exec_name;
    int r_code = create_string_from_zero_terminated(*(char**)(input_du->proc_data), &exec_name);
    ASSERT_R_CODE(r_code)
    r_code = create_string(path.size - 1 + exec_name.size, &exec_path, 0);
    ASSERT_R_CODE(r_code)
    memcpy(exec_path.data, path.data, path.size - 1);
    memcpy(exec_path.data + path.size - 1, exec_name.data, exec_name.size);
    int ret = file_exists(&exec_path, 0);
    if(!ret){
        perror("Command ");
        perror(exec_name.data);
        perror(" not found\n");
    }
    struct process_return* pr_ret = malloc(sizeof(struct process_return));
    if(!pr_ret){
        return 1; // TODO add error codes
    }
    r_code = execute_process(exec_path.data, (char**)input_du->proc_data, env_data, pr_ret);
    ASSERT_R_CODE(r_code)
    destroy_string(&exec_path);
    destroy_string(&exec_name);
    output_du->proc_data = (char*)pr_ret;
    output_du->data_unit_special_code = RESULT_PRINT_CODE;
    output_du->destructor = (void(*)(char*))destruct_process_return;
    return 0;
}

int result_print_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du){
    ASSERT_PROC_CODE(input_du->data_unit_special_code, RESULT_PRINT_CODE)
    printf("PROCESS RETURN CODE: %d\n", ((struct process_return*)input_du->proc_data)->process_exit_code);
    printf("PROCESS STDOUT:\n%s", ((struct process_return*)input_du->proc_data)->process_std_out.data);
    output_du->data_unit_special_code = CHAIN_END_CODE;
    output_du->proc_data = 0;
    output_du->destructor = 0;
    return 0;
}

int execute_processor_chain(const struct array* processor_chain){
    struct processor_data_unit chain_node_input = {
            CHAIN_BEGIN_CODE, 0, 0
    };
    struct processor_data_unit chain_node_output = {
            INVALID_CODE, 0, 0
    };
    struct processors_implementation* pi = (struct processors_implementation*)processor_chain->data;
    for(size_t i = 0; i < processor_chain->array_size; i++){
        int r_code = pi->process(&chain_node_input, &chain_node_output);
        if(r_code){
            printf("NODE WITH CODE %i exited with non zero exit code", chain_node_input.data_unit_special_code);
            FREE_PROCESSOR_DATA_UNIT(chain_node_output);
            FREE_PROCESSOR_DATA_UNIT(chain_node_input);
            return 1; // TODO add error codes
        }
        FREE_PROCESSOR_DATA_UNIT(chain_node_input);
        memcpy(&chain_node_input, &chain_node_output, sizeof(struct processor_data_unit));
        pi++;
    }
    FREE_PROCESSOR_DATA_UNIT(chain_node_output);
    return 0;
}