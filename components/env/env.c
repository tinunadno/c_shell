#include "env.h"

const char* find_env(const env* environment, const struct string* env_name){

    if(environment->struct_size != sizeof(struct string)){
        return 0;
    }

    for(size_t i = 0; i < environment->size; i++){
        size_t sign_pos = compare_to_sign((struct string*)environment->data + i, env_name, '$');
        if(sign_pos){
             return ((struct string*)environment->data + i)->data + sign_pos + 1;
        }
    }

    return 0;
}