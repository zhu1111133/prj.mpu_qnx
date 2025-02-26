# @copyright 2021 Robert Bosch GmbH. All rights reserved.

enable_testing()

#
# Locate GTest
find_package(GTest REQUIRED)
#
# locate GMOCK
find_library(GMOCK gmock)

#
# setup interface library
add_library(flatcfg_testing INTERFACE)
target_compile_definitions(
    flatcfg_testing
    INTERFACE
    GTEST_OS_SOLARIS=0
    GTEST_HAS_GLOBAL_WSTRING=0
    GTEST_OS_LINUX=0
    GTEST_OS_WINDOWS=0
    GTEST_OS_WINDOWS_MOBILE=0
    GTEST_OS_WINDOWS_PHONE=0
    GTEST_OS_WINDOWS_RT=0
    GTEST_OS_WINDOWS_DESKTOP=0
    GTEST_OS_WINDOWS_MINGW=0
    GTEST_OS_SYMBIAN=0
    GTEST_OS_MAC=0
    GTEST_OS_HPUX=0
    GTEST_OS_AIX=0
    GTEST_OS_OPENBSD=0
    GTEST_OS_FUCHSIA=0
    GTEST_OS_LINUX_ANDROID=0
    GTEST_OS_CYGWIN=0
    GTEST_OS_SOLARIS=0
    GTEST_USES_PCRE=0
    GTEST_HAS_STD_WSTRING=0
    GTEST_HAS_ABSL=0
    GTEST_ENV_HAS_TR1_TUPLE_=0
    GTEST_HAS_DOWNCAST_=0
    GTEST_HAS_MUTEX_AND_THREAD_LOCAL_=0
    GTEST_HAS_NOTIFICATION_=0
    GTEST_DONT_DEFINE_FAIL=0
    GTEST_DONT_DEFINE_SUCCEED=0
    GTEST_DONT_DEFINE_ASSERT_EQ=0
    GTEST_DONT_DEFINE_ASSERT_NE=0
    GTEST_DONT_DEFINE_ASSERT_LE=0
    GTEST_DONT_DEFINE_ASSERT_LT=0
    GTEST_DONT_DEFINE_ASSERT_GE=0
    GTEST_DONT_DEFINE_ASSERT_GT=0
    GTEST_DONT_DEFINE_TEST=0
    )

get_filename_component(GMOCK_LIBRARY_DIR "${GTEST_LIBRARIES}" DIRECTORY)
link_directories(${GMOCK_LIBRARY_DIR})

target_include_directories(
    flatcfg_testing
    INTERFACE
    ${GTEST_INCLUDE_DIRS}
    ${PROJECT_SOURCE_DIR}/tests/
    )

target_link_libraries(
    flatcfg_testing
    INTERFACE
    GTest::gtest_main
    GTest::gmock_main
    )

#
# export flatcfg::Testing
add_library(flatcfg::Testing ALIAS flatcfg_testing)

# interface library which holds the targets as properties and all tested cpp files as sources
add_library(ut-coverage INTERFACE)

#
# Unit test function helper
# - add an executable with NAME
# - add cpp files specified in SRC
# - include standard repository directories 'source' and 'include'
# - include additional directories specified by INCLUDES
# - link flatcfg::Testing automatically
# - maintain list of UT targets
# - maintain list of tested files
function(flatcfg_ut)
    cmake_parse_arguments(FLATCFG_UT
        ""
        "NAME"
        "SRC;INCLUDES;TESTED_FILES"
        ${ARGN}
        )

    add_executable(
        ${FLATCFG_UT_NAME}
        ${FLATCFG_UT_SRC}
        )

    target_include_directories(
        ${FLATCFG_UT_NAME}
        PRIVATE
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include
        ${FLATCFG_UT_INCLUDES}
        ${log-framework-if_MOCK_INCLUDE_DIRS}
        )

    target_link_libraries(
        ${FLATCFG_UT_NAME}
        flatcfg::Testing
        )

    # add tested files to sources to be checked later
    target_sources(ut-coverage INTERFACE ${FLATCFG_UT_TESTED_FILES})

    # add current target to ut-coverage property (used as CTC_TARGETS list later) and propagate
    set_property(
        TARGET ut-coverage
        APPEND
        PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${FLATCFG_UT_NAME}"
        )

    set(FLATCFG_UT_DEST share/demo/test/VRTE_UT/${FLATCFG_UT_NAME})

    install(
        TARGETS ${FLATCFG_UT_NAME}
        RUNTIME DESTINATION ${FLATCFG_UT_DEST}
        COMPONENT UT
        )

    # Add the test as dependency to the build target
    add_dependencies(build_UT ${FLATCFG_UT_NAME})
endfunction()

#
# Check if UT for the given sources are available
# Parameters:
# - USED_SOURCES: All sources that need to have a test
# - ABORT (flag): If set, the processing is aborted if not all sources have tests
function(flatcfg_ut_check_all_files_tested)
    # FLATCFG_UT_CHECK_USED_SOURCES contains all used sources
    # FLATCFG_UT_CHECK_ABORT tells if we shall continue or not if not all used sources are tested
    cmake_parse_arguments(FLATCFG_UT_CHECK
        "ABORT" # Options
        ""      # One-Value Args
        "USED_SOURCES" # Multi-Value Args
        ${ARGN}
        )

    if (NOT FLATCFG_UT_CHECK_USED_SOURCES)
        message(FATAL_ERROR "flatcfg_ut_check_all_files_tested: No files given to check")
    endif()


    # Extract the tested sources from the UTs
    get_target_property(FLATCFG_UT_CHECK_SUTS ut-coverage INTERFACE_SOURCES)
    get_target_property(FLATCFG_UT_CHECK_UT_TARGETS ut-coverage INTERFACE_INCLUDE_DIRECTORIES)

    # Remove the generator expressions
    list(TRANSFORM FLATCFG_UT_CHECK_USED_SOURCES GENEX_STRIP)
    list(TRANSFORM FLATCFG_UT_CHECK_SUTS GENEX_STRIP)

    # Sort
    list(SORT FLATCFG_UT_CHECK_USED_SOURCES)
    list(SORT FLATCFG_UT_CHECK_SUTS)

    # Remove duplicates
    list(REMOVE_DUPLICATES FLATCFG_UT_CHECK_USED_SOURCES)
    list(REMOVE_DUPLICATES FLATCFG_UT_CHECK_SUTS)

    # strip project source dir
    list(TRANSFORM FLATCFG_UT_CHECK_SUTS REPLACE "^${PROJECT_SOURCE_DIR}/" "")
    list(TRANSFORM FLATCFG_UT_CHECK_USED_SOURCES REPLACE "^${PROJECT_SOURCE_DIR}/" "")

    # Copy the used sources to a new list, to filter that one afterwards
    list(APPEND FLATCFG_UT_CHECK_UNTESTED ${FLATCFG_UT_CHECK_USED_SOURCES})

    # Filter out the tested files
    list(REMOVE_ITEM FLATCFG_UT_CHECK_UNTESTED ${FLATCFG_UT_CHECK_SUTS})

    list(LENGTH FLATCFG_UT_CHECK_UT_TARGETS   NUM_TESTS)
    list(LENGTH FLATCFG_UT_CHECK_USED_SOURCES NUM_USED)
    list(LENGTH FLATCFG_UT_CHECK_SUTS         NUM_TESTED)
    list(LENGTH FLATCFG_UT_CHECK_UNTESTED     NUM_UNTESTED)

    message(STATUS "Checking if all sources are unit tested")
    message(STATUS "=======================================")
    message(STATUS "UTs found:          ${NUM_TESTS}")
    message(STATUS "Used cpp-files:     ${NUM_USED}")
    message(STATUS "Tested cpp-files:   ${NUM_TESTED}")
    message(STATUS "Files without test: ${NUM_UNTESTED}")
    if (${NUM_UNTESTED} GREATER 0)
        message(STATUS "List of untested cpp-files:")
        
        foreach(UT IN LISTS FLATCFG_UT_CHECK_UNTESTED)
            if (NOT(UT STREQUAL ""))    
                message(STATUS " - ${UT}")
            endif()
        endforeach()
    
        if (${FLATCFG_UT_CHECK_ABORT})
            message(FATAL_ERROR "Not all sources have unit tests - build is aborted")
        endif()
    endif()
endfunction()

#
# software qt test function helper
# - add an executable with NAME
# - add cpp files specified in SRC
# - include standard repository directories 'source/' and 'include'
# - include additional directories specified by INCLUDES
# - link additional directories specified by LINKS
# - link flatcfg::Testing automatically
# - install the binary target to 'share/demo/projname/'
function(flatcfg_bt)
    cmake_parse_arguments(FLATCFG_BT
        ""
        "NAME"
        "SRC;INCLUDES;LINKS"
        ${ARGN}
        )

    add_executable(
        ${FLATCFG_BT_NAME}
        ${FLATCFG_BT_SRC}
        )

    target_include_directories(
        ${FLATCFG_BT_NAME}
        PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${FLATCFG_BT_INCLUDES}
        ${PROJECT_SOURCE_DIR}/external/flatbuffers/include
        )

    target_link_libraries(
        ${FLATCFG_BT_NAME}
        ${FLATCFG_BT_LINKS}
        flatcfg
        flatcfg::Testing
        )

    set(FLATCFG_BT_DEST share/demo/test/VRTE_BT/${FLATCFG_BT_NAME})

    install(
        TARGETS ${FLATCFG_BT_NAME}
        RUNTIME DESTINATION ${FLATCFG_BT_DEST}
        COMPONENT BT
        )

    ## install test helpers
    install(
        PROGRAMS run.sh
        DESTINATION ${FLATCFG_BT_DEST}
        OPTIONAL
        COMPONENT BT
    )

    install(
        PROGRAMS ${CMAKE_SOURCE_DIR}/tests/scripts/test_common.sh.inc
        DESTINATION ${FLATCFG_BT_DEST}
        OPTIONAL
        COMPONENT BT
    )

    # Add the test as dependency to the build target
    add_dependencies(build_BT ${FLATCFG_BT_NAME})
endfunction()
