#include <stdio.h>
#include "io.h"

int read_std_in_line(struct string* std_in){
    if(!fgets(std_in->data, (int)std_in->size, stdin)){
        return 1; //TODO add error codes
    }
    return 0; // TODO add error codes
}