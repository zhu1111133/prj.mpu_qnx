include(cmake/Helpers.cmake)
cmake_minimum_required(VERSION 3.20)

# Workaround: Don't warn about undefined preprocessor macros
# This is currently required as the tests are built by VRTEB with '-Wundef' and GTest bloats up the console
add_compile_options("-Wno-undef")

find_package(GTest 1.8 REQUIRED)

find_library(GMOCK gmock)
if (NOT GMOCK)
    message(FATAL_ERROR "ERROR: libgmock not found")
endif()

if(GTEST_FOUND)
   message(STATUS "GTEST_LIBRARIES=${GTEST_LIBRARIES}")
   message(STATUS "GTEST_MAIN_LIBRARIES=${GTEST_MAIN_LIBRARIES}")
   message(STATUS "GTEST_BOTH_LIBRARIES=${GTEST_BOTH_LIBRARIES}")
else()
   message(FATAL_ERROR "gtest libraries not found")
endif() 

set(GTEST_LIBS gtest gtest_main gmock gmock_main)
set(GTEST_LIBS ${GTEST_LIBS} CACHE STRING "Gtest/Gmock libraries")

# FOLDER IN WHICH "utilities" IS STORED
set (UTILITIES "${CMAKE_CURRENT_SOURCE_DIR}/VRTE_UT/utilities")
set (UTILITIES_BT "${CMAKE_CURRENT_SOURCE_DIR}/VRTE_BT/utilities")
set (UTILITIES_CT "${CMAKE_CURRENT_SOURCE_DIR}/VRTE_CT/utilities")

# Name of test-runner application
set(MAIN_TEST_EXE "_main_test_exe")
################################################################################################################

message( STATUS "Selected test type is: ${TEST_TYPE}" )
message( STATUS "Selected test name is: ${TEST_NAME}" )

if("${TEST_TYPE}" STREQUAL "")
    # No test type selected
    if(build_unit_tests)
        add_subdirectory(VRTE_UT)
    endif()
    if(build_component_tests)
        add_subdirectory(VRTE_CT)
    endif()
    if(build_binary_tests)
        add_subdirectory(VRTE_BT)
    endif()
else()
    # Select tests depending on filter
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${TEST_TYPE}")
        add_subdirectory(${TEST_TYPE})
    endif()
endif()
