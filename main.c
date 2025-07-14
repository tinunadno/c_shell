#include <stdio.h>
#include <stdlib.h>
#include "utils/dynamic_array/dynamic_array.h"
#include "utils/string/string.h"
#include "utils/file_system_api/fs_api.h"


// TODO add docs

int main(void) {

    struct string path ={
        ".", 1
    };


    struct array arr;

    int ret = get_directory_content(&path, &arr);

    if(ret){
        printf("Failed to check dir content: %s", path.data);
        exit(1);
    }

    struct string* current_dir = (struct string*)arr.data;

    for(size_t i = 0; i < arr.array_size; i++){
        printf("%s\n", current_dir->data);
        destroy_string(current_dir);
        current_dir++;
    }

    destroy_struct_array(&arr);

    return 0;
}
