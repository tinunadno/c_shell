#pragma once

#include "utils/string/string.h"

enum special_inputs{
    CTRL_Z = 0,       // ctrl+z special key
    CTRL_C = 1,       // ctrl+c special key
    CTRL_G = 2,       // ctrl+g special key
    UNKNOWN = -1      // no special key
};

[[nodiscard]]int read_std_in_line(struct string* std_in, int remove_dash_n);
