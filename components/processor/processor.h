#pragma once

#include <stdint-gcc.h>
#include "utils/struct_array/struct_array.h"

struct processor_data_unit{
    uint32_t data_unit_special_code;
    char* proc_data;
    void (*destructor)(char* proc_data);
};

enum processors_special_codes{
    CHAIN_BEGIN_CODE = 0x0,
    TOKENIZE_CODE = 0xF,
    EXECUTOR_CODE = 0xF0,
    RESULT_PRINT_CODE = 0xF00,
    CHAIN_END_CODE = 0xF000,
    INVALID_CODE = 0xFF
};

struct processors_implementation{
    [[nodiscard]]int(*process)(const struct processor_data_unit* input_du, struct processor_data_unit* output_du);
};

[[nodiscard]] int read_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du);

[[nodiscard]] int tokenize_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du);

[[nodiscard]] int execute_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du);

[[nodiscard]] int result_print_processor(const struct processor_data_unit* input_du, struct processor_data_unit* output_du);

[[nodiscard]] int execute_processor_chain(const struct array* processor_chain);
