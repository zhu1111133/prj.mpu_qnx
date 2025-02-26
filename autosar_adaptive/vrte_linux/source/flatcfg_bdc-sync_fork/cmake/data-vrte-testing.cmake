# @copyright 2022 Robert Bosch GmbH. All rights reserved.

enable_testing()

#
# load vrte_fs for generate_ecucfg function
include(vrteb_fs_cli)

#
# Locate GTest
find_package(GTest REQUIRED)

#
# locate GMOCK
find_library(GMOCK gmock REQUIRED)

#
# setup interface library
add_library(data_vrte_testing INTERFACE)
target_compile_definitions(
    data_vrte_testing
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
    data_vrte_testing
    INTERFACE
    ${GTEST_INCLUDE_DIRS}
    ${PROJECT_SOURCE_DIR}/tests
)

target_link_libraries(
    data_vrte_testing
    INTERFACE
    GTest::gtest_main
    GTest::gmock_main
)

#
# export data-vrte::Testing
add_library(data-vrte::Testing ALIAS data_vrte_testing)

# interface library which holds the targets as properties and all tested cpp files as sources
add_library(ut-coverage INTERFACE)

# common testscript may contain configurable items, so create it now
configure_file(${CMAKE_SOURCE_DIR}/tests/scripts/test_common.sh.inc.in ${PROJECT_BINARY_DIR}/test_common.sh.inc @ONLY)

# base directory where the tests shall be installed to
set(INSTALL_BASE_PATH "share/test")

#
# Unit test function helper
# - add an executable with NAME
# - add cpp files specified in SRC
# - include standard repository directories 'source/' and 'include'
# - include additional directories specified by INCLUDES
# - link data-vrte::Testing automatically
# - maintain list of UT targets
# - maintain list of tested files
# - install the binary target to 'share/test/VRTE_UT/<NAME>/'
function(data_vrte_ut)
    cmake_parse_arguments(ARGS_UT
        ""
        "NAME"
        "SRC;INCLUDES;TESTED_FILES"
        ${ARGN}
    )

    add_executable(
        ${ARGS_UT_NAME}
        ${ARGS_UT_SRC}
    )

    target_include_directories(
        ${ARGS_UT_NAME}
        PRIVATE
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/tests
        ${ARGS_UT_INCLUDES}
        ${log-framework-if_MOCK_INCLUDE_DIRS}
    )

    target_link_libraries(
        ${ARGS_UT_NAME}
        data-vrte::Testing
        flatcfg-api
    )

    # add tested files to sources to be checked later
    target_sources(ut-coverage INTERFACE ${ARGS_UT_TESTED_FILES})

    # add current target to ut-coverage property (used as CTC_TARGETS list later) and propagate
    set_property(
        TARGET ut-coverage
        APPEND
        PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${ARGS_UT_NAME}"
    )

    set(ARGS_UT_DEST ${INSTALL_BASE_PATH}/VRTE_UT/${ARGS_UT_NAME})

    install(
        TARGETS ${ARGS_UT_NAME}
        RUNTIME DESTINATION ${ARGS_UT_DEST}
        COMPONENT UT
    )

    # Add the test as dependency to the build target
    add_dependencies(build_UT ${ARGS_UT_NAME})
endfunction()

#
# SCT test function helper
# - add an executable with NAME
# - add cpp files specified in SRC
# - include standard repository directories 'source/' and 'include'
# - include additional directories specified by INCLUDES
# - link additional libraries specified by LINKS
# - link data-vrte::Testing automatically
# - install the binary target to 'share/test/VRTE_SCT/<NAME>/'
function(data_vrte_sct)
    cmake_parse_arguments(ARGS_SCT
        ""
        "NAME"
        "SRC;INCLUDES;LINKS"
        ${ARGN}
    )

    add_executable(
        ${ARGS_SCT_NAME}
        ${ARGS_SCT_SRC}
    )

    target_include_directories(
        ${ARGS_SCT_NAME}
        PRIVATE
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/tests/VRTE_UT/mocks
        ${PROJECT_SOURCE_DIR}/tests
        ${PROJECT_SOURCE_DIR}/tests/common
        ${ARGS_SCT_INCLUDES}
    )

    target_link_libraries(
        ${ARGS_SCT_NAME}
        ${ARGS_SCT_LINKS}
        data-vrte::Testing

        # Repository specific
    )

    set(SCT_DEST_DIR ${INSTALL_BASE_PATH}/VRTE_SCT/${ARGS_SCT_NAME})

    install(
        TARGETS ${ARGS_SCT_NAME}
        RUNTIME DESTINATION ${SCT_DEST_DIR}
        COMPONENT SCT
    )

    install(
        PROGRAMS run.sh
        DESTINATION ${SCT_DEST_DIR}
        OPTIONAL
        COMPONENT SCT
    )

    install(
        PROGRAMS ${PROJECT_BINARY_DIR}/test_common.sh.inc
        DESTINATION ${SCT_DEST_DIR}
        OPTIONAL
        COMPONENT SCT
    )

    # Needed for manifests that are possbily used
    install(
        DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/gen
        DESTINATION ${SCT_DEST_DIR}
        OPTIONAL
        COMPONENT SCT
    )

    # Add the test as dependency to the build target
    add_dependencies(build_SCT ${ARGS_SCT_NAME})
endfunction()

#
# software bt test function helper
# - add an executable with NAME
# - add cpp files specified in SRC
# - include standard repository directories 'source/' and 'include'
# - include additional directories specified by INCLUDES
# - link additional libraries specified by LINKS
# - link data-vrte::Testing automatically
# - install the binary target to 'share/demo/test/btname/'
function(data_vrte_bt)
    cmake_parse_arguments(ARGS_BT
        ""
        "NAME"
        "SRC;INCLUDES;LINKS"
        ${ARGN}
    )

    add_executable(
        ${ARGS_BT_NAME}
        ${ARGS_BT_SRC}
    )

    target_include_directories(
        ${ARGS_BT_NAME}
        PRIVATE
        ${PROJECT_SOURCE_DIR}/source
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/tests
        ${ARGS_BT_INCLUDES}
    )

    target_link_libraries(
        ${ARGS_BT_NAME}
        ${ARGS_BT_LINKS}
        data-vrte::Testing

        # Repository specific
        flatcfg
    )

    set(BT_DEST_DIR ${INSTALL_BASE_PATH}/VRTE_BT/${ARGS_BT_NAME})

    install(
        TARGETS ${ARGS_BT_NAME}
        RUNTIME DESTINATION ${BT_DEST_DIR}
        COMPONENT BT
    )

    install(
        PROGRAMS run.sh
        DESTINATION ${BT_DEST_DIR}
        OPTIONAL
        COMPONENT BT
    )

    install(
        PROGRAMS ${PROJECT_BINARY_DIR}/test_common.sh.inc
        DESTINATION ${BT_DEST_DIR}
        OPTIONAL
        COMPONENT BT
    )

    # Attention: If this is changed the run-scripts have to be adapted, too
    install(
        DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/gen
        DESTINATION ${BT_DEST_DIR}
        OPTIONAL
        COMPONENT BT
    )

    # Add the test as dependency to the build target
    add_dependencies(build_BT ${ARGS_BT_NAME})
endfunction()

#
# Check if UT for the given sources are available
# Parameters:
# - USED_SOURCES: All sources that need to have a test
# - ABORT (flag): If set, the processing is aborted if not all sources have tests
function(data_vrte_ut_check_all_files_tested)
    # ARGS_CHECK_UT_USED_SOURCES contains all used sources
    # ARGS_CHECK_UT_ABORT tells if we shall continue or not if not all used sources are tested
    cmake_parse_arguments(ARGS_CHECK_UT
        "ABORT" # Options
        "" # One-Value Args
        "USED_SOURCES" # Multi-Value Args
        ${ARGN}
    )

    if(NOT ARGS_CHECK_UT_USED_SOURCES)
        message(FATAL_ERROR "data_vrte_ut_check_all_files_tested: No files given to check")
    endif()

    # Extract the tested sources from the UTs
    get_target_property(CHECK_UT_SUTS ut-coverage INTERFACE_SOURCES)
    get_target_property(CHECK_UT_TARGETS ut-coverage INTERFACE_INCLUDE_DIRECTORIES)

    # Remove the generator expressions
    list(TRANSFORM ARGS_CHECK_UT_USED_SOURCES GENEX_STRIP)
    list(TRANSFORM CHECK_UT_SUTS GENEX_STRIP)

    # Sort
    list(SORT ARGS_CHECK_UT_USED_SOURCES)
    list(SORT CHECK_UT_SUTS)

    # Remove duplicates
    list(REMOVE_DUPLICATES ARGS_CHECK_UT_USED_SOURCES)
    list(REMOVE_DUPLICATES CHECK_UT_SUTS)

    # strip project source dir
    list(TRANSFORM CHECK_UT_SUTS REPLACE "^${PROJECT_SOURCE_DIR}/" "")
    list(TRANSFORM ARGS_CHECK_UT_USED_SOURCES REPLACE "^${PROJECT_SOURCE_DIR}/" "")

    # Copy the used sources to a new list, to filter that one afterwards
    list(APPEND CHECK_UT_UNTESTED ${ARGS_CHECK_UT_USED_SOURCES})

    # Filter out the tested files
    list(REMOVE_ITEM CHECK_UT_UNTESTED ${CHECK_UT_SUTS})

    list(LENGTH CHECK_UT_TARGETS NUM_TESTS)
    list(LENGTH ARGS_CHECK_UT_USED_SOURCES NUM_USED)
    list(LENGTH CHECK_UT_SUTS NUM_TESTED)
    list(LENGTH CHECK_UT_UNTESTED NUM_UNTESTED)

    message(STATUS "Checking if all sources are unit tested")
    message(STATUS "=======================================")
    message(STATUS "UTs found:          ${NUM_TESTS}")
    message(STATUS "Used cpp-files:     ${NUM_USED}")
    message(STATUS "Tested cpp-files:   ${NUM_TESTED}")
    message(STATUS "Files without test: ${NUM_UNTESTED}")

    if(${NUM_UNTESTED} GREATER 0)
        message(STATUS "List of untested cpp-files:")

        foreach(UT IN LISTS CHECK_UT_UNTESTED)
            if(NOT(UT STREQUAL ""))
                message(STATUS " - ${UT}")
            endif()
        endforeach()

        if(${ARGS_CHECK_UT_ABORT})
            message(FATAL_ERROR "Not all sources have unit tests - build is aborted")
        endif()
    endif()
endfunction()

#
# Generates flatcfg.bin file using vrteb_generate_ecucfg
#
# data_vrte_generate_flatcfg(
#     [TARGET target-to-be-created]
#     [ARXML arxml arxml arxml ...]
#     [SWCL_NAME name]
#     [OUTDIR path]
#     [PROCESS_NAME name]
#     [VERBOSE]
# )
#
# Required params: TARGET, ARXML, SWCL_NAME
# Optional params: OUTDIR, PROCESS_NAME, VERBOSE
#
# Note: TARGET must not be an existing target
#
function(data_vrte_generate_flatcfg)
    # Parse function arguments
    set(options
        "VERBOSE")
    set(one_value_args
        "OUTDIR"
        "TARGET"
        "PROCESS_NAME"
        "SWCL_NAME")
    set(multi_value_args
        "ARXML")
    cmake_parse_arguments(
        PARSE_ARGV 0
        ARGS
        "${options}"
        "${one_value_args}"
        "${multi_value_args}")

    # Inputs check
    set(args_valid TRUE)

    if(NOT DEFINED ARGS_TARGET)
        message(WARNING "TARGET needs to be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()

    if(TARGET ${ARGS_TARGET})
        message(WARNING "TARGET [${ARGS_TARGET}] already exists as a target. This is not allowed, please select a unique name for TARGET when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()

    if(NOT DEFINED ARGS_SWCL_NAME)
        message(WARNING "SWCL_NAME needs to be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()

    if(NOT DEFINED ARGS_ARXML)
        message(WARNING "ARXML needs to be specified when invoking '${CMAKE_CURRENT_FUNCTION}'")
        set(args_valid FALSE)
    endif()

    if(DEFINED ARGS_PROCESS_NAME AND NOT ${ARGS_PROCESS_NAME} STREQUAL "")
        if(NOT ${ARGS_PROCESS_NAME} MATCHES "^([a-z0-9](_?[a-z0-9])*)$")
            message(WARNING "PROCESS_NAME must match regex ^([a-z0-9](_?[a-z0-9])*)$ if it exists and is not an empty string")
            set(args_valid FALSE)
        endif()
    endif()

    if(NOT ${args_valid})
        message(FATAL_ERROR "Aborting '${CMAKE_CURRENT_FUNCTION}' due to invalid parameters")
    endif()

    # Optional inputs check
    if(NOT DEFINED ARGS_OUTDIR)
        set(ARGS_OUTDIR "${CMAKE_CURRENT_BINARY_DIR}/gen/${ARGS_TARGET}")
    endif()

    if(NOT DEFINED ARGS_PROCESS_NAME)
        set(ARGS_PROCESS_NAME "")
    endif()

    # Process name needs an underscore suffix
    if(NOT ${ARGS_PROCESS_NAME} STREQUAL "")
        set(ARGS_PROCESS_NAME "${ARGS_PROCESS_NAME}_")
    endif()

    # Get lower case name because vrteb_generate_ecucfg always makes lower case paths
    string(TOLOWER ${ARGS_SWCL_NAME} SWCL_NAME_LC)

    # Generate files
    if(${ARGS_VERBOSE})
        set(FWD_VERBOSE VERBOSE)
    else()
        set(FWD_VERBOSE "")
    endif()

    vrteb_generate_ecucfg(
        ${FWD_VERBOSE}
        OUTDIR
            "${ARGS_OUTDIR}"
        ECUCFG_LIB
            ${ARGS_TARGET}
        ECUCFG_COMMAND
            "flatbuffers"
        ARXML
            ${ARGS_ARXML}
        BINARY_SCHEMA
            "${ARGS_OUTDIR}/str_flatcfg.fbs"
        BINARY_JSON_DATA
            "${ARGS_OUTDIR}/${SWCL_NAME_LC}/str_${ARGS_PROCESS_NAME}_${ARGS_SWCL_NAME}_flatcfg.json"
        FC_NAME
            "str"
        OTHER_TOOL_OPTIONS
            "-sc" "${ARGS_SWCL_NAME}"
    )
endfunction()
