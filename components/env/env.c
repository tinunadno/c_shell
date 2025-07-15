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