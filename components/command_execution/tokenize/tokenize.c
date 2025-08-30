#include "tokenize.h"

#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include "utils/error_handling/errors.h"

int tokenize(struct string* str, char*** ret, char split_char) {
    if (!str || !ret) {
        fprintf(stderr, "Got empty command!\n");
        return INVALID_USER_INPUT;
    }

    if (!str->data || str->size == 0) {
        fprintf(stderr, "Got empty command!\n");
        return INVALID_USER_INPUT;
    }

    size_t repl_count = 0;
    bool in_token = false;
    char* current = str->data;
    char* end = str->data + str->size;

    for (; current < end && *current != '\0'; current++) {
        if (*current == split_char) {
            in_token = false;
        } else if (!in_token) {
            repl_count++;
            in_token = true;
        }
    }

    if (repl_count == 0) {
        *ret = malloc(sizeof(char*));
        if (!*ret) {
            return SHELL_ENOMEM;
        }
        **ret = NULL;
        return 0;
    }

    *ret = malloc((repl_count + 1) * sizeof(char*));
    if (!*ret) {
        return SHELL_ENOMEM;
    }

    char** ret_ptr = *ret;
    current = str->data;
    in_token = false;

    for (; current < end; current++) {
        if (*current != split_char && *current != '\0' && !in_token) {
            *ret_ptr++ = current;
            in_token = true;
        } else if (*current == split_char) {
            *current = '\0';
            in_token = false;
        }
    }
    *ret_ptr = NULL;

    return 0;
}