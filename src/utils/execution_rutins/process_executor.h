#pragma once

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint-gcc.h>
#include "string/string.h"

enum data_dest_type {
    PIPE_DT,
    STRING,
    EXIT_CODE_SUCCESS,
    EXIT_CODE_FAIL,
    NONE
};

struct data_destination {
    enum data_dest_type dd_type;
    union {
        int fd;
        char *data;
    };
};

struct process_input {
    int stdin_fd;
    struct data_destination stdout, stderr;
    int merge_output; // 0 - separated, 1 - merge stdin & stdout
    int exit_code;
};

[[nodiscard]]

int execute_process(const char *path, char *const argv[], char *const envp[], struct process_input *p_inp);

#ifdef __cplusplus
}
#endif
