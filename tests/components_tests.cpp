#include <gtest/gtest.h>
#include <filesystem>
#include "builtins/directories_builtins/dirs_builtins.h"

namespace {
    const char* envp[] = {
            "PATH=/usr/bin",
            "PWD=pwd",
            "OLD_PWD=old_pwd",
            "ASD=dSA"
    };
}

class components_tests : public ::testing::Test {
protected:
    env env_;

    void SetUp() override {
        (void)initialize_environment(envp, &env_);
    }

    void TearDown() override {
        free_dynamic_array_with_destructor(&env_, (void(*)(char*))destroy_string);
    }
};

TEST_F(components_tests, cwd_test_normal) {
    std::string old_wd = std::filesystem::current_path();
    std::string nu_dir = "../";
    int r_code = change_work_dir(&env_, nu_dir.c_str());
    ASSERT_EQ(r_code, 0);
    std::string new_wd = std::filesystem::current_path();
    ASSERT_TRUE(new_wd.size() < old_wd.size());
}
