#include <malloc.h>
#include "tokenize.h"

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

int tokenize(struct string* str, char*** ret, char split_char) {
    if (!str || !ret) {
        return 1;
    }

    if (!str->data || str->size == 0) {
        return 1; // TODO add error codes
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
            return 1;
        }
        **ret = NULL;
        return 0;
    }

    *ret = malloc((repl_count + 1) * sizeof(char*));
    if (!*ret) {
        return 1;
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