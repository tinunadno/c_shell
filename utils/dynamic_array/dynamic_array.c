#include <malloc.h>
#include <memory.h>
#include "dynamic_array.h"

int extend( struct dynamic_array* arr, size_t nu_capacity){

    if(nu_capacity <= arr->size){
        return 1; // TODO add error codes
    }

    char** temp = malloc(nu_capacity * sizeof(char*));
    if(!temp){
        return 1; // TODO add error codes
    }
    memcpy(temp, arr->data, arr->size * sizeof(char*));

    free(arr->data);

    arr->data = temp;

    arr->capacity  = nu_capacity;

    return 0;

}

int create_dynamic_array(struct dynamic_array* arr, size_t capacity){
    arr->data = malloc(capacity * sizeof(char*));
    if(!arr->data){
        return 1; // TODO add error codes
    }
    arr->capacity = capacity;
    arr->size = 1;
    return 0; // TODO add error codes
}



int push(struct dynamic_array* arr, char* data){
    if(arr->size + 1 > arr->capacity){
        int extend_exit_code = extend(arr, arr->capacity * 2);
        if(extend_exit_code != 0){
            return 1; // TODO add error codes
        }
    }

    arr->data[arr->size - 1] = data;
    arr->size++;

    return 0;
}

int pop(struct dynamic_array* arr){
    if(arr->size + 1 > arr->size){
        return 1;
    }
    arr->size--;
    return 0;
}

int get(const struct dynamic_array* arr, size_t index, char** data){
    if(index >= arr->size){
        return 1;
    }

    *data = *(arr->data + index);

    return 0;
}

int set(const struct dynamic_array* arr, size_t index, char* data){
    if(index >= arr->size){
        return 1;
    }

    *(arr->data + index) = data;

    return 0;
}

void free_dynamic_array(struct dynamic_array* arr, int free_stuff_inside){

    if(free_stuff_inside){
        for(size_t i = 0; i < arr->size; i++){
            free(*(arr->data + i));
        }
    }

    free(arr->data);
}