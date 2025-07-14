#include <malloc.h>
#include "string.h"

int create_string(size_t size, struct string* str, int zero_terminate){

    str->data = malloc(size * sizeof(char));

    if(!str->data) {
        str->size = 0;
        return 1; // TODO add error codes
    }

    str->size = size;

    if(zero_terminate){
        *(str->data + str->size -1) = '\0';
    }

    return 0; // TODO add error codes
}

int compare_strings(const struct string* a, const struct string* b){
    if(a->size != b->size){
        return 0;
    }
    for(size_t i = 0; i < a->size; i++){
        char a_i = *(a->data + i);
        char b_i = *(b->data + i);
        if (a_i != b_i){
            return 0;
        }
    }
    return 1;
}

int compare_to_sign(const struct string* a, const struct string* b, const char stop_sign){
    for(size_t i = 0; i < a->size && i < b->size; i++){
        char a_i = *(a->data + i);
        char b_i = *(b->data + i);
        if(a_i != b_i){
            return 0;
        }
        if(a_i == stop_sign){
            break;
        }
    }
    return 1;
}

void destroy_string(struct string* str){
    free(str->data);
    str->size = 0;
}