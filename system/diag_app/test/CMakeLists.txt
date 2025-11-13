cmake_minimum_required(VERSION 3.21)

# Find required packages
find_package(GTest REQUIRED)
find_package(GMock REQUIRED)

# Create the main library
add_library(diag_app_test STATIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp
)

# Make sure stub directory is included for both compilation and includes
target_include_directories(diag_app_test PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
    ${CMAKE_CURRENT_SOURCE_DIR}/utilities
    ${GTEST_INCLUDE_DIRS}
    ${GMOCK_INCLUDE_DIRS}
)

target_compile_definitions(diag_app_test PRIVATE SIOCGDRVSPEC=0x89F0)

# Set compiler flags for better testing
target_compile_options(diag_app_test PRIVATE
    -Wall
    -Wextra
    -Werror
    -g
    -std=c++14
)

# Create test executable
add_executable(diag_app_read_test 
    diag_app_read_test.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../diag_app_read.cpp
)

target_include_directories(diag_app_read_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/stub
    ${CMAKE_CURRENT_SOURCE_DIR}/utilities
    ${GTEST_INCLUDE_DIRS}
    ${GMOCK_INCLUDE_DIRS}
)

target_compile_options(diag_app_read_test PRIVATE
    -Wall
    -Wextra
    -Werror
    -g
    -std=c++14
)

target_link_libraries(diag_app_read_test
    GTest::gtest
    GTest::gtest_main
    GTest::gmock
    pthread
)

# Add test
add_test(NAME DiagAppReadTest COMMAND diag_app_read_test)

# Set test properties
set_tests_properties(DiagAppReadTest PROPERTIES
    TIMEOUT 30
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
)

# Add coverage if supported
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(diag_app_read_test PRIVATE --coverage)
    target_link_libraries(diag_app_read_test PRIVATE --coverage)
endif()

add_dependencies(mpc4_mcu_app_all_unit_tests DiagAppReadTest)