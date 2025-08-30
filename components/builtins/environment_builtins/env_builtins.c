#include <stdio.h>
#include <memory.h>
#include "env_builtins.h"
#include "utils/error_handling/errors.h"

int print_env(env* env_, const char* args){
    (void)args;
    struct string* current_env = (struct string*)env_->data;
    for(size_t i = 0; i < env_->size; i++){
        printf("%s\n", (current_env + i)->data);
    }
    return 0;
}

[[nodiscard]] int substitute_env(env* env_, const struct string* name, const struct string* val, size_t index, int override){
    struct string *old_env = 0;
    if(index != (size_t)-1){
        old_env = (struct string *) (env_->data + env_->struct_size * index);
    }
    struct string nu_env;
    if(override || old_env == 0){
        int r_code = create_string(name->size + val->size + 1, &nu_env, 1);
        ASSERT_R_CODE(r_code)
        memcpy(nu_env.data, name->data, name->size);
        nu_env.data[name->size] = ENV_SPLIT;
        memcpy(nu_env.data + name->size + 1, val->data, val->size);
    } else {
        int r_code = create_string(old_env->size + val->size, &nu_env, 1);
        ASSERT_R_CODE(r_code)
        memcpy(nu_env.data, old_env->data, old_env->size);
        int is_old_zero_terminated = old_env->data[old_env->size - 1] == '\0';
        nu_env.data[old_env->size - is_old_zero_terminated] = ENV_CONTENT_SPLIT;
        memcpy(nu_env.data + old_env->size + 1 - is_old_zero_terminated, val->data, val->size);
    }
    if(old_env != 0) {
        destroy_string(old_env);
        memcpy((char*)old_env, (const char*)&nu_env, sizeof(struct string));
    } else {
        return push_to_dynamic_array(env_, (char*)&nu_env);
    }
    return 0;
}
int export_env_no_parse(env* env_, const char* name, const char* val, int override){
    size_t name_size = 0;
    size_t val_size = 0;
    const char* name_ptr = name;
    const char* val_ptr = val;
    for(;*name_ptr != '\0'; name_ptr++) {name_size++;}
    for(;*val_ptr != '\0'; val_ptr++) {val_size++;}
    size_t idx;
    int r_code = find_env_index(env_, name, &idx);
    ASSERT_R_CODE(r_code)
    const struct string name_ = {
            .data = (char*)name, // it's not 'gonna be changed
            name_size
    };
    const struct string val_ = {
            .data = (char*)(val), // it's not 'gonna be changed
            val_size
    };
    return substitute_env(env_, &name_, &val_, idx, override);
}

int export_env(env* env_, const char* args){
    if(args == 0){
        fprintf(stderr, "Got invalid arguments in export_env function\n");
        return NULL_ARGS;
    }
    size_t name_size = 0;
    const char* current_ptr = args;
    for(;*current_ptr != ENV_SPLIT; current_ptr++) {name_size++;}
    current_ptr++;
    int override = *current_ptr == OVERRIDE_SIGN;
    if(override){current_ptr++;}
    *((char*)args + name_size) = '\0'; // i'l put it back, im too lazy to copy it
    int r_code = export_env_no_parse(env_, args, current_ptr, override);
    *((char*)args + name_size) = ENV_SPLIT; // so now it's const again :D
    return r_code;
}

int unset_env(env* env_, const char* args){
    if(args == 0){
        fprintf(stderr, "Got invalid arguments in unset_env function\n");
        return NULL_ARGS;
    }
    size_t env_idx;
    int r_code = find_env_index(env_, args, &env_idx);
    ASSERT_R_CODE(r_code)
    struct string* old_env_ptr = &((struct string*)env_->data)[env_idx];
    destroy_string(old_env_ptr);
    memcpy((char*)old_env_ptr, (char*)(old_env_ptr + 1), (env_->size - env_idx - 1) * env_->struct_size);
    return pop_from_dynamic_array(env_);
}
