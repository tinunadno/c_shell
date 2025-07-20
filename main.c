#include <stdio.h>
#include "components/processor/processor.h"

// TODO add docs

int main(void) {

    struct processors_implementation pc_data[4] = {
            read_processor,
            tokenize_processor,
            execute_processor,
            result_print_processor,
    };

    struct array processor_chain = {
            (char*)&pc_data,
            sizeof(struct processors_implementation),
                    4
    };

    int r_code = execute_processor_chain(&processor_chain);

    printf("shell exited with code %d: ", r_code);

    return 0;
}
