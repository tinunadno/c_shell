#include <gtest/gtest.h>
#include "utils/string/string.h"
#include "utils/error_handling/errors.h"

TEST(utils_tests, create_string_invalid_input_test) {
    int r_code = create_string(0, 0, 0);
    ASSERT_EQ(r_code, INVALID_USER_INPUT);
}
