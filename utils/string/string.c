#include <malloc.h>
#include <string.h>
#include "string.h"

#define ASSERT_RET_CODE(code, destroy) \
if(ret_code){                          \
destroy                                \
return ret_code;                       \
}                                      \

int create_string(size_t size, struct string* str, int zero_terminate){

    if(zero_terminate){
        size++;
    }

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
    for(size_t i = 0; i < a->size && i < b->size; i++){
        char a_i = *(a->data + i);
        char b_i = *(b->data + i);
        if (a_i != b_i){
            return 0;
        }
        if(a_i == '\0'){
            return 1;
        }
    }
    if(a->size != b->size){
        return 0;
    }
    return 1;
}

int compare_to_sign(const struct string* a, const struct string* b, const char stop_sign, size_t* ret){
    size_t i = 0;
    while(i < a->size && i < b->size){
        char a_i = *(a->data + i);
        char b_i = *(b->data + i);
        if(a_i == stop_sign){
            if(i + 1 < b->size && *(b->data + i + 1) != '\0'){
                return 0;
            }
            break;
        }
        if(b_i == stop_sign){
            if(i + 1 < a->size && *(a->data + i + 1) != '\0'){
                return 0;
            }
            break;
        }
        if(a_i != b_i){
            return 0;
        }
        i++;
    }
    *ret = i;
    return 1;
}

int split_string(const struct string* str, char sign, struct dynamic_array* ret){
    int ret_code = create_dynamic_array(ret, 10, sizeof(struct string));
    ASSERT_RET_CODE(ret_code,)

    size_t prev_sign = 0;
    for(size_t i = 0; i < str->size; i++){
        if (*(str->data + i) == sign || i + 1 >= str->size){
            size_t string_size = i - prev_sign;
            if(i + 1 >= str->size){
                string_size++;
            }
            struct string temp;
            ret_code = create_string(string_size, &temp, 1);
            ASSERT_RET_CODE(ret_code,)
            memcpy(temp.data, str->data + prev_sign, string_size);
            ret_code = push_to_dynamic_array(ret, (char*)&temp);
            ASSERT_RET_CODE(ret_code, destroy_string(&temp);)
            prev_sign = i + 1;
        }
    }
    return 0;
}

int concat_string(const struct string* str1, const struct string* str2, struct string* ret){
    int ret_code = create_string(str1->size + str2->size, ret, 1);
    ASSERT_RET_CODE(ret_code,)
    memcpy(ret->data, str1->data, str1->size);
    memcpy(ret->data + str1->size - 1, str2->data, str2->size);
    return 0;
}

size_t replace_char(struct string* str, char replaced, char replacement) {
    size_t repl_count = 0;
    char* current = str->data;
    for(size_t i = 0; i < str->size; i++){
        if(*current == replaced){
            *current = replacement;
            repl_count++;
        }
        current++;
    }
    return repl_count;
}

size_t find_char(const struct string* str, char sign){
    for(size_t i = 0; i < str->size; i++){
        char curr = *(str->data + i);
        if(curr == sign){
            return i;
        }
    }
    return -1;
}

void destroy_string(struct string* str){
    free(str->data);
    str->size = 0;
}

void destroy_whole_string(struct string* str){
    destroy_string(str);
    free(str);
}