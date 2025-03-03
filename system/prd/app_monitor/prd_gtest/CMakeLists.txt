cmake_minimum_required(VERSION 3.14)
project(prd_gtest C CXX)

# set project root directory which is strongly related to the location of root cmakefile
get_filename_component(PRD_DIR ${CMAKE_CURRENT_SOURCE_DIR}/.. ABSOLUTE)
set(PRD_GTEST_CMAKE_DIR ${PRD_DIR}/prd_gtest/cmake/)

set(UT_NAME "prd_gtest" CACHE STRING "Choose the name of prd module for executable")

set(TEST_CONFIGURATION_FILES_DIR ${CMAKE_CURRENT_BINARY_DIR}/prd_config/)
add_definitions(-DTEST_CONFIGURATION_FILES_DIR="${TEST_CONFIGURATION_FILES_DIR}")

include(${PRD_GTEST_CMAKE_DIR}/common_ut_code.cmake)
include(${PRD_GTEST_CMAKE_DIR}/gtest_helper.cmake)

execute_process(
    COMMAND lcov --version
    OUTPUT_VARIABLE LCOV_VERSION
    OUTPUT_STRIP_TRAILING_WHITESPACE)
string(REGEX MATCH "([0-9]+\\.[0-9]+)" LCOV_VERSION ${LCOV_VERSION})
print_variable(LCOV_VERSION)
set(ENV{LCOV_VERSION} ${LCOV_VERSION})

make_ut(
    NAME 
        ${UT_NAME}
    INSTALL_DIR
        usr/bin        
    SRC
        ${ALL_COMMON_CODE})

target_link_libraries(${UT_NAME} protobuf PRD::XML2)

# install app info configuration files
add_dependencies(${UT_NAME} TARGET_PRD_CONFIG_FILES)

run_ut(VERBOSE DEBUG
    TARGET
        ${UT_NAME}
    OUTDIR
        ${CMAKE_INSTALL_PREFIX})
