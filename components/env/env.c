#include <malloc.h>
#include "env.h"

int find_env(const env* environment, const struct string* env_name, struct string* ret){

    if(environment->struct_size != sizeof(struct string)){
        return 1;
    }

    for(size_t i = 0; i < environment->size; i++){
        size_t sign_pos = compare_to_sign((struct string*)environment->data + i, env_name, '$');
        if(sign_pos){
            return create_string_from_zero_terminated(
                    ((struct string*)environment->data + i)->data + sign_pos + 1, ret);
        }
    }

    return 1;
}

// its a pointer to an array of char* pointers
int get_env_as_char_array(const env* environment, char*** ret){
    *ret = malloc(environment->size * sizeof(char*) + 1);
    *(*ret + environment->size * sizeof(char*)) = 0;
    if(!*ret){
        return 1; // TODO add error codes
    }
    struct string* current_str = (struct string*)environment->data;
    for(size_t i = 0; i < environment->size; i++){
        *(*ret + i) = (current_str++)->data;
    }
    return 0;
}