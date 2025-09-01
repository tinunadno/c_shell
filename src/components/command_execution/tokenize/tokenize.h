#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "string/string.h"

//! replacing split_char in original to \0, so u shouldn't use it after
[[nodiscard]]

int tokenize(struct string *str, char ***ret, char split_char);

#ifdef __cplusplus
}
#endif
