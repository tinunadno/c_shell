#include <malloc.h>
#include <memory.h>
#include "dynamic_array.h"
#include "utils/error_handling/errors.h"

int extend_dynamic_array(struct dynamic_array *arr, size_t nu_capacity) {

    if (nu_capacity <= arr->size) {
        fprintf(stderr, "Got invalid size in extend for struct dynamic_array\n");
        return INVALID_MAINTAINER;
    }

    char *temp = malloc(nu_capacity * arr->struct_size);
    if (!temp) {
        return SHELL_ENOMEM;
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
        return SHELL_ENOMEM; // TODO add error codes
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
        fprintf(stderr, "truing to pop from empty dynamic array\n");
        return INVALID_MAINTAINER;
    }
    arr->size--;
    return 0;
}

int cast_dynamic_to_struct_array(struct dynamic_array *src_arr, struct array *dest_arr) {
    int ret_code = create_struct_array(src_arr->size, src_arr->struct_size, dest_arr);
    ASSERT_R_CODE(ret_code)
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

void swap(char* a, char* b, size_t size, char* temp) {
    memcpy(temp, a, size);
    memcpy(a, b, size);
    memcpy(b, temp, size);
}

// TODO remove recursion
int quicksort(char* base, int left, int right, size_t size, int (*is_bigger)(const char*, const char*), char* temp, char* pivot_temp) {
    if (left >= right) return 0;

    int i = left;
    int j = right;
    char* pivot = base + ((left + right) / 2) * size;
    memcpy(pivot_temp, pivot, size);

    while (i <= j) {
        while (is_bigger(pivot_temp, base + i * size)) i++;
        while (is_bigger(base + j * size, pivot_temp)) j--;
        if(i >= j) break;
        if (i != j)
            swap(base + i * size, base + j * size, size, temp);
        i++;
        j--;
    }

    quicksort(base, left, j, size, is_bigger, temp, pivot_temp);
    quicksort(base, j + 1, right, size, is_bigger, temp, pivot_temp);
    return 0;
}

int sort_dynamic_array(struct dynamic_array* arr, int (*is_bigger)(const char*, const char*)) {
    if (!arr || !arr->data || arr->size == 0 || arr->struct_size <= 0){
        fprintf(stderr, "got invalid thing for dynamic array sort\n");
        return INVALID_MAINTAINER;
    }


    char* temp;
    char* pivot_buf;
    int free_temp = 0;
    if(arr->capacity - arr->size >=2){
        temp = arr->data + arr->size * arr->struct_size;
        pivot_buf = temp + arr->struct_size;
    }else {
        free_temp = 1;
        temp = malloc(arr->struct_size * 2);
        if (!temp) return SHELL_ENOMEM;
        pivot_buf = temp + arr->struct_size;
    }

    int res = quicksort(arr->data, 0, arr->size - 1, arr->struct_size, is_bigger, temp, pivot_buf);

    if(free_temp)free(temp);
    return res;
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