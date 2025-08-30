#include <malloc.h>
#include "env.h"
#include "utils/file_system_api/fs_api.h"
#include "utils/error_handling/errors.h"

//debug
int find_env(const env *environment, const struct string *env_name, struct string *ret) {

    if (environment->struct_size != sizeof(struct string)) {
        fprintf(stderr, "Got miss-matching struct size on find_env function\n");
        return INVALID_MAINTAINER;
    }

    struct string *current_str = (struct string *) environment->data;

    for (size_t i = 0; i < environment->size; i++) {
        size_t sign_pos;
        int r_code = compare_to_sign(env_name, current_str++, '=', &sign_pos);
        ASSERT_R_CODE(r_code)
        if (sign_pos != (size_t)-1) {
            return create_string_from_zero_terminated(
                    ((struct string *) environment->data + i)->data + sign_pos + 1, ret);
        }
    }

    return INVALID_USER_INPUT;
}

//debug
int find_env_as_raw_char(const env *environment, const struct string *env_name, char **ret) {
    if (environment->struct_size != sizeof(struct string)) {
        fprintf(stderr, "Got miss-matching struct size on find_env function\n");
        return INVALID_MAINTAINER;
    }

    struct string *current_str = (struct string *) environment->data;

    for (size_t i = 0; i < environment->size; i++) {

        size_t sign_pos;
        int r_code = compare_to_sign(env_name, current_str++, '=', &sign_pos);
        ASSERT_R_CODE(r_code)
        if (sign_pos != (size_t)-1) {
            *ret = ((struct string *) environment->data + i)->data + sign_pos + 1;
            return 0;
        }
    }

    return INVALID_USER_INPUT;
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
        fprintf(stderr, "Got miss-matching struct size on find_env function\n");
        return INVALID_MAINTAINER;
    }
    struct string tmp;
    create_string_wrapper_from_zero_terminated((char*)env_name, &tmp); // it's not changing, i'll be careful

    struct string *current_str = (struct string *) environment->data;
    int r_code;
    for (size_t i = 0; i < environment->size; i++) {
        size_t sign_pos;
        r_code = compare_to_sign(&tmp, current_str++, '=', &sign_pos);
        ASSERT_R_CODE(r_code)
        if (sign_pos != (size_t)-1) {
            *ret = i;
            return 0;
        }
    }
    *ret = (size_t)-1;
    return 0;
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

int check_if_executable(const env* environment, const char* exec_name, struct string* ret){
    const char* exec_path_content;
    int r_code = find_env_from_raw_char(environment, PATH_NAME, (char**)&exec_path_content); // it wond be changed
    ASSERT_R_CODE(r_code)
    struct dynamic_array paths;
    r_code = split_to_non_freed_able(exec_path_content, &paths, ENV_CONTENT_SPLIT);
    ASSERT_R_CODE(r_code)
    const struct string* current_path = (struct string*)paths.data;

    struct string exec_name_str;
    r_code = create_string_from_zero_terminated(exec_name, &exec_name_str);
    ASSERT_R_CODE_D(r_code, free_dynamic_array(&paths))
    for(int i = 0; i < paths.size; i++){
        int exists = 0;
        (void)check_file_exists_in_directory(current_path, &exec_name_str, &exists, ret); // non critical
        if(exists){
            free_dynamic_array(&paths);
            destroy_string(&exec_name_str);
            return 0;
        }
        current_path++;
    }
    free_dynamic_array(&paths);
    destroy_string(&exec_name_str);
    return 0;
}

int check_file_in_pwd(const env* environment, const char* f_name, struct string* ret){
    struct string f_name_str;
    create_string_wrapper_from_zero_terminated((char*)f_name, &f_name_str);
    struct string path;
    int r_code = find_env(environment, &pwd_as_str, &path);
    ASSERT_R_CODE_D(r_code, destroy_string(&f_name_str);)
    int is_exists = 0;
    r_code = check_file_exists_in_directory(&path, &f_name_str, &is_exists, ret);
    ASSERT_R_CODE_D(r_code, destroy_string(&f_name_str);destroy_string(&path);)
    destroy_string(&path);
    if(!is_exists){
        ret->data = 0;
        ret->size = 0;
    }
    return 0;
}

// its a pointer to an array of char* pointers
int get_env_as_char_array(const env *environment, char ***ret) {
    *ret = malloc((environment->size + 1) * sizeof(char *));
    if (!*ret) {
        return SHELL_ENOMEM;
    }
    *(*ret + environment->size) = 0;
    struct string *current_str = (struct string *) environment->data;
    for (size_t i = 0; i < environment->size; i++) {
        *(*ret + i) = (current_str++)->data;
    }
    return 0;
}