#include <malloc.h>
#include <string.h>
#include "string.h"

#define ASSERT_RET_CODE(code, destroy) \
if(code){                              \
destroy                                \
return code;                           \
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

void create_string_wrapper_from_zero_terminated(char* src, struct string* dst) {
    size_t size = 0;
    for(const char* ptr = src; *ptr != '\0'; ptr++) {size++;}
    dst->data = src;
    dst->size = size;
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

int compare_to_sign(const struct string* a, const struct string* b, const char stop_sign, size_t* ret) {
    // Проверка на NULL
    if (!a || !b || !ret) {
        return 1; // TODO add error codes
    }

    // Если одна из строк пустая
    if (a->size == 0) {
        *ret = 0;
        return 1; // TODO add error codes
    }

    // Указатели на данные
    const char* p_a = a->data;
    const char* p_b = b->data;

    // Проверяем, что указатели валидны (если size > 0, data не должен быть NULL)
    if (!p_a || !p_b) {
        *ret = (size_t)-1;
        return 1; // TODO add error codes
    }

    size_t i = 0;

    // Сравниваем по одному символу
    while (i < a->size) {
        // Проверяем, что b ещё не закончилась
        if (i >= b->size && p_a[i] != stop_sign) {
            *ret = (size_t)-1;
            return 0;
        }

        // Если встретили stop_sign в b — останавливаемся, считаем успех
        if (p_b[i] == stop_sign) {
            // Мы должны были совпасть до этого символа
            // i — это индекс stop_sign, но мы не сравнивали его
            // Значит, совпали первые i символов
            if (i == a->size) {
                *ret = i;  // индекс stop_sign (не включая его)
            } else {
                *ret = (size_t)-1;  // a длиннее, чем часть до stop_sign
            }
            return 0;
        }

        // Сравниваем текущий символ
        if (p_a[i] != p_b[i]) {
            *ret = (size_t)-1;
            return 0;
        }

        i++;
    }

    // Выйдя из цикла, мы успешно сравнили все символы a
    // Проверим, что в b либо закончилась строка, либо следующий символ — stop_sign
    if (i < b->size && b->data[i] != stop_sign) {
        // b продолжается, но не с stop_sign → не совпадает
        *ret = (size_t)-1;
    } else {
        // Либо b закончилась, либо следующий символ — stop_sign
        *ret = i;  // индекс, где был stop_sign или где закончилась a
    }

    return 0;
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
int is_zero_terminated(const struct string* str){
    return *(str->data + str->size - 1) == '\0';
}

int concat_string(const struct string* str1, const struct string* str2, struct string* ret){
    int is_fst_terminated = is_zero_terminated(str1);
    int is_snd_terminated = is_zero_terminated(str2);
    size_t result_size = str1->size + str2->size;
    if(!is_fst_terminated){
        result_size--;
    }
    int ret_code = create_string(str1->size + str2->size, ret, !is_snd_terminated);
    ASSERT_RET_CODE(ret_code,)
    memcpy(ret->data, str1->data, str1->size);
    char* dest = ret->data + str1->size;
    if(is_fst_terminated){
        dest--;
    }
    memcpy(dest, str2->data, str2->size);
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

int split_to_non_freed_able(const char* origin, struct dynamic_array* ret, char split_sign){
    int last_split = 0;
    int is_begin = 1;
    int r_code = create_dynamic_array(ret, 15, sizeof(struct string));
    ASSERT_RET_CODE(r_code,)
    size_t last_size = 0;
    for(const char* i = origin; *i!='\0'; i++){
        if(*i == split_sign){
            if(is_begin){
                continue;
            }
            if(last_split){
                continue;
            }
            last_split = 1;
            ((struct string*)ret->data)[ret->size - 1].size = last_size;
            continue;
        }
        if(last_split || is_begin){
            struct string current_str = {
                    (char*)i, -1
            };
            r_code = push_to_dynamic_array(ret, (char*)&current_str);
            ASSERT_RET_CODE(r_code, free_dynamic_array(ret);)
            last_size = 0;
        }
        last_size++;
        if(is_begin){
            is_begin = 0;
        }
        last_split = 0;
    }
    struct string* last = &((struct string*)ret->data)[ret->size - 1];
    if(last->size == (size_t)(-1)){
        last->size = last_size;
    }
    return 0;
}

int compare_zero_terminated(const char* a, const char* b){
    for(;*a != '\0' && *b != '\0';){
        if(*(a++) != *(b++)){
            return 0;
        }
    }
    return *a == '\0' && *b == '\0';
}

int compare_zero_terminated_and_len(const char* a, const char* b, size_t size) {
    size_t counter = 0;
    for(;*a != '\0' && *b != '\0' && counter < size; counter++){
        if(*(a++) != *(b++)){
            return 0;
        }
    }
    return *a == '\0' && (*b == '\0' || counter == size - 1);
}

void destroy_string(struct string* str){
    free(str->data);
    str->size = 0;
}

void destroy_whole_string(struct string* str){
    destroy_string(str);
    free(str);
}