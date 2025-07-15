#include <stdio.h>
#include <stdlib.h>
#include "components/env/env.h"


// TODO add docs

int main(void) {

    struct string env_data[6] = {
            {"PATH$/home/yura", 15},
            {"ASS$.asd", 8},
            {"ASD$afds", 8},
            {"BIN$oipiopjgn", 13},
            {"CMAKE_BUILD_DEBU$WRONG_ONE!", 26},
            {"CMAKE_BUILD_DEBUG$UIOIUIUIU", 26}
    };

    env env_ = {
            6, 6, sizeof(struct string), (char*)&env_data
    };

    struct string path = {
            "CMAKE_BUILD_DEBUG",
            17
    };

    const char* ret = find_env(&env_, &path);

    printf("%s", ret);

    return 0;
}
