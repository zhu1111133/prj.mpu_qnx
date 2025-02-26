#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# This file defines functions that create unit test binaries and modules for STM.
# It also reads the option DO_COVERAGE.

# build a library from custom test main file to be linked by every test,
# by this way this file is intended to be removed from code coverage reports
add_library(custom_test_main ${PROJECT_SOURCE_DIR}/tests/main.cpp)
target_include_directories(custom_test_main PRIVATE ${PROJECT_SOURCE_DIR}/libs/common/include)
target_link_libraries(custom_test_main PRIVATE googletest)

# Include CTC if DO_COVERAGE is ON.
if(DO_COVERAGE)
    set(CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${PROJECT_SOURCE_DIR}/_tools/vrteb/bin/modules/")
    find_package(CtcHotaLibrary)
    include(vrteb_instrument_ctc)
endif()

# Set coverage instrumentation based on whether DO_COVERAGE is ON or OFF.
function(add_test_coverage TARGET CTC_INI_FILE)
    if(DO_COVERAGE)
        vrteb_instrument_ctc(
            TARGETS ${TARGET}
            SYM "_allInOne"
            INI_FILE "${CTC_INI_FILE}"
            VERBOSE True)
    else()
        target_compile_options(${TARGET} PRIVATE -g -fprofile-arcs -ftest-coverage)
        target_link_options(${TARGET} PRIVATE -fprofile-arcs -ftest-coverage)
    endif()
endfunction()

# Create a unit test and apply a default configuration on it.
function(stm_unittest)
    cmake_parse_arguments(
        ARG              # Prefix
        "USE_EXM_THREAD" # Options
        "TARGET;VRTE_TEST_NAME;CTC_INI_FILE;TYPE" # Single value parameters
        "SOURCES;INCLUDE_DIRS"  # Multi value parameters
        ${ARGN})

    if(NOT ARG_TYPE)
        set(TYPE UT)
        set(TEST_TARGET "stm-ut")
    else()
        set(TYPE ${ARG_TYPE})
        string(TOLOWER ${ARG_TYPE} TEST_TYPE)
        string(CONCAT TEST_TARGET "stm-" ${TEST_TYPE})
    endif()

    # We use our custom main instead of gtest_main to be able to toggle traces.
    add_executable(${ARG_TARGET} ${ARG_SOURCES})
    add_dependencies(${ARG_TARGET} event_name_generator)
    add_dependencies(${TEST_TARGET} ${ARG_TARGET})

    target_include_directories(${ARG_TARGET} PRIVATE ${ARG_INCLUDE_DIRS})

    # Redirect traces to stdout.
    target_compile_definitions(${ARG_TARGET} PRIVATE VRTE_STM_LOG_TO_STDOUT)

    # Enable code coverage instrumentation.
    add_test_coverage(${ARG_TARGET} "${ARG_CTC_INI_FILE}")

    # Link custom test main.
    target_link_libraries(${ARG_TARGET} PRIVATE custom_test_main)

    # Link gtest.
    target_link_libraries(${ARG_TARGET} PRIVATE googletest)

    if(ARG_USE_EXM_THREAD)
        target_link_libraries(${ARG_TARGET} PRIVATE exm-aap-execution-manager-common-executionclient-lib)
        target_compile_definitions(${ARG_TARGET} PRIVATE STM_USE_EXM_THREAD)
    endif()

    # Strip target after linking
    if(DO_STRIP)
        add_custom_command(TARGET ${ARG_TARGET} POST_BUILD COMMAND ${CMAKE_STRIP} --strip-all "$<TARGET_FILE:${ARG_TARGET}>")
    endif()

    message(VERBOSE "${ARG_VRTE_TEST_NAME}_${TYPE} --> ${CMAKE_BINARY_DIR}/VRTE_${TYPE}/${ARG_VRTE_TEST_NAME}")
    set_target_properties(${ARG_TARGET} PROPERTIES
        RUNTIME_OUTPUT_NAME ${ARG_VRTE_TEST_NAME}_${TYPE}
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/VRTE_${TYPE}/${ARG_VRTE_TEST_NAME}"
    )
endfunction()

# Create a module library to be used by a unit test and apply a default configuration on it.
function(stm_unittest_module)
    cmake_parse_arguments(
        ARG              # Prefix
        "USE_EXM_THREAD" # Options
        "TARGET;CTC_INI_FILE;TYPE"   # Single value parameters
        "SOURCES;INCLUDE_DIRS"  # Multi value parameters
        ${ARGN})

    if(NOT ARG_TYPE)
        set(TYPE UT)
        set(TEST_TARGET "stm-ut")
    else()
        set(TYPE ${ARG_TYPE})
        string(TOLOWER ${ARG_TYPE} TEST_TYPE)
        string(CONCAT TEST_TARGET "stm-" ${TEST_TYPE})
    endif()

    add_library(${ARG_TARGET} MODULE ${ARG_SOURCES})
    add_dependencies(${ARG_TARGET} event_name_generator)
    add_dependencies(${TEST_TARGET} ${ARG_TARGET})

    target_include_directories(${ARG_TARGET} PRIVATE ${ARG_INCLUDE_DIRS})

    # Redirect traces to stdout.
    target_compile_definitions(${ARG_TARGET} PRIVATE VRTE_STM_LOG_TO_STDOUT)

    # Enable code coverage instrumentation.
    add_test_coverage(${ARG_TARGET} "${ARG_CTC_INI_FILE}")

    if(ARG_USE_EXM_THREAD)
        target_link_libraries(${ARG_TARGET} PRIVATE exm-aap-execution-manager-common-executionclient-lib)
        target_compile_definitions(${ARG_TARGET} PRIVATE STM_USE_EXM_THREAD)
    endif()

    string(TOLOWER "_${TYPE}_lib" LIB_DIR)
    set_target_properties(${ARG_TARGET} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${LIB_DIR}"
    )

endfunction()
