include(FetchContent)

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG release-1.11.0
)

FetchContent_MakeAvailable(googletest)

add_executable(utils_tests utils_tests.cpp)
add_executable(components_tests components_tests.cpp)

target_include_directories(utils_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/utils
        ${CMAKE_SOURCE_DIR}/src/components
)

target_include_directories(components_tests PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/utils
        ${CMAKE_SOURCE_DIR}/src/components
)

target_link_libraries(utils_tests PRIVATE
        shell_utils
        shell_components
        gtest_main
)

target_link_libraries(components_tests PRIVATE
        shell_utils
        shell_components
        gtest_main
)

include(GoogleTest)
gtest_discover_tests(utils_tests)
gtest_discover_tests(components_tests)