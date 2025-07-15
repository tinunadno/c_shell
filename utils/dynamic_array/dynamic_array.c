#include <malloc.h>
#include <memory.h>
#include "dynamic_array.h"

int extend_dynamic_array(struct dynamic_array *arr, size_t nu_capacity) {

    if (nu_capacity <= arr->size) {
        return 1; // TODO add error codes
    }

    char *temp = malloc(nu_capacity * sizeof(arr->struct_size));
    if (!temp) {
        return 1; // TODO add error codes
    }
    memcpy(temp, arr->data, arr->size * arr->struct_size);

    free(arr->data);

    arr->data = temp;

    arr->capacity = nu_capacity;

    return 0;

}

int create_dynamic_array(struct dynamic_array *arr, size_t capacity, int struct_size) {
    arr->data = malloc(capacity * struct_size);
    if (!arr->data) {
        return 1; // TODO add error codes
    }
    arr->capacity = capacity;
    arr->size = 0;
    arr->struct_size = struct_size;
    return 0; // TODO add error codes
}

int push_to_dynamic_array(struct dynamic_array* arr, char* data){
    if(arr->size >= arr->capacity){
        int extend_ret_code = extend_dynamic_array(arr, arr->capacity * 2);
        if(extend_ret_code != 0){
            return extend_ret_code;
        }
    }

    memcpy(arr->data + (arr->size) * arr->struct_size, data, arr->struct_size);

    arr->size++;

    return 0;
}

int pop_from_dynamic_array(struct dynamic_array* arr){
    if(arr->size - 1 > arr->size){
        return 1;
    }
    arr->size--;
    return 0;
}

int cast_dynamic_to_struct_array(struct dynamic_array *src_arr, struct array *dest_arr) {
    int ret_code = create_struct_array(src_arr->size, src_arr->struct_size, dest_arr);
    if(ret_code){
        return ret_code;
    }
    memcpy(dest_arr->data, src_arr->data, src_arr->struct_size * src_arr->size);
    dest_arr->array_size = src_arr->size;
    dest_arr->struct_size = src_arr->struct_size;
    free(src_arr->data);
    src_arr->data = 0;
    src_arr->capacity = 0;
    src_arr->size = 0;
    src_arr->struct_size = 0;
    return 0;
}

void free_dynamic_array(struct dynamic_array *arr) {
    free(arr->data);
}

void free_dynamic_array_with_destructor(struct dynamic_array* arr, void(*destructor)(char*)){
    char* ptr = arr->data;
    for(size_t i = 0; i < arr->size; i++){
        destructor(ptr);
        ptr += arr->struct_size;
    }
    free_dynamic_array(arr);
}