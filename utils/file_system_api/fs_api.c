#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include "fs_api.h"
#include "utils/dynamic_array/dynamic_array.h"

int file_exists(const struct string* path){
    return access(path->data, F_OK);
}

int is_directory(const struct string* path){
    struct stat info;
    if(stat(path->data, &info)){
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

    while((entry = readdir(dir))){

        struct string current;
        int str_from_term_ret = create_string_from_zero_terminated(entry->d_name, &current);

        if(str_from_term_ret){
            for(int i = 0; i < temp_storage.size; i++){
                destroy_string((struct string*)(temp_storage.data + i * sizeof(struct string)));
            }
            return str_from_term_ret;
        }

        int push_ret_code = push_to_dynamic_array(&temp_storage, (char*)&current);

        if(push_ret_code){
            for(int i = 0; i < temp_storage.size; i++){
                destroy_string((struct string*)(temp_storage.data + i * sizeof(struct string)));
            }
            return push_ret_code;
        }
    }

    closedir(dir);

    cast_dynamic_to_struct_array(&temp_storage, arr);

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