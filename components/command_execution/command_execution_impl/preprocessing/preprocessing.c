#include <malloc.h>
#include <memory.h>
#include "preprocessing.h"
#include "utils/error_handling/errors.h"

struct substitution{
    size_t idx;
    size_t removal_size;
    struct string contents;
};

void free_substitution(struct substitution* s){
    destroy_string(&s->contents);
}

int perform_env_substitution(env* env_, const char* cmd, char** ret){
    const char* current_char = cmd;
    size_t subst_count = 0;

    for(; *current_char != 0; current_char++){
        if(*current_char == ENV_SPECIAL_CHAR){
            subst_count++;
        }
    }

    if(subst_count == 0){
        return copy_zero_to_zero(cmd, ret);
    }

    size_t pos = 0;
    size_t total_size = sizeof_zero_terminated(cmd);
    struct array substitutions;
    int r_code = create_struct_array(subst_count, sizeof(struct substitution), &substitutions);
    ASSERT_R_CODE(r_code)

    current_char = cmd;
    struct substitution* current_substitution = (struct substitution*)substitutions.data;

    size_t s_count = 0;
    for(; *current_char != 0; current_char++, pos++){
        if(*current_char == ENV_SPECIAL_CHAR){
            current_substitution->idx = pos;

            if(*(current_char + 1) == '\0') {
                destroy_struct_array_with_destructor_to_size(&substitutions, (void(*)(char*)) free_substitution, s_count);
                fprintf(stderr, "Got invalid substitution condition\n");
                return INVALID_USER_INPUT;
            }

            if(*(current_char + 1) != ENV_RANGED_BRACKET_OPEN) {

                const char* var_start = current_char + 1;
                size_t var_len = 0;


                for(const char* p = var_start; *p != 0 && *p != COMMAND_ARGS_SPLIT_CHAR &&
                                               *p != ENV_SPECIAL_CHAR && *p != COMMAND_SPLIT_CHAR; p++, var_len++);

                current_substitution->removal_size = 1 + var_len;


                struct string var_name = { .data = (char*)var_start, .size = var_len };
                struct string var_value;
                r_code = find_env(env_, &var_name, &var_value);
                ASSERT_R_CODE_D(r_code, destroy_struct_array_with_destructor_to_size(&substitutions,
                                                                                     (void(*)(char*)) free_substitution, s_count);)

                current_substitution->contents = var_value;
                s_count++;
                total_size = total_size - current_substitution->removal_size + var_value.size;


                current_char += var_len;
                pos += var_len;

            } else {

                const char* var_start = current_char + 2;
                size_t var_len = 0;
                int found_close = 0;


                for(const char* p = var_start; *p != 0; p++, var_len++){
                    if(*p == ENV_RANGED_BRACKET_CLOSE){
                        found_close = 1;
                        break;
                    }
                }

                if(!found_close){
                    destroy_struct_array_with_destructor_to_size(&substitutions, (void(*)(char*)) free_substitution, s_count);
                    fprintf(stderr, "Got invalid substitution condition\n");
                    return INVALID_USER_INPUT;
                }

                current_substitution->removal_size = 3 + var_len;


                struct string var_name = { .data = (char*)var_start, .size = var_len };
                struct string var_value;
                r_code = find_env(env_, &var_name, &var_value);
                ASSERT_R_CODE_D(r_code, destroy_struct_array_with_destructor_to_size(&substitutions,
                                                                                     (void(*)(char*)) free_substitution, s_count);)

                current_substitution->contents = var_value;

                s_count++;
                total_size = total_size - current_substitution->removal_size + var_value.size;


                current_char += var_len + 2;
                pos += var_len + 2;
            }

            current_substitution++;
        }
    }


    char* result = (char*)malloc(total_size + 1);
    if(result == NULL){
        destroy_struct_array_with_destructor(&substitutions, (void(*)(char*)) free_substitution);
        return SHELL_ENOMEM;
    }

    current_char = cmd;
    char* output_ptr = result;
    struct substitution* subst_ptr = (struct substitution*)substitutions.data;
    size_t substitutions_processed = 0;

    for(pos = 0; *current_char != 0; current_char++, pos++){
        if(substitutions_processed < subst_count && pos == subst_ptr->idx){

            memcpy(output_ptr, subst_ptr->contents.data, subst_ptr->contents.size - 1);
            output_ptr += subst_ptr->contents.size - 1;


            current_char += subst_ptr->removal_size - 1;
            pos += subst_ptr->removal_size - 1;

            subst_ptr++;
            substitutions_processed++;
        } else {

            *output_ptr++ = *current_char;
        }
    }

    *output_ptr = '\0';
    *ret = result;

    destroy_struct_array_with_destructor(&substitutions, (void(*)(char*)) free_substitution);
    return 0;
}