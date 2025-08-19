# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# create object target that is automatically linked to all tests
# excluded from compilation unless a test is built
add_library(${test_target_name}-source OBJECT EXCLUDE_FROM_ALL)

# add dummy source because library can't be empty
target_sources(${test_target_name}-source PRIVATE
    dummy.cpp
)

# add dependencies
target_link_libraries(${test_target_name}-source PRIVATE
    ${test_target_name}-include
    GTest::gtest
    GTest::gmock
)

# require C++14 as minimum
target_compile_features(${test_target_name}-source PRIVATE
    cxx_std_17
)
