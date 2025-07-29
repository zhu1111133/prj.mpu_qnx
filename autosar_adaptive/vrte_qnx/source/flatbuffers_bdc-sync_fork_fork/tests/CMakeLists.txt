# @copyright 2024 Robert Bosch GmbH. All rights reserved.

# ---- Initialize Project ----

cmake_minimum_required(VERSION 3.21)

include(cmake/PreventInSourceBuilds.cmake)

project(
    vrte_flatbuffers_test
    DESCRIPTION "Standalone tests for flatbuffers-lib library"
    HOMEPAGE_URL "https://dev.azure.com/bosch-denso-common/VRTE-EcuConfiguration/_git/flatbuffers"
    LANGUAGES CXX
)

# options should always come first
include(cmake/OptionVariables.cmake)
include(cmake/CreateTest.cmake)

# need to enable testing ourselves if we're the root project
if(PROJECT_IS_TOP_LEVEL)
    enable_testing()
endif()


# ---- Dependencies ----

# get GTest
find_package(GTest REQUIRED)
include(GoogleTest)

# the coverage package is found when creating a UT target
# so that we don't depend on it unless building UTs

# get flatbuffers-lib if target doesn't already exist
if(NOT TARGET vrte::flatbuffers)
    find_package(flatbuffers-lib REQUIRED)
endif()


# ---- Declare Test Groups ----

set(test_target_name "vrte-flatbuffers-test")

# sub-test targets
add_custom_target(${test_target_name}-bt)
add_custom_target(${test_target_name}-ct)
add_custom_target(${test_target_name}-ut)

# top level test target
add_custom_target(${test_target_name})
add_dependencies(${test_target_name}
    ${test_target_name}-bt
    ${test_target_name}-ct
    ${test_target_name}-ut
)

# Note: each custom target above has a corresponding component with the same name


# ---- Define Tests ----

# always add include and source; used by all tests
# must be added first to create targets that we use when creating test targets
add_subdirectory(include)
add_subdirectory(source)

# add all test subdirectories
add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_CT)
add_subdirectory(VRTE_UT)
