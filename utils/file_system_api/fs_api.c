#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include "fs_api.h"
#include "utils/dynamic_array/dynamic_array.h"

int file_exists(const struct string* path, int print_reason) {
    if (access(path->data, F_OK) == 0) {
        return 1;
    } else {
        if(print_reason) {
            printf("%s (errno=%d): %s\n", strerror(errno), errno, path->data);
        }
        return 0;
    }
}
int is_directory(const struct string* path){
    struct stat info;
    if(!stat(path->data, &info)){
        if(S_ISDIR(info.st_mode)){
            return 1;
        } else if(S_ISREG(info.st_mode)){
            return 0;
        }
    }else{
        return 2; // TODO add error codes
    }

    return 3; // TODO add error codes
}

int get_directory_content(const struct string* path, struct array* arr){
    DIR* dir = opendir(path->data);

    if(!dir){
        return 1; // TODO add error codes
    }

    struct dirent *entry;

    struct dynamic_array temp_storage;

    int dn_create_ret = create_dynamic_array(&temp_storage, 20, sizeof(struct string));

    if(dn_create_ret){
        return dn_create_ret;
    }

    while((entry = readdir(dir)) != NULL){

        struct string current;
        int str_from_term_ret = create_string_from_zero_terminated(entry->d_name, &current);

        if(str_from_term_ret){
            for(int i = 0; i < temp_storage.size; i++){
                destroy_string((struct string*)(temp_storage.data + i * sizeof(struct string)));
            }
            free_dynamic_array(&temp_storage);
            closedir(dir);
            return str_from_term_ret;
        }

        int push_ret_code = push_to_dynamic_array(&temp_storage, (char*)&current);

        if(push_ret_code){
            for(int i = 0; i < temp_storage.size; i++){
                destroy_string((struct string*)(temp_storage.data + i * sizeof(struct string)));
            }
            free_dynamic_array(&temp_storage);
            closedir(dir);
            return push_ret_code;
        }
    }

    closedir(dir);

    int r_code = cast_dynamic_to_struct_array(&temp_storage, arr);
    if(r_code){
        for(int i = 0; i < temp_storage.size; i++){
            destroy_string((struct string*)(temp_storage.data + i * sizeof(struct string)));
        }
        free_dynamic_array(&temp_storage);
    }

    return 0;
}

void quick_ls(const struct string* path){
    DIR* dir = opendir(path->data);

    if(!dir){
        printf("directory doesn't exists: %s", path->data);
    }

    struct dirent *entry;

    printf("%s contents:\n", path->data);

    while((entry = readdir(dir)) != NULL) {
        printf("\t%s\n", entry->d_name);
    }

    closedir(dir);

}

int check_file_exists_in_directory(const struct string* dir_path, const struct string* f_name){
    DIR* dir = opendir(dir_path->data);

    if(!dir){
        return 2; // TODO add error codes
    }

    struct dirent *entry;

    while((entry = readdir(dir)) != NULL) {
        struct string current;
        int str_from_term_ret = create_string_from_zero_terminated(entry->d_name, &current);

        if(str_from_term_ret){
            closedir(dir);
            destroy_string(&current);
            return str_from_term_ret;
        }

        if(compare_strings(&current, f_name)){
            closedir(dir);
            destroy_string(&current);
            return 1;
        }
        destroy_string(&current);
    }

    closedir(dir);

    return 0;
}

int check_file_rights(const struct string* path){
    int ret = 0;
    if(access(path->data, R_OK)){
        ret |= R;
    }
    if(access(path->data, W_OK)){
        ret |= W;
    }
    if(access(path->data, X_OK)){
        ret |= X;
    }
    return ret;
}