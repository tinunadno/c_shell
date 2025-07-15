#include <malloc.h>
#include <string.h>
#include "string.h"

int create_string(size_t size, struct string* str, int zero_terminate){

    str->data = malloc(size * sizeof(char));

    if(!str->data) {
        str->size = 0;
        return 1; // TODO add error codes
    }

    str->size = size;

    if(zero_terminate){
        str->size++;
        *(str->data + str->size -1) = '\0';
    }

    return 0; // TODO add error codes
}

int create_string_from_zero_terminated(const char* src, struct string* dst){
    size_t size = 0;
    const char* ptr = src;
    while(*(ptr++) != '\0'){
        size++;
    }

    int create_ret = create_string(size, dst, 1);

    if(create_ret){
        return create_ret;
    }

    memcpy(dst->data, src, size);

    return 0;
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

size_t compare_to_sign(const struct string* a, const struct string* b, const char stop_sign){
    size_t i = 0;
    while(i < a->size && i < b->size){
        char a_i = *(a->data + i);
        char b_i = *(b->data + i);
        if(a_i == stop_sign || b_i == stop_sign){
            break;
        }
        if(a_i != b_i){
            return 0;
        }
        i++;
    }
    if(i < a->size && i < b->size){
        return 0;
    }
    return i;
}

void destroy_string(struct string* str){
    free(str->data);
    str->size = 0;
}