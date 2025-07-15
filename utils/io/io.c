#include <stdio.h>
#include "io.h"

int read_std_in_line(struct string* std_in, int remove_dash_n){
    if(!fgets(std_in->data, (int)std_in->size, stdin)){
        return 1; //TODO add error codes
    }

    if(remove_dash_n){
        size_t idx = find_char(std_in, '\n');
        if(idx == (size_t)0 - 1){
            return 2; // TODO add error codes
        }
        std_in->data[idx] = '\0';
    }

    return 0; // TODO add error codes
}