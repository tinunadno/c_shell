#include <malloc.h>
#include "env.h"

#define ASSERT_R_CODE(r_code) if(r_code) return r_code;

// TODO remove this rep

//debug
int find_env(const env *environment, const struct string *env_name, struct string *ret) {

    if (environment->struct_size != sizeof(struct string)) {
        return 1;
    }

    struct string *current_str = (struct string *) environment->data;

    for (size_t i = 0; i < environment->size; i++) {
        size_t sign_pos;
        int r_code = compare_to_sign(current_str++, env_name, '=', &sign_pos);
        if (r_code) {
            return create_string_from_zero_terminated(
                    ((struct string *) environment->data + i)->data + sign_pos + 1, ret);
        }
    }

    return 1;
}

//debug
int find_env_as_raw_char(const env *environment, const struct string *env_name, char **ret) {
    if (environment->struct_size != sizeof(struct string)) {
        return 1;
    }

    struct string *current_str = (struct string *) environment->data;

    for (size_t i = 0; i < environment->size; i++) {

        size_t sign_pos;
        int r_code = compare_to_sign(current_str++, env_name, '=', &sign_pos);
        if (r_code) {
            *ret = ((struct string *) environment->data + i)->data + sign_pos + 1;
            return 0;
        }
    }

    return 1;
}

//debug
int find_env_from_raw_char(const env *environment, const char *env_name, char **ret) {
    struct string tmp;
    int r_code = create_string_from_zero_terminated(env_name, &tmp);
    ASSERT_R_CODE(r_code)
    r_code = find_env_as_raw_char(environment, &tmp, ret);
    destroy_string(&tmp);
    return r_code;
}

//debug
int find_env_index(const env *environment, const char *env_name, size_t *ret) {
    if (environment->struct_size != sizeof(struct string)) {
        return 1;
    }
    struct string tmp;
    int r_code = create_string_from_zero_terminated(env_name, &tmp);
    if (r_code) {
        return r_code;
    }

    struct string *current_str = (struct string *) environment->data;

    for (size_t i = 0; i < environment->size; i++) {
        size_t sign_pos;
        r_code = compare_to_sign(current_str++, &tmp, '=', &sign_pos);
        if (r_code) {
            *ret = i;
            destroy_string(&tmp);
            return 0;
        }
    }

    destroy_string(&tmp);
    return 1;
}

int initialize_environment(const char *envp[], env *environment) {
    const char **envp_ptr = envp;
    size_t env_size = 0;
    for (; *envp_ptr != 0; envp_ptr++) {
        env_size++;
    }
    int r_code = create_dynamic_array(environment, env_size, sizeof(struct string));
    ASSERT_R_CODE(r_code)
    envp_ptr = envp;
    for (size_t i = 0; i < env_size; i++) {
        struct string tmp;
        r_code = create_string_from_zero_terminated(*(envp_ptr++), &tmp);
        ASSERT_R_CODE(r_code)
        r_code = push_to_dynamic_array(environment, (char *) &tmp);
        ASSERT_R_CODE(r_code)
    }
    return 0;
}

// its a pointer to an array of char* pointers
int get_env_as_char_array(const env *environment, char ***ret) {
    *ret = malloc(environment->size * sizeof(char *) + 1);
    *(*ret + environment->size * sizeof(char *)) = 0;
    if (!*ret) {
        return 1; // TODO add error codes
    }
    struct string *current_str = (struct string *) environment->data;
    for (size_t i = 0; i < environment->size; i++) {
        *(*ret + i) = (current_str++)->data;
    }
    return 0;
}