#include <malloc.h>
#include "struct_array.h"
#include "utils/error_handling/errors.h"

[[nodiscard]]int create_struct_array(size_t array_size, int struct_size, struct array* array){
    array->data = malloc(array_size * struct_size);
    if(!array->data){
        return SHELL_ENOMEM;
    }
    array->struct_size = struct_size;
    array->array_size = array_size;
    return 0;
}

size_t find_array_match(const struct array* arr, const char* instance, int (*compare)(const char* a, const char* b)){
    for(size_t i = 0; i < arr->array_size; i++){
        if(compare(arr->data + i * arr->struct_size, instance)){
            return i;
        }
    }
    return -1;
}

void destroy_struct_array(struct array* array){
    free(array->data);
    array->array_size = 0;
}

void destroy_struct_array_with_destructor(struct array* array, void(*destructor)(char*)){
    for(size_t i = 0; i < array->array_size; i++){
        destructor(array->data + i * array->struct_size);
    }
    destroy_struct_array(array);
}

void destroy_struct_array_with_destructor_to_size(struct array* array, void(*destructor)(char*), size_t size){
    for(size_t i = 0; i < array->array_size && i < size; i++){
        destructor(array->data + i * array->struct_size);
    }
    destroy_struct_array(array);
}