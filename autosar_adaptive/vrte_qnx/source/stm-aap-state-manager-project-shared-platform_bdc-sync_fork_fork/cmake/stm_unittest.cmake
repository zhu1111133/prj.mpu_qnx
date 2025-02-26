#==============================================================================
# C O P Y R I G H T
#------------------------------------------------------------------------------
# Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
#
# This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
# distribution is an offensive act against international law and may be
# prosecuted under federal law. Its content is company confidential.
#==============================================================================

# This file defines functions that create unit test binaries and modules for STM.
# It also reads the options TESTS_VRTE and CTC_COVERAGE.

# Include CTC if CTC_COVERAGE is ON.
if(CTC_COVERAGE)
    set(Coverage_DIR "${CONAN_LIB_DIRS_CTC}/cmake/coverage")
    find_package(Coverage CONFIG REQUIRED)
endif()

# Set coverage instrumentation based on whether DO_COVERAGE is ON or OFF.
function(add_test_coverage TARGET)
    if(CTC_COVERAGE)
        coverage_instrument_targets(
            TARGETS ${TARGET}
            VERBOSE True)
    else()
        target_compile_options(${TARGET} PRIVATE -g -fprofile-arcs -ftest-coverage)
        target_link_options(${TARGET} PRIVATE -fprofile-arcs -ftest-coverage)
    endif()
endfunction()

# Create a unit test and apply a default configuration on it.
function(stm_unittest)
    cmake_parse_arguments(
        ARG             # Prefix
        "EXPORT_DYNAMIC_WHOLE_ARCHIVE_GENERIC" # Options
        "NAME;TYPE" # Single value parameters
        "SOURCES;HELPER_SOURCES;INCLUDE_DIRS;LIBRARIES" # Multi value parameters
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
    add_executable(${ARG_NAME} ${ARG_SOURCES} ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/main.cpp)
    add_dependencies(${TEST_TARGET} ${ARG_NAME})

    # The directories are prepended to override the directories coming via the toolchain settings which includes the "include" folder from _dep_QNX_<arch> folder
    # Otherwise the stubs written specifically for UTs are not resolved correctly.
    target_include_directories(${ARG_NAME} BEFORE PRIVATE ${ARG_INCLUDE_DIRS})

    # Redirect traces to stdout.
    target_compile_definitions(${ARG_NAME} PRIVATE VRTE_STM_LOG_TO_STDOUT)

    # Enable code coverage instrumentation.
    add_test_coverage(${ARG_NAME})

    if(ARG_EXPORT_DYNAMIC_WHOLE_ARCHIVE_GENERIC)
        target_link_libraries(${ARG_NAME} PRIVATE
            -Wl,--export-dynamic -Wl,--whole-archive stm-generic -Wl,--no-whole-archive
        )
    else()
        target_link_libraries(${ARG_NAME} PRIVATE stm-generic)
    endif()

    # Link required libraries.
    target_link_libraries(${ARG_NAME} PRIVATE
        stm-events
        GTest::gmock
        GTest::gtest
        execution-manager       # for exm::Thread dependency of stm-generic
    ${flatcfg-lib_LIBRARIES}
        stm_cfg_flatcfg_headers
    )

    if(ARG_LIBRARIES)
        target_link_libraries(${ARG_NAME} PRIVATE ${ARG_LIBRARIES})
    endif()

    if(DEFINED ARG_HELPER_SOURCES)
        # exclude helper sources from instrumentation
        target_sources(${ARG_NAME} INTERFACE ${ARG_HELPER_SOURCES})
    endif()

    set_target_properties(${ARG_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/VRTE_${TYPE}/${ARG_NAME}"
    )
endfunction()

# Create a module library to be used by a unit test and apply a default configuration on it.
function(stm_unittest_module)
    cmake_parse_arguments(
        ARG              # Prefix
        "" # Options
        "TARGET;TYPE"   # Single value parameters
        "SOURCES;INCLUDE_DIRS;LINK_LIBRARIES;DEFINITIONS;INSTALL_FOLDER"  # Multi value parameters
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
    add_dependencies(${TEST_TARGET} ${ARG_TARGET})
    target_link_libraries(${ARG_TARGET} PRIVATE stm-events)
    target_include_directories(${ARG_TARGET} PRIVATE ${ARG_INCLUDE_DIRS})

    # Redirect traces to stdout.
    target_compile_definitions(${ARG_TARGET} PRIVATE VRTE_STM_LOG_TO_STDOUT)

    # Enable code coverage instrumentation.
    add_test_coverage(${ARG_TARGET})

    if(ARG_LINK_LIBRARIES)
        target_link_libraries(${ARG_TARGET} PRIVATE ${ARG_LINK_LIBRARIES})
    endif()

    if(ARG_DEFINITIONS)
        target_compile_definitions(${ARG_TARGET} PRIVATE ${ARG_DEFINITIONS})
    endif()

    if (ARG_INSTALL_FOLDER)
        string(TOLOWER "_${TYPE}_lib" LIB_DIR)
        set(LIB_DIR "${LIB_DIR}/${ARG_INSTALL_FOLDER}")
    else()
        string(TOLOWER "_${TYPE}_lib" LIB_DIR)
    endif()

    set_target_properties(${ARG_TARGET} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/${LIB_DIR}"
    )
endfunction()
