#include <stdio.h>
#include "utils/execution_routins/process_executor.h"
#include "utils/io/io.h"
#include "utils/string/string.h"
#include "utils/struct_array/struct_array.h"

int main(void) {
    struct array arr;
    (void)create_struct_array(3, sizeof(struct string), &arr);
    ((struct string*)arr.data)[0].data = "asdasd";
    ((struct string*)arr.data)[0].size = 6;
    ((struct string*)arr.data)[1].data = "asdasd1";
    ((struct string*)arr.data)[1].size = 7;
    ((struct string*)arr.data)[2].data = "asdasd2";
    ((struct string*)arr.data)[2].size = 7;

    struct string str;
    (void)create_string(8, &str, 1);
    str.data = "asdasd12";

    size_t ret = find_array_match(&arr, (const char*)&str, (int(*)(const char*, const char*))compare_strings);

    printf("%d", ret);

    return 0;
}
