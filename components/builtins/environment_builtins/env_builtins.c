#include <stdio.h>
#include <memory.h>
#include "env_builtins.h"


#define ASSERT_R_CODE(r_code) if(r_code) return r_code;

int print_env(char** args){
    env* env_ = (env*)args[0];
    struct string* current_env = (struct string*)env_->data;
    for(size_t i = 0; i < env_->size; i++){
        printf("%s\n", current_env++->data);
    }
    return 0;
}

void substitute_env(env* env_, const struct string* env_var, size_t index){
    struct string* old_env = (struct string*)(env_->data + env_->struct_size * index);
    destroy_string(old_env);
    memcpy((char*)old_env, (char*)env_var, sizeof(struct string));
}

int export_env(char** args){
    env* env_ = (env*)args[0];
    const char* name = (const char*)args[1];
    const char* value = (const char*)args[2];
    size_t name_size = 0;
    size_t value_size = 0;
    const char* n_char = name;
    for(; *n_char != '\0'; n_char++){
        name_size++;
    }
    n_char = value;
    for(; *n_char != '\0'; n_char++){
        value_size++;
    }
    struct string nu_env;
    int r_code = create_string(name_size + value_size + 2, &nu_env, 0);
    memcpy(nu_env.data, name, name_size);
    memcpy(nu_env.data + name_size + 1, value, value_size);
    nu_env.data[nu_env.size - 1] = '\0';
    nu_env.data[name_size] = ENV_SPLIT;
    ASSERT_R_CODE(r_code)
    size_t env_idx;
    r_code = find_env_index(env_, name, &env_idx);
    if(r_code){
        return push_to_dynamic_array(env_, (char*)&nu_env);
    }else{
        substitute_env(env_, &nu_env, env_idx);
    }
    return 0;
}

int unset_env(char** args){
    env* env_ = (env*)args[0];
    const char* name = (const char*)args[1];
    size_t env_idx;
    int r_code = find_env_index(env_, name, &env_idx);
    if(r_code){
        return r_code;
    }else{
        struct string* old_env_ptr = &((struct string*)env_->data)[env_idx];
        destroy_string(old_env_ptr);
        memcpy((char*)old_env_ptr, (char*)(old_env_ptr + 1), (env_->size - env_idx - 1) * env_->struct_size);
        return pop_from_dynamic_array(env_);
    }
}
