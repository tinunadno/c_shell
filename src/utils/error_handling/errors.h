#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "stdio.h"

#define CRITICAL (0xFF << 6 * 4)
#define COMMAND_SCOPE_CRITICAL (0xFE << 6 * 4)
#define CREATE_ERROR_VAL(error_type, error_value) (error_type | error_value)
#define SHOW_CRITICAL_DESCRIPTION(r_code) \
    switch (r_code) { \
        case SHELL_ENOMEM: { \
            fprintf(stderr, "Failed to allocate memory, im quiting\n"); \
            break; \
        } \
        case BAD_WORK_DIR: { \
            fprintf(stderr, "failed to fetch current workdir, idk wat 2 do further\n"); \
            break; \
        } \
        default: { \
            fprintf(stderr, "idk, everything seems 2 be fine, check exit code\n"); \
            break; \
        } \
    }

#define ASSERT_CRITICAL(error_value, if_critical, if_non_critical) if(r_code != 0){if(((r_code & CRITICAL) == CRITICAL)) \
{ SHOW_CRITICAL_DESCRIPTION(r_code);if_critical;} else {if_non_critical;}}

#define ASSERT_CRITICAL_D(error_value, if_critical, if_non_critical, destructor) ASSERT_CRITICAL(error_value, destructor; if_critical, destructor; if_non_critical)

#define ASSERT_R_CODE(r_code) if(r_code) return r_code;
#define ASSERT_R_CODE_D(r_code, destructor) if(r_code){ destructor; return r_code;}

enum critical_errors{
    SHELL_ENOMEM = CREATE_ERROR_VAL(CRITICAL, 0x1),
    BAD_WORK_DIR = CREATE_ERROR_VAL(CRITICAL, 0x2)
};

enum non_critical_errors{
    FILE_STUFF = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x1),
    NULL_ARGS = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x2),
    NO_MATCHING_BUILTIN = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x3),
    INVALID_USER_INPUT = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x4),
    INVALID_MAINTAINER = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x5), //! for my errors
    BAD_PIPE = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x6),
    PIPE_OPEN_FAILED = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x7),
    FORK_FAIL = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x8),
    PROC_FAIL = CREATE_ERROR_VAL(COMMAND_SCOPE_CRITICAL, 0x9)
};

#ifdef __cplusplus
}
#endif
