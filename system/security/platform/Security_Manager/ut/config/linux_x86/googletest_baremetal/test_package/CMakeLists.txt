#=============================================================================
#  C O P Y R I G H T
#-----------------------------------------------------------------------------
#  Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
#=============================================================================
# Maintainer(s): Christian Power CC-DA/ESV1
# ----------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.12)
project(GoogleTestBaremetalQualification LANGUAGES CXX)

# Include utilities & helpers.
include(cmake/qual_utils.cmake)

# Print meta information.
qual_print_repo_info()
qual_print_config_info()

# Find dependency.
find_package(GTest REQUIRED CONFIG)

# Store executables in "bin" subdirectory.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# GTest test sources.
set(GTEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/source/test/gtest)
list(APPEND
     GTEST_TESTS
     ${GTEST_DIR}/typed_tests.cpp
     ${GTEST_DIR}/iso_tests/iso_tests.cpp
     ${GTEST_DIR}/api_tests/api_tests.cpp
     ${GTEST_DIR}/api_tests/death_tests.cpp
     ${GTEST_DIR}/api_tests/parameterized_tests.cpp
     ${GTEST_DIR}/api_tests/hresult_tests.cpp
     ${GTEST_DIR}/api_tests/skip_tests.cpp
     ${GTEST_DIR}/api_tests/failure_tests.cpp
     ${GTEST_DIR}/api_tests/exception_tests.cpp
     ${GTEST_DIR}/api_tests/predicate_tests.cpp
     ${GTEST_DIR}/api_tests/predicate_format_tests.cpp
     ${GTEST_DIR}/api_tests/reflexive_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/eq_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/neq_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/lt_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/gt_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/le_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/ge_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/near_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/string_tests.cpp
     ${GTEST_DIR}/api_tests/compare_tests/boolean_tests.cpp
     ${GTEST_DIR}/general_tests/general_tests.cpp
     ${GTEST_DIR}/feature_tests/feature_tests.cpp)

# GMock test sources.
set(GMOCK_DIR ${CMAKE_CURRENT_SOURCE_DIR}/source/test/gmock)
list(APPEND
     GMOCK_TESTS
     ${GMOCK_DIR}/gmock_tests.cpp
     ${GMOCK_DIR}/mock_matchers/mock_matchers.cpp
     ${GMOCK_DIR}/mock_matchers/201703_tests.cpp
     ${GMOCK_DIR}/mock_matchers/adapters_tests.cpp
     ${GMOCK_DIR}/mock_matchers/composite_tests.cpp
     ${GMOCK_DIR}/mock_matchers/container_tests.cpp
     ${GMOCK_DIR}/mock_matchers/defining_tests.cpp
     ${GMOCK_DIR}/mock_matchers/float_tests.cpp
     ${GMOCK_DIR}/mock_matchers/generic_tests.cpp
     ${GMOCK_DIR}/mock_matchers/macro_tests.cpp
     ${GMOCK_DIR}/mock_matchers/member_tests.cpp
     ${GMOCK_DIR}/mock_matchers/multiargument_tests.cpp
     ${GMOCK_DIR}/mock_matchers/pointer_tests.cpp
     ${GMOCK_DIR}/mock_matchers/predicate_tests.cpp
     ${GMOCK_DIR}/mock_matchers/string_tests.cpp
     ${GMOCK_DIR}/mock_matchers/wildcard_tests.cpp
     ${GMOCK_DIR}/mock_tests/mock_tests.cpp
     ${GMOCK_DIR}/mock_tests/convention_tests.cpp
     ${GMOCK_DIR}/mock_tests/action_tests.cpp
     ${GMOCK_DIR}/mock_tests/function_tests.cpp
     ${GMOCK_DIR}/mock_tests/method_tests.cpp
     ${GMOCK_DIR}/mock_tests/order_tests.cpp
     ${GMOCK_DIR}/mock_tests/output_tests.cpp)

# Add main qualification target.
qual_add_target(
    ${PROJECT_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/source/src/validation_sample_code.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/source/src/validation_mock_class.cpp
    ${GTEST_TESTS}
    ${GMOCK_TESTS})

# If target platform is non-baremetal, add optional tests.
if(NOT GTEST_OS_BARE_METAL)
    qual_add_target(gtest_brief ${CMAKE_CURRENT_SOURCE_DIR}/source/test/options_test/gtest_brief_tests.cpp)
    qual_add_target(gtest_filter ${CMAKE_CURRENT_SOURCE_DIR}/source/test/options_test/gtest_filter_tests.cpp)
    qual_add_target(gtest_output ${CMAKE_CURRENT_SOURCE_DIR}/source/test/options_test/gtest_output_tests.cpp)
    qual_add_target(gtest_shuffle ${CMAKE_CURRENT_SOURCE_DIR}/source/test/options_test/gtest_shuffle_tests.cpp)
    qual_add_target(gtest_repeat ${CMAKE_CURRENT_SOURCE_DIR}/source/test/options_test/gtest_repeat_tests.cpp)
    qual_add_target(gtest_death_test_style ${CMAKE_CURRENT_SOURCE_DIR}/source/test/options_test/gtest_death_test_style_tests.cpp)
endif()

# Calculate fingerprints as a last step.
qual_print_executable_sha()
