#pragma once

#include "utils/string/string.h"

//! replacing split_char in original to \0, so u shouldn't use it after
[[nodiscard]] int tokenize(struct string* str, char*** ret, char split_char);