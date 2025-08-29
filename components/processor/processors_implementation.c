#include <malloc.h>
#include <memory.h>
#include "processor.h"
#include "utils/string/string.h"
#include "utils/io/io.h"
#include "components/command_execution//tokenize/tokenize.h"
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
}

int result_print_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du){
}

int execute_processor_chain(const struct array* processor_chain){
}