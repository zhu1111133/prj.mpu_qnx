# @copyright 2021 Robert Bosch GmbH. All rights reserved.

# options should always come first
include(cmake/OptionVariables.cmake)
include(cmake/CreateTest.cmake)
include(cmake/GenerateFlatCfg.cmake)


# ---- Test Dependencies ----

find_package(coverage REQUIRED)
find_package(GTest REQUIRED)
include(GoogleTest)


# ---- Declare Test Groups ----

# sub-test targets
add_custom_target(ara-per-test-bt)
add_custom_target(ara-per-test-ct)
add_custom_target(ara-per-test-ut)

# top level test target
add_custom_target(ara-per-test)
add_dependencies(
    ara-per-test
    ara-per-test-bt
    ara-per-test-ct
    ara-per-test-ut
)

# Note: each custom test target above has a corresponding component with the same name


# ---- Configure Files ----

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/scripts/test_common.sh.inc.in"
    "${PROJECT_BINARY_DIR}/scripts/test_common.sh.inc"
    @ONLY
)


# ---- Define Tests ----

# add helpers subdirectory
add_subdirectory(include)

# add all test subdirectories
add_subdirectory(VRTE_BT)
add_subdirectory(VRTE_CT)  # SCTs
add_subdirectory(VRTE_QT)  # old BTs,  part of ara-per-test-bt  group
add_subdirectory(VRTE_UT)


# ---- Check UT Coverage ----

# this check does not require UT targets to actually be created/built
# it's based on info provided by data_vrte_ut(...)
data_vrte_ut_assert_all_files_tested()
